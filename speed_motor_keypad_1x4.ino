/*
Keypad 1x4 to control speed motor

Wire connection
1. DC Motor + Motor Driver (e.g., L298N, L9110S, or L293D)
Motor Driver Pin	Arduino Pin	Notes
IN1	8	Motor direction
IN2	9	Motor direction
ENA (PWM)	10	Motor speed (via analogWrite())
Motor A+/-	Motor leads	Connect to DC motor
VCC	External power	(e.g., 9V battery for motor)
GND	Arduino GND	Common ground with Arduino

⚠️ Important: Do not power motor directly from Arduino. 
Use an external battery (e.g., 9V or 12V) for the motor 
driver power and connect GNDs.

2. keypad 
Keypad Buttons (Speed Select)
Button	Arduino Pin	Speed Level
Button 1	A0	0% (0 PWM)
Button 2	A1	30% (77 PWM)
Button 3	A2	60% (153 PWM)
Button 4	A3	100% (255 PWM)

3. SSD1306 OLED (I2C)
OLED Pin	Arduino Pin	Description
VCC	5V	Power
GND	GND	Ground
SCL	A5	Clock (I2C)
SDA	A4	Data (I2C)

*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Motor Pins
const int in1 = 8;
const int in2 = 9;
const int enA = 10;

// Keypad Pins
const int keyPins[4] = {A0, A1, A2, A3};

// Speeds mapped to keys (PWM: 0–255)
const int speedLevels[4] = {0, 77, 153, 255}; // 0%, 30%, 60%, 100%

int currentSpeed = 0;
int objectX = 0;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);

  for (int i = 0; i < 4; i++) {
    pinMode(keyPins[i], INPUT_PULLUP);
  }

  // Start motor forward
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  // Init OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }
  display.clearDisplay();
  display.display();
}

void loop() {
  // Read keypad input
  for (int i = 0; i < 4; i++) {
    if (digitalRead(keyPins[i]) == LOW) {
      currentSpeed = speedLevels[i];
      analogWrite(enA, currentSpeed);
      delay(200);  // debounce
    }
  }

  // Update object position
  objectX += map(currentSpeed, 0, 255, 0, 3); // speed-dependent step
  if (objectX > 120) objectX = 0;

  // Update OLED display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.print("Speed: ");
  display.print(map(currentSpeed, 0, 255, 0, 100));
  display.println("%");

  // Draw progress bar
  display.drawRect(10, 10, 100, 10, SSD1306_WHITE);
  display.fillRect(10, 10, map(currentSpeed, 0, 255, 0, 100), 10, SSD1306_WHITE);

  // Draw moving object
  display.fillRect(objectX, 40, 8, 8, SSD1306_WHITE);

  display.display();
  delay(100);
}
