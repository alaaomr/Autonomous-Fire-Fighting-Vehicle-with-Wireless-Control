#include <DHT.h>

// Pin Definitions
const int relayPin = 7; // Pump relay control
const int sensorPins[] = { A0, A1, A2 }; // Flame sensors
#define DHTPIN 2 // DHT11 data pin
#define DHTTYPE DHT11 // Sensor type

DHT dht(DHTPIN, DHTTYPE);
const int threshold = 500; // Flame detection threshold

void setup() {
  Serial.begin(9600);
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // Start with pump off
  dht.begin();
}

void loop() {
  bool fireDetected = false;

  // Check all flame sensors
  for (int i = 0; i < 3; i++) {
    int val = analogRead(sensorPins[i]);
    if (val < threshold) {
      fireDetected = true;
      break;
    }
  }

  // Control pump based on detection
  digitalWrite(relayPin, fireDetected ? LOW : HIGH);

  // Read environmental sensors
  float temp = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Serial debugging output
  Serial.print("Status: ");
  Serial.println(fireDetected ? "FIRE DETECTED" : "Normal");
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print(" C\tHumidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  delay(2000); // Sample every 2 seconds
}
