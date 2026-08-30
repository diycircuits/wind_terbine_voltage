#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define LCD address and size
LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27 or 0x3F, check accordingly

// Define analog input
#define ANALOG_IN_PIN A1

// Floats for ADC voltage & Input voltage
float adc_voltage = 0.0;
float in_voltage = 0.0;

// Floats for resistor values in divider (in ohms)
float R1 = 30000.0;
float R2 = 7500.0;

// Float for Reference Voltage
float ref_voltage = 5.0;

// Integer for ADC value
int adc_value = 0;

void setup(){
  // Setup Serial Monitor
  Serial.begin(9600);

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.print("Voltage Monitor");
  delay(2000);
  lcd.clear();
}

void loop(){
  // Read the Analog Input
  adc_value = analogRead(ANALOG_IN_PIN);
  
  // Determine voltage at ADC input
  adc_voltage  = (adc_value * ref_voltage) / 1024.0;
  
  // Calculate voltage at divider input
  in_voltage = adc_voltage * (R1 + R2) / R2;
  
  // Print to Serial Monitor
  Serial.print("Input Voltage = ");
  Serial.println(in_voltage, 2);
  
  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Voltage:");
  
  lcd.setCursor(0, 1);
  lcd.print(in_voltage, 2);
  lcd.print(" V     "); // Extra spaces to overwrite old characters

  delay(500);
}

