//sends a jt encoded message 

int jtTicks = 0;
int jtPointer = 0;
int jtStartDelay = 1000;                        //mS from the start of the period to the first symbol (WSJT-X standard)
int jtStartTicks = 0;                           //mS remaining before the first symbol of the current message

double jtInit(void)
{
  double nominal = chipGetFrequency();
  double nomf = 0;
  double thisf = 0;
  double worsterr = 0;
  int period = 60;                              //Digi mode T/R period in seconds
  
  switch(chanData[channel].jtMode)
    {
      case 0:
      return 0;
      break;

      case 1:
      jtEncode.jt4_encode(chanData[channel].jtid , jtBuffer);
      jtToneDelay = JT4_DELAY;
      jtNumberOfTones = 4;
      jtToneSpacing = JT4G_TONE_SPACING;
      jtSymbolCount = JT4_SYMBOL_COUNT;
      period = 60;                              //JT4 uses 60 second periods
      jtStartDelay = 1000;                      //WSJT-X starts JT4 1 second into the period
      break;

      case 2 ... 4: //Q65-15
      Q65Encode(chanData[channel].jtid , jtBuffer);
      jtToneDelay = Q65_DELAY;
      jtNumberOfTones = 65;
      jtToneSpacing = Q65_TONE_SPACING *2;

      if(chanData[channel].jtMode == 3)
       {
        jtToneSpacing = Q65_TONE_SPACING *4;
       }
      if(chanData[channel].jtMode == 4)
       {
        jtToneSpacing = Q65_TONE_SPACING *8;
       }

      jtSymbolCount = Q65_SYMBOL_COUNT;
      period = 15;                              //Q65-15 uses 15 second periods
      jtStartDelay = 500;                       //WSJT-X starts Q65-15 0.5 seconds into the period
      break;

      case 5 ... 8: //Q65-30
      Q65Encode(chanData[channel].jtid , jtBuffer);
      jtToneDelay = Q65_DELAY *2;
      jtNumberOfTones = 65;
      jtToneSpacing = Q65_TONE_SPACING;

      if(chanData[channel].jtMode == 6)
       {
        jtToneSpacing = Q65_TONE_SPACING *2;
       }
      if(chanData[channel].jtMode == 7)
       {
        jtToneSpacing = Q65_TONE_SPACING *4;
       }
      if(chanData[channel].jtMode == 8)
       {
        jtToneSpacing = Q65_TONE_SPACING *8;
       }

      jtSymbolCount = Q65_SYMBOL_COUNT;
      period = 30;                              //Q65-30 uses 30 second periods
      jtStartDelay = 500;                       //WSJT-X starts Q65-30 0.5 seconds into the period
      break;
 
    }

  //Without CW ID the Digi mode message is sent every period.
  //With CW ID the Digi mode message and the CW ID are sent in alternate periods.
  nextjtTime = 0;                               //Digi mode message is scheduled at the start of the period. jtStartDelay sets when the first symbol is sent
  if(chanData[channel].fskMode & CWIDBIT)
    {
      chanData[channel].jtInterval = period * 2;
      chanData[channel].cwidInterval = period * 2;   //override CW interval when Digi mode is active
      nextcwidTime = period;                         //CW ID in the following period (it starts with 1 second of silence)
    }
  else
    {
      chanData[channel].jtInterval = period;
    }

     chipSetFrequency(nominal);
     chipSaveJt(0);                           //save the nominal carrier frequency to JT Index 0
  for(int i = 0;i < jtNumberOfTones;i++)
   {
    nomf = nominal + (chanData[channel].jtTone1 / (double) chanData[channel].extMult) + i * ((jtToneSpacing/1000000.0) / (double) chanData[channel].extMult);
     chipSetFrequency(nomf);
     chipSaveJt(i+1);
     thisf = chipGetFrequency();
     if(abs(thisf - nomf) > worsterr )
     {
       worsterr = abs(thisf - nomf);   
     } 
   }

   chipSetFrequency(nominal);

  jtPointer = 0;
  jtTicks = 0;

  return worsterr * (double) chanData[channel].extMult;
}

//abandon any Digi mode message in progress and return to the nominal carrier. The next message starts from the beginning.
void jtAbort(void)
{
  jtActive = false;
  jtPointer = 0;
  jtTicks = 0;
  chipJtShift(0);
}

//start a Digi mode message. Called at the start of the period; the first symbol is sent jtStartDelay mS later.
void jtStart(void)
{
  jtActive = true;
  jtPointer = 0;
  jtTicks = 0;
  jtStartTicks = jtStartDelay;
}

void jtTick(void)
{
  if(jtActive)
  {
    if(jtStartTicks > 0)                              //waiting for the WSJT-X start time
      {
        jtStartTicks--;
        if(jtStartTicks == 0)
          {
            chipJtShift(jtBuffer[jtPointer++] +1);    //send the first symbol
          }
        return;
      }
    jtTicks++;
    if(jtTicks == jtToneDelay)
      {
        jtTicks = 0;
        if(jtPointer == jtSymbolCount) 
          {
            jtActive = false;
            jtPointer =  0;
            chipJtShift(0);                                 //Reset to nominal carrier frequency
          }
        else
        {
         chipJtShift(jtBuffer[jtPointer++] +1);
        }
      }
  }
}