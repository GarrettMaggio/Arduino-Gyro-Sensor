// this code was written for the ardunio nano with the mpu6050 accelerometer
#include <MPU6050_light.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiAvrI2c.h>
#include <SSD1306AsciiSoftSpi.h>
#include <SSD1306AsciiSpi.h>
#include <SSD1306AsciiWire.h>
#include <SSD1306init.h>

#include <Adafruit_SSD1306.h>
#include <splash.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GrayOLED.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h>
#include <gfxfont.h>
#include <SPI.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3D
#define I2C_ADDRESS 0x78

SSD1306AsciiWire oled;
MPU6050 mpu(Wire);

unsigned long timer = 0;

int pin_number = 0; // 0 is equal to rx and 1 is equal to tx 
// the setup function runs once when you press reset or power the board
void setup() {

  Wire.begin();
  Wire.setClock(400000L);

  mpu.begin();
  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(Verdana12_bold);
  oled.println("Welcome");
  oled.println(F("Calculating gryo offset, please do not move MPU6050"));
  delay(1000);
  mpu.calcGyroOffsets();
  oled.println("Done: \n");
  oled.clear();

  Serial.begin(9600); // for oled display
  Serial.begin(115200); // for mpu6050 gyro

  if(!mpu.begin())
  {
    Serial.println("Failed to find MPU6050");
    {
      delay(10);
    }
  }
    Serial.println("MPU6050 Found");

    //mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    //mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    //mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

    delay(100);

  // initialize digital pin LED_BUILTIN as an output.
  pinMode(pin_number, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {

  mpu.update();

  //if((millis()-timer) > 10 )

    oled.print(" X: ");
    oled.print(mpu.getAngleX());
    oled.print(" deg \n");

    oled.print(" Y: ");
    oled.print(mpu.getAngleY());
    oled.print(" deg \n");

    oled.print(" Z: ");
    oled.print(mpu.getAngleZ());
    oled.print(" deg \n");
    delay(100); 
    oled.clear();
  
  // other measurements that can be displayed to the screen
  /* 
  Serial.print(" X: ");
  Serial.print(mpu.get);

  Serial.print("Acceleration X: ");
  Serial.print(a.acceleration.x);
  //oled.print("Acceleration X: \n");
  //oled.print(a.acceleration.x);
  //oled.print(" \n ");
  Serial.print(", Y: ");
  Serial.print(a.acceleration.y);
  //oled.print(" Y: ");
  //oled.print(a.acceleration.y);
  //oled.print(" \n ");
  Serial.print(", Z: ");
  Serial.print(a.acceleration.z);
  //oled.print(" Z: ");
  //oled.print(a.acceleration.z);
  Serial.println(" m/s^2 ");
  //oled.println(" m/s^2 ");
  //delay(100);
  
  Serial.print("Rotation X: ");
  Serial.print(g.gyro.x * (180 / 3.14159));
  //oled.print("Rotation \n");
  //oled.print(" X: ");
  //oled.print(g.gyro.x * (180 / 3.14159));
  //oled.print(" deg/s");
  Serial.print(" Y: ");
  Serial.print(g.gyro.y * (180 / 3.14159));
  //oled.print("\n");
  //oled.print(" Y: ");
  //oled.print(g.gyro.y * (180 / 3.14159));
  //oled.print(" deg/s");
  Serial.print(" Z: ");
  Serial.print(g.gyro.z * (180 / 3.14159));
  //oled.print("\n");
  //oled.print(" Z: ");
  //oled.print(g.gyro.z * (180 / 3.14159));
  Serial.println(" deg/s ");
  //oled.print(" deg/s");
  //oled.print("\n");
  delay(100);

  Serial.print("Temperature: ");
  Serial.print((temp.temperature * 9/5 ) + 32);
  Serial.println(" degF ");
  oled.print("Temperature: \n");
  oled.print((temp.temperature * 9/5) + 32);
  oled.print(" degF \n");
*/

  //digitalWrite(pin_number, HIGH);  // turn the LED on (HIGH is the voltage level)
  //delay(1000);                      // wait for a second
  //digitalWrite(pin_number, LOW);   // turn the LED off by making the voltage LOW
  //delay(1000);                      // wait for a second
}
