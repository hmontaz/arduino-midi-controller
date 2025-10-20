#include <EEPROM.h>
#include <HM_Encoder.h>
#include <HM_Button.h>
#include <Mux4051.h>
#include <ShiftRegister.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "bank.cpp"
#include "settings.cpp"
#include "copytool.cpp"

// Modes
#define INIT_MODE 0
#define PLAY_MODE 1
#define EDIT_MODE 2
#define SETTING_MODE 3
#define COPY_MODE 4
//---
#define LONG_HOLD 1000 // ms
#define INIT_DURATION 450 //ms
#define MIN_CHAR 32
#define MAX_CHAR 127
// Editor Indexes
#define SysExIndex_INDEX 16
#define CH_INDEX 17
#define MSB_INDEX 18
#define LSB_INDEX 19
#define PC_INDEX 20
// Characters
#define POINT_RIGHT char(126)
#define POINT_LEFT char(127)

#define ARROW_LEFT byte(0)
#define ARROW_RIGHT byte(1)
#define ARROW_UP byte(2)
#define CH_SYMBOL byte(3)
#define OPTION_SET byte(4)
#define OPTION_CLEARED byte(5)
#define TWO_ARROWS byte(6)
//#define LOCKED_ICON byte(6)
//#define UNLOCKED_ICON byte(7)
byte arrow_right[] = {B01000, B01100, B01110, B01111, B01110, B01100, B01000, B00000};
byte arrow_left[] = {B00010, B00110, B01110, B11110, B01110, B00110, B00010, B00000};
byte arrow_up[] = {B00100, B01110, B11111, B00000, B00000, B00000, B00000, B00000};
//byte arrow_down[] = {B00000, B00000, B00000, B00000, B00000, B11111, B01110, B00100};
byte ch_symbol[] = {B00110, B01000, B01000, B00110, B00000, B01010, B01110, B01010};
byte option_set[] = {B00000, B00000, B11111, B11111, B11111, B11111, B11111, B00000};//full
byte option_cleared[] = {B00000, B00000, B11111, B10001, B10001, B10001, B11111, B00000};
byte two_arrows[] = {B00100, B00010, B11111, B00000, B11111, B01000, B00100, B00000};
//byte locked_icon[] = {B0000000, B01110, B10001, B10001, B11111, B11011, B11011, B11111};
//byte unlocked_icon[] = {B01110, B10001, B00001, B00001, B11111, B11011, B11011, B11111};
//byte note_8[] = {B00100, B00110, B00101, B00101, B00101, B11100, B11100, B01100};
//byte note_16[]= {  B00100,  B00110,  B00101,  B00111,  B00101,  B11101,  B11100,  B01100};
//----------
#define DEVMODE false
// LEDs
// 0-4 Presets
#define LED_SAVE 5
#define LED_MIDI_IN 6   // Green
#define LED_MIDI_OUT 7  // Red

#define COPY_COMMAND 0
#define SWAP_COMMAND 1
//#define NOTE_8 byte(1)
//#define NOTE_16 byte(2)
// MIDI Thru

LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);
Bank bank = Bank();
Settings settings = Settings();
CopyTool copy = CopyTool();
int mode = INIT_MODE;
// Indexes
byte edit_index = 0;
// Edit Variables
String edit_name = "";
byte edit_msb = 0;
byte edit_lsb = 0;
byte edit_pc = 0;
byte edit_ch = 0;
byte edit_sysExIndex = 0;
byte blink_count[] = {0, 0, 0, 0, 0, 0, 0, 0};

void setup() {
  initMIDI();
  //lcd.createChar(0, arrow_right);
  lcd.begin(16, 2);
  lcd.createChar(TWO_ARROWS, two_arrows);
  lcd.createChar(ARROW_LEFT, arrow_left);
  lcd.createChar(ARROW_RIGHT, arrow_right);
  lcd.createChar(ARROW_UP, arrow_up);
  lcd.createChar(CH_SYMBOL, ch_symbol);
  lcd.createChar(OPTION_SET, option_set);
  lcd.createChar(OPTION_CLEARED, option_cleared);
  //lcd.createChar(LOCKED_ICON, locked_icon);
  //lcd.createChar(UNLOCKED_ICON, unlocked_icon);
  //  lcd.createChar(NOTE_8, note_8);
  //  lcd.createChar(NOTE_16, note_16);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Booting...      ");
  lcd.setCursor(0, 1);
  lcd.print("            v1.1");
  //EEPROM.write(0, 255);
  if (!bank.Initialized())
  {
    lcd.setCursor(0, 0);
    lcd.print("Initilizing...  ");
    bank.InitAll();
    //delay(1000);
  }
#if (DEVMODE)
  Serial.begin(9600);
  Serial.println("Init");
#endif
  //attachInterrupt(1, _loop_encoder, CHANGE);
}

void loop() {
  if (millis() % 2 == 0) updateLeds();
  if (millis() % 50 == 0) updateCursor();
  if (millis() > (INIT_DURATION + 50) && mode == INIT_MODE) {
    mode = PLAY_MODE;
    if (settings.getOpt_Panic()) {
      //midi.sendReset
      midiAllNotesOff();
    }
    _updateDisplay();
  }
  _loop_encoder();
  _loop_buttons();
  _loop_MIDI();
  _loop_display();
  _loop_toast();
}

bool blink(int interval, byte on, byte off)
{
  unsigned long i = millis() / interval;
  return i % (on + off ) < on;
}

void save() {
  bank.saveName(bank.getBank(), edit_name);
  bank.savePreset(edit_msb, edit_lsb, edit_pc, edit_ch, edit_sysExIndex);
  blink_count[LED_SAVE] = 5;
  toast("[ Preset Saved ]");
}

void goPlayMode() {
  mode = PLAY_MODE;
  _updateDisplay();
}

void goEditMode() {
  mode = EDIT_MODE;
  //edit_index = 0;
  edit_name = bank.getName();
  edit_msb = bank.getMSB();
  edit_lsb = bank.getLSB();
  edit_pc = bank.getPC();
  edit_ch = bank.getCH();
  edit_sysExIndex = bank.getSysExIndex();
  _updateDisplay();
}

void goSettingMode() {
  mode = SETTING_MODE;
  _updateDisplay();
}

void goCopyMode() {
  copy.setIndex(0);
  copy.setCommand(255);// Set Invalid Command
  //copy.setSrcSet(bank.getSet());
  copy.setSrcBank(bank.getBank());
  //copy.setDstSet();
  copy.setDstBank(bank.getTempBank());
  mode = COPY_MODE;
  _updateDisplay();
}

char constrainChar(char c)
{
  if (c < MIN_CHAR) return MAX_CHAR;
  if (c > MAX_CHAR) return MIN_CHAR;
  return c;
}

int constrainCursor(int index)
{
  if (index < 0) return PC_INDEX;
  if (index > PC_INDEX) return 0;
  return index;
}

void tempBankUp() {
  bank.tempBankUp();
}

void tempBankDown() {
  bank.tempBankDown();
}

void(* resetFunc) (void) = 0; //declare reset function @ address 0

String padLeft(int num, byte len, char c) {
  String result = String(num);
  while (result.length() < len)
    result = c + result;
  return result;
}

String padRight(String s, byte len, char c) {
  String result = s;
  while (result.length() < len)
    result = result + c;
  return result;
}
