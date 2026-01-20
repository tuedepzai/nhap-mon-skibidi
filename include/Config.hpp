#ifndef CONFIGURE
#define CONFIGURE


#define RELAY_IN 13
#define HUM_D0 25
#define HUM_A0 33
#define ENA 14
#define OUT3 27
#define OUT4 26
#define SERVO_PIN  32

#define BLYNK_TEMPLATE_ID "TMPL6txAupNmT"
#define BLYNK_TEMPLATE_NAME "plant watering and monitoring"
#define BLYNK_AUTH_TOKEN "GCoGSedM3HCqfrSS5CFhS63gNqVKvBzo"
#define BLYNK_PRINT Serial
extern const char ssid[] = "d";
extern const char pass[] = "";
extern const int DEFAULT_DRYNESS = 25;

#define HUMIDITY_DISPLAY V0
#define DRYNESS_OF_DIRT_THREADHOLD_PIN V2
#define ManuallyOperatePIN V3
#define RELAY V1
#define PUMB_SPEED V4
#define ANGLE V5
#define WATER_MODE V6
#endif