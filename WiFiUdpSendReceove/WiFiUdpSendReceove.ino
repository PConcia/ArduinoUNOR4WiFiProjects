/* 
WiFi UDP Send and Receive String
This sketch wait for a UDP packet on localPort using the WiFi module.
When a packet is received and Acknowledgment packet is sent to the client on port remotePort
*/

#include <WiFiS3.h>

int status = WL_IDLE_STATUS;
#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int keyIndex = 0;

unsigned int localPort = 2390;

char packetBuffer[256];
char ReplyBuffer[] = "acknowledged\n";

WiFiUDP Udp;

void setup() {
  // initialize serial and wait for port to open:
  Serial.begin(9600);
  while(!Serial){
    ;
  }

  pinMode(8, OUTPUT); // LED 1
  pinMode(9, OUTPUT); // LED 2

  //check for WiFi module:
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi failed ");
    //don't contiue
    while(true);
  }
  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Please upgrade firmware");
  }

  // attempt to connect to wifi network
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    // connect to WPA/WPA2 network.
    status = WiFi.begin(ssid, pass);

    // wait 10 seconds for connection:
    delay(10000);
  }
  Serial.println("Connected to WiFi");
  printWiFiStatus();

  Serial.println("\nStarting connection to server...");
  // if you get a connection, report back via serial:
  Udp.begin(localPort);
}

void loop() {

  //if there's data available, read a packet
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    Serial.print("Received packet of size: ");
    Serial.println(packetSize);
    Serial.print("From: ");
    IPAddress remoteIp = Udp.remoteIP();
    Serial.print(remoteIp);
    Serial.print(", port ");
    Serial.println(Udp.remotePort());

    // read the packet into packetBuffer
    int len = Udp.read(packetBuffer, 225);
    if (len > 0) {
      packetBuffer[len] = 0;
    }
    Serial.println("Content: ");
    Serial.println(packetBuffer);
    digitalWrite(9,HIGH);
    digitalWrite(8,LOW);

    // send a reply, to the IP address and port taht sent us the packet we received
    Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
    Udp.write(ReplyBuffer);
    delay(10000);
    Udp.endPacket();
  }
  else{
    digitalWrite(8,HIGH);
    digitalWrite(9,LOW);
  }
}

void printWiFiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strenght:
  long rssi = WiFi.RSSI();
  Serial.print("Signal strenght (RSSI): ");
  Serial.print(rssi);
  Serial.println(" dBm");
}