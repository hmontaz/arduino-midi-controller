#include <arduino.h>
#include <EEPROM.h>
// Setting Indexes
#define SETTINGS_ADDRESS 0x0
#define OPT_THRU_INDEX 0
#define OPT_PANIC_INDEX 1
#define OPT2_INDEX 2// bank index base (0~255/1-256)
#define OPT3_INDEX 3// pc index base (0~255/1~256)

class Settings {
    bool _opt_thru;
    bool _opt_panic;
    bool _opt2;
    bool _opt3;
    byte _index = 0;
  public:
    Settings() {
      load();
    }
    void load() {
      byte value = EEPROM.read(SETTINGS_ADDRESS);
      _opt_thru = value & 0b0001;
      _opt_panic = value & 0b0010;
      _opt2 = value & 0b0100;
      _opt3 = value & 0b1000;
      /*
      _opt4 = value & 0b00010000;
      _opt5 = value & 0b00100000;
      _opt6 = value & 0b01000000;
      */
    }
    void save() {
      byte value = 0b0;
      value |= _opt_thru ? 0b0001 : 0;
      value |= _opt_panic ? 0b0010 : 0;
      value |= _opt2 ? 0b0100 : 0;
      value |= _opt3 ? 0b1000 : 0;
      /*
      value |= _opt4 ? 0b10000 : 0;
      value |= _opt5 ? 0b100000 : 0;
      value |= _opt6 ? 0b1000000 : 0;
      */
      EEPROM.write(SETTINGS_ADDRESS, value);
    }
    byte getIndex() {
      return _index;
    }
    bool getOpt_Thru() {
      return _opt_thru;
    }
    bool getOpt_Panic() {
      return _opt_panic;
    }
    bool getOpt2() {
      return _opt2;
    }
    bool getOpt3() {
      return _opt3;
    }

    void editUp() {
      if (_index == OPT_THRU_INDEX)_opt_thru = !_opt_thru;
      if (_index == OPT_PANIC_INDEX)_opt_panic = !_opt_panic;
      if (_index == OPT2_INDEX)_opt2 = !_opt2;
      if (_index == OPT3_INDEX)_opt3 = !_opt3;
    }

    void editDown() {
      if (_index == OPT_THRU_INDEX)_opt_thru = !_opt_thru;
      if (_index == OPT_PANIC_INDEX)_opt_panic = !_opt_panic;
      if (_index == OPT2_INDEX)_opt2 = !_opt2;
      if (_index == OPT3_INDEX)_opt3 = !_opt3;
    }

    void goNext() {
      _index = (_index + 1) % 4;
    }

    void goPrev() {
      _index = (4 + _index - 1) % 4;
    }

};

