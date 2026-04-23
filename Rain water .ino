#define PH_PIN A0

// LED Pins
#define RED_LED 8
#define GREEN_LED 9
#define BLUE_LED 10

float voltage = 0.0;
float phValue = 0.0;

// Calibration
float slope = -4.03;
float offset = 17.08;

void setup() {
  Serial.begin(9600);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
}

void loop() {
  int analogValue = analogRead(PH_PIN);

  voltage = analogValue * (5.0 / 1023.0);
  phValue = slope * voltage + offset;

  Serial.print("Analog: ");
  Serial.print(analogValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | pH: ");
  Serial.println(phValue, 2);

  // LED Logic
  if (phValue < 6.0) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BLUE_LED, LOW);
  }
  else if (phValue >= 6.0 && phValue <= 8.0) {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BLUE_LED, LOW);
  }
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BLUE_LED, HIGH);
  }

  delay(1000);
}
