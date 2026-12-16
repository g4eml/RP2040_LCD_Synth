//Chip type - single field showing the current chip; tap to open the full
//auto-populated selection list (see ChipPad.ino). No positions to add here
//when a new chip type is added.
#define CHIP_LX 10
#define CHIP_LY 15
#define CHIP_X 130
#define CHIP_Y 5
#define CHIP_W 200
#define CHIP_H 20

//Reference Frequency
#define REF_LX 10
#define REF_LY 40
#define REF_X 180
#define REF_Y 30
#define REF_W 110
#define REF_H 20

//PFD
#define PFD_LX 320
#define PFD_LY 40
#define PFD_X 370
#define PFD_Y 30
#define PFD_W 105
#define PFD_H 20

//MULT
#define MULT_LX 10
#define MULT_LY 65
#define MULT_X 180
#define MULT_Y 55
#define MULT_W 40
#define MULT_H 20

//Key Shift
#define KEYSH_LX 10
#define KEYSH_LY 90
#define KEYSH_X 200
#define KEYSH_Y 80
#define KEYSH_W 100
#define KEYSH_H 20

//CWID
#define CWID_LX 10
#define CWID_LY 115
#define CWID_X 100
#define CWID_Y 105
#define CWID_W 375
#define CWID_H 20

//CWSP
#define CWSP_LX 10
#define CWSP_LY 140
#define CWSP_X 170
#define CWSP_Y 130
#define CWSP_W 50
#define CWSP_H 20

//CWINT
#define CWINT_LX 240
#define CWINT_LY 140
#define CWINT_X 405
#define CWINT_Y 130
#define CWINT_W 50
#define CWINT_H 20


//CW Shift
#define CWSH_LX 10
#define CWSH_LY 165
#define CWSH_X 170
#define CWSH_Y 155
#define CWSH_W 100
#define CWSH_H 20

//CW Enable
#define CWEN_LX 300
#define CWEN_LY 165
#define CWEN_X 380
#define CWEN_Y 155
#define CWEN_W 20
#define CWEN_H 20

//JTmode 0
#define JTM0_LX 10
#define JTM0_LY 190
#define JTM0_X 75
#define JTM0_Y 180
#define JTM0_W 20
#define JTM0_H 20

//JTmode JT4
#define JTM1_LX 110
#define JTM1_LY 190
#define JTM1_X 155
#define JTM1_Y 180
#define JTM1_W 20
#define JTM1_H 20

//JTmode Q65
#define JTM2_LX 190
#define JTM2_LY 190
#define JTM2_X 228
#define JTM2_Y 180
#define JTM2_W 20
#define JTM2_H 20

//JTmode JT65
#define JTM3_LX 263
#define JTM3_LY 190
#define JTM3_X 307
#define JTM3_Y 180
#define JTM3_W 20
#define JTM3_H 20

//JTmode PI4
#define JTM4_LX 342
#define JTM4_LY 190
#define JTM4_X 375
#define JTM4_Y 180
#define JTM4_W 20
#define JTM4_H 20

//Q65 and JT65 Submode
#define Q65M_LX 315
#define Q65M_LY 215
#define Q65M_X 395
#define Q65M_Y 205
#define Q65M_W 80
#define Q65M_H 20


//JTT1
#define JTT1_LX 10
#define JTT1_LY 215
#define JTT1_X 200
#define JTT1_Y 205
#define JTT1_W 100
#define JTT1_H 20

//JTID
#define JTID_LX 10
#define JTID_LY 240
#define JTID_X 90
#define JTID_Y 230
#define JTID_W 200
#define JTID_H 20

//Spare row (new line) - Y=255, LY=265 available for a new field before the Exit button

//Battery Cal
#define BATCAL_LX 10
#define BATCAL_LY 305
#define BATCAL_X 160
#define BATCAL_Y 290
#define BATCAL_W 70
#define BATCAL_H 30

//exit Button

#define EXIT_X 400
#define EXIT_Y 290
#define EXIT_W 70
#define EXIT_H 30


