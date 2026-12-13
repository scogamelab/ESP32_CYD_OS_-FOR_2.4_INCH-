#pragma once
#include "os_core.h"
// 1. DONG HO VN & QUOC TE + BAM GIO + DEN PIN
int clockTab = 0;
bool swRunning = false;
unsigned long swStartMs = 0, swElapsedMs = 0;
void runClockAndTorchApp() {
if (clockTab == 2) { analogWrite(TFT_BL_PIN, 255);
spr.fillSprite(TFT_WHITE);
spr.setTextColor(TFT_BLACK, TFT_WHITE);
spr.setTextDatum(MC_DATUM); spr.drawString("DEN PIN DANG BAT (BAM DE TAT)", 160, 120, 2); spr.setTextDatum(TL_DATUM);
drawCursor(); spr.pushSprite(0, 0);
if (leftClickEvent) { clockTab = 0; applyBrightness(); }
return;
}
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 8, 28, 96, 26)) clockTab = 0;
else if (inRect(mx, my, 112, 28, 96, 26)) clockTab = 1;
else if (inRect(mx, my, 216, 28, 96, 26)) { clockTab = 2; return; }
if (clockTab == 1) {
if (inRect(mx, my, 35, 165, 115, 38)) {
if (!swRunning) { swRunning = true; swStartMs = millis() - swElapsedMs; }
else { swRunning = false; swElapsedMs = millis() - swStartMs; }
} else if (inRect(mx, my, 170, 165, 115, 38)) { swRunning = false; swElapsedMs = 0; }
}
}
spr.fillSprite(0x0841);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("DONG HO & TIEN ICH", 10, 4, 2);
drawHomeButton();
auto drawTab = [&](int x, const char* txt, bool act) {
spr.fillRoundRect(x, 28, 96, 26, 4, act ? TFT_BLUE : 0x2945);
spr.setTextColor(TFT_WHITE, act ? TFT_BLUE : 0x2945);
spr.setTextDatum(MC_DATUM); spr.drawString(txt, x + 48, 41, 1); spr.setTextDatum(TL_DATUM);
};
drawTab(8, "VN & QUOC TE", clockTab == 0);
drawTab(112, "BAM GIO", clockTab == 1);
drawTab(216, "DEN PIN", false);
if (clockTab == 0) {
struct tm ti;
bool hasTime = getLocalTime(&ti, 10);
spr.fillRoundRect(14, 64, 292, 68, 6, 0x18E3);
spr.setTextColor(TFT_YELLOW, 0x18E3); spr.drawString("VIET NAM (UTC+7)", 24, 70, 1);
spr.setTextColor(TFT_WHITE, 0x18E3);
if (hasTime) {
char timeBuf[32], dateBuf[32], worldBuf[80];
strftime(timeBuf, sizeof(timeBuf), "%H:%M:%S", &ti);
strftime(dateBuf, sizeof(dateBuf), "%d/%m/%Y", &ti);
spr.drawString(timeBuf, 24, 86, 4);
spr.setTextColor(TFT_CYAN, 0x18E3); spr.drawString(dateBuf, 195, 96, 2);
int utcH = (ti.tm_hour - 7 + 24) % 24;
snprintf(worldBuf, sizeof(worldBuf), "Tokyo: %02d:%02d | London: %02d:%02d | NY: %02d:%02d",
(utcH + 9) % 24, ti.tm_min, utcH, ti.tm_min, (utcH - 5 + 24) % 24, ti.tm_min);
spr.fillRoundRect(14, 144, 292, 54, 6, 0x10A2);
spr.setTextColor(TFT_GREEN, 0x10A2); spr.drawString("GIO QUOC TE:", 24, 152, 1);
spr.setTextColor(TFT_WHITE, 0x10A2); spr.drawString(worldBuf, 24, 172, 1);
} else {
spr.drawString("Dang dong bo gio NTP...", 24, 92, 2);
}
} else {
unsigned long curMs = swRunning ? (millis() - swStartMs) : swElapsedMs;
char swBuf[32];
snprintf(swBuf, sizeof(swBuf), "%02lu:%02lu.%02lu", curMs / 60000, (curMs / 1000) % 60, (curMs / 10) % 100);
spr.setTextDatum(MC_DATUM); spr.setTextColor(TFT_CYAN, 0x0841); spr.drawString(swBuf, 160, 110, 4); spr.setTextDatum(TL_DATUM);
spr.fillRoundRect(35, 165, 115, 38, 5, swRunning ? TFT_MAROON : TFT_DARKGREEN);
spr.setTextColor(TFT_WHITE, swRunning ? TFT_MAROON : TFT_DARKGREEN); spr.drawString(swRunning ? "TAM DUNG" : "BAT DAU", 55, 176, 2);
spr.fillRoundRect(170, 165, 115, 38, 5, TFT_DARKGREY);
spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString("DAT LAI", 198, 176, 2);
}
drawCursor(); spr.pushSprite(0, 0);
}
// 2. PAINT MINI
TFT_eSprite canvasSpr = TFT_eSprite(&tft);
bool paintInitDone = false;
uint16_t paintCol = TFT_RED;
void runPaintApp() {
if (!paintInitDone) { canvasSpr.setColorDepth(8); canvasSpr.createSprite(320, 214); canvasSpr.fillSprite(TFT_WHITE); paintInitDone = true; }
const uint16_t pal[7] = {TFT_BLACK, TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_MAGENTA, TFT_CYAN};
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 224, 2, 48, 20)) { canvasSpr.fillSprite(TFT_WHITE); return; }
for (int i = 0; i < 7; i++) if (inRect(mx, my, 6 + i * 28, 2, 24, 20)) { paintCol = pal[i]; return; }
}
if (rawActionHeld && mouseY > 26) canvasSpr.fillCircle((int)mouseX, (int)mouseY - 26, 3, paintCol);
spr.fillSprite(0x18E3);
for (int i = 0; i < 7; i++) {
spr.fillRect(6 + i * 28, 2, 24, 20, pal[i]);
if (paintCol == pal[i]) spr.drawRect(5 + i * 28, 1, 26, 22, TFT_WHITE);
}
spr.fillRoundRect(224, 2, 48, 20, 3, TFT_DARKGREY); spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString("XOA", 236, 5, 1);
drawHomeButton();
canvasSpr.pushToSprite(&spr, 0, 26);
drawCursor(); spr.pushSprite(0, 0);
}
// 3. RICKROLL MEME
bool rickTriggered = false;
int rickFrame = 0;
void runRickrollApp() {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { rickTriggered = false; currentApp = APP_DESKTOP; return; }
if (!rickTriggered && inRect(mx, my, 60, 105, 200, 48)) rickTriggered = true;
}
if (!rickTriggered) {
spr.fillSprite(0x0841);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("QUA TANG BI MAT!", 10, 4, 2);
drawHomeButton();
spr.fillRoundRect(60, 105, 200, 48, 8, TFT_RED);
spr.setTextColor(TFT_WHITE, TFT_RED); spr.setTextDatum(MC_DATUM);
spr.drawString("NHAN 1000$ MIEN PHI", 160, 129, 2); spr.setTextDatum(TL_DATUM);
drawCursor(); spr.pushSprite(0, 0); return;
}
rickFrame++;
int sway = (int)(sin(rickFrame * 0.25f) * 14);
int armY = (int)(cos(rickFrame * 0.25f) * 12);
spr.fillSprite(0x2010);
spr.fillRect(0, 0, 320, 24, TFT_MAROON);
spr.setTextColor(TFT_YELLOW, TFT_MAROON); spr.drawString("YOU GOT RICKROLLED! XD", 10, 4, 2);
drawHomeButton();
int cx = 160 + sway;
spr.fillCircle(cx, 66, 16, 0xFDB2);
spr.fillRoundRect(cx - 16, 46, 32, 12, 4, 0x9980);
spr.fillRect(cx - 20, 84, 40, 56, TFT_BLACK);
spr.fillTriangle(cx - 6, 84, cx + 6, 84, cx, 110, TFT_WHITE);
spr.drawLine(cx - 20, 92, cx - 44, 80 + armY, TFT_BLACK);
spr.drawLine(cx + 20, 92, cx + 44, 80 - armY, TFT_BLACK);
spr.drawLine(cx - 10, 140, cx - 18 - sway / 2, 178, 0x2124);
spr.drawLine(cx + 10, 140, cx + 18 - sway / 2, 178, 0x2124);
spr.setTextDatum(MC_DATUM);
spr.setTextColor(TFT_CYAN, 0x2010); spr.drawString("Never gonna give you up,", 160, 196, 2);
spr.setTextColor(TFT_YELLOW, 0x2010); spr.drawString("Never gonna let you down!", 160, 216, 2);
spr.setTextDatum(TL_DATUM);
drawCursor(); spr.pushSprite(0, 0);
}

