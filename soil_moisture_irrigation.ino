#define SOIL_SENSOR A0
#define RELAY_PIN 8

// Calibrate these values
#define DRY_VALUE 800
#define WET_VALUE 300

#define THRESHOLD 30  // percentage

void setup() {
  Serial.begin(9600);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH); // Motor OFF

  Serial.println("Soil Moisture Monitoring Started");
  Serial.println("--------------------------------");
}

void loop() {
  int sensorValue = analogRead(SOIL_SENSOR);

  int moisturePercent = map(sensorValue, DRY_VALUE, WET_VALUE, 0, 100);
  moisturePercent = constrain(moisturePercent, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.print(moisturePercent);
  Serial.print("%  ");

  if (moisturePercent < THRESHOLD) {
    // DRY
    digitalWrite(RELAY_PIN, LOW);   // Motor ON
    Serial.println("😢  Soil Dry - Motor ON");
  } else {
    // WET
    digitalWrite(RELAY_PIN, HIGH);  // Motor OFF
    Serial.println("🙂  Soil Wet - Motor OFF");
  }

  delay(2000);
}