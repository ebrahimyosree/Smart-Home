#include <DHT11.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte ROWS = 4;
const byte COLS = 3;
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {2,3,4,5};
byte colPins[COLS] = {6,7,8};
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );
String correctpass = "111";
String up = "";

DHT11 dht11(11);

bool doorOpen = false;
unsigned long lastDoor = 0,lastTemp = 0,lastLight = 0,lastGarage = 0,doorOpenTime = 0;
int IR1 = A2;
int IR2 = A3;
int LDR = A1;
int trig = 12;
int echo = 13;
int led1 = 0,led2 = 1;

Servo Servo1;
Servo Servo2;

int readSensor(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long t = pulseIn(echoPin, HIGH, 5000);
  return t * 0.034 / 2;
}
void setup()
{
  Servo1.attach(10);
  Servo1.write(0);
  Servo2.attach(9);
  Servo2.write(81);

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Please,Enter The");
  lcd.setCursor(0, 1);
  lcd.print("Password:");

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(LDR, INPUT);
}

void loop()
{
  if(millis() - lastDoor > 50)
  {
    char key = keypad.getKey();
    lastDoor = millis();
    if (key)
    {
      Serial.print("key: ");
      Serial.println(key);

      if (key == '#')
      {
        if (up == correctpass)
        {
          lcd.clear();
          lcd.setCursor(1, 0);
          lcd.print("Welcome Home!");
          Servo1.write(90);

          doorOpen = true;
          doorOpenTime = millis();
        }
        else
        {
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("The Password Is");
          lcd.setCursor(0, 1);
          lcd.print("Incorrect");
          Servo1.write(0);
          up = "";
        }

      }
      else if (key == '*')
      {
        up = "";
        Servo1.write(0);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Please,Enter The");
        lcd.setCursor(0, 1);
        lcd.print("Password:");
      }
      else
      {
        if (up.length() < correctpass.length())
        {
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Please,Enter The");
          lcd.setCursor(0, 1);
          lcd.print("Password: ");
          up = up + key;
          lcd.print(up);
        }
      }
    }
    if (doorOpen)
    {
      int value2 = digitalRead(IR2);
      Serial.print("IR2: ");
      Serial.println(value2);
      static unsigned long detectStart = 0;

      if (value2 == LOW)
      {
        if (detectStart == 0)
          detectStart = millis();


        if (millis() - detectStart > 1000)
        {
          Serial.println("Someone is passing through the door");
          Servo1.write(0);
          doorOpen = false;
          up = "";
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("Please,Enter The");
          lcd.setCursor(0, 1);
          lcd.print("Password:");
        }
      }
      else
        detectStart = 0;
    }
  }


  if(millis() - lastTemp > 20000){
    int temperature = 0;
    int humidity = 0;
    dht11.readTemperatureHumidity(temperature, humidity);

    lastDoor += 300;
    lastTemp = millis();

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temperature: ");
    lcd.print(temperature);
    lcd.setCursor(0, 1);
    lcd.print("Humidity: ");
    lcd.print(humidity);
    lcd.print("%");
  }

  if(millis() - lastLight > 1000){
    int valueLDR = analogRead(LDR);
    Serial.print("ldr: ");
    Serial.println(valueLDR);

    if (valueLDR > 300) {
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
    }
    else{
      digitalWrite(led1, LOW);
      digitalWrite(led2, LOW);
    }
    lastLight = millis();
  }

  if(millis() - lastGarage > 1000)
  {
 ِ int value1 = digitalRead(IR1);
    int distance = readSensor(trig, echo);

    Serial.print("IR1: ");
    Serial.println(value1);
    Serial.print("distance: ");
    Serial.println(distance);

    lastGarage = millis();

    if(value1 == LOW)
      Servo2.write(0);
    if(distance < 5)
      Servo2.write(81);
  }
}
