
//Frequency 
#define FREQ_LX 10
#define FREQ_LY 30
#define FREQ_X 135
#define FREQ_Y 5
#define FREQ_W 240
#define FREQ_H 50
#define MHx 395
#define MHy 30

//Mult 
#define M_LX 95
#define M_LY 35

//Power
#define POWER_LX 10
#define POWER_LY 95
#define POWER_X 120
#define POWER_Y 70
#define POWER_W 60
#define POWER_H 50


//Output On/Off Button
#define OUT_LX 250
#define OUT_LY 95
#define OUT_X 370
#define OUT_Y 70
#define OUT_W 50
#define OUT_H 50

//Channel
#define CHANNEL_LX 10
#define CHANNEL_LY 160
#define CHANNEL_X 150
#define CHANNEL_Y 135
#define CHANNEL_W 50
#define CHANNEL_H 50

//GPS
#define GPS_X 200
#define GPS_Y 305

//Configure Button
#define CONFIG_X 10
#define CONFIG_Y 290
#define CONFIG_W 70
#define CONFIG_H 30

//Sync time  Button
#define SYNC_X 280
#define SYNC_Y 290
#define SYNC_W 100
#define SYNC_H 30

//Save Button

#define SAVE_X 400
#define SAVE_Y 290
#define SAVE_W 70
#define SAVE_H 30

//Voltage Display
#define VOLT_X 10
#define VOLT_Y 270
#define VOLT_W 100
#define VOLT_H 30

//Local clock display. Shown in place of the GPS time when there is no GPS.
#define CLOCK_X GPS_X
#define CLOCK_Y GPS_Y
#define CLOCK_W 60


float getVolts(bool raw)
{
  uint16_t vbat = 0;
  for(int i=0;i<10;i++)
   {
    vbat = vbat + analogRead(A3);
   }
  vbat=vbat /10;
  if(raw) return (float) vbat;
  else
  return (float) vbat/batcal;
}

