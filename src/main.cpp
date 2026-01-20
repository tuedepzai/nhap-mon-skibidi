#include <Arduino.h>

#include "Config.hpp"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>
int DRYNESS_OF_DIRT_THREADHOLD = DEFAULT_DRYNESS;
BlynkTimer timer;
bool PumbEnable = false;
bool old_pumb;
bool WaterMode = false;
bool old_watermode = true;
bool CanControlAngle = true;
bool ManuallyOperate = false;
int PumbSpeed = 30;
int old_thred;
float odd_hum;

float angle = 0;
Servo waterArm;
BLYNK_WRITE(RELAY){
  ManuallyOperate = true;
  int p = param.asInt();
  PumbEnable = (bool) p;
  Serial.println(PumbEnable);
}

BLYNK_WRITE(PUMB_SPEED){
  int p = param.asInt();
  PumbSpeed = p;
  // Serial.println(PumbSpeed);
}

BLYNK_WRITE(ManuallyOperatePIN){
  int p = param.asInt();
  ManuallyOperate = (bool) p;
  PumbEnable = false;
}

BLYNK_WRITE(DRYNESS_OF_DIRT_THREADHOLD_PIN){
  int p = param.asInt();
  DRYNESS_OF_DIRT_THREADHOLD = p;
  Serial.println(DRYNESS_OF_DIRT_THREADHOLD);
}

BLYNK_WRITE(ANGLE){
  int p = param.asInt();
  angle = p;
}
BLYNK_WRITE(WATER_MODE){
  int p = param.asInt();
  WaterMode = p;

  Serial.println(WaterMode);
}

void turn_on_pum(){
  digitalWrite(OUT3, LOW);
  digitalWrite(OUT4, HIGH);
}
void turn_off_pum(){
  digitalWrite(OUT3, LOW);
  digitalWrite(OUT4, LOW);
}


void loop_(){
  int Ahum = analogRead(HUM_A0);
  double humidityPercent = 100 -  ((Ahum / 4095.0) * 100.0);
  if(!ManuallyOperate){
    if (humidityPercent <= DRYNESS_OF_DIRT_THREADHOLD + 0.05) {
      PumbEnable = true; 
    } else if (humidityPercent >= (DRYNESS_OF_DIRT_THREADHOLD )) {
      PumbEnable = false; 
    }
  }
  if(PumbEnable){
    turn_on_pum(); 
  } else {
    turn_off_pum();
  }

  analogWrite(ENA, map(PumbSpeed, 0, 100, 43, 255));
  if(Ahum != odd_hum){
    Blynk.virtualWrite(HUMIDITY_DISPLAY, 100 -  ((Ahum / 4095.0) * 100.0));
    odd_hum = Ahum;
  }
  if(DRYNESS_OF_DIRT_THREADHOLD != old_thred){
    Blynk.virtualWrite(DRYNESS_OF_DIRT_THREADHOLD_PIN, DRYNESS_OF_DIRT_THREADHOLD);
    old_thred = DRYNESS_OF_DIRT_THREADHOLD;
  }
  if(PumbEnable != old_pumb){
    Blynk.virtualWrite(RELAY, PumbEnable);
    old_pumb = PumbEnable;
  }
  if(old_watermode != WaterMode){
    Blynk.virtualWrite(WATER_MODE, WaterMode);
    old_watermode = WaterMode;
  }
  Serial.println(WaterMode);
  if(WaterMode) {
    // Automatic Sweep Mode
    static bool increasing = true; // Remembers direction
    
    if(increasing) angle += 30; // Move in larger steps since timer is 1s
    else angle -= 30;

    if(angle >= 180) { angle = 180; increasing = false; }
    if(angle <= 0) { angle = 0; increasing = true; }
    
    waterArm.write(angle);
    Blynk.virtualWrite(ANGLE, angle); // Update slider on phone
  } 
  else {
    // Manual Mode: only write if Blynk sent a new angle
    waterArm.write(angle);
  }

  
}

void setup(){
  Serial.begin(115200);
  while (!Serial) {
    ;
  }
  Serial.println("Serial is ready!");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  pinMode(OUT3, OUTPUT);
  pinMode(OUT4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(HUM_A0, INPUT);
  pinMode(HUM_D0, INPUT);
  waterArm.attach(SERVO_PIN); 

  timer.setInterval(1000L, loop_);
}

void loop(){
  Blynk.run();
  timer.run();
}