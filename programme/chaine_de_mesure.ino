#include "SSD1306Ascii.h"
#include "SSD1306AsciiAvrI2c.h"
#define I2C_ADDRESS 0x3C
SSD1306AsciiAvrI2c oled;
const int signalentree = A0;
int Vanalog;
float Vcapteur;
float Vcapteur2; 
float VConsigne = 4.3;
float f;
void setup() {
 Serial.begin(9600);
 pinMode(signalentree, INPUT);
 oled.begin(&Adafruit128x64, I2C_ADDRESS);
 oled.setFont(Adafruit5x7); 
}
void loop() {
 
 Vanalog = analogRead(signalentree);
 Vcapteur = map(Vanalog,0,1023,0,1000); 
 Vcapteur2 = Vcapteur/100.0; 
 f = (Vcapteur2 -0.3982)/8.7448;
 
 Serial.println("");
 Serial.print("---------------");
 Serial.println(Vanalog);
 Serial.println(Vcapteur);
 Serial.println(Vcapteur2);
 
 oled.clear();
 oled.set2X();
 oled.print("Vc = ");
 oled.print(Vcapteur2);
 oled.print("v");
 oled.println("");
 oled.print("f = ");
 oled.print(f);
 oled.print("mm"); 
 delay(500);
}