void configScreenUpdate(void) 
{
  tft.fillScreen(TFT_CYAN);
  drawLabel(CHIP_LX, CHIP_LY, "Chip Type", TFT_BLUE,0);
  drawTextBox(CHIP_X, CHIP_Y, CHIP_W, CHIP_H, chipTypeName(chip), false, 0);
  drawLabel(REF_LX, REF_LY, "Reference Oscillator", TFT_BLUE,0);
  drawNumBox(REF_X, REF_Y, REF_W, REF_H, refOsc, 6, false);
  drawLabel(PFD_LX, PFD_LY, "PFD", TFT_BLUE,0);
  drawNumBox(PFD_X, PFD_Y, PFD_W, PFD_H, chipGetPfd(), 6, false);
  drawLabel(MULT_LX, MULT_LY, "External Multiplier X", TFT_BLUE,0);
  drawNumBox(MULT_X, MULT_Y, MULT_W, MULT_H, chanData[channel].extMult, 0, false);
  drawLabel(KEYSH_LX, KEYSH_LY, "Ext Key FSK Shift (Hz)", TFT_BLUE,0);
  drawNumBox(KEYSH_X, KEYSH_Y, KEYSH_W, KEYSH_H, (chanData[channel].keyShift * 1000000.0), 0, false);
  drawLabel(CWID_LX, CWID_LY, "CW Ident", TFT_BLUE,0);
  drawTextBox(CWID_X, CWID_Y, CWID_W, CWID_H, &chanData[channel].cwid[1],false,0);
  drawLabel(CWSP_LX, CWSP_LY, "CW Speed (WPM)", TFT_BLUE,0);
  drawNumBox(CWSP_X, CWSP_Y, CWSP_W, CWSP_H, chanData[channel].cwidSpeed, 0, false);
  drawLabel(CWINT_LX, CWINT_LY, "CW Interval (Secs)", TFT_BLUE,0);
  drawNumBox(CWINT_X, CWINT_Y, CWINT_W, CWINT_H, chanData[channel].cwidInterval, 0, false);
  drawLabel(CWSH_LX, CWSH_LY, "CW FSK Shift (Hz)", TFT_BLUE,0);
  drawNumBox(CWSH_X, CWSH_Y, CWSH_W, CWSH_H, (chanData[channel].cwidShift * 1000000.0), 0, false);
  drawLabel(CWEN_LX, CWEN_LY, "CWID On", TFT_BLUE,0);
  drawOnOff(CWEN_X, CWEN_Y, CWEN_W, CWEN_H, chanData[channel].fskMode & CWIDBIT);
  drawLabel(JTID_LX, JTID_LY, "Digi Ident", TFT_BLUE,0);
  drawTextBox(JTID_X, JTID_Y, JTID_W, JTID_H, chanData[channel].jtid,false,0);
  drawLabel(JTT1_LX, JTT1_LY, "Digi Tone 1 Offset (Hz)", TFT_BLUE,0);
  drawNumBox(JTT1_X, JTT1_Y, JTT1_W, JTT1_H, (chanData[channel].jtTone1 * 1000000.0) , 0, false);
  drawLabel(BATCAL_LX, BATCAL_LY, "Battery Calibrate", TFT_BLUE,0);
  drawNumBox(BATCAL_X, BATCAL_Y, BATCAL_W, BATCAL_H, getVolts(0), 2, false);
  if(!activeChip->jtDisable)
    {
    uint8_t mode = chanData[channel].jtMode;
    drawLabel(JTM0_LX, JTM0_LY, "Digi Off", TFT_BLUE,0);
    drawOnOff(JTM0_X, JTM0_Y, JTM0_W, JTM0_H, mode == JTMODE_NONE);
    drawLabel(JTM1_LX, JTM1_LY, activeChip->jt4Only ? "JT4G" : "JT4", TFT_BLUE,0);
    drawOnOff(JTM1_X, JTM1_Y, JTM1_W, JTM1_H, jtIsJT4(mode));
    drawLabel(JTM4_LX, JTM4_LY, "PI4", TFT_BLUE,0);
    drawOnOff(JTM4_X, JTM4_Y, JTM4_W, JTM4_H, mode == JTMODE_PI4);
    if(!activeChip->jt4Only)
      {
      drawLabel(JTM2_LX, JTM2_LY, "Q65", TFT_BLUE,0);
      drawOnOff(JTM2_X, JTM2_Y, JTM2_W, JTM2_H, jtIsQ65(mode));
      drawLabel(JTM3_LX, JTM3_LY, "JT65", TFT_BLUE,0);
      drawOnOff(JTM3_X, JTM3_Y, JTM3_W, JTM3_H, jtIsJT65(mode));
      if(jtIsJT4(mode) || jtIsQ65(mode) || jtIsJT65(mode))
        {
        drawLabel(Q65M_LX, Q65M_LY, "SubMode", TFT_BLUE,0);
        drawTextBox(Q65M_X, Q65M_Y, Q65M_W, Q65M_H, jtModeName(mode),false,0);
        }
      }
    }
  drawTextBox(EXIT_X, EXIT_Y, EXIT_W, EXIT_H, "Exit" , true, 0);
}


