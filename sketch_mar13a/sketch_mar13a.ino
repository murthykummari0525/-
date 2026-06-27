#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,2);

// -------- PINS --------
#define F_TRIG 2
#define F_ECHO 3
#define B_TRIG 4
#define B_ECHO 5

#define GREEN 6
#define BLUE 7
#define RED 8
#define BUZZER 9

// -------- DISTANCE FUNCTION --------
long getDistance(int trig,int echo)
{
  digitalWrite(trig,LOW);
  delayMicroseconds(2);
  digitalWrite(trig,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig,LOW);

  long duration=pulseIn(echo,HIGH);
  long distance=duration*0.034/2;
  return distance;
}

void setup()
{
  pinMode(F_TRIG,OUTPUT);
  pinMode(F_ECHO,INPUT);
  pinMode(B_TRIG,OUTPUT);
  pinMode(B_ECHO,INPUT);

  pinMode(GREEN,OUTPUT);
  pinMode(BLUE,OUTPUT);
  pinMode(RED,OUTPUT);
  pinMode(BUZZER,OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

// -------- LOOP --------
void loop()
{
  long front = getDistance(F_TRIG,F_ECHO);
  long back  = getDistance(B_TRIG,B_ECHO);

  bool frontDanger=false;
  bool backDanger=false;
  bool frontCollision=false;
  bool backCollision=false;

  String status="SAFE";

  // ----- FRONT CHECK -----
if(front < 20) 
    frontCollision = true;
else if(front < 50) 
    frontDanger = true;

// ----- BACK CHECK -----
if(back < 20) 
    backCollision = true;
else if(back < 50) 
    backDanger = true;


// ----- STATUS -----
if(frontCollision || backCollision)
    status = "COLLISION";
else if(frontDanger || backDanger)
    status = "DANGER";
else if(front < 70 || back < 70)
    status = "WARNING";
else
    status = "SAFE";

  // RESET
  digitalWrite(GREEN,LOW);
  digitalWrite(BLUE,LOW);
  digitalWrite(RED,LOW);
  noTone(BUZZER);

  // ===== FRONT LED =====
  if(frontDanger){
    digitalWrite(GREEN,HIGH);
    tone(BUZZER,1000);
    delay(200);
    noTone(BUZZER);
  }

  if(frontCollision){
    digitalWrite(GREEN,HIGH);
    tone(BUZZER,2000);
    delay(120);
    digitalWrite(GREEN,LOW);
  }

  // ===== BACK LED =====
  if(backDanger){
    digitalWrite(BLUE,HIGH);
    tone(BUZZER,1000);
    delay(200);
    noTone(BUZZER);
  }

  if(backCollision){
    digitalWrite(BLUE,HIGH);
    tone(BUZZER,2000);
    delay(120);
    digitalWrite(BLUE,LOW);
  }

  // ===== RED LED (BOTH SAME TIME) =====
  if(frontDanger && backDanger){
    digitalWrite(RED,HIGH);
    tone(BUZZER,1200);
    delay(200);
    noTone(BUZZER);
  }

  if(frontCollision && backCollision){
    digitalWrite(RED,HIGH);
    tone(BUZZER,2500);
    delay(120);
    digitalWrite(RED,LOW);
  }

  // ===== LCD DISPLAY =====
  lcd.setCursor(0,0);
  lcd.print("F:");
  lcd.print(front);
  lcd.print("cm ");

  lcd.setCursor(9,0);
  lcd.print("B:");
  lcd.print(back);
  lcd.print("cm");

  lcd.setCursor(0,1);
  lcd.print("Status:");
  lcd.print(status);
  lcd.print("   ");

  delay(150);
}