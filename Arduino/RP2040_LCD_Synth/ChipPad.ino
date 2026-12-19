// Full-screen grid of chip types to choose from, replacing the old row of
// individually hand-positioned buttons in ConfigScreen.ino. This list needs no
// changes when a new chip type is added - the number of buttons, their layout,
// and their labels are all generated from NUM_CHIP_TYPES/chipTypeName(), which
// in turn come from CHIP_LIST in ChipList.h. See the note at the top of
// SynthChip.h for the full process of adding a new chip type.

// The buttons are laid out in a grid, filled left to right then top to bottom.
// The grid has room for CHIPPAD_COLS x CHIPPAD_ROWS chip types. If there are ever
// more than that, extra rows are added and the buttons get shorter to fit.
#define CHIPPAD_COLS 3                //number of button columns
#define CHIPPAD_ROWS 8                //minimum number of button rows
#define CHIPPAD_LEFT 10               //left edge of the button grid
#define CHIPPAD_RIGHT 470             //right edge of the button grid
#define CHIPPAD_TOP 10                //top of the button grid
#define CHIPPAD_BOTTOM 310            //bottom of the button grid
#define CHIPPAD_XSPACING 10           //horizontal gap between buttons
#define CHIPPAD_YSPACING 8            //vertical gap between buttons
#define CHIPPAD_FONT &FreeSansBold12pt7b

LGFX_Button chipKey[NUM_CHIP_TYPES - 1];     //one button per real chip type (excludes NONE)

//------------------------------------------------------------------------------------------
uint8_t doChipSelect(void)
{
  uint8_t sel = chip;
  int n = NUM_CHIP_TYPES - 1;                    //number of selectable chip types
  int rows = (n + CHIPPAD_COLS - 1) / CHIPPAD_COLS;
  if(rows < CHIPPAD_ROWS) rows = CHIPPAD_ROWS;
  int keyW = (CHIPPAD_RIGHT - CHIPPAD_LEFT - (CHIPPAD_COLS - 1) * CHIPPAD_XSPACING) / CHIPPAD_COLS;
  int keyH = (CHIPPAD_BOTTOM - CHIPPAD_TOP - (rows - 1) * CHIPPAD_YSPACING) / rows;

  tft.fillRect(0, 0, 480, 320, TFT_DARKGREY);
  tft.setFont(CHIPPAD_FONT);

  for(uint8_t i = 0; i < n; i++)
  {
    int col = i % CHIPPAD_COLS;
    int row = i / CHIPPAD_COLS;
    chipKey[i].initButton(&tft, CHIPPAD_LEFT + col * (keyW + CHIPPAD_XSPACING) + keyW / 2,
                      CHIPPAD_TOP + row * (keyH + CHIPPAD_YSPACING) + keyH / 2, // x, y (centre), w, h, outline, fill, text
                      keyW, keyH, TFT_WHITE, (i + 1 == chip) ? TFT_DARKGREEN : TFT_BLUE, TFT_WHITE,
                      "", 1);
    chipKey[i].drawButton(0, chipTypeName(i + 1));
  }

  bool done = false;
  while(!done)
  {
    // Pressed will be set true if there is a valid touch on the screen
    bool pressed = getTouchDebounced(&t_x, &t_y);

    // Check if any key coordinate boxes contain the touch coordinates
    for(uint8_t b = 0; b < n; b++)
    {
      if(pressed && chipKey[b].contains(t_x, t_y))
      {
        chipKey[b].press(true);   // tell the button it is pressed
      }
      else
      {
        chipKey[b].press(false);  // tell the button it is NOT pressed
      }
    }

    // Check if any key has changed state
    for(uint8_t b = 0; b < n; b++)
    {
      if(chipKey[b].justPressed())
      {
        sel = b + 1;
        done = true;
        delay(10);  // UI debouncing
      }
    }
  }

  touchConsumed = true;   // caller's next touch poll will ignore this same physical touch until it's released

  return sel;
}