void doConfigScreen(void) 
{
  bool done = false;
  double ret = 0;
  bool pressed;
  configScreenUpdate();
  while(!done)
  {
    pressed = getTouchDebounced(&t_x, &t_y);
    if(pressed)
    {
      if(touchZone(CHIP_X, CHIP_Y, CHIP_W, CHIP_H))
      {
        uint8_t newChip = doChipSelect();
        if(newChip != chip)
        {
          chip = newChip;
          changeChip();
          chipEncodeRegs();
          chipUpdate();
          saveRequired = true;
        }
        configScreenUpdate();
      }

      else if (touchZone(REF_X, REF_Y, REF_W, REF_H)) 
      {
      ret = getNumber("Enter Ref. Freq. (MHz)", 12);
      refOsc = ret;
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(PFD_X, PFD_Y, PFD_W, PFD_H)) 
      {
      double temp = chipGetFrequency();
      ret = getNumber("Enter PFD Freq. (MHz)", 12);
      chipCalcPfd(ret);
      chipSetFrequency(temp);
      chipUpdate();  
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(MULT_X, MULT_Y, MULT_W, MULT_H)) 
      {
      ret = getNumber("Enter Multiplier", 3);
      chanData[channel].extMult = ret;
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(KEYSH_X, KEYSH_Y, KEYSH_W, KEYSH_H)) 
      {
      ret = getNumber("Enter Ext Key FSK (Hz)", 5);
      chanData[channel].keyShift = ret ;
      chanData[channel].keyShift = chanData[channel].keyShift / 1000000.0;      //convert to MHz
      if(chanData[channel].keyShift != 0)
        {
          chanData[channel].fskMode |= EXTKEYBIT;
        }
      else
        {
          chanData[channel].fskMode &= NOTEXTKEYBIT;
        }
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(CWID_X, CWID_Y, CWID_W, CWID_H)) 
      {
      chanData[channel].cwidLen = getText("Enter CWID", &chanData[channel].cwid[1], 32);
      checkCwValid();
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(CWSP_X, CWSP_Y, CWSP_W, CWSP_H)) 
      {
      ret = getNumber("Enter CW Speed (WPM)", 3);
      chanData[channel].cwidSpeed = ret;
      checkCwValid();
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(CWINT_X, CWINT_Y, CWINT_W, CWINT_H)) 
      {
      ret = getNumber("Enter CW Interval (Secs)", 3);
      chanData[channel].cwidInterval = ret;
      checkCwValid();
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(CWSH_X, CWSH_Y, CWSH_W, CWSH_H)) 
      {
      ret = getNumber("Enter CW ID FSK (Hz)", 5);
      chanData[channel].cwidShift = ret ;
      chanData[channel].cwidShift = chanData[channel].cwidShift / 1000000.0;      //convert to MHz
      checkCwValid();
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(CWEN_X, CWEN_Y, CWEN_W, CWEN_H)) 
      {
      if(chanData[channel].fskMode & CWIDBIT)
        {
          chanData[channel].fskMode &= NOTCWIDBIT;
        }
      else
        {
          checkCwValid();
        }      
      configScreenUpdate();
      saveRequired = true;
      }

      else if (touchZone(JTT1_X, JTT1_Y, JTT1_W, JTT1_H)) 
      {
      ret = getNumber("Enter Tone 1 Offset (Hz)", 5);
      chanData[channel].jtTone1 = ret ;
      chanData[channel].jtTone1 = chanData[channel].jtTone1 / 1000000.0;      //convert to MHz
      configScreenUpdate();
      saveRequired = true;
      }

      else if ((!activeChip->jt4Only) && jtIsJT4(chanData[channel].jtMode) && (touchZone(Q65M_X, Q65M_Y, Q65M_W, Q65M_H))) 
      {
        char temp[4];
        bool done = false;
        while(!done)
        {
          getText("Enter JT4 Submode (A-G)", temp, 1);
          if((temp[0] >= 'a') && (temp[0] <= 'g')) temp[0] = temp[0] - 'a' + 'A';
          if((temp[0] >= 'A') && (temp[0] <= 'G'))
          {
          chanData[channel].jtMode = jt4Mode(temp[0]);
          done = true;
          }
        }
        jtInit();
        configScreenUpdate();
        saveRequired = true;
      }

      else if ((!activeChip->jt4Only) && jtIsJT65(chanData[channel].jtMode) && (touchZone(Q65M_X, Q65M_Y, Q65M_W, Q65M_H))) 
      {
        char temp[4];
        bool done = false;
        while(!done)
        {
          getText("Enter JT65 Submode (A-C)", temp, 1);
          if((temp[0] >= 'a') && (temp[0] <= 'c')) temp[0] = temp[0] - 'a' + 'A';
          if((temp[0] >= 'A') && (temp[0] <= 'C'))
          {
          chanData[channel].jtMode = JTMODE_JT65A + temp[0] - 'A';
          done = true;
          }
        }
        jtInit();
        configScreenUpdate();
        saveRequired = true;
      }

      else if ((!activeChip->jt4Only) && jtIsQ65(chanData[channel].jtMode) && (touchZone(Q65M_X, Q65M_Y, Q65M_W, Q65M_H))) 
      {
        char temp[4];
        bool done = false;
        while(!done)
        {
          getText("Enter Q65 Submode (15A-C 30A-D)", temp, 3);
          if(strcmp(temp,"15A")==0)
          {      
          chanData[channel].jtMode = 2;
          done = true;
          }
          if(strcmp(temp,"15B")==0)
          {      
          chanData[channel].jtMode = 3;
          done = true;
          }
          if(strcmp(temp,"15C")==0)
          {      
          chanData[channel].jtMode = 4;
          done = true;
          }
          if(strcmp(temp,"30A")==0)
          {      
          chanData[channel].jtMode = 5;
          done = true;
          }
          if(strcmp(temp,"30B")==0)
          {      
          chanData[channel].jtMode = 6;
          done = true;
          }
          if(strcmp(temp,"30C")==0)
          {      
          chanData[channel].jtMode = 7;
          done = true;
          }
          if(strcmp(temp,"30D")==0)
          {      
          chanData[channel].jtMode = 8;
          done = true;
          }
        }

        configScreenUpdate();
        saveRequired = true;
      }


      else if (touchZone(JTID_X, JTID_Y, JTID_W, JTID_H)) 
      {
        if(jtIsJT4(chanData[channel].jtMode))
        {
          getText("Enter JT4 ID", &chanData[channel].jtid[0], 13);
          jtInit();
        }
        else if(jtIsJT65(chanData[channel].jtMode))
        {
          getText("Enter JT65 ID", &chanData[channel].jtid[0], 13);
          jtInit();
        }
        else if(chanData[channel].jtMode == JTMODE_PI4)
        {
          getText("Enter PI4 ID (Max 8 Chars)", &chanData[channel].jtid[0], 8);
          jtInit();
        }
        else
        {
          for(int i =0;i<13;i++)
           {
            chanData[channel].jtid[i]=0; 
           }
          getText("Enter Q65 Callsign (Max 6 Chars)", &chanData[channel].jtid[0], 6);
          for(int i =0;i<13;i++)
           {
            if(chanData[channel].jtid[i] == 0) chanData[channel].jtid[i]=' '; 
           }
          getText("Enter Q65 Locator (4 Chars)", &chanData[channel].jtid[7], 4);
          chanData[channel].jtid[11] = 0;
          jtInit();
        }

        configScreenUpdate();
        saveRequired = true;
      }

      else if ((!activeChip->jtDisable) && (touchZone(JTM0_X, JTM0_Y, JTM0_W, JTM0_H))) 
      {
      chanData[channel].jtMode = 0;
      configScreenUpdate();
      saveRequired = true;
      }

      else if ((!activeChip->jtDisable) && (touchZone(JTM1_X, JTM1_Y, JTM1_W, JTM1_H))) 
      {
      chanData[channel].jtMode = 1;
      jtInit();
      configScreenUpdate();
      saveRequired = true;
      }

      else if ((!activeChip->jt4Only) && (touchZone(JTM2_X, JTM2_Y, JTM2_W, JTM2_H))) 
      {
      chanData[channel].jtMode = 2;
      jtInit();
      configScreenUpdate();
      saveRequired = true;
      }

      else if ((!activeChip->jt4Only) && (touchZone(JTM3_X, JTM3_Y, JTM3_W, JTM3_H))) 
      {
      chanData[channel].jtMode = JTMODE_JT65A;
      jtInit();
      configScreenUpdate();
      saveRequired = true;
      }

      else if ((!activeChip->jtDisable) && (touchZone(JTM4_X, JTM4_Y, JTM4_W, JTM4_H))) 
      {
      chanData[channel].jtMode = JTMODE_PI4;
      jtInit();
      configScreenUpdate();
      saveRequired = true;
      }

      else if(touchZone(BATCAL_X, BATCAL_Y, BATCAL_W, BATCAL_H)) 
      {
      ret = getNumber("Enter Measured Voltage ", 4);
      batcal = round(getVolts(1)/(ret));
      configScreenUpdate();
      saveRequired = true;
      }
      

      else if (touchZone(EXIT_X, EXIT_Y, EXIT_W, EXIT_H)) 
      {
      done = true;
      }  
    }
  }
}


void checkCwValid(void)
{
  if((chanData[channel].cwidInterval != 0) && (chanData[channel].cwidShift != 0) && (chanData[channel].cwidSpeed != 0) && (chanData[channel].cwidLen > 1))
   {
     cwidInit();
     chanData[channel].fskMode |= CWIDBIT;
   }
   else
   {
     chanData[channel].fskMode &= NOTCWIDBIT;
   }
}

