/*
 * ============================================================
 *  Smart Soil Management System
 *  Author  : [Your Name] & Team
 *  Result  : 🥉 4th Place — Arduino Competition Round 2
 * ============================================================
 *  Description:
 *    An automated smart agriculture system that monitors soil
 *    moisture, temperature, and humidity in real time.
 *    When soil is too dry, a water pump activates automatically.
 *    All readings are displayed on a 16x2 LCD screen and
 *    reported via Serial Monitor for logging.
 *
 *  Features:
 *    ✔ Real-time soil moisture monitoring
 *    ✔ Temperature & humidity sensing (DHT11)
 *    ✔ Automatic irrigation (relay-controlled pump)
 *    ✔ Manual override button
 *    ✔ LCD display for live readings
 *    ✔ LED status indicators
 * ============================================================
 *  Hardware:
 *    - Arduino Uno
 *    - Soil Moisture Sensor
 *    - DHT11 Temperature & Humidity Sensor
 *    - 16×2 LCD (I2C, address 0x27)
 *    - 5V Relay Module (controls water pump)
 *    - Small Water Pump
 *    - Green LED (soil OK) + Red LED (soil dry)
 *    - Push Button (manual pump override)
 * ============================================================
 *  Libraries needed (install via Arduino Library Manager):
 *    - DHT sensor library by Adafruit
 *    - LiquidCrystal_I2C by Frank de Brabander
 * ============================================================
 */

#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ── Pin Definitions ─────────────────────────────────────────
#define SOIL_SENSOR_PIN   A0   // Analog soil moisture sensor
#define DHT_PIN           7    // DHT11 data pin
#define DHT_TYPE          DHT11
#define RELAY_PIN         6    // Relay → water pump
#define GREEN_LED         4    // Soil OK indicator
#define RED_LED           5    // Soil dry indicator
#define BUTTON_PIN        2    // Manual override button

// ── Thresholds ──────────────────────────────────────────────
#define MOISTURE_DRY      400  // Below this → soil is dry (pump ON)
#define MOISTURE_WET      700  // Above this → soil is wet enough (pump OFF)
// Note: soil sensor gives LOWER values when WET, HIGHER when DRY

// ── Timing ──────────────────────────────────────────────────
#define READ_INTERVAL     2000   // Read sensors every 2 seconds
#define PUMP_ON_TIME      5000   // Pump runs for 5 seconds per cycle
#define LCD_SWITCH_TIME   3000   // Switch LCD display every 3 seconds

// ── Objects ─────────────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// ── State Variables ─────────────────────────────────────────
unsigned long lastReadTime    = 0;
unsigned long lastLCDSwitch   = 0;
unsigned long pumpStartTime   = 0;
bool pumpActive               = false;
bool manualOverride           = false;
bool showTempHumidity         = false;

int  moistureRaw  = 0;
int  moisturePct  = 0;
float temperature = 0;
float humidity    = 0;

// ── Setup ───────────────────────────────────────────────────
void setup() {
  pinMode(RELAY_PIN,  OUTPUT);
  pinMode(GREEN_LED,  OUTPUT);
  pinMode(RED_LED,    OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  digitalWrite(RELAY_PIN, HIGH);   // Relay OFF by default (active LOW)
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED,   LOW);

  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Soil Mgmt");
  lcd.setCursor(0, 1);
  lcd.print("  Initializing..");
  delay(2000);
  lcd.clear();

  Serial.println("========================================");
  Serial.println("  Smart Soil Management System Ready");
  Serial.println("========================================");
  Serial.println("Moisture% | Temp(C) | Humidity(%) | Pump");
}

// ── Main Loop ───────────────────────────────────────────────
void loop() {
  unsigned long now = millis();

  // ── Read sensors every READ_INTERVAL ──────────────────────
  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;
    readSensors();
    updateLEDs();
    controlPump();
    logToSerial();
  }

  // ── Alternate LCD display every LCD_SWITCH_TIME ───────────
  if (now - lastLCDSwitch >= LCD_SWITCH_TIME) {
    lastLCDSwitch = now;
    showTempHumidity = !showTempHumidity;
    updateLCD();
  }

  // ── Manual override button (active LOW) ───────────────────
  if (digitalRead(BUTTON_PIN) == LOW) {
    delay(50);   // debounce
    if (digitalRead(BUTTON_PIN) == LOW) {
      manualOverride = !manualOverride;
      if (manualOverride) {
        activatePump();
        Serial.println(">> Manual pump override: ON");
      } else {
        deactivatePump();
        Serial.println(">> Manual pump override: OFF");
      }
      delay(500);   // prevent double-press
    }
  }

  // ── Auto turn pump off after PUMP_ON_TIME ─────────────────
  if (pumpActive && !manualOverride && (now - pumpStartTime >= PUMP_ON_TIME)) {
    deactivatePump();
  }
}

// ── Read Sensors ────────────────────────────────────────────
void readSensors() {
  moistureRaw = analogRead(SOIL_SENSOR_PIN);
  // Map raw value to percentage (sensor: low raw = wet, high raw = dry)
  moisturePct = map(moistureRaw, 1023, 0, 0, 100);
  moisturePct = constrain(moisturePct, 0, 100);

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    humidity    = h;
    temperature = t;
  }
}

// ── Control Pump Automatically ──────────────────────────────
void controlPump() {
  if (manualOverride) return;   // Skip auto-control if manual override

  if (moistureRaw > MOISTURE_DRY && !pumpActive) {
    // Soil is dry — turn pump on
    activatePump();
  } else if (moistureRaw < MOISTURE_WET && pumpActive) {
    // Soil is wet enough — turn pump off
    deactivatePump();
  }
}

void activatePump() {
  digitalWrite(RELAY_PIN, LOW);   // Active LOW relay
  pumpActive    = true;
  pumpStartTime = millis();
}

void deactivatePump() {
  digitalWrite(RELAY_PIN, HIGH);
  pumpActive = false;
}

// ── Update Status LEDs ──────────────────────────────────────
void updateLEDs() {
  if (moistureRaw > MOISTURE_DRY) {
    digitalWrite(RED_LED,   HIGH);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED,   LOW);
    digitalWrite(GREEN_LED, HIGH);
  }
}

// ── Update LCD Display ──────────────────────────────────────
void updateLCD() {
  lcd.clear();
  if (!showTempHumidity) {
    // Screen 1: Moisture
    lcd.setCursor(0, 0);
    lcd.print("Soil Moisture:");
    lcd.setCursor(0, 1);
    lcd.print(moisturePct);
    lcd.print("%  ");
    lcd.print(pumpActive ? "Pump:ON " : "Pump:OFF");
  } else {
    // Screen 2: Temp & Humidity
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature, 1);
    lcd.print((char)223);   // degree symbol
    lcd.print("C");
    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity, 1);
    lcd.print("%");
  }
}

// ── Serial Log ──────────────────────────────────────────────
void logToSerial() {
  Serial.print(moisturePct);   Serial.print("%\t\t| ");
  Serial.print(temperature);   Serial.print("C\t | ");
  Serial.print(humidity);      Serial.print("%\t\t | ");
  Serial.println(pumpActive ? "ON" : "OFF");
}
