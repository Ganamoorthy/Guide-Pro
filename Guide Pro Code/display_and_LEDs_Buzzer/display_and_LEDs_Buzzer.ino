#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// LED and Buzzer Pin Configuration
#define GREEN_LED 32
#define ORANGE_LED 33
#define RED_LED 25
#define BUZZER_PIN 26

// Timer Configuration
const unsigned long totalTime = 30 * 1000; // 30 seconds in milliseconds
unsigned long startTime;

// Blink timing variables
unsigned long lastBlinkTimeGreen = 0;
unsigned long lastBlinkTimeOrange = 0;
unsigned long lastBlinkTimeRed = 0;
bool greenState = LOW, orangeState = LOW, redState = LOW;

void setup() {
  // Initialize Serial Monitor
  Serial.begin(115200);

  // Initialize OLED
  Wire.begin(18, 5); // Custom SDA (18) and SCL (5) pins
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.println("Countdown Timer");
  display.display();

  // Initialize LEDs and Buzzer
  pinMode(GREEN_LED, OUTPUT);
  pinMode(ORANGE_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(ORANGE_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  // Start the countdown timer
  startTime = millis();
}

void loop() {
  unsigned long elapsedTime = millis() - startTime;
  unsigned long remainingTime = (elapsedTime < totalTime) ? totalTime - elapsedTime : 0;

  if (remainingTime > 0) {
    // Update OLED Display
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println("Countdown Timer");
    display.setCursor(0, 20);
    display.setTextSize(2);
    display.print("Time: ");
    display.print(remainingTime / 1000);
    display.println(" s");
    display.display();

    // Control LEDs and Buzzer

    // Green LED blinks from 20s to 10s and stays ON from 10s to 0s
    if (remainingTime <= 20000 && remainingTime > 10000) {
      if (millis() - lastBlinkTimeGreen >= 750) {
        greenState = !greenState;
        digitalWrite(GREEN_LED, greenState);
        lastBlinkTimeGreen = millis();
      }
    } else if (remainingTime <= 10000 && remainingTime > 0) {
      digitalWrite(GREEN_LED, HIGH); // Keep Green LED ON after 10s
    }

    // Orange LED blinks from 10s to 5s and stays ON from 5s to 0s
    if (remainingTime <= 10000 && remainingTime > 5000) {
      if (millis() - lastBlinkTimeOrange >= 500) {
        orangeState = !orangeState;
        digitalWrite(ORANGE_LED, orangeState);
        lastBlinkTimeOrange = millis();
      }
    } else if (remainingTime <= 5000 && remainingTime > 0) {
      digitalWrite(ORANGE_LED, HIGH); // Keep Orange LED ON after 5s
    }

    // Red LED blinks during the last 5 seconds
    if (remainingTime <= 5000 && remainingTime > 0) {
      if (millis() - lastBlinkTimeRed >= 250) {
        redState = !redState;
        digitalWrite(RED_LED, redState);
        lastBlinkTimeRed = millis();
      }
      tone(BUZZER_PIN, 1000); // 1kHz tone
    } else {
      noTone(BUZZER_PIN); // Ensure buzzer is off outside the last 5 seconds
    }
  } else {
    // Countdown finished
    display.clearDisplay();
    display.setCursor(0, 20);
    display.setTextSize(2);
    display.println("Your Time Is Over");
    display.display();

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(ORANGE_LED, LOW);
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER_PIN);

    while (true); // Halt further execution
  }
}
