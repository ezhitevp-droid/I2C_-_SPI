
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <MFRC522.h>

// I2C pins
#define SDA_PIN 21
#define SCL_PIN 22

// SPI pins
#define SS_PIN   5
#define RST_PIN  27
#define SCK_PIN  18
#define MISO_PIN 19
#define MOSI_PIN 23

Adafruit_MPU6050 mpu;

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {

  Serial.begin(115200);

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  Serial.println("Initializing I2C...");

  if (!mpu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1) {
      delay(100);
    }
  }

  Serial.println("MPU6050 connected using I2C!");

  // Initialize SPI
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);

  rfid.PCD_Init();

  Serial.println("MFRC522 connected using SPI!");

  Serial.println("---------------------------");
  Serial.println("I2C and SPI Communication");
  Serial.println("---------------------------");
}

void loop() {

  // Read MPU6050 through I2C
  sensors_event_t accel;
  sensors_event_t gyro;
  sensors_event_t temp;

  mpu.getEvent(&accel, &gyro, &temp);

  Serial.println("\n--- I2C: MPU6050 ---");

  Serial.print("Acceleration X: ");
  Serial.print(accel.acceleration.x);
  Serial.println(" m/s^2");

  Serial.print("Acceleration Y: ");
  Serial.print(accel.acceleration.y);
  Serial.println(" m/s^2");

  Serial.print("Acceleration Z: ");
  Serial.print(accel.acceleration.z);
  Serial.println(" m/s^2");

  Serial.print("Gyroscope X: ");
  Serial.print(gyro.gyro.x);
  Serial.println(" rad/s");

  Serial.print("Gyroscope Y: ");
  Serial.print(gyro.gyro.y);
  Serial.println(" rad/s");

  Serial.print("Gyroscope Z: ");
  Serial.print(gyro.gyro.z);
  Serial.println(" rad/s");

  // Read RFID through SPI
  Serial.println("\n--- SPI: MFRC522 ---");

  if (rfid.PICC_IsNewCardPresent() &&
      rfid.PICC_ReadCardSerial()) {

    Serial.print("RFID Card UID: ");

    for (byte i = 0; i < rfid.uid.size; i++) {

      if (rfid.uid.uidByte[i] < 0x10) {
        Serial.print("0");
      }

      Serial.print(rfid.uid.uidByte[i], HEX);
      Serial.print(" ");
    }

    Serial.println();

    Serial.println("RFID Card Detected!");

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

  } else {
    Serial.println("Waiting for RFID card...");
  }

  Serial.println("---------------------------");

  delay(1000);
}
