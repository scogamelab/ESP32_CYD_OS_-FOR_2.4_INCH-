#pragma once
#include <Arduino.h>
#include <vector>

struct SysConfig {
    int cursorSize = 1;
    int cursorSpeed = 4;
    int uiTheme = 0;
    int iconSize = 1;
};

enum AppID {
    APP_DESKTOP = 0,
    APP_WEB,
    APP_GD,
    APP_TAPTAP,
    APP_CASIO,
    APP_SETTINGS
};

struct WebLink {
    String title;
    String url;
    int yPos;
};

struct PathNode {
    int x;
    int y;
    int dir;
};

struct AppIcon {
    const char* name;
    int x;
    int y;
    AppID id;
};
