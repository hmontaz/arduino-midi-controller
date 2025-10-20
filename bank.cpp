#include <arduino.h>
#include <EEPROM.h>

//#define bytesPerPreset 4
//#define presetsPerBank 5

class Bank {
  private:
    byte _bank = 0;
    byte _temp_bank = 0;
    byte _preset = 0;

    int getPresetAddress(byte bank, byte preset)
    {
      return presetsOffset + bytesPerPreset * (bank * presetsPerBank + preset);
    }

  public:
    static const int names_offset = 512;
    static const byte name_length = 16;
    static const byte total_banks = 24;
    static const byte presetsOffset = 32;
    static const byte bytesPerPreset = 4;
    static const byte presetsPerBank = 5;


    void saveName(byte bank, String s)
    {
      int address = names_offset + bank * name_length;
      for (byte i = 0; i < name_length; i++) {
        if (i < s.length())
          EEPROM.write(address + i, s[i]);
        else
          EEPROM.write(address + i, ' ');
      }
    }

    byte getBank() {
      return _bank;
    }

    byte getTempBank() {
      return _temp_bank;
    }

    void setTempBank(byte value) {
      _temp_bank = value;
    }

    byte getPreset() {
      return _preset;
    }

    byte getMSB() {
      int address = getPresetAddress(_bank, _preset);
      return EEPROM.read(address);
    }

    byte getLSB() {
      int address = getPresetAddress(_bank, _preset) + 1;
      return EEPROM.read(address);
    }

    byte getPC() {
      int address = getPresetAddress(_bank, _preset) + 2;
      return EEPROM.read(address);
    }

    byte getCH() {
      int address = getPresetAddress(_bank, _preset) + 3;
      return EEPROM.read(address) & 0b1111;
    }

    byte getSysExIndex() {
      int address = getPresetAddress(_bank, _preset) + 3;
      return (EEPROM.read(address) & 0b11110000) >> 4;
    }

    byte savePreset(byte msb, byte lsb, byte pc, byte ch, byte sysexIndex) {
      int address = getPresetAddress(_bank, _preset);
      EEPROM.write(address, msb);
      EEPROM.write(address + 1, lsb);
      EEPROM.write(address + 2, pc);
      EEPROM.write(address + 3, ch | (sysexIndex << 4));
    }

    void setPreset(byte preset) {
      _bank = _temp_bank;
      _preset = constrain(preset, 0, presetsPerBank - 1);
    }

    String getName(byte bank)
    {
      char text[16];
      for (byte i = 0; i < 16; i++) {
        int address = names_offset + i + bank * name_length;
        text[i] = EEPROM.read(address);
      }
      return String(text);
    }

    String getName() {
      return getName(_bank);
    }

    String getTempName() {
      return getName(_temp_bank);
    }

    void tempBankUp() {
      //_temp_bank = constrain(_temp_bank + 1, 0, total_banks - 1);
      _temp_bank = (_temp_bank + 1) % total_banks;
    }

    void tempBankDown() {
      //_temp_bank = constrain(_temp_bank - 1, 0, total_banks - 1);
      _temp_bank = (total_banks + _temp_bank - 1) % total_banks;
    }

    bool isTemp() {
      return _bank != _temp_bank;
    }
    bool Initialized() {
      return EEPROM.read(0) & 0B1000000 == 0;
    }
    void InitAll() {
      return;
      String s = "Song ";
      for (byte i = 0; i < total_banks; i++) {
        _bank = i;
        String name = s + (i + 1);
        while (name.length() < 16) name = name + ' ';
        this->saveName(i, name);
        for (int j = 0; j < presetsPerBank; j++)
        {
          _preset = j;
          this->savePreset(63, i, j, 1, 0);
        }
      }
      EEPROM.write(0, 0b10000000);
      _bank = 0;
      _preset = 0;
    }
    void copy(byte srcSet, byte srcBank, byte dstSet, byte dstBank) {
      int srcAddress = getPresetAddress(srcBank, 0);
      int dstAddress = getPresetAddress(dstBank, 0);
      int n = bytesPerPreset * presetsPerBank;
      for (int i = 0; i < n; i++)
      {
        byte value = EEPROM.read(srcAddress + i);
        EEPROM.write(dstAddress + i, value);
      }
      String name = getName(srcBank);
      saveName(dstBank, name);
    }

    void swap(byte srcSet, byte srcBank, byte dstSet, byte dstBank) {
      int srcAddress = getPresetAddress(srcBank, 0);
      int dstAddress = getPresetAddress(dstBank, 0);
      int n = bytesPerPreset * presetsPerBank;
      for (int i = 0; i < n; i++)
      {
        byte tempA = EEPROM.read(srcAddress + i);
        byte tempB = EEPROM.read(dstAddress + i);
        EEPROM.write(srcAddress + i, tempB);
        EEPROM.write(dstAddress + i, tempA);
      }
      String nameA = getName(srcBank);
      String nameB = getName(dstBank);
      saveName(srcBank, nameB);
      saveName(dstBank, nameA);
    }

};
