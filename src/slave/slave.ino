/*
 * XIAO SAMD21 SPI Slave + Built-in OLED (Expansion Board)
 * FINAL CLEAN VERSION — All fixes applied.
 *
 * SPI SLAVE pins (board pins):
 *   Master MOSI -> Slave board pin 2
 *   Master SCK  -> Slave board pin 3
 *   Master MISO <- Slave board pin 4
 *   Master SS   -> Slave board pin 5
 *
 * Built-in OLED uses I2C:
 *   SDA = D4 (PA08)
 *   SCL = D5 (PA09)
 */

#include <Arduino.h>
#include <Wire.h>
#include <Servo.h>

// ---------------------- SPI pin definitions ----------------------
#define SPI_MOSI_B_PIN  2
#define SPI_SCK_B_PIN   3
#define SPI_MISO_B_PIN  4
#define SPI_CS_B_PIN    5

#define SPI_MOSI_PIN    10   // PA10 -> SERCOM0 PAD2
#define SPI_SCK_PIN     11   // PA11 -> SERCOM0 PAD3
#define SPI_MISO_PIN     8   // PA08 -> SERCOM0 PAD0 (D4)
#define SPI_CS_PIN       9   // PA09 -> SERCOM0 PAD1 (D5)

// ---------------------- Shared ISR state ----------------------
volatile uint8_t data = 0;
volatile bool data_ready = false;

Servo myservo;

// ---------- Built-in OLED (U8x8 over HW I2C) ----------
#define U8X8_DO_NOT_SET_WIRE_CLOCK
#include <U8x8lib.h>
U8X8_SSD1306_128X64_NONAME_HW_I2C u8x8(U8X8_PIN_NONE);


// ---------------------- OLED Health Check ----------------------
bool oledOK() {
  Wire.beginTransmission(0x3C);
  return (Wire.endTransmission() == 0);
}

// ---------------------- I2C Bus Recovery ----------------------
void recoverI2CAndOLED() {

  pinMode(PIN_WIRE_SCL, INPUT_PULLUP);
  pinMode(PIN_WIRE_SDA, INPUT_PULLUP);

  pinMode(PIN_WIRE_SCL, OUTPUT);
  digitalWrite(PIN_WIRE_SCL, HIGH);

  // 9 SCL pulses
  for (uint8_t i = 0; i < 9; i++) {
    if (digitalRead(PIN_WIRE_SDA) == HIGH) break;
    digitalWrite(PIN_WIRE_SCL, LOW); delayMicroseconds(6);
    digitalWrite(PIN_WIRE_SCL, HIGH); delayMicroseconds(6);
  }

  // STOP condition
  pinMode(PIN_WIRE_SDA, OUTPUT);
  digitalWrite(PIN_WIRE_SDA, LOW); delayMicroseconds(6);
  digitalWrite(PIN_WIRE_SCL, HIGH); delayMicroseconds(6);
  digitalWrite(PIN_WIRE_SDA, HIGH); delayMicroseconds(6);

  // Restore I2C + OLED
  Wire.begin();
  u8x8.begin();
  u8x8.setFlipMode(1);
  u8x8.setFont(u8x8_font_chroma48medium8_r);
  u8x8.clearDisplay();
  u8x8.setCursor(0,0);
  u8x8.print("I2C recovered");
}

// ---------------------- Setup ----------------------
void setup() {

  pinMode(SPI_MOSI_B_PIN, INPUT);
  pinMode(SPI_SCK_B_PIN, INPUT);
  pinMode(SPI_MISO_B_PIN, OUTPUT);
  pinMode(SPI_CS_B_PIN, INPUT);

  Serial.begin(9600);
  while (!Serial) {}

  Wire.begin();
  u8x8.begin();
  u8x8.setFlipMode(1);
  u8x8.setFont(u8x8_font_chroma48medium8_r);
  u8x8.clearDisplay();
  u8x8.setCursor(0,0);
  u8x8.print("Ready");

  pinMode(LED_BUILTIN, OUTPUT);
  myservo.attach(0);

  Seeeduino_spiSlave_init();
}

