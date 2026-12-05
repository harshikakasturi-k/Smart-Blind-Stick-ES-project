#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

// ==========================================
// 1. PIN CONFIGURATION
// ==========================================

#define SIDE_TRIG       17
#define SIDE_ECHO       19

#define FRONT_TRIG      5
#define FRONT_ECHO      18

#define SOS_BUTTON      25

#define WATER_SENSOR    34

#define BUZZER          26


// ==========================================
// 2. BLE CONFIGURATION
// ==========================================

#define SERVICE_UUID \
"12345678-1234-1234-1234-123456789abc"

#define CHARACTERISTIC_UUID \
"abcd1234-1234-1234-1234-123456789abc"

BLECharacteristic *emergencyCharacteristic;

bool deviceConnected = false;


// ==========================================
// 3. SENSOR THRESHOLDS
// ==========================================

const float DISTANCE_LIMIT = 25.0;

const int WATER_THRESHOLD = 1000;


// ==========================================
// 4. BLE CALLBACKS
// ==========================================

class ServerCallbacks : public BLEServerCallbacks {

  void onConnect(BLEServer *server) override {

    deviceConnected = true;

    Serial.println("Phone connected!");
  }

  void onDisconnect(BLEServer *server) override {

    deviceConnected = false;

    Serial.println("Phone disconnected!");

    BLEDevice::startAdvertising();
  }
};


// ==========================================
// 5. ULTRASONIC SENSOR FUNCTION
// ==========================================

float getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);

  if (duration == 0) {
    return -1;
  }

  float distance = duration * 0.0343 / 2;

  return distance;
}


// ==========================================
// 6. ACTIVE BUZZER FUNCTION
// ==========================================

// Mode 0 = OFF
// Mode 1 = OBSTACLE
// Mode 2 = WATER

void updateBuzzer(bool waterDetected,
                  bool obstacleDetected) {

  static int previousMode = -1;

  static int phase = 0;

  static unsigned long lastChange = 0;

  int mode = 0;

  // Water has priority

  if (waterDetected) {
    mode = 2;
  }

  else if (obstacleDetected) {
    mode = 1;
  }

  unsigned long now = millis();

  // Reset pattern when detection changes

  if (mode != previousMode) {

    previousMode = mode;

    phase = 0;

    lastChange = now;

    digitalWrite(BUZZER, LOW);
  }

  // No detection

  if (mode == 0) {

    digitalWrite(BUZZER, LOW);

    return;
  }

  int duration;

  bool buzzerOn;

  // WATER: Two short beeps

  if (mode == 2) {

    int durations[] = {
      120, 120, 120, 500
    };

    duration = durations[phase];

    buzzerOn = (phase == 0 || phase == 2);
  }

  // OBSTACLE: One long beep

  else {

    int durations[] = {
      400, 400
    };

    duration = durations[phase];

    buzzerOn = (phase == 0);
  }

  // Change buzzer state

  if (now - lastChange >= (unsigned long)duration) {

    lastChange = now;

    digitalWrite(BUZZER,
                 buzzerOn ? HIGH : LOW);

    phase++;

    if (mode == 2 && phase >= 4) {
      phase = 0;
    }

    if (mode == 1 && phase >= 2) {
      phase = 0;
    }
  }
}


// ==========================================
// 7. EMERGENCY BUTTON FUNCTION
// ==========================================

void sendEmergency() {

  Serial.println("SOS BUTTON PRESSED!");

  if (deviceConnected) {

    emergencyCharacteristic->setValue("EMERGENCY");

    emergencyCharacteristic->notify();

    Serial.println("EMERGENCY sent to phone!");
  }

  else {

    Serial.println("Phone not connected!");
  }
}


// ==========================================
// 8. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // Ultrasonic sensors

  pinMode(SIDE_TRIG, OUTPUT);
  pinMode(SIDE_ECHO, INPUT);

  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);

  // SOS button

  pinMode(SOS_BUTTON, INPUT_PULLUP);

  // Active buzzer

  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  // Water sensor

  analogReadResolution(12);

  analogSetPinAttenuation(
    WATER_SENSOR,
    ADC_11db
  );

  // Initialize BLE

  BLEDevice::init("SmartBlindStick");

  BLEServer *server = BLEDevice::createServer();

  server->setCallbacks(new ServerCallbacks());

  BLEService *service =
    server->createService(SERVICE_UUID);

  emergencyCharacteristic =
    service->createCharacteristic(

      CHARACTERISTIC_UUID,

      BLECharacteristic::PROPERTY_READ |
      BLECharacteristic::PROPERTY_NOTIFY
    );

  emergencyCharacteristic->addDescriptor(
    new BLE2902()
  );

  emergencyCharacteristic->setValue("READY");

  service->start();

  // BLE Advertising

  BLEAdvertising *advertising =
    BLEDevice::getAdvertising();

  advertising->addServiceUUID(SERVICE_UUID);

  advertising->start();

  Serial.println("--------------------------------");

  Serial.println("SMART BLIND STICK INITIALIZED");

  Serial.println("BLE Name: SmartBlindStick");

  Serial.println("Waiting for phone connection...");

  Serial.println("--------------------------------");
}


// ==========================================
// 9. MAIN LOOP
// ==========================================

void loop() {

  // A. FRONT ULTRASONIC SENSOR

  float frontDistance =
    getDistance(FRONT_TRIG, FRONT_ECHO);

  delay(30);


  // B. SIDE ULTRASONIC SENSOR

  float sideDistance =
    getDistance(SIDE_TRIG, SIDE_ECHO);


  // C. WATER SENSOR

  int waterValue = analogRead(WATER_SENSOR);

  bool waterDetected =
    (waterValue >= WATER_THRESHOLD);


  // D. OBSTACLE DETECTION

  bool frontObstacle =
    (frontDistance > 0 &&
     frontDistance < DISTANCE_LIMIT);

  bool sideObstacle =
    (sideDistance > 0 &&
     sideDistance < DISTANCE_LIMIT);

  bool obstacleDetected =
    frontObstacle || sideObstacle;


  // E. ACTIVE BUZZER CONTROL

  updateBuzzer(
    waterDetected,
    obstacleDetected
  );


  // F. SOS PUSH BUTTON

  static bool previousButtonState = HIGH;

  static unsigned long lastButtonTime = 0;

  bool currentButtonState =
    digitalRead(SOS_BUTTON);

  if (currentButtonState == LOW &&
      previousButtonState == HIGH &&
      millis() - lastButtonTime > 250) {

    lastButtonTime = millis();

    sendEmergency();
  }

  previousButtonState = currentButtonState;


  // G. SERIAL MONITOR
  // PRINT EVERY 3 SECONDS

  static unsigned long lastPrint = 0;

  if (millis() - lastPrint >= 3000) {

    lastPrint = millis();

    Serial.println();

    Serial.println("-------- SENSOR STATUS --------");

    Serial.print("Front Distance: ");
    Serial.print(frontDistance);
    Serial.println(" cm");

    Serial.print("Side Distance: ");
    Serial.print(sideDistance);
    Serial.println(" cm");

    Serial.print("Water Reading: ");
    Serial.println(waterValue);

    Serial.print("Water Detected: ");
    Serial.println(waterDetected ? "YES" : "NO");

    Serial.print("Obstacle Detected: ");
    Serial.println(obstacleDetected ? "YES" : "NO");

    Serial.print("BLE Connected: ");
    Serial.println(deviceConnected ? "YES" : "NO");

    Serial.println("-------------------------------");
  }

  delay(10);
}
