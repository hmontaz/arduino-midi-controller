//ShiftRegister shiftRegister(6, 7, 8);
ShiftRegister shiftRegister(7, 6, 5); // PCB
//ShiftRegister shiftRegister(5, 6, 7); //Prototype

byte blink_state[] = {0, 0, 0, 0, 0, 0, 0, 0};
byte getLedValue()
{
  byte leds = 0;
  if (mode == INIT_MODE)
  {
    unsigned long n =  millis() / (INIT_DURATION / 16);
    byte m = n % 8;
    return 1 << m;
  }
  if (mode == PLAY_MODE)
  {
    byte preset = bank.getPreset();
    leds = 1 << preset;
  }
  if (mode == EDIT_MODE)
  {
    if (edit_index <= 15)if (blink(100, 3, 3)) leds |= 0b100000;// LED5
    if (edit_index == SysExIndex_INDEX)if (blink(100, 3, 3)) leds |= 0b1;// LED0
    if (edit_index == CH_INDEX)if (blink(100, 3, 3)) leds |= 0b10;// LED1
    if (edit_index == MSB_INDEX)if (blink(100, 3, 3)) leds |= 0b100;// LED2
    if (edit_index == LSB_INDEX)if (blink(100, 3, 3)) leds |= 0b1000;// LED3
    if (edit_index == PC_INDEX)if (blink(100, 3, 3)) leds |= 0b00010000;// LED4
  }
  if (mode != INIT_MODE) {
    for (byte i = 0; i < 8; i++)
    {
      if (blink_count[i] > 0)
      {
        if (blink(25, 1, 2))
        {
          if (blink_state[i] == 0)
          {
            blink_state[i] = 1;
          }
          leds |= (1 << i);
        }
        else
        {
          if (blink_state[i] == 1)
          {
            blink_state[i] = 0;
            blink_count[i]--;
          }
        }
      }
    }
  }
  return leds;
}
void updateLeds() {
  shiftRegister.Write(getLedValue());
}


