#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

const char* ssid = "data_esp";
const char* password = "123456789";

#define sensor A0
int reading;

WiFiUDP udp;
unsigned int udpPort = 8081;  // UDP port

const int BUFFER_SIZE = 5;  // Adjust buffer size 3-5 works ok
float zBuffer[BUFFER_SIZE];
unsigned long timeBuffer[BUFFER_SIZE];
int bufferIndex = 0;

// Low-pass filter
float filteredZ = 0;
float min_freq = 70.0;  //hz

float dt = 1.0 / 800.0; //data acquisition rate ??
float RC = 1.0 / (2 * PI * min_freq);
float alpha = dt / (dt + RC);

void setup() {
  Serial.begin(115200);

  // AP
  WiFi.softAP(ssid, password);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  pinMode(sensor, INPUT);
}

void loop() {

  reading = analogRead(sensor) * (5/1024) ; 

  unsigned long currentMillis = millis();

  // Apply low-pass filter
  filteredZ = alpha * reading + (1 - alpha) * filteredZ;

  zBuffer[bufferIndex] = filteredZ;
  timeBuffer[bufferIndex] = currentMillis;
  bufferIndex++;

  if (bufferIndex >= BUFFER_SIZE) {
    sendBufferUDP();
    bufferIndex = 0;
  }
}

void sendBufferUDP() {
  IPAddress serverIP(192, 168, 4, 2);  // laptop ip when connected

  char packetBuffer[1024];

  String packet = "";
  for (int i = 0; i < BUFFER_SIZE; i++) {
    packet += String(timeBuffer[i]) + "," + String(zBuffer[i]) + ";";
  }

  packet.toCharArray(packetBuffer, 1024);

  // Send the UDP packet
  udp.beginPacket(serverIP, udpPort);
  udp.write(packetBuffer);
  udp.endPacket();
}
