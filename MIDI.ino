#include <MIDI.h>
MIDI_CREATE_DEFAULT_INSTANCE();

byte sysExArray_0[5] = {0x42, 0x30, 0x50, 0x4E, 0x00}; //Triton Combi
byte sysExArray_1[5] = {0x42, 0x30, 0x50, 0x4E, 0x02}; //Triton Prog
byte last_sysexIndex = 0;

void initMIDI() {
  MIDI.begin();
  MIDI.turnThruOff();
  MIDI.setInputChannel(0);
}

void _send_sysex(byte sysexIndex) {
  //MIDI.sendSysEx(7, sysExArray_0, true);

  if ( sysexIndex != last_sysexIndex)
  {
    if (sysexIndex == 1) MIDI.sendSysEx(sizeof(sysExArray_0), sysExArray_0, false);
    if (sysexIndex == 2) MIDI.sendSysEx(sizeof(sysExArray_1), sysExArray_1, false);
    if (sysexIndex > 0 )  delay(50);
  }
  last_sysexIndex = sysexIndex;
}

void sendCommands(byte msb, byte lsb, byte pc, byte ch, byte sysexIndex)
{
  _send_sysex(sysexIndex);

  MIDI.sendControlChange(0, msb, ch);
  MIDI.sendControlChange(32, lsb, ch);
  MIDI.sendProgramChange(pc, ch);

  blink_count[LED_MIDI_OUT] = sysexIndex == 0 ? 1 : 2;

}

void _loop_MIDI() {

  if (!MIDI.read())return;

  byte type = MIDI.getType();
  byte data1 = MIDI.getData1();
  byte data2 = MIDI.getData2();
  byte ch = MIDI.getChannel();
  bool processed = false;
  if (mode == EDIT_MODE)
  {
    if (type == midi::ControlChange && data1 == 0 && edit_msb != data2) {
      edit_msb = data2;
      edit_index = MSB_INDEX;
      processed = true;
    }
    if (type == midi::ControlChange && data1 == 32 && edit_lsb != data2) {
      edit_lsb = data2;
      edit_index = LSB_INDEX;
      processed = true;
    }
    if (type == midi::ProgramChange && edit_pc != data1)
    {
      edit_pc = data1;
      edit_index = PC_INDEX;
      processed = true;
    }
    if (processed && edit_ch != ch )
    {
      edit_ch = ch;
    }
  }
  if (processed) {
    blink_count[LED_MIDI_IN] = 1;
    _updateDisplay();
  }
  if (settings.getOpt_Thru())
  {
    MIDI.send(type, data1, data2, ch);
    if (type != midi::Clock && type != midi::SystemExclusive)
    {
      blink_count[LED_MIDI_IN] = 1;
      blink_count[LED_MIDI_OUT] = 1;
    }
  }
}

void midiAllNotesOff() {
  //MIDI.send(midi::SystemReset, 0, 0, 1);
  MIDI.sendControlChange(midi::AllNotesOff, 0, 1);
  blink_count[LED_MIDI_OUT] = 1;
}

