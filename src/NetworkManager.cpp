#include "NetworkManager.h"

NetworkManager::NetworkManager(PubSubClient& client) : _mqttClient(client) {}

void NetworkManager::setup() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected");
    Serial.println(WiFi.localIP());

    _mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
}

void NetworkManager::loop() {
    if (!_mqttClient.connected()) {
        reconnect();
    }
    _mqttClient.loop();
}

void NetworkManager::reconnect() {
    if (!_mqttClient.connected()) {
        Serial.print("Attempting MQTT connection...");
        if (_mqttClient.connect(DEVICE_ID, MQTT_USER, MQTT_PASS)) {
            Serial.println("connected");
            // Subscribe to our specific response topic
            String topic = String("amongus/device/") + DEVICE_ID + "/response";
            _mqttClient.subscribe(topic.c_str());
        } else {
            Serial.print("failed, rc=");
            Serial.print(_mqttClient.state());
            Serial.println(" try again in 5 seconds");
            // Non-blocking via main loop logic, but for simplicity here we assume connection is vital
            // In a real FSM, we should not block, but this is a helper. 
            // We'll let the main loop handle timing, just return here.
        }
    }
}

void NetworkManager::sendAuthRequest(String playerId, String taskType) {
    StaticJsonDocument<200> doc;
    doc["device_id"] = DEVICE_ID;
    doc["player_id"] = playerId;
    doc["task_type"] = taskType;

    char buffer[256];
    serializeJson(doc, buffer);
    
    String topic = String("amongus/device/") + DEVICE_ID + "/auth";
    _mqttClient.publish(topic.c_str(), buffer);
}

void NetworkManager::sendGameResult(String playerId, bool success, long duration) {
    StaticJsonDocument<200> doc;
    doc["device_id"] = DEVICE_ID;
    doc["player_id"] = playerId;
    doc["result"] = success ? "SUCCESS" : "FAIL";
    doc["duration"] = duration;

    char buffer[256];
    serializeJson(doc, buffer);

    String topic = String("amongus/device/") + DEVICE_ID + "/result";
    _mqttClient.publish(topic.c_str(), buffer);
}
