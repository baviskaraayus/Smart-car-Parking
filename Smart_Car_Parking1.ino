#include <Servo.h> //includes the servo library
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20,4);
Servo myservo;
#include "SPI.h"
#include "MFRC522.h"
#include <Servo.h>
#define ir_enter 2
#define ir_back 4
#define SS_PIN 10
#define RST_PIN 9
#define ir_car1 5
#define ir_car2 6
#define ir_car3 7
#define ir_car4 8
#define ir_car5 A0
#define ir_car6 A1
MFRC522 rfid(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
int S1=0, S2=0, S3=0, S4=0, S5=0, S6=0;
int flag1=0, flag2=0;
int slot = 6;
void setup(){
Serial.begin(9600);
pinMode(ir_car1, INPUT);
pinMode(ir_car2, INPUT);
pinMode(ir_car3, INPUT);
pinMode(ir_car4, INPUT);
pinMode(ir_car5, INPUT);
pinMode(ir_car6, INPUT);
pinMode(ir_enter, INPUT);
pinMode(ir_back, INPUT);
SPI.begin();
rfid.PCD_Init();
Serial.println("Waiting for card...");
lcd.backlight();
myservo.attach(3);
myservo.write(90);
lcd.begin(20, 4);
lcd.setCursor (0,1);
lcd.print(" Car parking ");
lcd.setCursor (0,2);
lcd.print(" System project ");
delay (5000);
lcd.clear();
Read_Sensor();
int total = S1+S2+S3+S4+S5+S6;}
void loop(){
int empty_slots = 6-(S1 + S2 + S3 + S4 + S5 + S6);
lcd.setCursor(0, 0);
lcd.print(" Empty Slots: ");
lcd.print(empty_slots);
lcd.print(" ");
if (empty_slots == 0) {
lcd.setCursor(0, 0);
lcd.print(" Parking is Full ");
} else {// Clear the line if not full}
Read_Sensor();
lcd.setCursor (0,1);
if(S1==1){lcd.print("S1:Full ");}
else{lcd.print("S1:Empty");}
lcd.setCursor (10,1);
if(S2==1){lcd.print("S2:Full ");}
else{lcd.print("S2:Empty");}
lcd.setCursor (0,2);
if(S3==1){lcd.print("S3:Full ");}
else{lcd.print("S3:Empty");}
lcd.setCursor (10,2);
if(S4==1){lcd.print("S4:Full ");}
else{lcd.print("S4:Empty");}
lcd.setCursor (0,3);
if(S5==1){lcd.print("S5:Full ");}
else{lcd.print("S5:Empty");}
lcd.setCursor (10,3);
if(S6==1){lcd.print("S6:Full ");}
else{lcd.print("S6:Empty");}
if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
return;
// Serial.print(F("PICC type: "));
MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
// Serial.println(rfid.PICC_GetTypeName(piccType));
// Check if the PICC is of Classic MIFARE type
if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI &&
piccType != MFRC522::PICC_TYPE_MIFARE_1K &&
piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
Serial.println(F("Your tag is not of type MIFARE Classic."));
return;}
String strID = "";
for (byte i = 0; i < 4; i++) {
strID +=
(rfid.uid.uidByte[i] < 0x10 ? "0" : "") +
String(rfid.uid.uidByte[i], HEX) +
(i != 3 ? ":" : "");}
strID.toUpperCase();
delay(500);
if (strID.indexOf("E1:6E:C1:0D") >= 0 && empty_slots > 0) { // Put your own Serial.println("**Authorised access**");
myservo.write(180); // Motor moves 180 degrees
delay(5000); // Wait for 5 seconds
myservo.write(90); // Return servo to initial position (90 degrees)
} else {
Serial.println("**Access denied**");
myservo.write(90); // Return servo to initial position (90 degrees)
delay(2000);
}}
void Read_Sensor(){
S1=0, S2=0, S3=0, S4=0, S5=0, S6=0;
if(digitalRead(ir_car1) == 0){S1=1;}
if(digitalRead(ir_car2) == 0){S2=1;}
if(digitalRead(ir_car3) == 0){S3=1;}
if(digitalRead(ir_car4) == 0){S4=1;}
if(digitalRead(ir_car5) == 0){S5=1;}
if(digitalRead(ir_car6) == 0){S6=1;}
}
