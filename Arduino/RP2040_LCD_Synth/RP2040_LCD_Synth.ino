// Synthesiser controller with touchscreen LCD interface
// Colin Durbridge G4EML 2024
// Optional support for LCD controller using crowpanel 3.5" HMI panel.

#include "SynthChip.h"
#include "ChipList.h"

#define LCDVERSION

#define VERSION 2.40

#define EEPROMVER 0x54

#define NUMBEROFCHANNELS 10

//Global values...

//enum chipType and NUM_CHIP_TYPES are both generated from CHIP_LIST in ChipList.h -
//to add a new chip type, edit that list, not this one.
enum chipType
{
  NONE,
  #define CHIP_ENTRY(name, instance) name,
  CHIP_LIST
  #undef CHIP_ENTRY
  NUM_CHIP_TYPES        //always 1 past the last valid chip type; also equals the number of chip types including NONE
};

//Each chip's display name is set in its own constructor (see e.g. MAX2870.ino) and
//retrieved via chipTypeName(index) in redirects.ino - there is no separate name list to update.

//Pointer to the SynthChip object for the currently selected chip type.
//Set (and kept in sync with "chip") by chipInit() in redirects.ino.
//To add a new chip type see the notes at the top of SynthChip.h.
SynthChip* activeChip = nullptr;

bool saveRequired = false;

//These values are saved to the eeprom for recall on statup. 
//these values alpply to all channels

uint8_t chip = MAX2870;                 //index to the current chip type (applies to all channels)
uint8_t selChan = 0;                    //FF if channel is externally selected by switches. Channel number to force one channel. 
double refOsc = 100.000 ;               //reference oscillator frequency in MHz (applies to all channels)
uint16_t batcal = 492;                  //battery calibration value

//Bit definitions for fskMode flags

#define CWIDBIT 0x01
#define NOTCWIDBIT 0xFE
#define EXTKEYBIT 0x02
#define NOTEXTKEYBIT 0xFD

//this structure is repeated for each channel

struct chanstruct
{
uint32_t reg[80];                       // allow for up to 80 32 bit registers. 
uint8_t fskMode = 0;                    // 8 flag bits to indicate enabled special FSK modes.  Bit 0 = CWID   Bit 1 = External Key  
uint8_t cwidLen = 1;                    //number of characters in the CWID
uint8_t cwidSpeed = 10;                 //CWID speed in words per minute
uint8_t cwidInterval = 60;              //CWID Inteval in seconds.
float cwidShift = 0;                    //CW ID FSK Shift in MHz 
float keyShift = 0;                     //external key FSK Shift in MHz 
char cwid[32] = " ";                    // up to 30 CWID characters
uint8_t jtMode = 0;                     //JT mode
char jtid[13] = " ";                    //JT Message
float jtTone1 = 0;                      //JT Tone 1 Offset from Nominal Frequency (Mhz)
uint8_t jtInterval = 60;              //Digi mode Interval in seconds.
uint8_t extMult = 1;                    //Multiplcation factor for external frequency multiplier. (used to calculate the correct FSK Shifts.)
};

struct chanstruct chanData[NUMBEROFCHANNELS];


//End of saved values

//Note: numberOfRegs, maxPfd, minPfd, maxOsc, minOsc, jt4Only and jtDisable used to be
//duplicated here as globals, kept in sync with the selected chip by chipInit(). They are
//now read directly from activeChip (e.g. activeChip->numberOfRegs) wherever needed, so
//there is only one copy of this data - the one on the chip object itself.
uint8_t channel = 0;                      //currently active channel.

uint32_t cwidKeyUpN = 1;                  //key up value for the PLL N used to shift the frequency for CWID. Calculated by cwidInit()
uint32_t cwidKeyUpNum = 1;                //Key up value for the PLL numerator used to shift the frequency for CWID. Calculated by cwidInit()
uint32_t cwidKeyUpDen = 1;                //Key up value for the PLL denominator used to shift the frequency for CWID. Calculated by cwidInit()

uint32_t ExtKeyUpN = 1;                  //key up value for the PLL N used to shift the frequency for External Key. Calculated by ExtKeyInit()
uint32_t ExtKeyUpNum = 1;                //Key up value for the PLL numerator used to shift the frequency for External Key. Calculated by ExtKeyInit()
uint32_t ExtKeyUpDen = 1;                //Key up value for the PLL denominator used to shift the frequency for External Key. Calculated by ExtKeyInit()

void saveSettings(void);

#include <EEPROM.h>
#include <SPI.h>
#include <JTEncode.h>



