#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

#define DHTPIN D4     
#define GREEN_LED D6
#define RED_LED D7   

#define DHTTYPE DHT11 

DHT_Unified dht(DHTPIN, DHTTYPE);
uint32_t delayMS;

void setup() {
  Serial.begin(115200);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  dht.begin();
  
  sensor_t sensor;
  dht.temperature().getSensor(&sensor);
  delayMS = sensor.min_delay / 1000;
}

void loop() {
  delay(delayMS);
  sensors_event_t event;
  dht.temperature().getEvent(&event);
  
  if (isnan(event.temperature)) {
    Serial.println("Error reading temperature!");
    return;
  }
  
  float currentTemp = event.temperature;
  
  if (currentTemp <= 26.50) {
    digitalWrite(GREEN_LED, HIGH); 
    digitalWrite(RED_LED, LOW);    
    Serial.print(currentTemp);
    Serial.println("C | LED: GREEN");
  } else {
    digitalWrite(GREEN_LED, LOW);   
    digitalWrite(RED_LED, HIGH);    
    Serial.print(currentTemp);
    Serial.println("C | LED: RED");
  }
}