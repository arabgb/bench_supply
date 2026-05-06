#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

// Define pin
#define RELAY_PIN 2
#define BUTTON_RELAY_PIN 3
#define BUTTON_RESET_CURRENT_PIN 4
#define VOLTAGE_SENSOR A0
#define CURRENT_SENSOR A1

// Global variable
bool relayState = HIGH;

// We Cant use delay, because we want to do asynchronais task,
// so we will not use delay, we will use millis() inested 
const unsigned long debounceDelay = 200; // for button to prevent press flood
const unsigned long readInterval = 100; // read voltage and current every 100ms
unsigned long lastButtonPressRelay = 0;
unsigned long lastButtonPressReset = 0;
unsigned long lastReadTime = 0;
unsigned long lastScreenAction = 0;

// my voltage reader voltage registor divider
float rd_r1 = 10000;
float rd_r2 = 4700;
float voltage_calibration = 1.0;

// setup for current sensor
int CurrentZeroOffset = 512; // will calibrate in setup()
float CurrentSensitivity = 0.185; // 5A version



// Set the LCD address to 0x27 for a 16 chars and 2 line display
// If 0x27 doesn't work, try 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);


void setup() {
  // Initilize pins
  pinMode(BUTTON_RELAY_PIN, INPUT_PULLUP);
  pinMode(BUTTON_RESET_CURRENT_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);

  // turn off relay at startup
  digitalWrite(RELAY_PIN, relayState);

  // Initialize the LCD
  initalize_screen();
  

  // 🔧 Auto-calibration (no current flowing!)
  long sum = 0;
  for (int i = 0; i < 500; i++) {
    sum += analogRead(CURRENT_SENSOR);
    delay(2);
  }
  CurrentZeroOffset = sum / 500;

  // change screen text
  delay(1000);
  updateScreent("nasser bench", "power supply");





}

void loop() {
  unsigned long currentMillis = millis();
  readButtons(currentMillis);
  readVoltageAndCurrent(currentMillis);
}

void readButtons(unsigned long currentMillis) {
  if (digitalRead(BUTTON_RELAY_PIN) == LOW && (currentMillis - lastButtonPressRelay) > debounceDelay) {
    lastButtonPressRelay = currentMillis;
    relayState = !relayState;
    digitalWrite(RELAY_PIN, relayState);
    if (relayState == HIGH) {
      updateScreent("variable voltage is", "now off");
    }
    else {
      updateScreent("variable voltage is", "now on");
    }
  }
}
void initalize_screen()
{
  // Initialize the LCD
  lcd.init();
  
  // Turn on the backlight (Remember: the pins must be shorted/connected)
  lcd.backlight();

  //
  lcd.clear();
  
  // Print a welcome message
  
  updateScreent("Loading firmware", "version 1.0");
  
  
}

void updateScreent(String line0, String line1){
  // I put extra space, to avoid using lcd.clear, so we overwrites the old characters one by one.
  // this will protect from intense flickering
  lcd.setCursor(0, 0); // Start at character 0 on line 0
  lcd.print(line0)+ "           ";
  
  lcd.setCursor(0, 1); // Start at character 0 on line 1
  lcd.print(line1 + "           ");
}

void readVoltageAndCurrent(unsigned long currentMillis) {
  if (relayState == LOW && (currentMillis  - lastReadTime >= readInterval)) {

    lastReadTime = currentMillis;
    // read voltage, screen 0 for V and sreen 1 for I
    int rawValue = analogRead(VOLTAGE_SENSOR);
    float voltage = rawValue * (5.0 / 1023.0) * ((rd_r1 + rd_r2) / rd_r2) * voltage_calibration;
    String screen_line_0 = "VOLTAGE: " + String(voltage) + "V";

    // Read current
    int raw = analogRead(CURRENT_SENSOR);
    // Convert ADC to voltage difference
    float voltage2 = (raw - CurrentZeroOffset) * (5.0 / 1023.0);
    // Convert to current
    float current = voltage2 / CurrentSensitivity;
    // Remove noise (small values near zero)
    if (abs(current) < 0.05) current = 0;
    String screen_line_1 = "Current: " + String(current);

    // update screen
    updateScreent(screen_line_0, screen_line_1);
  }
}


