// Control Pins
int RS = 13;
int R_W = 12;
int ENABLE = 14;

// Data Pins
int DB0 = 27;
int DB1 = 26;
int DB2 = 25;
int DB3 = 33;
int DB4 = 32;
int DB5 = 19;
int DB6 = 18;
int DB7 = 5;

const char hello[] = "Hello, Isaac!";

const byte DISPLAY_OFF = 0b00001000;
const byte DISPLAY_ON = 0b00001110;
const byte DISPLAY_CLEAR = 0b00000001;
const byte AUTO_ENTRY_MODE = 0b00000010;
const byte FUNCTION_SET = 0b00111000;

void write_data(byte d) {
  digitalWrite(DB7, (d >> 7) & 1);
  digitalWrite(DB6, (d >> 6) & 1);
  digitalWrite(DB5, (d >> 5) & 1);
  digitalWrite(DB4, (d >> 4) & 1);
  digitalWrite(DB3, (d >> 3) & 1);
  digitalWrite(DB2, (d >> 2) & 1);
  digitalWrite(DB1, (d >> 1) & 1);
  digitalWrite(DB0, (d >> 0) & 1);
}

void turn_off_display() {
  digitalWrite(RS, LOW);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);

  write_data(DISPLAY_OFF);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);
}

void display_on() {
  digitalWrite(RS, LOW);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);

  write_data(DISPLAY_ON);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);
}

void clear_display() {
  digitalWrite(RS, LOW);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);

  write_data(DISPLAY_CLEAR);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);

  delay(2);
}

void entry_mode_set(byte MODE) {
  digitalWrite(RS, LOW);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);
  
  write_data(MODE);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);
}

void function_set() {
  digitalWrite(RS, LOW);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);

  write_data(FUNCTION_SET);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);
}

void write_char(char c) {
  digitalWrite(RS, HIGH);
  digitalWrite(R_W, LOW);
  delayMicroseconds(1);

  write_data((byte) c);
  delayMicroseconds(1);

  digitalWrite(ENABLE, HIGH);
  delayMicroseconds(1);
  digitalWrite(ENABLE, LOW);
  delayMicroseconds(1);
}

void write_string(const char* str) {
  while (*str) {
    write_char(*str);
    str++;
    delayMicroseconds(50);
  }
}

void initialize_display() {
  // Follows initialize sequence on page 13 of data sheet
  delay(50);
  function_set();
  delay(5);

  function_set();
  delayMicroseconds(150);

  function_set();

  turn_off_display();
  clear_display();
  entry_mode_set(AUTO_ENTRY_MODE);

  delayMicroseconds(50);
}

void setup() {
  // Set everything as an output, esp32 data pins can only handle 3.3v, so no input allowed.
  pinMode(DB0, OUTPUT); pinMode(DB1, OUTPUT);
  pinMode(DB2, OUTPUT); pinMode(DB3, OUTPUT);
  pinMode(DB4, OUTPUT); pinMode(DB5, OUTPUT);
  pinMode(DB6, OUTPUT); pinMode(DB7, OUTPUT);
  pinMode(RS, OUTPUT);
  pinMode(R_W, OUTPUT);
  pinMode(ENABLE, OUTPUT);

  // Initialize
  initialize_display();
}

void loop() {
  display_on();
  delayMicroseconds(50);
  write_string(hello);
  delay(1000);
  clear_display();
  turn_off_display();
  delay(1000);
}
