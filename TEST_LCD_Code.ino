#include <Wire.h> 
#include <LiquidCrystal_I2C.h>


#include <Adafruit_MAX31856.h>

#define DRDY_PIN 5

Adafruit_MAX31856 maxthermo = Adafruit_MAX31856(10);
LiquidCrystal_I2C lcd(0x27, 2, 1, 0, 4, 5, 6, 7, 3, POSITIVE);  // Set the LCD I2C address
  
void setup() {

  pinMode(DRDY_PIN, INPUT);
  
  if (!maxthermo.begin()) {
    lcd.setCursor(0,0);
    lcd.println("Could not initialize");
    while (1) delay(10
    );
 
  }
  maxthermo.setThermocoupleType(MAX31856_TCTYPE_K);
   lcd.begin(20,4); 
  lcd.setCursor(0,0);
  lcd.print("Thermocouple type: ");
  switch (maxthermo.getThermocoupleType() ) {
    case MAX31856_TCTYPE_B: Serial.println("B Type"); break;
    case MAX31856_TCTYPE_E: Serial.println("E Type"); break;
    case MAX31856_TCTYPE_J: Serial.println("J Type"); break;
    case MAX31856_TCTYPE_K: Serial.println("K Type"); break;
    case MAX31856_TCTYPE_N: Serial.println("N Type"); break;
    case MAX31856_TCTYPE_R: Serial.println("R Type"); break;
    case MAX31856_TCTYPE_S: Serial.println("S Type"); break;
    case MAX31856_TCTYPE_T: Serial.println("T Type"); break;
    case MAX31856_VMODE_G8: Serial.println("Voltage x8 Gain mode"); break;
    case MAX31856_VMODE_G32: Serial.println("Voltage x8 Gain mode"); break;
    default: Serial.println("Unknown"); break;
  }
  
  // put your setup code here, to run once:
  pinMode(8,OUTPUT);
  lcd.begin(20,4); 
  lcd.setCursor(0,0);
  lcd.print("If Something Breaks");
  lcd.setCursor(7,1);
  lcd.print("*****");
  lcd.setCursor(2,2);
  lcd.print("Fix it Yourself");
  lcd.setCursor(0,3);
  lcd.print("*** BE A MAN !!!!***");
  
  maxthermo.setConversionMode(MAX31856_CONTINUOUS);
}

void loop() {
 // The DRDY output goes low when a new conversion result is available
  int count = 0;


  while (digitalRead(DRDY_PIN)) {
    if (count++ > 5000) {
      count = 0;
      lcd.begin(20,4); 
      lcd.setCursor(3,1);
     lcd.print(".");
    }
  }
 
  lcd.setCursor(0,1);
  lcd.print(String(maxthermo.readThermocoupleTemperature())+" Degrees C");
  delay(1000);

}
