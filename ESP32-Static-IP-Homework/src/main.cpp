#include <WiFi.h>   // ESP32 Wi-Fi library
 
// ---------- Wi-Fi credentials (Wokwi virtual network) ----------
const char* wifiSSID     = "oplus_co_apwgtt";
const char* wifiPassword = "aoea5456";            // open network, no password
 
// ---------- Static network settings ----------
IPAddress staticIP(10, 10, 0, 50);        // IP address for the ESP32
IPAddress gatewayIP(10, 10, 0, 1);        // Gateway (router)
IPAddress subnetMask(255, 255, 255, 0);   // Subnet mask
IPAddress primaryDNS(8, 8, 8, 8);         // Primary DNS (Google)
IPAddress secondaryDNS(8, 8, 4, 4);       // Secondary DNS (optional)
 
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32 Static IP Wi-Fi Connection");
 
  // 1. Put the ESP32 in Station mode
  WiFi.mode(WIFI_STA);
 
  // 2. Set the static IP BEFORE WiFi.begin()
  if (!WiFi.config(staticIP, gatewayIP, subnetMask, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP configuration FAILED!");
  }
 
  // 3. Start connecting
  Serial.print("Connecting to ");
  Serial.println(wifiSSID);
  WiFi.begin(wifiSSID, wifiPassword);
 
  // 4. Wait until connected (stop after about 20 seconds)
  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    Serial.print(".");
    tries++;
  }
  Serial.println();
 
  // 5. Show the result
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi Connected Successfully!");
    Serial.print("IP Address  : "); Serial.println(WiFi.localIP());
    Serial.print("Gateway     : "); Serial.println(WiFi.gatewayIP());
    Serial.print("Subnet Mask : "); Serial.println(WiFi.subnetMask());
    Serial.print("Primary DNS : "); Serial.println(WiFi.dnsIP(0));
    Serial.print("Second. DNS : "); Serial.println(WiFi.dnsIP(1));
  } else {
    Serial.println("Connection FAILED. Check the settings.");
  }
}
 
void loop() {
  // nothing to do, the task is only to connect and display the details
}