// ================= 4. THOI TIET THUC TE DA NANG (OPEN-METEO API) =================
#include <HTTPClient.h>

String wxTemp = "--.-";
String wxHum = "--";
String wxWind = "--";
String wxDesc = "Bam CAP NHAT de lay du lieu";
bool wxLoaded = false;

void fetchDaNangWeather() {
    if (WiFi.status() != WL_CONNECTED) {
        wxDesc = "Loi: Chua ket noi Wi-Fi!";
        return;
    }
    spr.fillSprite(0x0255);
    spr.setTextColor(TFT_YELLOW, 0x0255);
    spr.setTextDatum(MC_DATUM);
    spr.drawString("Dang tai thoi tiet Da Nang...", 160, 115, 2);
    spr.setTextDatum(TL_DATUM);
    spr.pushSprite(0, 0);

    HTTPClient http;
    // Toa do Da Nang, Viet Nam (16.0544, 108.2022)
    String url = "http://open-meteo.com";
    if (http.begin(url)) {
        http.setTimeout(8000);
        if (http.GET() == 200) {
            String payload = http.getString();
            int curIdx = payload.indexOf("\"current\":");
            if (curIdx != -1) {
                String sub = payload.substring(curIdx);
                auto extractVal = [&](const char* key) -> String {
                    int k = sub.indexOf(key);
                    if (k == -1) return "--";
                    int c = sub.indexOf(':', k);
                    int e1 = sub.indexOf(',', c);
                    int e2 = sub.indexOf('}', c);
                    int end = (e1 != -1 && (e2 == -1 || e1 < e2)) ? e1 : e2;
                    return sub.substring(c + 1, end);
                };
                wxTemp = extractVal("\"temperature_2m\"");
                wxHum = extractVal("\"relative_humidity_2m\"");
                wxWind = extractVal("\"wind_speed_10m\"");
                int wCode = extractVal("\"weather_code\"").toInt();

                if (wCode == 0) wxDesc = "Troi quang nang dep";
                else if (wCode <= 3) wxDesc = "Co may nhe, mat me";
                else if (wCode <= 48) wxDesc = "Co suong mu nhe";
                else if (wCode <= 67) wxDesc = "Co mua rao";
                else if (wCode <= 82) wxDesc = "Mua rao rai rac";
                else wxDesc = "Co dong / Mua lon";
                wxLoaded = true;
            }
        } else {
            wxDesc = "Khong ket noi duoc may chu!";
        }
        http.end();
    }
}

