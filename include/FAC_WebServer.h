#pragma once
#include <WebServer.h>
#include "ConfigManager.h"
#include "FilamentManager.h"

class FAC_WebServer {
private:
    WebServer _server;
    ConfigManager& _configMgr;
    FilamentManager& _filamentMgr;

public:
    FAC_WebServer(ConfigManager& config, FilamentManager& filament);
    void begin();
    void handle();

private:
    void registerEndpoints();
    void handleGetConfig();
    void handlePostConfig();
    void handleCommand();
    void handleStatus();
};