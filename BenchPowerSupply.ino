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

  // Initialize serial communication at 9600 bits per second
  Serial.begin(9600); 





}

void loop() {
  unsigned long currentMillis = millis();
  readButtons(currentMillis);

}

void readButtons(unsigned long currentMillis) {
  if (digitalRead(BUTTON_RELAY_PIN) == LOW && (currentMillis - lastButtonPressRelay) > debounceDelay) {
    relayState = !relayState;
    digitalWrite(RELAY_PIN, relayState);
    lastButtonPressRelay = currentMillis;
  }
}
void initalize_screen()
{
  // Initialize the LCD
  lcd.init();
  
  // Turn on the backlight (Remember: the pins must be shorted/connected)
  lcd.backlight();
  
  // Print a welcome message
  lcd.setCursor(0, 0); // Start at character 0 on line 0
  lcd.print("Loading App ..");
  
  lcd.setCursor(0, 1); // Start at character 0 on line 1
  lcd.print("Version 0.1");
  
  delay(2000); // Wait for 3 seconds
  
  lcd.clear(); // Clear the screen
}
