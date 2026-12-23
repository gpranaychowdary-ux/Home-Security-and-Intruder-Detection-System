
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// Pin definitions
#define PIR_PIN 33
#define LED_PIN 25
#define BUZZER_PIN 26

int motionState = LOW;

void setup() {
  Serial.begin(115200);

  // Configure pins
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  noTone(BUZZER_PIN);

  // Initialize OLED
  Wire.begin(21, 22);

  if (!display.begin(
      SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }

  // Welcome screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(15, 10);
  display.println("SMART HOME");

  display.setCursor(15, 25);
  display.println("MONITORING SYSTEM");

  display.setCursor(20, 45);
  display.println("System Starting...");

  display.display();

  delay(2000);

  Serial.println("Smart Home Monitoring Started");
}

void loop() {

  motionState = digitalRead(PIR_PIN);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  if (motionState == HIGH) {

    // Motion detected
    digitalWrite(LED_PIN, HIGH);

    tone(BUZZER_PIN, 1000);

    display.setTextSize(1);
    display.setCursor(20, 5);
    display.println("SMART HOME");

    display.drawLine(0, 18, 128, 18, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(10, 25);
    display.println("MOTION");

    display.setCursor(10, 45);
    display.println("DETECTED!");

    Serial.println("WARNING: Motion Detected!");

  } 
  else {

    // No motion detected
    digitalWrite(LED_PIN, LOW);

    noTone(BUZZER_PIN);

    display.setTextSize(1);
    display.setCursor(20, 5);
    display.println("SMART HOME");

    display.drawLine(0, 18, 128, 18, SSD1306_WHITE);

    display.setTextSize(2);
    display.setCursor(15, 28);
    display.println("HOME SAFE");

    display.setTextSize(1);
    display.setCursor(20, 52);
    display.println("No Motion Detected");

    Serial.println("Home Safe");

  }

  display.display();

  delay(200);
}