//Digi mode numbers stored in chanData[channel].jtMode
#define JTMODE_NONE   0
#define JTMODE_JT4G   1
#define JTMODE_Q65    2                      // 2 - 4 = Q65-15 A-C, 5 - 8 = Q65-30 A-D
#define JTMODE_JT65A  9                      // 9 - 11 = JT65 A-C
#define JTMODE_JT65C  11
#define JTMODE_PI4    12
#define JTMODE_JT4A   13                     // 13 - 18 = JT4 A-F. JT4G is mode 1.
#define JTMODE_JT4F   18
#define JTMODE_MAX    18

#define JT4_TONE_SPACING         4.375       // 11025 / 2520 Hz for JT4A
#define JT4_SYMBOL_US            228571      // 2520 / 11025 seconds
#define Q65_TONE_SPACING        3.33333       // 3.3333 Hz for Mode 30A
#define Q65_15_SYMBOL_US         150000      // 1800 / 12000 seconds for Q65 15. Q65 30 is twice this.
#define Q65_SYMBOL_COUNT     85          //85 symbols
#define JT65_TONE_SPACING       2.691650390625 // 11025 / 4096 Hz for JT65A. B is x2, C is x4
#define JT65_SYMBOL_US           371519      // 4096 / 11025 seconds
#define PI4_TONE_SPACING        234.375      // 40 * 12000 / 2048 Hz
#define PI4_SYMBOL_US            166667      // 1/6 second
#define PI4_SYMBOL_COUNT         146


uint8_t jtBuffer[256];
uint8_t jtSymbolCount;
uint32_t jtSymbolUs;                    //Digi mode symbol duration in microseconds
double jtToneSpacing;
uint8_t jtNumberOfTones;

uint32_t jtN[67];               //Note Element 0 is the nominal frequency. Element 1 is the Tone 1 frequency. JT65 uses 66 tones.
uint32_t jtNum[67];
uint32_t jtDen[67];


JTEncode jtEncode;

//The local time (position in the 120 second even/odd minute cycle) is kept by the functions in clock.ino.
#define GPS_SYNC_LAG_MS 500             //assumed time into the second at which the GPS RMC sentence has been received
#define GPS_SYNC_TOLERANCE_MS 200       //only correct the local clock if it is further than this from GPS time
#define GPS_TIMEOUT_MS 10000            //GPS considered lost if no valid time for this long
#define MAX_TICK_CATCHUP_MS 50          //longest stall the 1mS ticks will catch up on (e.g. a slow screen redraw)

bool cwidActive = false;                //flag to start sending CW ID
int nextcwidTime = 60;                   //trigger time for next CWID

bool jtActive = false;                  //flag to start Jt Sending
int  nextjtTime = 1;                       //trigger time for next JT sequence

bool lastKeyState = 1;                 //external key state last pass 1 = key up 0 = key down

#define GPSTXPin 0                      //Serial data to GPS module 
#define GPSRXPin 1                      //SeriaL data from GPS module

//The touchscreen board's display/touch SPI wiring uses GPIO 8-16, so channel select and
//external key use different pins here than on the non-LCD board.
#define CHANSEL0Pin 19                  //External channel select pins. Pulled up to 3V3. High is Logic 0 Low is Logic 1
#define CHANSEL1Pin 20
#define CHANSEL2Pin 21
#define CHANSEL3Pin 26
#define EXTKEYPin 27                    //External Key input Pulled upp to 3V3 ground to key

char gpsBuffer[256];                     //GPS data buffer
int gpsPointer;                          //GPS buffer pointer. 
char gpsCh;
int gpsSec = -1;                         //gps Seconds counter 0-59 is even minute, 60-119 is odd minute. -1 is GPS Invalid 
bool gpsActive = false; 
int lastsec=0;
int lastGpsSec = -1;                     //previous valid gpsSec, used to check for two consecutive GPS readings
int gpsH=0;
int gpsM=0;
int gpsS=0;

bool showSync=false;                     //true while the Sync Time button is on screen
int lastSecond = -1;                     //last second of the cycle the scheduler ran. -1 forces it to run the current second.
bool showingGPS = false;
unsigned long lastGpsMillis = 0;         //millis() when the last valid GPS time was received

#include "LGFX_Config.h"   // LovyanGFX display/touch configuration for this hardware (see LGFX_Config.h)
LGFX tft;                   // Display and touch object
// Set REPEAT_CAL to true instead of false to run calibration again, otherwise it will only be done once.
#define REPEAT_CAL false
uint16_t t_x = 0, t_y = 0; // To store the touch coordinates

//Set true by a screen/pad right before it returns after acting on a touch (e.g.
//selecting an item from a popup list). While true, getTouchDebounced() reports
//"not touched" regardless of what the touch controller says, so the same
//physical touch can't immediately bleed through and re-trigger something on the
//screen underneath as soon as it redraws. Cleared automatically the first time
//a genuine release is seen. See getTouchDebounced() in commonScreen.ino.
bool touchConsumed = false;