void runWeatherApp() {
    if (!wxLoaded && WiFi.status() == WL_CONNECTED) {
        fetchDaNangWeather();
    }
    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
        if (inRect(mx, my, 95, 188, 130, 34)) { fetchDaNangWeather(); return; }
    }

    spr.fillSprite(0x0255);
    spr.fillRect(0, 0, 320, 24, TFT_NAVY);
    spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("THOI TIET DA NANG (VN)", 10, 4, 2);
    drawHomeButton();

    spr.fillRoundRect(16, 34, 288, 142, 8, 0x118D);
    spr.drawRoundRect(16, 34, 288, 142, 8, TFT_CYAN);

    // Bieu tuong mat troi / may
    spr.fillCircle(64, 82, 18, TFT_YELLOW);
    spr.fillCircle(76, 92, 14, TFT_WHITE);
    spr.fillCircle(58, 94, 12, TFT_WHITE);

    spr.setTextColor(TFT_YELLOW, 0x118D);
    spr.drawString(wxTemp + " C", 115, 58, 4);

    spr.setTextColor(TFT_WHITE, 0x118D);
    spr.drawString(wxDesc, 30, 118, 2);

    spr.setTextColor(TFT_CYAN, 0x118D);
    spr.drawString("Do am: " + wxHum + "%  |  Gio: " + wxWind + " km/h", 30, 146, 2);

    bool hovRef = cursorVisible && inRect((int)mouseX, (int)mouseY, 95, 188, 130, 34);
    spr.fillRoundRect(95, 188, 130, 34, 5, hovRef ? TFT_BLUE : TFT_DARKGREEN);
    spr.setTextColor(TFT_WHITE, hovRef ? TFT_BLUE : TFT_DARKGREEN);
    spr.setTextDatum(MC_DATUM); spr.drawString("CAP NHAT", 160, 205, 2); spr.setTextDatum(TL_DATUM);

    drawCursor(); spr.pushSprite(0, 0);
}

