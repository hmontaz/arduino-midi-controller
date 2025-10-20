#include <arduino.h>
#include <EEPROM.h>

//Indexes
#define COPY_SRC_SET_INDEX 0
#define COPY_SRC_BANK_INDEX 1
#define COPY_COMMAND_INDEX 2
#define COPY_DST_SET_INDEX 3
#define COPY_DST_BANK_INDEX 4
#define COPY_TOTAL_PARAMS 5

#define TOTAL_BANKS 24
#define TOTAL_SETS 8

class CopyTool {
  private:
    byte _index = 0;
    byte _srcSet = 0;
    byte _srcBank = 0;
    byte _command = 0;
    byte _dstSet = 0;
    byte _dstBank = 0;
  public:
    void setIndex(byte index) {
      _index = index;
    }
    byte getIndex() {
      return _index;
    }
    byte getSrcSet() {
      return _srcSet;
    }
    void setSrcBank(byte bank) {
      _srcBank = bank;
    }
    byte getSrcBank() {
      return _srcBank;
    }
    byte setCommand(byte command) {
      _command = command;
    }
    byte getCommand() {
      return _command;
    }
    void setDstBank(byte bank) {
      _dstBank = bank;
    }
    byte getDstSet() {
      return _dstSet;
    }
    byte getDstBank() {
      return _dstBank;
    }
    void editUp() {
      if (_index == COPY_SRC_SET_INDEX)_srcSet = (_srcSet + 1) % TOTAL_SETS;
      if (_index == COPY_SRC_BANK_INDEX)_srcBank = (_srcBank + 1) % TOTAL_BANKS;
      if (_index == COPY_COMMAND_INDEX)_command = (_command + 1) % 2;
      if (_index == COPY_DST_SET_INDEX)_dstSet = (_dstSet + 1) % TOTAL_SETS;
      if (_index == COPY_DST_BANK_INDEX)_dstBank = (_dstBank + 1) % TOTAL_BANKS;
    }
    void editDown() {
      if (_index == COPY_SRC_SET_INDEX)_srcSet = (TOTAL_SETS + _srcSet - 1) % TOTAL_SETS;
      if (_index == COPY_SRC_BANK_INDEX)_srcBank = (TOTAL_BANKS + _srcBank - 1) % TOTAL_BANKS;
      if (_index == COPY_COMMAND_INDEX)_command = (2 + _command - 1) % 2;
      if (_index == COPY_DST_SET_INDEX)_dstSet = (TOTAL_SETS + _dstSet - 1) % TOTAL_SETS;
      if (_index == COPY_DST_BANK_INDEX)_dstBank = (TOTAL_BANKS + _dstBank - 1) % TOTAL_BANKS;
    }
    void goNext() {
      _index = (_index + 1) % COPY_TOTAL_PARAMS;
    }

    void goPrev() {
      _index = (COPY_TOTAL_PARAMS + _index - 1) % COPY_TOTAL_PARAMS;
    }
};