void setup() 
{
  Serial.begin();                       //USB serial port
  analogReadResolution(12);
  Serial1.setRX(GPSRXPin);              //Configure the GPIO pins for the GPS module
  Serial1.setTX(GPSTXPin);

  pinMode(CHANSEL0Pin, INPUT_PULLUP);   //configure the channel select pins. 
  pinMode(CHANSEL1Pin, INPUT_PULLUP);   //Inverted logic to allow switches to ground. 
  pinMode(CHANSEL2Pin, INPUT_PULLUP);
  pinMode(CHANSEL3Pin, INPUT_PULLUP);

  pinMode(EXTKEYPin, INPUT_PULLUP);     //configure the external Key Input

  Serial1.begin(9600);                  //start GPS port comms on pins 0 and 1
  gpsPointer = 0;
  delay(1000);
  EEPROM.begin(4096);
  if(EEPROM.read(0) == EEPROMVER)        //magic number to indcate EEPROM is valid
    {
      EEPROM.get(1,chip);              //chip type for all channels
      EEPROM.get(2,selChan);           //read the selected channel. 0xFF if externally switched.
      EEPROM.get(3,refOsc);           //reference oscillator for all channels.
      EEPROM.get(11,batcal);          //battery cal factor 
      EEPROM.get(13,chanData);         //get channel data structure.
      if(selChan == 255)
        {
          channel = readChannelInputs();      //read the channel select bits. 
        }
      else
        {
          channel = selChan;          //fix the channel number. 
        } 
    }
  else
    {
      changeChip();                 //blank/invalid EEPROM - force reset of all channels to valid defaults.
    }
   chipInit();
   initChannel();
   clockReset();                        //until GPS or the Sync button sets it, start the cycle at power up

  tft.init();
  tft.setRotation(1);
  tft.setBrightness(255);             // backlight fully on (TFT_eSPI did this automatically in init())
  if(homeScreenTouched())
   {
    while(homeScreenTouched());
    delay(1000);
    touch_calibrate(1);
   }
   else
   {
    touch_calibrate(0);
   }
  homeScreenUpdate();

}

void loop() 
{
  Serial.print("\n");
  Serial.print(chipTypeName(chip));
  Serial.println(" Synthesiser programmed, Sleeping");

  chipUpdate();
  delay(100);
  chipUpdate();
  
  unsigned long tickTimer = millis();
  while(1)
   {
     while(tickTimer == millis());          //wait for the next 1mS timeslot
     unsigned long now = millis();
     unsigned long elapsedMs = now - tickTimer;   //normally 1, more if the last pass was slow
     tickTimer = now;
     if(elapsedMs > MAX_TICK_CATCHUP_MS) elapsedMs = 1;   //returning from a blocking screen. Don't burst out a backlog of ticks.

//synchronise the local clock to the GPS clock if available

     if((gpsSec !=-1)&&(gpsS != lastsec))
       {
        lastsec=gpsS;
        displayGPS();
        showingGPS = true;
        lastGpsMillis = now;
        //Need two consecutive readings, so a stale sentence left in the serial buffer after a blocking screen can't set the clock wrongly.
        if((lastGpsSec != -1) && (gpsSec == (lastGpsSec + 1) % 120))
         {
          int32_t gpsMs = gpsSec * 1000L + GPS_SYNC_LAG_MS;
          if(abs(clockErrorMs(gpsMs)) > GPS_SYNC_TOLERANCE_MS)
           {
            clockSet(gpsMs);
           }
         }
        lastGpsSec = gpsSec;
       }

    if(showingGPS && (now - lastGpsMillis > GPS_TIMEOUT_MS))
      {
        showingGPS = false;
        gpsSec = -1;
        lastGpsSec = -1;
        homeScreenUpdate();
      }

     if(selChan == 255)             //external chaannel selection
       {
         uint8_t newChan=readChannelInputs();
         if(newChan != channel)
           {
            channel=newChan;
            jtActive = false;
            cwidActive = false;
            chipUpdate();
            initChannel();
           }

       }

//run the scheduler once for each new second of the cycle

     int seconds = clockSeconds();
     if(seconds != lastSecond)
       {
        int gap = (seconds - lastSecond + 120) % 120;
        int s = (gap <= 3) ? lastSecond : (seconds + 119) % 120;    //a small step forward (e.g. GPS correction) runs each skipped second so no event is missed
        while(s != seconds)
          {
           s = (s + 1) % 120;
           runSchedule(s);
          }
        lastSecond = seconds;
        displayVolts();
        if(showSync) drawSyncButton(seconds);   //the Sync Time button shows the local clock
       }

    for(unsigned long t = 0; t < elapsedMs; t++)        //one tick per elapsed mS keeps CW and Digi mode timing correct after a slow pass
     {
      if(chanData[channel].fskMode & CWIDBIT)
        {
          cwidTick();
        }

      if(chanData[channel].jtMode != 0)
        {
          jtTick();
        }
     }

    if(chanData[channel].fskMode & EXTKEYBIT)
      {
        keyTick();
      }

      if(Serial.available() > 0 )          //test for USB command connected
     {
      bool valid = false;
         while(Serial.available())
         {
           if(Serial.read() == 13)
            {
              valid = true;
            }
         }
       if(!valid) return;
       abortTransmissions();                //abandon any CW ID or Digi mode message. It would be late by the time the menu exits.
       chipExtKey(true);                    //reset to nominal carrier frequency
       mainMenu();                         //the local clock keeps running while the menu system is in use.
       initChannel();
       chipUpdate();    
       Serial.print("\nSynthesiser programmed. Press any key for menu");
       delay(500);
       flushInput();
     }
    
    if(Serial1.available() > 0)           //data received from GPS module on pins 0 and 1
      {
        while(Serial1.available() >0)
          {
            gpsCh=Serial1.read();
            if(gpsCh > 31) gpsBuffer[gpsPointer++] = gpsCh;
            if((gpsCh == 13) || (gpsPointer > 255))
              {
                gpsBuffer[gpsPointer] = 0;
                processNMEA();
                gpsPointer = 0;
              }
          }

      }

   if(homeScreenTouched())
    {
    if(processHomeScreenTouch())
      {
       homeScreenUpdate();
      }
    }   

  }  
}

