#include <Arduino_RouterBridge.h>
#include <Wire.h>
#include <math.h>

float roll = 0;
float pitch = 0;
float yaw = 0;

float gxOffset = 0;
float gyOffset = 0;
float gzOffset = 0;

unsigned long lastTime;
unsigned long lastRange = 0;

bool initialized = false;

int16_t readRaw() {
  uint8_t high = Wire.read();
  uint8_t low = Wire.read();
  return (int16_t)((high << 8) | low);
}

void setup() {
  Monitor.begin(115200);
  delay(1000);

  Wire.begin();

  pinMode(7, OUTPUT);
  pinMode(8, INPUT);

  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  delay(100);

  lastTime = micros();

  Monitor.println("Scanner ready");
}

void loop() {
  Wire.beginTransmission(0x68);
  Wire.write(0x3B);

  if (Wire.endTransmission() != 0) {
    Monitor.println("IMU error");
    delay(500);
    return;
  }

  int count = Wire.requestFrom(0x68, 14);

  if (count != 14) {
    Monitor.println("Incomplete IMU data");
    delay(500);
    return;
  }

  float ax = readRaw() / 16384.0;
  float ay = readRaw() / 16384.0;
  float az = readRaw() / 16384.0;

  readRaw();

  float gx = readRaw() / 131.0;
  float gy = readRaw() / 131.0;
  float gz = readRaw() / 131.0;

  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  float accRoll = atan2(ay, az) * 180.0 / PI;
  float accPitch = atan2(-ax, sqrt(ay*ay + az*az))
                   * 180.0 / PI;

  if (!initialized) {
    roll = accRoll;
    pitch = accPitch;
    initialized = true;
  } else {
    roll = 0.98 * (roll + gx * dt)
         + 0.02 * accRoll;

    pitch = 0.98 * (pitch + gy * dt)
          + 0.02 * accPitch;

    yaw += gz * dt;
  }

  if (millis() - lastRange >= 100) {
    lastRange = millis();

    digitalWrite(7, LOW);
    delayMicroseconds(2);
    digitalWrite(7, HIGH);
    delayMicroseconds(10);
    digitalWrite(7, LOW);

    unsigned long duration = pulseIn(8, HIGH, 30000);

    float distance = duration > 0
                   ? duration * 0.0343 / 2.0
                   : -1;

    String data = String(roll, 2) + "," +
                  String(pitch, 2) + "," +
                  String(yaw, 2) + "," +
                  String(distance, 2);

    Monitor.println(data);
  }

  delay(20);
}


 i think I want to upload this scaner to github. I want to start drafting the emails gto the professors