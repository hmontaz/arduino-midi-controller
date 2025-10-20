Encoder encoder(4, 3); // PCB
//Encoder encoder(3, 4);// Prototype

// !"#$%&'()*+,-./0123456789:;<=>?@A
// [ ] 32
// [0] 48
// [A] 65
// [:] 58
// [a] 97
// [{] 123
//volatile bool led;
void _loop_encoder()
{
  /*led = !led;
    digitalWrite(13, led);
    return;*/
  encoder.update();
  if (encoder.isCW())
  {
    if (mode == PLAY_MODE) tempBankUp();
    if (mode == EDIT_MODE) editUp();
    if (mode == SETTING_MODE) settings.editUp();
    if (mode == COPY_MODE) {
      copy.editUp();
      if (copy.getIndex() == COPY_SRC_BANK_INDEX) toast(bank.getName(copy.getSrcBank()));
      if (copy.getIndex() == COPY_DST_BANK_INDEX) toast(bank.getName(copy.getDstBank()));
    }
    _updateDisplay();
  }
  if (encoder.isCCW()) {
    if (mode == PLAY_MODE) tempBankDown();
    if (mode == EDIT_MODE) editDown();
    if (mode == SETTING_MODE) settings.editDown();
    if (mode == COPY_MODE) {
      copy.editDown();
      if (copy.getIndex() == COPY_SRC_BANK_INDEX) toast(bank.getName(copy.getSrcBank()));
      if (copy.getIndex() == COPY_DST_BANK_INDEX) toast(bank.getName(copy.getDstBank()));
    }
    _updateDisplay();
  }
}


void editUp()
{
  bool send = false;
  switch (edit_index)
  {
    case SysExIndex_INDEX:
      edit_sysExIndex = (edit_sysExIndex + 1) % 3;
      send = true;
      break;
    case MSB_INDEX:
      edit_msb++;
      send = true;
      break;
    case LSB_INDEX:
      edit_lsb++;
      send = true;
      break;
    case PC_INDEX:
      edit_pc = (edit_pc + 1) % 128;
      send = true;
      break;
    case CH_INDEX:
      edit_ch = constrain(edit_ch + 1, 1, 16);
      send = true;
      break;
    default:
      edit_name[edit_index] = constrainChar(edit_name[edit_index] + 1);
      break;
  }
  if (send)sendCommands(edit_msb, edit_lsb, edit_pc, edit_ch, edit_sysExIndex);
}

void editDown()
{
  bool send = false;
  switch (edit_index)
  {
    case SysExIndex_INDEX:
      edit_sysExIndex = (3 + edit_sysExIndex - 1) % 3;
      send = true;
      break;
    case MSB_INDEX:
      edit_msb--;
      send = true;
      break;
    case LSB_INDEX:
      edit_lsb --;
      send = true;
      break;
    case PC_INDEX:
      edit_pc = (128 + edit_pc - 1) % 128;
      send = true;
      break;
    case CH_INDEX:
      edit_ch = constrain(edit_ch - 1, 1, 16);
      send = true;
      break;
    default:
      edit_name[edit_index] = constrainChar(edit_name[edit_index] - 1);
      break;
  }
  sendCommands(edit_msb, edit_lsb, edit_pc, edit_ch, edit_sysExIndex);
}