//start any CW ID or Digi mode transmission scheduled for second s of the 120 second cycle
void runSchedule(int s)
{
  if((chanData[channel].fskMode & CWIDBIT) && (s == nextcwidTime))
    {
     cwidActive = true;                                        //start this CW ID
     nextcwidTime = (s + chanData[channel].cwidInterval) % 120;            //schedule the next CW ID
    }

  if((chanData[channel].jtMode != 0) && (s == nextjtTime))
    {
     if(cwidActive) cwidAbort();                             //a CW ID that has overrun its period is cut off so it cannot clash with the Digi mode message
     jtStart();                                              //start the JT Sequence
     nextjtTime = (s + chanData[channel].jtInterval) % 120;            //schedule the next JT Sequence
    }
}

//abandon any CW ID or Digi mode message in progress, e.g. one interrupted by the Config screen.
//The local clock keeps running, so the next one starts at its normal scheduled time.
void abortTransmissions(void)
{
  if(!cwidActive && !jtActive) return;
  if(cwidActive) cwidAbort();
  if(jtActive) jtAbort();
  chipUpdate();                       //make sure the synthesiser is back on the nominal carrier from the current settings
}

void initChannel()
{
  chipDecodeRegs();
  if(chanData[channel].fskMode & CWIDBIT)
    {
      cwidInit();
    }
   
  if(chanData[channel].fskMode & EXTKEYBIT)
    {
      keyInit();
    }

   if(chanData[channel].jtMode)
     {
       jtInit();
     }


}

void processNMEA(void)
{
  float gpsTime;

 if(strstr(gpsBuffer , "RMC") != NULL)                         //is this the RMC sentence?
  {
    if(strstr(gpsBuffer , ",A,") != NULL)                       // is the data valid?
      {
       int p=strcspn(gpsBuffer , ",");                         // find the first comma
       gpsTime = strtof(gpsBuffer+p+1 , NULL);                 //copy the time to a floating point number
       gpsSec = 60 * ((int(gpsTime) / 100) % 2);                 // count odd and even minutes
       gpsSec = gpsSec + (int(gpsTime) % 100); 
       gpsH=int(gpsTime)/10000;
       gpsM=(int(gpsTime)/100) % 100;
       gpsS= int(gpsTime) % 100;
       gpsActive = true;
      }
    else
     {
       gpsSec = -1;                                            //GPS time not valid
     }
  }


}

uint8_t readChannelInputs(void)
{
  uint8_t ch;
  ch = (digitalRead(CHANSEL3Pin) << 3) | (digitalRead(CHANSEL2Pin) << 2) | (digitalRead(CHANSEL1Pin) << 1) | (digitalRead(CHANSEL0Pin));
  ch = ~ch & 0x0F;           //invert the logic and limit to 4 bits. 
  if(ch > (NUMBEROFCHANNELS -1)) ch = NUMBEROFCHANNELS-1;
  return ch;
}

void saveSettings(void)
{
    EEPROM.write(0, EEPROMVER);         //magic number to indcate EEPROM is valid
    EEPROM.put(1,chip);            //save the chip type
    EEPROM.put(2,selChan);         //Save the currently selected channel
    EEPROM.put(3,refOsc);          //reference oscillator for all channels.
    EEPROM.put(11,batcal);           //battery calibration factor
    EEPROM.put(13,chanData);         //get channel data structure. 
    EEPROM.commit();
}
