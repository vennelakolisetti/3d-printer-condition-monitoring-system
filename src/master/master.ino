#include <SPI.h>
#include <Wire.h>
#include <U8x8lib.h>
#include "DHT.h"
#include "pt.h"
 
// ---------------- SPI ----------------
#define SS_PIN 2
 
// ---------------- Sensors ----------------
#define ROTARY_ANGLE_SENSOR A0
#define ADC_REF 3
#define GROVE_VCC 3
#define FULL_ANGLE 300
 
#define DHTTYPE DHT20
DHT dht(DHTTYPE);
 
// ---------------- OLED ----------------
#define U8X8_DO_NOT_SET_WIRE_CLOCK
U8X8_SSD1306_128X64_NONAME_HW_I2C u8x8(U8X8_PIN_NONE);

// ---------------- Protothreads ----------------
static struct pt pt1, pt2;
// ---------------- Variables ----------------
float temperature = 0;
float humidity = 0;
float rotaryAngle = 0;
 
byte statusCode = 0;
 
 
// ======================================================
// TEMPERATURE THREAD
// ======================================================
 
static int protothreadTemp(struct pt *pt)
{
  static unsigned long t;
 
  PT_BEGIN(pt);
 
  while(1)
  {
    t = millis();
 
    PT_WAIT_UNTIL(pt, millis() - t > 5000);
 
    float th[2] = {0};
 
    if(!dht.readTempAndHumidity(th))
    {
      humidity = th[0];
      temperature = th[1];
 
      Serial.print("Humidity: ");
      Serial.print(humidity);
      Serial.print("%  Temp: ");
      Serial.println(temperature);
    }
  }
 
  PT_END(pt);
}
 
 
// ======================================================
// ROTARY THREAD
// ======================================================
 
static int protothreadRotary(struct pt *pt)
{
  static unsigned long t;
 
  PT_BEGIN(pt);
 
  while(1)
  {
    t = millis();
 
    PT_WAIT_UNTIL(pt, millis() - t > 3000);
 
    int sensor_value = analogRead(ROTARY_ANGLE_SENSOR);
 
    float voltage = sensor_value * ADC_REF / 1023.0;
 
    rotaryAngle = (voltage * FULL_ANGLE) / GROVE_VCC;
 
    Serial.print("Filament angle: ");
    Serial.println(rotaryAngle);
  }
 
  PT_END(pt);
}
 
 
// ======================================================
// SETUP
// ======================================================
 
void setup()
{
  Serial.begin(9600);
 
  SPI.begin();
 
  pinMode(SS_PIN, OUTPUT);
  digitalWrite(SS_PIN, HIGH);
 
  pinMode(ROTARY_ANGLE_SENSOR, INPUT);
 
  Wire.begin();
  dht.begin();
 
  // OLED INIT
  u8x8.begin();
  u8x8.setFlipMode(1);
  u8x8.setFont(u8x8_font_chroma48medium8_r);
 
  u8x8.clearDisplay();
  u8x8.drawString(0,0,"MASTER READY");
 
  PT_INIT(&pt1);
  PT_INIT(&pt2);
}
 
 
// ======================================================
// LOOP
// ======================================================
 
void loop()
{
 
  PT_SCHEDULE(protothreadTemp(&pt1));
  PT_SCHEDULE(protothreadRotary(&pt2));
 
 
  // ---------- Extrusion Logic ----------
 
  if( temperature < 24 || rotaryAngle < 30 )
  {
    statusCode = 1;  // UNDER EXTRUSION
  }
  else if(temperature > 30 || rotaryAngle > 220)
  {
    statusCode = 2;  // OVER EXTRUSION
  }
  else
  {
    statusCode = 0;  // NORMAL
  }
 
 
  // ---------- OLED Display ----------
 
  u8x8.clearDisplay();
 
  u8x8.setCursor(0,0);
  u8x8.print("Temp:");
  u8x8.print(temperature);
  u8x8.print("C");
 
  u8x8.setCursor(0,1);
  u8x8.print("Hum:");
  u8x8.print(humidity);
  u8x8.print("%");
 
  u8x8.setCursor(0,2);
  u8x8.print("Angle:");
  u8x8.print(rotaryAngle);
 
  u8x8.setCursor(0,4);
 
  // if(statusCode == 0)
  // {
  //   u8x8.print("Status:NORMAL");
  // }
  // else if(statusCode == 1)
  // {
  //   u8x8.print("UNDER EXTRUSION");
  // }
  // else if(statusCode == 2)
  // {
  //   u8x8.print("OVER EXTRUSION");
  // }
 
 
  // ---------- SPI Send ----------
 
  digitalWrite(SS_PIN, LOW);
 
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
  SPI.transfer(statusCode);
  SPI.endTransaction();
 
  digitalWrite(SS_PIN, HIGH);
 
 
  Serial.print("Status sent: ");
  Serial.println(statusCode);
 
  delay(500);
}