// ---------------------- Loop ----------------------
void loop() {
  static int lastValue = -1;
  static uint32_t lastHealth = 0;
  static uint32_t lastDbg = 0;

  // Check OLED bus every 500 ms
  if (millis() - lastHealth > 500) {
    lastHealth = millis();
    if (!oledOK()) recoverI2CAndOLED();
  }

  if (data_ready) {
    uint8_t v = data;
    data_ready = false;

    if (!oledOK()) recoverI2CAndOLED();

    if (v != lastValue) {
if (v == 0) {

  digitalWrite(LED_BUILTIN, LOW);
  myservo.write(0);

  u8x8.clearDisplay();
  u8x8.setCursor(0,0); u8x8.print("SYSTEM STATUS");
  u8x8.setCursor(0,1); u8x8.print("Normal extrusion");
  delay(1000);
  u8x8.setCursor(0,3); u8x8.print("Feed stable");
  delay(1000);
  u8x8.setCursor(0,4); u8x8.print("Temp OK");
  delay(1000);
  u8x8.setCursor(0,5); u8x8.print("Received:");
  u8x8.setCursor(0,6); u8x8.print(v);

}

else if (v == 1) {

  digitalWrite(LED_BUILTIN, HIGH);
  myservo.write(90);

  u8x8.clearDisplay();
  u8x8.setCursor(0,0); u8x8.print("WARNING");
  u8x8.setCursor(0,1); u8x8.print("UNDER EXTRUSION");
  delay(1000);
  u8x8.setCursor(0,3); u8x8.print("Low filament");
  delay(1000);
  u8x8.setCursor(0,4); u8x8.print("Layer gaps");
  delay(1000);
  u8x8.setCursor(0,5); u8x8.print("Received:");
  u8x8.setCursor(0,6); u8x8.print(v);


}

else if (v == 2) {

  digitalWrite(LED_BUILTIN, HIGH);
  myservo.write(180);

  u8x8.clearDisplay();
  u8x8.setCursor(0,0); u8x8.print("WARNING");
  u8x8.setCursor(0,1); u8x8.print("OVER EXTRUSION");
  delay(1000);
  u8x8.setCursor(0,3); u8x8.print("High feed rate");
  delay(1000);
  u8x8.setCursor(0,4); u8x8.print("Surface defects");
  delay(1000);
  u8x8.setCursor(0,5); u8x8.print("Received:");
  u8x8.setCursor(0,6); u8x8.print(v);


  

}

      lastValue = v;
    }
  }

  if (millis() - lastDbg > 250) {
    lastDbg = millis();
    Serial.print("Received status: ");
    Serial.println(lastValue);
  }

  delay(1);
}

