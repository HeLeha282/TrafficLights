#include <Arduino.h>

#define people_red_pin 32
#define people_green_pin 33
#define car_red_pin 5
#define car_yelow_pin 17
#define car_green_pin 16
#define btn_pin 13

#define mem

int led_pin_state = LOW;

void pressBtn();
void blinkLed(int pin_num, int count, boolean firstValue, int firstDelayMilis, int secondDelayMilis);
void goPeople();
void stopPeople();
void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  Serial.println("Hello, ESP32!");
  pinMode(people_red_pin, OUTPUT);
  pinMode(people_green_pin, OUTPUT);
  pinMode(car_red_pin, OUTPUT);
  pinMode(car_yelow_pin, OUTPUT);
  pinMode(car_green_pin, OUTPUT);
  pinMode(btn_pin, INPUT_PULLDOWN);

  digitalWrite(car_green_pin, true);
  digitalWrite(people_red_pin, true);
}

unsigned long last_ml;
void loop()
{
  int buttonState = digitalRead(btn_pin);
  if (buttonState == true)
  {
    pressBtn();
    last_ml = millis();
  }

  if (millis() - last_ml > 9000)
  {
    goPeople();
    stopPeople();

    last_ml = millis();
  }
}

void pressBtn()
{
  goPeople();

  stopPeople();
}

void goPeople()
{
  delay(3000);
  digitalWrite(car_green_pin, false);

  blinkLed(car_yelow_pin, 3, true, 800, 500);
  // digitalWrite(car_yelow_pin, true);
  // delay(800);
  // digitalWrite(car_yelow_pin, false);
  // delay(500);
  // digitalWrite(car_yelow_pin, true);
  // delay(800);
  // digitalWrite(car_yelow_pin, false);
  // delay(500);
  // digitalWrite(car_yelow_pin, true);
  // delay(800);
  // digitalWrite(car_yelow_pin, false);
  // delay(500);

  digitalWrite(people_red_pin, false);
  digitalWrite(car_red_pin, true);
  digitalWrite(people_green_pin, true);
  delay(3000);
}

void stopPeople()
{
  blinkLed(people_green_pin, 3, false, 500, 800);
  // digitalWrite(people_green_pin, false);
  // delay(500);
  // digitalWrite(people_green_pin, true);
  // delay(800);
  // digitalWrite(people_green_pin, false);
  // delay(500);
  // digitalWrite(people_green_pin, true);
  // delay(800);
  // digitalWrite(people_green_pin, false);
  // delay(500);
  // digitalWrite(people_green_pin, true);
  // delay(800);
  digitalWrite(people_green_pin, false);

  digitalWrite(car_red_pin, false);

  digitalWrite(car_green_pin, true);
  digitalWrite(people_red_pin, true);
}

void blinkLed(int pin_num, int count, boolean firstValue, int firstDelayMilis, int secondDelayMilis)
{
  for (int i = 0; i < count; i++)
  {
    digitalWrite(pin_num, firstValue);
    delay(firstDelayMilis);
    digitalWrite(pin_num, !firstValue); // последнее состояние
    // обратное переданному первому значенеию
    delay(secondDelayMilis);
  }
}
