#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pins
#define DATA_PIN 23
#define CLOCK_PIN 18
#define LATCH_PIN 5

#define NUM_PHASES 8
#define SETTLE_TIME 80

// Variables
int bestPhase = 0;
float bestSNR = -9999;
float currentSNR = 0;

// Patterns
uint8_t SR1_patterns[NUM_PHASES] = {
  0b00000000, 0b00001111, 0b00111111, 0b11111111,
  0b11110000, 0b11000000, 0b10000000, 0b01010101
};

uint8_t SR2_patterns[NUM_PHASES] = {
  0b00000000, 0b11110000, 0b11111100, 0b11111111,
  0b00001111, 0b00000011, 0b00000001, 0b10101010
};

// =============================
void sendPattern(int phase) {
  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, SR2_patterns[phase]);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, SR1_patterns[phase]);
  digitalWrite(LATCH_PIN, HIGH);
}

// =============================
// READ ONE SNR VALUE
float readOneSNR() {
  String data = "";

  while (true) {
    if (Serial.available()) {
      char c = Serial.read();

      if (c == '\n') {
        return data.toFloat();
      } else {
        data += c;
      }
    }
  }
}

// =============================
// GLOBAL SCAN
void runScan() {

  bestSNR = -9999;

  for (int i = 0; i < NUM_PHASES; i++) {

    sendPattern(i);

    // LCD -> scanning
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Scanning...");
    lcd.setCursor(0, 1);
    lcd.print("Phase:");
    lcd.print(i);

    delay(SETTLE_TIME);

    float snr = readOneSNR();  // read from LabVIEW

    // Show SNR of that phase
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("P:");
    lcd.print(i);
    lcd.print(" SNR:");
    lcd.print(snr, 1);

    delay(500);

    if (snr > bestSNR) {
      bestSNR = snr;
      bestPhase = i;
    }
  }

  // Lock best phase
  sendPattern(bestPhase);

  // Show best result
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("BEST PH:");
  lcd.print(bestPhase);

  lcd.setCursor(0, 1);
  lcd.print("SNR:");
  lcd.print(bestSNR, 1);

  delay(2000);
}

// =============================
void setup() {

  Serial.begin(115200);

  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("RIS Controller");
  lcd.setCursor(0, 1);
  lcd.print("Waiting SNR...");
}

// =============================
void loop() {

  // WAIT for new SNR from LabVIEW
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Waiting Input");

  currentSNR = readOneSNR();

  // Show received SNR
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Input SNR:");
  lcd.setCursor(0, 1);
  lcd.print(currentSNR, 1);

  delay(1500);

  // Run scan
  runScan();

  // Loop repeats automatically
}

