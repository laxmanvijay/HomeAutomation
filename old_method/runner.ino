#include <InitMQTT_ESP32.h>
#include <ArduinoJson.h>

InitMQTT_ESP32 mqtt;

static const char CERT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)EOF";

// Device Certificate
static const char CERT_CRT[] PROGMEM = R"KEY(
-----BEGIN CERTIFICATE-----
-----END CERTIFICATE-----
)KEY";

// Device Private Key
static const char CERT_PRIVATE[] PROGMEM = R"KEY(
-----BEGIN RSA PRIVATE KEY-----
-----END RSA PRIVATE KEY-----
)KEY";

void onMsg(const char* topic, const char* msg) {
  Serial.println(msg);
  if (String(topic) == "device/led") {
    StaticJsonDocument<64> doc;

    DeserializationError error = deserializeJson(doc, msg);
    if (error) {
      Serial.print("JSON parse failed: ");
      Serial.println(error.f_str());
      return;
    }

    // Extract integer from JSON
    int ledValue = doc["state"];  // expects {"state": 1}

    if (ledValue == 1) {
      digitalWrite(2, HIGH);
      digitalWrite(4, HIGH);
    } else if (ledValue == 0) {
      digitalWrite(2, LOW);
      digitalWrite(4, LOW);
    } else {
      Serial.println("Invalid command received");
    }
    
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
  WiFi.begin("SSID", "PASSWORD");
  while (WiFi.status() != WL_CONNECTED) delay(500);

  mqtt.setCertificates(CERT_CA, CERT_CRT, CERT_PRIVATE);
  // mqtt.setInsecure();

  mqtt.setCallback(onMsg);
  mqtt.connect("ENDPOINT", 8883);
  mqtt.subscribe("device/led");
}

void loop() {
  mqtt.refresh();
  // mqtt.put("switch_control", "hello");
}