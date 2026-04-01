#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

const char* mqtt_server = "9a7277b731e1482883f8ff80cdc9a77f.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;
const char* mqtt_username = "datle";
const char* mqtt_password = "Bopbop123123";

WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastMsg = 0;

// ================= WIFI =================
void setup_wifi() {
  Serial.println("\nConnecting WiFi...");
  WiFi.begin(ssid, pass);  // ✅ sửa tại đây

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ================= SEND DATA =================
void sendFakeData() {
  int motion = random(0, 2);
  int gas = random(200, 800);
  float temp = random(200, 350) / 10.0;
  float humi = random(400, 900) / 10.0;

  String payload = "{";
  payload += "\"motion\":" + String(motion) + ",";
  payload += "\"gas\":" + String(gas) + ",";
  payload += "\"temp\":" + String(temp) + ",";
  payload += "\"humi\":" + String(humi);
  payload += "}";

  Serial.println("Send: " + payload);

  if (client.publish("esp/home", payload.c_str())) {
    Serial.println("Publish OK");
  } else {
    Serial.println("Publish FAIL");
  }
}

// ================= RECEIVE =================
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";

  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Topic: ");
  Serial.println(topic);
  Serial.print("Received: ");
  Serial.println(message);
}

// ================= MQTT RECONNECT =================
void reconnect() {
  while (!client.connected()) {
    Serial.print("Connecting MQTT...");

    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);

    if (client.connect(clientId.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Connected!");
      client.subscribe("esp/led"); // vẫn giữ để nhận dữ liệu
    } else {
      Serial.print("Failed, rc=");
      Serial.print(client.state());
      Serial.println(" -> retry in 5s");
      delay(5000);
    }
  }
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  setup_wifi();

  espClient.setInsecure();  // ⚠️ dùng cho test (bỏ kiểm tra SSL)
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  randomSeed(micros());
}

// ================= LOOP =================
void loop() {
  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  if (millis() - lastMsg > 5000) {
    lastMsg = millis();
    sendFakeData();
  }
}