// ================= 5. TASK MANAGER (GIAM SAT TAI NGUYEN HE THONG) =================
int ramHistory[50] = {0};
unsigned long lastTmSample = 0;

void runTaskManagerApp() {
    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
    }

    uint32_t freeHeapKB = ESP.getFreeHeap() / 1024;
    uint32_t totalHeapKB = ESP.getHeapSize() / 1024;
    int ramUsedPct = constrain(100 - (int)(freeHeapKB * 100 / max((uint32_t)1, totalHeapKB)), 5, 99);

    if (millis() - lastTmSample > 300) {
        lastTmSample = millis();
        for (int i = 0; i < 49; i++) ramHistory[i] = ramHistory[i + 1];
        ramHistory[49] = ramUsedPct;
    }

    spr.fillSprite(0x0841);
    spr.fillRect(0, 0, 320, 24, 0x2104);
    spr.setTextColor(TFT_GREEN, 0x2104); spr.drawString("TASK MANAGER - ESP32", 10, 4, 2);
    drawHomeButton();

    // Bieu do RAM theo thoi gian thuc
    spr.fillRect(14, 32, 292, 92, TFT_BLACK);
    spr.drawRect(14, 32, 292, 92, TFT_DARKGREEN);
    for (int i = 0; i < 49; i++) {
        int x1 = 16 + i * 5.8;
        int y1 = 122 - map(ramHistory[i], 0, 100, 2, 86);
        int x2 = 16 + (i + 1) * 5.8;
        int y2 = 122 - map(ramHistory[i + 1], 0, 100, 2, 86);
        spr.drawLine(x1, y1, x2, y2, TFT_GREEN);
    }

    float cpuTemp = temperatureRead();
    int rssi = (WiFi.status() == WL_CONNECTED) ? WiFi.RSSI() : 0;

    spr.setTextColor(TFT_CYAN, 0x0841);
    spr.drawString("RAM Su Dung: " + String(ramUsedPct) + "% (Con trong: " + String(freeHeapKB) + " KB)", 16, 134, 2);

    spr.setTextColor(TFT_YELLOW, 0x0841);
    spr.drawString("Nhiet do Chip: " + String(cpuTemp, 1) + " C  |  CPU: 240 MHz", 16, 160, 2);

    spr.setTextColor(TFT_WHITE, 0x0841);
    spr.drawString("Song Wi-Fi: " + (rssi != 0 ? (String(rssi) + " dBm") : "Ngat ket noi"), 16, 186, 2);

    spr.setTextColor(TFT_LIGHTGREY, 0x0841);
    spr.drawString("Flash: 4MB (Partition: Huge App 3MB)", 16, 212, 1);

    drawCursor(); spr.pushSprite(0, 0);
}
