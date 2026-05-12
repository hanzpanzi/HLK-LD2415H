#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "wifi"; (((chnage this your wifi))))
const char* password = "passw";  (((chnage this your passw)))

ESP8266WebServer server(80);

// Global variable to store the latest speed value as a String
String detectedSpeed = "N/A";

void handleRoot() {
  String htmlResponse = "<html><head><meta http-equiv='refresh' content='2'><title>LD2415H Radar Data</title></head><body>";
  htmlResponse += "<h1>Hastighet                                           (LD2415H)</h1>";
  htmlResponse += "<p>Latest Detected Speed: <strong>" + detectedSpeed + "</strong></p>";
  htmlResponse += "</body></html>";
  server.send(200, "text/html", htmlResponse);
}

void setup() {
  Serial.begin(115200); // USB Serial Monitor for debugging
  delay(100);

  // Initialize Hardware Serial for LD2415H sensor at 9600 baud
  // Connect LD2415H TX pin to ESP8266 RX (GPIO3) pin
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected. IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  readAndParseRadarData(); 
}

// Function to read and parse the 9-byte ASCII data frame from the LD2415H sensor
void readAndParseRadarData() {
  // Use a static char array to build the incoming frame
  static char speedBuffer[10]; // Max 9 bytes + null terminator
  static uint8_t bufferIndex = 0;

  while (Serial.available() > 0) {
    char incomingChar = Serial.read();

    // Check for the end of the frame (Newline character 0x0A)
    if (incomingChar == '\n') {
      // We received the end marker. Null-terminate the buffer to make it a valid C string.
      speedBuffer[bufferIndex] = '\0'; 

      // Process the complete frame
      // Check if the frame starts with 'V' and '+' or '-'
      if (speedBuffer[0] == 'V' && (speedBuffer[1] == '+' || speedBuffer[1] == '-')) {
        // The speed data starts from the second character (index 1)
        detectedSpeed = String(speedBuffer).substring(1); 
        detectedSpeed += " KM/H";
      }
      
      // Reset the buffer index for the next frame
      bufferIndex = 0; 
      
    } else if (incomingChar != '\r') { 
      // Ignore the Carriage Return (0x0D) and add other characters to the buffer
      if (bufferIndex < sizeof(speedBuffer) - 1) {
        speedBuffer[bufferIndex++] = incomingChar;
      }
    }
  }
}
