#include <Wire.h>
#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <HTTPClient.h>

// Pin definition for the RFID module
#define SS_PIN 5    // SDA (SS) pin for the RFID module
#define RST_PIN 22  // Reset pin for the RFID module

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance

// WiFi credentials
const char* ssid = "SLT-Fiber-1Gbps";
const char* password = "vimukthi70";

// Your servlet URL (replace with actual URL)
const String servletURL = "http://192.168.162.235:8080/LectureAttendance/AttendanceServlet";

// WiFi connection setup
void setup() {
  Serial.begin(115200);  // Initialize serial communication
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("Connected to WiFi!");

  SPI.begin();         // Initialize SPI bus
  mfrc522.PCD_Init();  // Initialize RFID reader
  Serial.println("Scan a RFID tag to mark attendance");
}

// Loop to read RFID tags and send data to servlet
void loop() {
  if (mfrc522.PICC_IsNewCardPresent() && mfrc522.PICC_ReadCardSerial()) {
    String rfidUid = getRFIDUID();  // Get the UID of the RFID tag
    Serial.print("RFID UID: ");
    Serial.println(rfidUid);  // Print the RFID UID to the Serial Monitor

    // Send data to the servlet
    sendAttendanceData(rfidUid);

    // Stop reading the card to avoid reading the same card repeatedly
    mfrc522.PICC_HaltA();
    delay(2000);  // Wait for 2 seconds before scanning another card
  }
}

// Function to get the RFID UID as a string
String getRFIDUID() {
  String rfidUid = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    // Convert each byte to a two-character hex string
    rfidUid += String(mfrc522.uid.uidByte[i], HEX);
  }
  rfidUid.toUpperCase();  // Convert the UID to uppercase to maintain consistency
  return rfidUid;
}

// Function to send attendance data to the servlet
void sendAttendanceData(String rfidUid) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = servletURL + "?rfidUid=" + rfidUid;  // Construct the GET request URL
    http.begin(url);                                  // HTTP GET request with RFID UID as parameter
    int httpResponseCode = http.GET();

    if (httpResponseCode > 0) {
      Serial.print("Attendance Mark Successfull  ");
      Serial.println(httpResponseCode);  // Print response code to the Serial Monitor
    } else {
      Serial.print("Error on sending GET request: ");
      Serial.println(httpResponseCode);  // Print error code
    }

    http.end();  // End the HTTP request
  } else {
    Serial.println("Error: WiFi not connected");
  }
}
