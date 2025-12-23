#include <Arduino.h>

#include "Config.hpp"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>


BlynkTimer timer;
bool PumbEnable = false;
bool ManuallyOperate = false;

int DRYNESS_OF_DIRT_THREADHOLD = DEFAULT_DRYNESS;

BLYNK_WRITE(RELAY){
  ManuallyOperate = true;
  int p = param.asInt();
  PumbEnable = (bool) p;
  Serial.println(PumbEnable);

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

void send_analog_data(){
  int Ahum = analogRead(HUM_A0);
  double humidityPercent = 100 -  ((Ahum / 4095.0) * 100.0);

  if(!ManuallyOperate){
    if (humidityPercent <= DRYNESS_OF_DIRT_THREADHOLD + 0.05) {
      PumbEnable = true;  // 
    } else if (humidityPercent >= (DRYNESS_OF_DIRT_THREADHOLD )) {
      PumbEnable = false; 
    }
  }
  if(PumbEnable){
    digitalWrite(RELAY_IN, LOW);
  } else {
    digitalWrite(RELAY_IN, HIGH);
  }
  Blynk.virtualWrite(RELAY, PumbEnable);
  Blynk.virtualWrite(V0, 100 -  ((Ahum / 4095.0) * 100.0));
  Blynk.virtualWrite(DRYNESS_OF_DIRT_THREADHOLD_PIN, DRYNESS_OF_DIRT_THREADHOLD);
  Blynk.virtualWrite(ManuallyOperatePIN, ManuallyOperate);
}


void setup() {
  Serial.begin(115200);
  
  delay(3000);
  pinMode(RELAY_IN, OUTPUT);
  pinMode(HUM_A0, INPUT);
  pinMode(HUM_D0, INPUT);
  digitalWrite(RELAY_IN, HIGH); // turn off relay!

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(1000L, send_analog_data);
}

void loop() {
  Blynk.run();
  timer.run();



  
  
}
