#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "Config.h"

class NetworkManager {
public:
    NetworkManager(PubSubClient& client);
    void setup();
    void loop();
    void sendAuthRequest(String playerId, String taskType);
    void sendGameResult(String playerId, bool success, long duration);
    bool isConnected() { return _mqttClient.connected(); }

private:
    void reconnect();
    PubSubClient& _mqttClient;
};

#endif