// ---------------------- SERCOM0 SPI INIT (Corrected) ----------------------
void Seeeduino_spiSlave_init()
{
  // Assign pins to SERCOM0
  gpio_set_pin_function(SPI_MOSI_PIN, PINMUX_PA10C_SERCOM0_PAD2);
  gpio_set_pin_function(SPI_SCK_PIN,  PINMUX_PA11C_SERCOM0_PAD3);
  gpio_set_pin_function(SPI_MISO_PIN, PINMUX_PA08C_SERCOM0_PAD0);
  gpio_set_pin_function(SPI_CS_PIN,   PINMUX_PA09C_SERCOM0_PAD1);

  SERCOM0->SPI.CTRLA.bit.ENABLE = 0;
  while (SERCOM0->SPI.SYNCBUSY.bit.ENABLE);

  SERCOM0->SPI.CTRLA.bit.SWRST = 1;
  while (SERCOM0->SPI.CTRLA.bit.SWRST || SERCOM0->SPI.SYNCBUSY.bit.SWRST);

  NVIC_EnableIRQ(SERCOM0_IRQn);
  NVIC_SetPriority(SERCOM0_IRQn, 2);

  // GCLK
  GCLK->CLKCTRL.reg =
    GCLK_CLKCTRL_ID(GCM_SERCOM0_CORE) |
    GCLK_CLKCTRL_GEN_GCLK0 |
    GCLK_CLKCTRL_CLKEN;
  while (GCLK->STATUS.bit.SYNCBUSY);

  SERCOM0->SPI.CTRLA.bit.DORD = 0;
  SERCOM0->SPI.CTRLA.bit.CPOL = 0;
  SERCOM0->SPI.CTRLA.bit.CPHA = 0;
  SERCOM0->SPI.CTRLA.bit.FORM = 0;
  SERCOM0->SPI.CTRLA.bit.DIPO = 2;
  SERCOM0->SPI.CTRLA.bit.DOPO = 1;
  SERCOM0->SPI.CTRLA.bit.MODE = 2;
  SERCOM0->SPI.CTRLA.bit.IBON = 1;
  SERCOM0->SPI.CTRLA.bit.RUNSTDBY = 1;

  SERCOM0->SPI.CTRLB.bit.SSDE = 1;
  SERCOM0->SPI.CTRLB.bit.CHSIZE = 0;

  // Correct interrupt enables
  SERCOM0->SPI.INTENSET.bit.SSL   = 1;
  SERCOM0->SPI.INTENSET.bit.RXC   = 1;
  SERCOM0->SPI.INTENSET.bit.TXC   = 1;
  SERCOM0->SPI.INTENSET.bit.ERROR = 1;
  SERCOM0->SPI.INTENSET.bit.DRE   = 1;

  SERCOM0->SPI.CTRLA.bit.ENABLE = 1;
  while (SERCOM0->SPI.SYNCBUSY.bit.ENABLE);

  SERCOM0->SPI.CTRLB.bit.RXEN = 1;
  while (SERCOM0->SPI.SYNCBUSY.bit.CTRLB);
}

// ---------------------- SPI ISR ----------------------
void SERCOM0_Handler()
{
  uint8_t f = SERCOM0->SPI.INTFLAG.reg;

  if (f & (1 << 3)) SERCOM0->SPI.INTFLAG.bit.SSL = 1;

  if (f & (1 << 2)) {
    data = SERCOM0->SPI.DATA.reg;
    data_ready = true;
    SERCOM0->SPI.INTFLAG.bit.RXC = 1;
  }

  if (f & (1 << 1)) SERCOM0->SPI.INTFLAG.bit.TXC = 1;

  if (f & (1 << 0)) SERCOM0->SPI.DATA.reg = 0xAA;
}


// ---------------------- MINIMAL PMUX HELPERS (SAFE) ----------------------
#define GPIO_PIN(n) (((n)&0x1Fu) << 0)
#define GPIO_PORT(n) ((n) >> 5)
#define GPIO_PIN_FUNCTION_OFF 0xffffffff

static inline void hri_port_write_PINCFG_PMUXEN_bit(const void *const hw,
                                                    uint8_t group, uint8_t pin,
                                                    bool val)
{
  uint8_t tmp = ((Port*)hw)->Group[group].PINCFG[pin].reg;
  tmp &= ~PORT_PINCFG_PMUXEN;
  tmp |= (val << PORT_PINCFG_PMUXEN_Pos);
  ((Port*)hw)->Group[group].PINCFG[pin].reg = tmp;
}

static inline void gpio_set_pin_function(uint32_t gpio, uint32_t func)
{
  uint8_t port = GPIO_PORT(gpio);
  uint8_t pin  = GPIO_PIN(gpio);

  if (func == GPIO_PIN_FUNCTION_OFF) {
    hri_port_write_PINCFG_PMUXEN_bit(PORT, port, pin, false);
  } else {
    hri_port_write_PINCFG_PMUXEN_bit(PORT, port, pin, true);

    uint8_t index = pin >> 1;
    if (pin & 1) {
      ((Port*)PORT)->Group[port].PMUX[index].bit.PMUXO = func;
    } else {
      ((Port*)PORT)->Group[port].PMUX[index].bit.PMUXE = func;
    }
  }
}