void displayVolts(void)
{
  float vbat = getVolts(0);
  if((vbat > 1.0) & (vbat < 6.0))
  {
  char vstr[24];
  tft.fillRect(VOLT_X, VOLT_Y-10, VOLT_W, VOLT_H, TFT_CYAN);
  sprintf(vstr,"Bat:- %0.2f V",vbat);
  drawLabel(VOLT_X, VOLT_Y, vstr, TFT_BLUE,0);
  }
}
//show the local clock as m:ss within the 2 minute cycle: 0:xx is an even minute, 1:xx an odd minute
void displayClock(int seconds)
{
  char cstr[16];
  tft.fillRect(CLOCK_X, CLOCK_Y-9, CLOCK_W, 18, TFT_CYAN);
  sprintf(cstr, "%d:%02d", seconds / 60, seconds % 60);      //0:xx even minute, 1:xx odd minute
  drawLabel(CLOCK_X, CLOCK_Y, cstr, TFT_BLUE, 0);
}

 void homeScreenUpdate(void)
 {
  tft.fillScreen(TFT_CYAN);
  // Draw numeric Boxes
  drawLabel(FREQ_LX, FREQ_LY, "Freq.", TFT_BLUE,1);
  drawNumBox(FREQ_X, FREQ_Y, FREQ_W, FREQ_H, chipGetFrequency() * chanData[channel].extMult , 6,true);
  drawLabel(MHx,MHy,"MHz",TFT_BLUE,1);

  if(chanData[channel].extMult > 1)
  {
  char ms[8];
  sprintf(ms,"(x%d)",chanData[channel].extMult);
  drawLabel(M_LX, M_LY, ms, TFT_BLUE,0); 
  }
  if(activeChip->hasPowerControl())
  {
  drawLabel(POWER_LX, POWER_LY, "Power", TFT_BLUE, 1);
  drawNumBox(POWER_X, POWER_Y, POWER_W, POWER_H, chipGetPower() , 0, true);
  }
  if(activeChip->hasOutputControl())
  {
  drawLabel(OUT_LX, OUT_LY, "Output", TFT_BLUE,1);  
  drawOnOff(OUT_X, OUT_Y, OUT_W, OUT_H, chipGetOutput());
  }
  drawLabel(CHANNEL_LX, CHANNEL_LY, "Channel", TFT_BLUE, 1);
  drawNumBox(CHANNEL_X, CHANNEL_Y, CHANNEL_W, CHANNEL_H, channel , 0, true);
  drawTextBox(CONFIG_X, CONFIG_Y, CONFIG_W, CONFIG_H, "Config" , true, 0);


  if(!showingGPS && ((chanData[channel].fskMode & CWIDBIT) || (chanData[channel].jtMode >0)))
  {
  drawTextBox(SYNC_X, SYNC_Y, SYNC_W, SYNC_H, "Sync Time" , true, 0);
  showSync = true;
  }

  if(saveRequired)
  {
    drawTextBox(SAVE_X, SAVE_Y, SAVE_W, SAVE_H, "Save" , true, 0);
  }
  displayVolts();
  if(!showingGPS) displayClock(clockSeconds());
 }

 void displayGPS(void)
 {
      if(showSync)
    {
      tft.fillRect(SYNC_X, SYNC_Y, SYNC_W, SYNC_H, TFT_CYAN);
      showSync = false; 
    }
    if(!showingGPS)                    //GPS time has just appeared. Remove the local clock that was shown in its place.
    {
      tft.fillRect(CLOCK_X, CLOCK_Y-9, CLOCK_W, 18, TFT_CYAN);
    }
    char gpsstr[24];
    tft.fillRect(GPS_X+100, GPS_Y-8, 90, 16, TFT_CYAN);
    sprintf(gpsstr,"Time (UTC) = %02d:%02d:%02d",gpsH,gpsM,gpsS);
    drawLabel(GPS_X, GPS_Y, gpsstr, TFT_BLUE,0); 
 }

 bool homeScreenTouched(void)
 {
  //LovyanGFX has no getTouchRawZ(); its XPT2046 driver already rejects
  //readings without sufficient pressure, so just poll the touch directly.
  return getTouchDebounced(&t_x, &t_y);
    
 }

 bool processHomeScreenTouch(void)
 {
  double ret = 0;
  if(touchZone(FREQ_X, FREQ_Y, FREQ_W, FREQ_H))
  {
  ret = getNumber("Enter Frequency" , 12);
  chipSetFrequency(ret / chanData[channel].extMult);
  chipUpdate();
  saveRequired = true;
  return true;
  }

  if(activeChip->hasPowerControl() && touchZone(POWER_X, POWER_Y, POWER_W, POWER_H))
  {
  ret = getNumber("Enter Power",3);
  chipSetPower(ret);
  saveRequired = true;
  return true;
  }

  if(activeChip->hasOutputControl() && touchZone(OUT_X, OUT_Y, OUT_W, OUT_H))
  {
  chipEnableOutput(!chipGetOutput());
  saveRequired = true;
  return true;
  }

  if(touchZone(CHANNEL_X, CHANNEL_Y, CHANNEL_W, CHANNEL_H))
  {
  channel = doMemPad();
  selChan=channel;
  initChannel();
  chipUpdate();
  saveRequired = true;
  return true;
  }

  if(touchZone(CONFIG_X, CONFIG_Y, CONFIG_W, CONFIG_H))
  {
  doConfigScreen();
  abortTransmissions();               //a message interrupted by the Config screen would now be late, so abandon it
  return true;
  }

  if(touchZone(SYNC_X, SYNC_Y, SYNC_W, SYNC_H))
  {
  clockStartCycle();                  //cycle starts (second 0 of an even minute) one second from now
  if(chanData[channel].fskMode & CWIDBIT) cwidInit();
  if(chanData[channel].jtMode >0) jtInit();
  return true;
  }

  if(touchZone(SAVE_X, SAVE_Y, SAVE_W, SAVE_H))
  {
  saveSettings();
  saveRequired = false;
  return true;
  }

  return false;
 }

