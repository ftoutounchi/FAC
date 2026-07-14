#include "FAC_WebServer.h"

FAC_WebServer::FAC_WebServer(ConfigManager& config, FilamentManager& filament)
    : _server(80), _configMgr(config), _filamentMgr(filament) {}

void FAC_WebServer::begin() {
    registerEndpoints();
    _server.begin();
    Serial.println("[Web Server] Listening on port 80");
}

void FAC_WebServer::handle() {
    _server.handleClient();
}

void FAC_WebServer::registerEndpoints() {
    _server.on("/api/config", HTTP_GET, std::bind(&FAC_WebServer::handleGetConfig, this));
    _server.on("/api/config", HTTP_POST, std::bind(&FAC_WebServer::handlePostConfig, this));
    _server.on("/api/command", HTTP_POST, std::bind(&FAC_WebServer::handleCommand, this));
    _server.on("/api/status", HTTP_GET, std::bind(&FAC_WebServer::handleStatus, this));
}

void FAC_WebServer::handleGetConfig() {
    JsonDocument doc;
    SystemConfig& cfg = _configMgr.getConfig();
    doc["load_speed"] = cfg.load_speed;
    doc["unload_speed"] = cfg.unload_speed;
    doc["change_speed"] = cfg.change_speed;
    doc["distance_switcher_to_switch"] = cfg.distance_switcher_to_switch;
    doc["distance_switch_to_extruder"] = cfg.distance_switch_to_extruder;
    doc["stall_threshold"] = cfg.stall_threshold;
    doc["current_ma"] = cfg.current_ma;

    String res;
    serializeJson(doc, res);
    _server.send(200, "application/json", res);
}

void FAC_WebServer::handlePostConfig() {
    if (_server.hasArg("plain")) {
        JsonDocument doc;
        deserializeJson(doc, _server.arg("plain"));
        _configMgr.updateConfig(doc);
        _server.send(200, "application/json", "{\"status\":\"saved\"}");
    } else {
        _server.send(400, "application/json", "{\"status\":\"bad_request\"}");
    }
}

void FAC_WebServer::handleCommand() {
    if (_server.hasArg("plain")) {
        JsonDocument doc;
        deserializeJson(doc, _server.arg("plain"));
        String cmd = doc["action"] | "";

        bool accepted = false;
        if (cmd == "load") {
            accepted = _filamentMgr.startLoad();
        } else if (cmd == "unload") {
            accepted = _filamentMgr.startUnload();
        } else if (cmd == "select") {
            uint8_t channel = doc["channel"] | 1;
            accepted = _filamentMgr.selectChannel(channel);
        }

        if (accepted) {
            _server.send(200, "application/json", "{\"status\":\"accepted\"}");
        } else {
            _server.send(409, "application/json", "{\"status\":\"controller_busy\"}");
        }
    }
}

void FAC_WebServer::handleStatus() {
    JsonDocument doc;
    doc["state"] = static_cast<int>(_filamentMgr.getState());
    doc["active_channel"] = _filamentMgr.getChannel();

    String res;
    serializeJson(doc, res);
    _server.send(200, "application/json", res);
}