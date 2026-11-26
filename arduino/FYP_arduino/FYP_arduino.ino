#include <WiFiS3.h>
#include <Firebase.h>
#include <NTPClient.h>
#include <WiFiUdp.h>


#include "arduino_secrets.h"

#define WIFI_SSID SECRET_WIFI_SSID
#define WIFI_PASSWORD SECRET_WIFI_PASSWORD
#define FIREBASE_AUTH SECRET_FIREBASE_AUTH
#define FIREBASE_HOST SECRET_FIREBASE_HOST

Firebase firebase(FIREBASE_HOST, FIREBASE_AUTH);

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 8 * 3600, 60000);

const int numSensors = 3;
int trigPins[] = {7, 5, 3};
int echoPins[] = {8, 6, 4};
int ledPins[]   = {11, 10, 9}; 

int occupancyThreshold = 15;   
bool lastStatus[] = {false, false, false}; 
int distances[3];
bool initialSyncDone = false; 

void setup() {
  Serial.begin(9600);
  
  for(int i = 0; i < numSensors; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) { 
    delay(500); 
    Serial.print("."); 
  }
  
  timeClient.begin();
  Serial.println("\n=== SYSTEM READY - Occupied when distance <= 15 cm ===");
}

void loop() {
  timeClient.update();
  int totalOccupied = 0;

  for (int i = 0; i < numSensors; i++) {
    // Read sensor
    digitalWrite(trigPins[i], LOW); delayMicroseconds(2);
    digitalWrite(trigPins[i], HIGH); delayMicroseconds(10);
    digitalWrite(trigPins[i], LOW);

    long duration = pulseIn(echoPins[i], HIGH, 30000);
    distances[i] = (duration == 0) ? -1 : duration * 0.034 / 2;

    // === LOGIC: <= 15 cm = Occupied ===
    bool occupied = (distances[i] > 0 && distances[i] <= occupancyThreshold);

    // LED control
    digitalWrite(ledPins[i], occupied ? LOW : HIGH);
    if (occupied) totalOccupied++;

    // === FIREBASE UPDATE ===
    if (occupied != lastStatus[i] || !initialSyncDone) {
      String path = "/Floor1/Reading" + String(i + 1) + "/";

      Serial.print("Updating → "); Serial.println(path);

      
      firebase.setInt(path + "Distance", distances[i]);
      firebase.setBool(path + "Occupied", occupied);
      firebase.setInt(path + "FloorID", 1);
      firebase.setInt(path + "SpotID", i + 1);
      firebase.setString(path + "Time", timeClient.getFormattedTime());

      Serial.println("Firebase update sent");

      lastStatus[i] = occupied;
    }
    
    delay(50);
  }

  initialSyncDone = true;
  delay(1000);
}
