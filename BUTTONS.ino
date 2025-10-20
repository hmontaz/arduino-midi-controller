
#define BUTTON_PIN 2
Mux4051 mux(8, 9, 10);
static int mux_index = 0;
Button *buttons[8] = {0, 0, 0, 0, 0, 0, 0, 0};

void _loop_buttons() {
  mux.setIndex(mux_index);
  if (!buttons[mux_index]) {
#if (DEVMODE)
    Serial.print("button init [");
    Serial.print(mux_index);
    Serial.println("]");
#endif
    buttons[mux_index] = new Button(BUTTON_PIN);
  }
  buttons[mux_index]->update();
  if (buttons[mux_index]->rose()) {
#if (DEVMODE)
    Serial.print("Button ");
    Serial.println(mux_index);
#endif
    _handleClick(mux_index);
  }
  if (buttons[mux_index]->fell(LONG_HOLD)) {
#if (DEVMODE)
    Serial.print("Button Held ");
    Serial.println(mux_index);
#endif
    _handleLongClick(mux_index);
  }
  mux_index = (mux_index + 1) % 8;
}

void _handleClick(int index) {
  switch (index)
  {
    case 0:
      if (mode == PLAY_MODE) {
        bank.setPreset(0);
        sendCommands(bank.getMSB(), bank.getLSB(), bank.getPC(), bank.getCH(), bank.getSysExIndex());
      }
      if (mode == EDIT_MODE) edit_index = 0;
      _updateDisplay();
      break;
    case 1:
      if (mode == PLAY_MODE) {
        bank.setPreset(1);
        sendCommands(bank.getMSB(), bank.getLSB(), bank.getPC(), bank.getCH(), bank.getSysExIndex());
      }
      //if (mode == EDIT_MODE) edit_index = CH_INDEX;
      if (mode == EDIT_MODE) edit_index = SysExIndex_INDEX;
      _updateDisplay();
      break;
    case 2:
      if (mode == PLAY_MODE) {
        bank.setPreset(2);
        sendCommands(bank.getMSB(), bank.getLSB(), bank.getPC(), bank.getCH(), bank.getSysExIndex());
      }
      if (mode == EDIT_MODE) edit_index = MSB_INDEX;
      _updateDisplay();
      break;
    case 3:
      if (mode == PLAY_MODE) {
        bank.setPreset(3);
        sendCommands(bank.getMSB(), bank.getLSB(), bank.getPC(), bank.getCH(), bank.getSysExIndex());
      }
      if (mode == EDIT_MODE) edit_index = LSB_INDEX;
      _updateDisplay();
      break;
    case 4:
      if (mode == PLAY_MODE) {
        bank.setPreset(4);
        sendCommands(bank.getMSB(), bank.getLSB(), bank.getPC(), bank.getCH(), bank.getSysExIndex());
      }
      if (mode == EDIT_MODE) edit_index = PC_INDEX;
      _updateDisplay();
      break;
    case 5:// Down Button
      if (mode == PLAY_MODE) tempBankDown();
      if (mode == EDIT_MODE) edit_index = constrainCursor(edit_index - 1);
      if (mode == SETTING_MODE) settings.goPrev();
      if (mode == COPY_MODE) copy.goPrev();
      _updateDisplay();
      break;
    case 6: // Up Button
      if (mode == PLAY_MODE) tempBankUp();
      if (mode == EDIT_MODE) edit_index = constrainCursor(edit_index + 1);
      if (mode == SETTING_MODE) settings.goNext();
      if (mode == COPY_MODE) copy.goNext();
      _updateDisplay();
      break;
    case 7:
      if (mode == PLAY_MODE && bank.isTemp())
      {
        bank.setTempBank(bank.getBank());
        _updateDisplay();
      }
      if (mode == EDIT_MODE && edit_index < 16)
      {
        //[ 0Aa]
        if (edit_name[edit_index] >= 'a')
          edit_name[edit_index] = ' ';
        else if (edit_name[edit_index] >= 'A')
          edit_name[edit_index] = 'a';
        else if (edit_name[edit_index] >= '0')
          edit_name[edit_index] = 'A';
        else if (edit_name[edit_index] >= ' ')
          edit_name[edit_index] = '0';
      }
      _updateDisplay();
      break;
  }
}

void _handleLongClick(int index) {
  switch (index)
  {
    case 0:
      toast("[All Notes Off ]");
      midiAllNotesOff();
      break;
    case 1:
      break;
    case 2:
      break;
    case 3:
      break;
    case 4:
      resetFunc();
      break;
    case 5:
      if (mode == PLAY_MODE) {
        goCopyMode();
        break;
      }
      if (mode == EDIT_MODE)
      {
        //Exit Edit Mode & Discard Changes
        goPlayMode();
      }
      if (mode == SETTING_MODE)
      {
        //Exit Settings & Discard Changes
        settings.load();
        goPlayMode();
      }
      if (mode == COPY_MODE)
      {
        //Exit Copy Mode
        goPlayMode();
      }
      break;
    case 6:
      if (mode == PLAY_MODE)goSettingMode();
      //if(mode==SETTING_MODE) resetFunc();
      break;
    case 7:
      if (mode == PLAY_MODE) {
        goEditMode();
        break;
      }
      if (mode == EDIT_MODE)
      {
        // Save and Exit
        save();
        goPlayMode();
        break;
      }
      if (mode == SETTING_MODE)
      {
        settings.save();
        blink_count[LED_SAVE] = 5;
        goPlayMode();
        toast("[Settings Saved]");
        break;
      }
      if (mode == COPY_MODE)
      {
        byte command = copy.getCommand();
        byte srcSet = copy.getSrcSet();
        byte srcBank = copy.getSrcBank();
        byte dstSet = copy.getDstSet();
        byte dstBank = copy.getDstBank();
        if (command > SWAP_COMMAND) {
          toast("[Select Command]");
          break;
        }
        if (srcSet ==  dstSet && srcBank == dstBank) {
          toast("[Change Src/Dst]");
          break;
        }
        if (command == COPY_COMMAND) {
          bank.copy(srcSet, srcBank, dstSet, dstBank);
          toast("[    Copied    ]");
          goPlayMode();
        }
        if (command == SWAP_COMMAND) {
          bank.swap(srcSet, srcBank, dstSet, dstBank);
          toast("[   Swapped    ]");
          goPlayMode();
        }

      }
  }
}




