/*
  Temperature Reading and I2C LCD Display
  Trade Code: SPE - Embedded Systems Software Integration

  Hardware:
    - DHT11 Temperature & Humidity Sensor
        DATA -> Digital Pin 2
        VCC  -> Digital Pin 7
        GND  -> GND
    - 16x2 LCD with I2C backpack
        SDA = A4
        SCL = A5

  Function:
    - Reads temperature from DHT11
    - Row 1 of LCD: candidate name (scrolls if > 16 characters)
    - Row 2 of LCD: temperature value
    - Sends temperature value to PC over USB serial
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>


#define DHTPIN 2
#define DHTTYPE DHT11

// DHT11 power pin
#define DHT_POWER_PIN 7


String candidateName = "Cyizere Happy";


#define LCD_I2C_ADDR 0x27

const int LCD_WIDTH = 16;
const unsigned long SCROLL_DELAY = 400;   // ms between scroll steps
const unsigned long READ_INTERVAL = 2000; // ms between sensor readings/serial sends

// ---------- OBJECTS ----------
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, 16, 2);
DHT dht(DHTPIN, DHTTYPE);

// ---------- STATE ----------
String scrollText;
int scrollIndex = 0;
unsigned long lastScrollTime = 0;
unsigned long lastReadTime = 0;
float lastTemp = 0;
bool nameNeedsScroll = false;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  // Power the DHT11 from Digital Pin 7
  pinMode(DHT_POWER_PIN, OUTPUT);
  digitalWrite(DHT_POWER_PIN, HIGH);

  delay(1000); // allow sensor to stabilize

  dht.begin();

  nameNeedsScroll = candidateName.length() > LCD_WIDTH;

  if (nameNeedsScroll) {
    scrollText = candidateName + "   "; // gap before it repeats
  } else {
    lcd.setCursor(0, 0);
    lcd.print(candidateName);
  }

  lcd.setCursor(0, 1);
  lcd.print("Reading...");
}

void loop() {
  unsigned long now = millis();

  // ---- Handle name scrolling (row 1) ----
  if (nameNeedsScroll && (now - lastScrollTime >= SCROLL_DELAY)) {
    lastScrollTime = now;

    String window = "";
    int len = scrollText.length();

    for (int i = 0; i < LCD_WIDTH; i++) {
      window += scrollText[(scrollIndex + i) % len];
    }

    lcd.setCursor(0, 0);
    lcd.print(window);

    scrollIndex = (scrollIndex + 1) % len;
  }

  // ---- Handle temperature reading + display + serial send (row 2) ----
  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;

    float temp = dht.readTemperature(); // Celsius

    if (isnan(temp)) {
      lcd.setCursor(0, 1);
      lcd.print("Sensor Error    ");
      Serial.println("ERROR");
    } else {
      lastTemp = temp;

      lcd.setCursor(0, 1);
      lcd.print("Temp: ");
      lcd.print(temp, 1);
      lcd.print((char)223); // degree symbol
      lcd.print("C   ");

      // Send to PC over serial
      Serial.print("TEMP,");
      Serial.println(temp, 1);
    }
  }
}