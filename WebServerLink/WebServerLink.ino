#include "WiFiS3.h"

#include "arduino_secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
int KeyInedex = 0;

int led = LED_BUILTIN;
int status = WL_IDLE_STATUS;
WiFiServer server(80);

void setup() {
  Serial.begin(9600);
  delay(5000);
  while (!Serial) {
    ;
  }
  Serial.println("Access Point Web Server");

  pinMode(led, OUTPUT);
  pinMode(8, OUTPUT); // LED 1
  pinMode(9, OUTPUT); // LED 2

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    while (true)
      ;
  }

  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Please upgrade firmware");
  }

  WiFi.config(IPAddress(192, 168, 4, 1));

  Serial.print("Creating access point named:");
  Serial.println(ssid);

  // Create open network. Change this line if you want to create an WEP network:
  status = WiFi.beginAP(ssid, pass);
  Serial.println(status);
  Serial.println(WL_AP_LISTENING);
  if (status != WL_AP_LISTENING) {
    Serial.println("Creating access point failed");
    // don't continue
    while (true)
      ;
  }
  //wait 10 seconds for connection:
  delay(5000);
  //start the web server on port 80
  server.begin();

  //now it's connected print out the status
  printWiFiStatus();
}

void loop() {
  //compare the previous status to the current status
  if (status != WiFi.status()) {
    //it has changed update the variable
    status = WiFi.status();

    if (status == WL_AP_CONNECTED) {
      // a device has connected to the ap
      Serial.println("device connected to the AP");
      digitalWrite(9,HIGH);
      digitalWrite(8,LOW);
    } else {
      Serial.println("Device disconnected from AP");
      digitalWrite(8,HIGH);
      digitalWrite(9,LOW);
    }
  }
  
  WiFiClient client = server.available();

  if (client) {
    Serial.println("new client");
    String currentLine = "";
    while (client.connected()) {
      delayMicroseconds(10);
      if (client.available()) {
        char c = client.read();
        Serial.write(c);
        if (c == '\n') {  //if the byte is a newline charater

          // if the curent line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP heares are always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knoes what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();

            // the content of the HTTp response follows the header:
            client.println("<p style=\"font-size:7vw;\">Click <a href=\"/H\">here</a> turn the LED on<br></p>");
            client.println("<p style=\"font-size:7vw;\">Click <a href=\"/L\">here</a> turn the LED off<br></p>");

            // the HTTP response ends with another blank line:
            client.println();
            //break ot of the while loop:
            break;
          } else {  // if you got a newline, then clear currentline:
            currentLine = "";
          }
        } else if (c != '\r') {  // if u got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }

        // check to see if the client request was "GET /H" or "GET /L" :
        if (currentLine.endsWith("GET /H")) {
          digitalWrite(led, HIGH);
        }
        if (currentLine.endsWith("GET /L")) {
          digitalWrite(led, LOW);
        }
      }
    }
    //close the connection:
    client.stop();
    Serial.println("client disconnected");
  }
}

void printWiFiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your WiFi shield's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Adress:");
  Serial.println(ip);

  //print where to go in a browser:
  Serial.print("To see this page in action, open a browser to http://");
  Serial.println(ip);
}