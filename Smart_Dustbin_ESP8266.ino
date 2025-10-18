#include <ESP8266.h>
#include <LiquidCrystal.h>

// Pin Definitions
#define IR1P A0
#define IR2P A1
#define LDRPIN A3
#define TRIGP A2
#define ECOP A5
#define STRL 2
#define LED1 3
#define LED2 4
#define LED3 5
#define LED4 6
#define BUZ 13

// Global Variables
int LDR, IR1 = 1, IR2 = 1;
int duration, distance, LEV, almstp;

// LCD Initialization (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 10, 9, 8, 7);

void setup() {
  Serial.begin(9600);
  pinMode(BUZ, OUTPUT);
  pinMode(STRL, OUTPUT);
  pinMode(TRIGP, OUTPUT);
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(ECOP, INPUT);
  pinMode(IR1P, INPUT);
  pinMode(IR2P, INPUT);

  // Welcome Display
  lcd.begin(16, 2);
  lcd.setCursor(0, 0);
  lcd.print(" WELCOME TO ");
  lcd.setCursor(0, 1);
  lcd.print(" BUBT ");
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SUBMITTED BY:");
  lcd.setCursor(0, 1);
  lcd.print(" SANOWAR ");
  delay(1500);

  lcd.setCursor(0, 1);
  lcd.print(" SOFIYAN ");
  delay(1500);
  lcd.setCursor(0, 1);
  lcd.print(" NOYEEM ");
  delay(1500);
  lcd.setCursor(0, 1);
  lcd.print(" RANA ");
  delay(1500);
  lcd.setCursor(0, 1);
  lcd.print(" AZMIR ");
  delay(1500);

  SendMessage();
}

void loop() {
  SENSOR();
  DISPLAY1();
  CONTROL();
  // Blynk.run();  // Uncomment if using Blynk
}

// LCD Display
void DISPLAY1() {
  lcd.setCursor(0, 0);
  lcd.print("CONTAINER STATUS");
  lcd.setCursor(0, 1);
  lcd.print("LEV:");
  lcd.print(LEV);
  lcd.print(" OK OK ");
}

// Sensor Reading
void SENSOR() {
  LDR = analogRead(LDRPIN);
  IR1 = digitalRead(IR1P);
  IR2 = digitalRead(IR2P);

  digitalWrite(TRIGP, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGP, LOW);

  duration = pulseIn(ECOP, HIGH);
  distance = duration * 0.034 / 2;
  LEV = map(distance, 0, 100, 100, 0); // Example level mapping
  Serial.print("Distance: ");
  Serial.println(distance);
}

// Control Logic
void CONTROL() {
  if (LEV < 10) {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    digitalWrite(LED4, LOW);
  } else if (LEV < 31) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, LOW);
    digitalWrite(LED3, LOW);
    digitalWrite(LED4, LOW);
  } else if (LEV < 51) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, LOW);
    digitalWrite(LED4, LOW);
  } else if (LEV < 71) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);
    digitalWrite(LED4, LOW);
  } else if (LEV >= 100) {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
    digitalWrite(LED3, HIGH);
    digitalWrite(LED4, HIGH);
    almstp = 3;
    SendMessage3();
    alarm();
  }

  if (IR1 == 0) {
    almstp = 1;
    SendMessage1();
    alarm();
  } else if (IR2 == 0) {
    almstp = 2;
    SendMessage2();
    alarm();
  } else {
    digitalWrite(BUZ, LOW);
    almstp = 0;
  }
}

// Alarm Display
void alarm() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" WARNING ");
  digitalWrite(BUZ, HIGH);
  delay(300);
  digitalWrite(BUZ, LOW);

  lcd.setCursor(0, 1);
  if (almstp == 1)
    lcd.print("CONTAINER-1 FULL");
  else if (almstp == 2)
    lcd.print("CONTAINER-2 FULL");
  else if (almstp == 3)
    lcd.print("CONTAINER-3 FULL");
  delay(300);
}

// GSM Message Functions
void SendMessage() {
  Serial.println("AT+CMGS=\"+8801639322404\"\r");
  Serial.println("System ready...");
}

void SendMessage1() {
  Serial.println("AT+CMGS=\"+8801639322404\"\r");
  Serial.println("DUST CONTAINER-1 FULL!");
}

void SendMessage2() {
  Serial.println("AT+CMGS=\"+8801639322404\"\r");
  Serial.println("DUST CONTAINER-2 FULL!");
}

void SendMessage3() {
  Serial.println("AT+CMGS=\"+8801639322404\"\r");
  Serial.println("DUST CONTAINER-3 FULL!");
}
