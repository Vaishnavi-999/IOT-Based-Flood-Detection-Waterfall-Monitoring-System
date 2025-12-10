#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Ultrasonic.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

#define SDA_PIN 21
#define SCL_PIN 22
#define TRIG_PIN 26
#define ECHO_PIN 27
#define BUZZER_PIN 33
#define DISTANCE_THRESHOLD 20

char auth[] = "XCa2Hkp1MGNNolAfFFpf6LIJ5VWAkZdS";
char ssid[] = "Vaishu";
char pass[] = "Vaishu3103";

LiquidCrystal_I2C lcd(0x27, 16, 2);
Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);

unsigned long previousMillis = 0;
const long interval = 1000; // 1-second interval

void setup() {
  Serial.begin(115200);
  lcd.init();  // Initialize LCD
  lcd.backlight();
  pinMode(BUZZER_PIN, OUTPUT);

  // Connect to Blynk   
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if the time interval has passed
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;  // Save the current time

    int distance = ultrasonic.read();  // Read the distance

    // Update LCD display
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Distance: ");
    lcd.print(distance);
    lcd.print(" cm");

    // Send the value to Blynk virtual pin (V1)
    Blynk.virtualWrite(V1, distance);

    if (distance < DISTANCE_THRESHOLD) {
      lcd.setCursor(0, 1);
      lcd.print("!! Flood Alert !!");

      // Play Emergency Alarm
      playEmergencySound();

      // Trigger Blynk Notification
      Blynk.logEvent("flood_alert", "Distance below threshold!");

      // Send alert to Blynk (V2)
      Blynk.virtualWrite(V2, "Flood Alert!");

    } else {
      lcd.setCursor(0, 1);
      lcd.print("Safe Distance   ");
      noTone(BUZZER_PIN);  // Turn off buzzer sound

      // Send safe status to Blynk (V2)
      Blynk.virtualWrite(V2, "Safe");
    }
  }

  Blynk.run();  // Run Blynk
}

// Function to Play Emergency Alarm
void playEmergencySound() {
  for (int i = 0; i < 3; i++) {  // Repeat pattern 3 times
    tone(BUZZER_PIN, 1000, 300); // Frequency: 1000 Hz, Duration: 300 ms
    delay(300);
    tone(BUZZER_PIN, 1500, 300); // Frequency: 1500 Hz, Duration: 300 ms
    delay(300);
  }
}
