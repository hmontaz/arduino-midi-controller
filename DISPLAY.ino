
void _updateDisplay() {
  updateLeds();
  updateCursor();
  displayPlayMode();
  displayEditMode();
  displaySettingMode();
  displayCopyMode();
}

void updateCursor() {
  if (mode == PLAY_MODE)
  {
    lcd.noCursor();
    lcd.noBlink();
  }
  if (mode == EDIT_MODE)
  {
    if (edit_index >= 0 && edit_index < 16) {
      lcd.setCursor(edit_index, 0);
      if (blink(240, 3, 2))
        lcd.cursor();
      else
        lcd.noCursor();
    }
    if (edit_index == SysExIndex_INDEX)
    {
      lcd.noCursor();
      lcd.setCursor(1, 1);
    }
    if (edit_index == CH_INDEX)
    {
      lcd.noCursor();
      lcd.setCursor(3, 1);
    }
    if (edit_index == MSB_INDEX)
    {
      lcd.noCursor();
      lcd.setCursor(5, 1);
    }
    if (edit_index == LSB_INDEX) {
      lcd.noCursor();
      lcd.setCursor(9, 1);
    }
    if (edit_index == PC_INDEX)
    {
      lcd.noCursor();
      lcd.setCursor(13, 1);
    }

  }
}

void _loop_display() {
  if (bank.isTemp() && mode == PLAY_MODE)
  {
    //lcd.setCursor(0, 0);
    lcd.setCursor(0, 1);
    if (blink(200, 3, 2))
      lcd.print(padLeft(bank.getTempBank() + settings.getOpt2(), 2, '0'));
    else
      lcd.print("  ");
  }
}

void displayPlayMode() {
  if (mode != PLAY_MODE) return;
  lcd.setCursor(0, 0);
  //lcd.write(LOCKED_ICON);
  //lcd.write(UNLOCKED_ICON);
  //lcd.write(TWO_ARROWS);
  //lcd.write(NOTE_8);
  //lcd.write(NOTE_16);
  lcd.print(bank.getTempName());
  lcd.setCursor(0, 1);
  lcd.print(padLeft(bank.getTempBank() + settings.getOpt2(), 2, '0'));
  if (bank.isTemp())
    lcd.write(ARROW_RIGHT);
  else
    lcd.print('.');
  lcd.write(byte(bank.getPreset() + 65));
  lcd.print(' ');
  lcd.print(padLeft(bank.getMSB(), 3, '0'));
  lcd.print(' ');
  lcd.print(padLeft(bank.getLSB(), 3, '0'));
  lcd.print(' ');
  lcd.print(padLeft(bank.getPC() + settings.getOpt3(), 3, '0'));
}

void displayEditMode()
{
  if (mode != EDIT_MODE) return;
  lcd.setCursor(0, 0);
  lcd.print(edit_name);

  lcd.setCursor(0, 1);
  //if (edit_index < 16) lcd.write(ARROW_UP);else if (edit_index == SysExSeqIn_INDEX) lcd.write(ARROW_RIGHT); else lcd.print(' ');

  if (edit_sysExIndex == 1)lcd.print('C');
  else if (edit_sysExIndex == 2)lcd.print('P');
  else lcd.print(' ');

  if (edit_index == SysExIndex_INDEX) lcd.write(ARROW_LEFT);
  else if (edit_index == CH_INDEX) lcd.write(ARROW_RIGHT);
  else lcd.write(CH_SYMBOL);

  //if (edit_index == CH_INDEX) lcd.write(ARROW_RIGHT); else lcd.write(CH_SYMBOL);

  lcd.print(padLeft(edit_ch , 2, '0'));

  if (edit_index == MSB_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print(padLeft(edit_msb, 3, '0'));

  if (edit_index == LSB_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print(padLeft(edit_lsb, 3, '0'));

  if (edit_index == PC_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print(padLeft(edit_pc + settings.getOpt3(), 3, '0'));
}

void displaySettingMode()
{
  if (mode != SETTING_MODE) return;
  byte index = settings.getIndex();
  lcd.setCursor(0, 0);
  // Option 0
  if (index == OPT_THRU_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print("Thru  ");
  lcd.write(settings.getOpt_Thru() ? OPTION_SET : OPTION_CLEARED);
  // Option 1
  if (index == OPT_PANIC_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print("Panic ");
  lcd.write(settings.getOpt_Panic() ? OPTION_SET : OPTION_CLEARED);
  // Option 2
  lcd.setCursor(0, 1);
  if (index == OPT2_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print("Bank+1");
  lcd.write(settings.getOpt2() ? OPTION_SET : OPTION_CLEARED);
  // Option 3
  if (index == OPT3_INDEX)lcd.write(ARROW_RIGHT); else lcd.print(' ');
  lcd.print("PC+1  ");
  lcd.write(settings.getOpt3() ? OPTION_SET : OPTION_CLEARED);
}

unsigned long toast_ms;
String toast_text;
bool toast_cleared = true;
bool toast_displayed = false;
void toast(String msg) {
  toast_ms = millis() + 1000;
  toast_text = msg;
  toast_cleared = true;
  toast_displayed = false;
}
void _loop_toast() {
  if (millis() > toast_ms)
  {
    if (!toast_cleared)
    {
      _updateDisplay();
      toast_cleared = true;
    }
    return;
  }
  if (toast_displayed)return;
  //byte x = constrain((16 - toast_text.length()) / 2, 0, 15);
  //lcd.setCursor(x, 0);
  lcd.setCursor(0, 0);
  lcd.print(toast_text);
  lcd.print("                ");
  toast_displayed = true;
  toast_cleared = false;
}

void displayCopyMode() {
  if (mode != COPY_MODE) return;
  byte index = copy.getIndex();
  lcd.setCursor(0, 0);
  lcd.print(" Src      Dst   ");
  lcd.setCursor(0, 1);
  // Source
  if (index == COPY_SRC_SET_INDEX)lcd.print('['); else lcd.print(' ');
  lcd.print(copy.getSrcSet());
  if (index == COPY_SRC_SET_INDEX)
    lcd.print(']');
  else if (index == COPY_SRC_BANK_INDEX)
    lcd.print('[');
  else lcd.print(':');
  lcd.print(padLeft(copy.getSrcBank() + settings.getOpt2(), 2, '0'));
  if (index == COPY_SRC_BANK_INDEX)lcd.print(']'); else lcd.print(' ');
  // Command
  if (index == COPY_COMMAND_INDEX)lcd.print('['); else lcd.print(' ');
  if (copy.getCommand() == COPY_COMMAND)
    lcd.write(POINT_RIGHT);
  else if (copy.getCommand() == SWAP_COMMAND)
    lcd.write(TWO_ARROWS);
  else
    lcd.print('-');//Unknown Command
  if (index == COPY_COMMAND_INDEX)lcd.print(']'); else lcd.print(' ');
  // Dest
  if (index == COPY_DST_SET_INDEX)lcd.print('['); else lcd.print(' ');
  lcd.print(copy.getDstSet());
  if (index == COPY_DST_SET_INDEX)
    lcd.print(']');
  else if (index == COPY_DST_BANK_INDEX)
    lcd.print('[');
  else lcd.print(':');
  lcd.print(padLeft(copy.getDstBank() + settings.getOpt2(), 2, '0'));
  if (index == COPY_DST_BANK_INDEX)lcd.print(']'); else lcd.print(' ');
  //
  lcd.print("     ");
}

