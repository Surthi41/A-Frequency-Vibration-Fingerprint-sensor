#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

// Define pins for RX and TX
SoftwareSerial mySerial(2, 3); // RX, TX

Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void setup() {
  Serial.begin(9600);
  while (!Serial);  // Wait for Serial
  delay(100);
  Serial.println("Fingerprint Sensor Test");

  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Found fingerprint sensor!");
  } else {
    Serial.println("Did not find fingerprint sensor :(");
    while (1) { delay(1); }
  }
}

void loop() {
  getFingerprintID();
  delay(50); // don’t overload the sensor
}

int getFingerprintID() {
  uint8_t p = finger.getImage();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK) return -1;

  p = finger.fingerSearch();
  if (p == FINGERPRINT_OK) {
    Serial.print("Found ID #"); 
    Serial.print(finger.fingerID);
    Serial.print(" with confidence "); 
    Serial.println(finger.confidence);
    return finger.fingerID;
  } else {
    Serial.println("No match found");
    return -1;
  }
}