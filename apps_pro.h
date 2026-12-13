#pragma once
#include <HTTPClient.h>
#include "os_core.h"

// ================= 1. AI TRO LY AO (GEMINI MINI) =================
String aiPrompt = "";
String aiResponse = "Bam vao khung nhap ben duoi de hoi AI...";
bool aiKbOpen = false;
bool aiShift = false;

void sendAiPrompt(String q) {
    if (WiFi.status() != WL_CONNECTED) { aiResponse = "Loi: Chua ket noi Wi-Fi!"; return; }
    spr.fillSprite(0x0841);
    spr.setTextColor(TFT_CYAN, 0x0841);
    spr.setTextDatum(MC_DATUM); spr.drawString("AI dang suy nghi...", 160, 115, 2); spr.setTextDatum(TL_DATUM);
    spr.pushSprite(0, 0);

    String encoded = "";
    for (unsigned int i = 0; i < q.length(); i++) {
        char c = q[i];
        if (isalnum(c)) encoded += c;
        else if (c == ' ') encoded += '+';
        else { char b[5]; snprintf(b, sizeof(b), "%%%02X", (unsigned char)c); encoded += b; }
    }

    HTTPClient http;
    String url = "http://" + String(sysCfg.pcIp) + ":8080/ai?q=" + encoded;
    if (http.begin(url)) {
        http.setTimeout(12000);
        if (http.GET() == 200) aiResponse = http.getString();
        else aiResponse = "Loi: Hay chay python3 ~/cyd_hub.py tren Laptop (" + String(sysCfg.pcIp) + ")";
        http.end();
    }
}

void runAiApp() {
    if (aiKbOpen) {
        const char* rowsLow[4] = {"1234567890", "qwertyuiop", "asdfghjkl?", "zxcvbnm., "};
        const char* rowsUp[4]  = {"!@#$%^&*()", "QWERTYUIOP", "ASDFGHJKL+", "ZXCVBNM/- "};
        const char** rows = aiShift ? rowsUp : rowsLow;

        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 10; c++) {
                    if (inRect(mx, my, 10 + c * 30, 46 + r * 34, 28, 30)) { aiPrompt += rows[r][c]; return; }
                }
            }
            if (inRect(mx, my, 10, 188, 65, 36)) { aiShift = !aiShift; return; }
            if (inRect(mx, my, 80, 188, 65, 36) && aiPrompt.length() > 0) { aiPrompt.remove(aiPrompt.length() - 1); return; }
            if (inRect(mx, my, 150, 188, 95, 36)) { aiKbOpen = false; if (aiPrompt.length() > 0) sendAiPrompt(aiPrompt); return; }
            if (inRect(mx, my, 250, 188, 60, 36)) { aiKbOpen = false; return; }
        }

        spr.fillSprite(0x18E3);
        spr.fillRect(10, 8, 300, 30, TFT_BLACK); spr.drawRect(10, 8, 300, 30, TFT_CYAN);
        spr.setTextColor(TFT_CYAN, TFT_BLACK); spr.drawString(aiPrompt + "_", 14, 15, 2);

        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 10; c++) {
                int kx = 10 + c * 30, ky = 46 + r * 34;
                char ch[2] = {rows[r][c], '\0'};
                bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, kx, ky, 28, 30);
                spr.fillRoundRect(kx, ky, 28, 30, 3, hov ? TFT_BLUE : TFT_DARKGREY);
                spr.setTextColor(TFT_WHITE, hov ? TFT_BLUE : TFT_DARKGREY);
                spr.drawString(ch[0] == ' ' ? "SP" : ch, ch[0] == ' ' ? kx + 6 : kx + 10, ky + 7, 2);
            }
        }
        spr.fillRoundRect(10, 188, 65, 36, 4, aiShift ? TFT_ORANGE : TFT_DARKGREY); spr.setTextColor(TFT_WHITE, aiShift ? TFT_ORANGE : TFT_DARKGREY); spr.drawString("HOA/TH", 15, 200, 1);
        spr.fillRoundRect(80, 188, 65, 36, 4, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("XOA", 98, 198, 2);
        spr.fillRoundRect(150, 188, 95, 36, 4, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("GUI AI", 170, 198, 2);
        spr.fillRoundRect(250, 188, 60, 36, 4, TFT_NAVY); spr.setTextColor(TFT_WHITE, TFT_NAVY); spr.drawString("HUY", 266, 198, 2);
        drawCursor(); spr.pushSprite(0, 0); return;
    }

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
        if (inRect(mx, my, 12, 196, 296, 34)) { aiKbOpen = true; aiPrompt = ""; return; }
    }

    spr.fillSprite(0x0841);
    spr.fillRect(0, 0, 320, 24, 0x4010);
    spr.setTextColor(TFT_CYAN, 0x4010); spr.drawString("CYD AI ASSISTANT", 10, 4, 2);
    drawHomeButton();

    spr.fillRoundRect(12, 32, 296, 154, 6, 0x10A2);
    spr.drawRoundRect(12, 32, 296, 154, 6, TFT_MAGENTA);

    spr.setTextColor(TFT_WHITE, 0x10A2);
    int curY = 40, pos = 0;
    while (pos < (int)aiResponse.length() && curY < 170) {
        int len = min(44, (int)aiResponse.length() - pos);
        spr.drawString(aiResponse.substring(pos, pos + len), 18, curY, 1);
        curY += 14; pos += len;
    }

    bool hovAsk = cursorVisible && inRect((int)mouseX, (int)mouseY, 12, 196, 296, 34);
    spr.fillRoundRect(12, 196, 296, 34, 6, hovAsk ? TFT_BLUE : TFT_DARKGREEN);
    spr.setTextColor(TFT_WHITE, hovAsk ? TFT_BLUE : TFT_DARKGREEN);
    spr.setTextDatum(MC_DATUM); spr.drawString("BAM DE NHAP CAU HOI CHO AI...", 160, 213, 2); spr.setTextDatum(TL_DATUM);

    drawCursor(); spr.pushSprite(0, 0);
}

// ================= 2. DIEU KHIEN DA NANG: LAPTOP PC / TIVI / DIEN THOAI =================
int remoteTab = 0; // 0: Laptop PC, 1: Smart TV & Dien Thoai
int lastPadX = -1, lastPadY = -1;
unsigned long lastRemoteSend = 0;

void sendPcCmd(String endpoint) {
    if (WiFi.status() != WL_CONNECTED) return;
    HTTPClient http;
    if (http.begin("http://" + String(sysCfg.pcIp) + ":8080" + endpoint)) {
        http.setTimeout(350);
        http.GET();
        http.end();
    }
}

void runRemotePcApp() {
    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
        if (inRect(mx, my, 8, 26, 148, 22)) { remoteTab = 0; return; }
        if (inRect(mx, my, 164, 26, 148, 22)) { remoteTab = 1; return; }

        if (remoteTab == 0) {
            if (inRect(mx, my, 12, 168, 110, 32)) { sendPcCmd("/mouse?btn=left"); return; }
            if (inRect(mx, my, 130, 168, 110, 32)) { sendPcCmd("/mouse?btn=right"); return; }
            if (inRect(mx, my, 250, 54, 58, 30)) { sendPcCmd("/key?k=volup"); return; }
            if (inRect(mx, my, 250, 88, 58, 30)) { sendPcCmd("/key?k=voldown"); return; }
            if (inRect(mx, my, 250, 122, 58, 30)) { sendPcCmd("/key?k=play"); return; }
            if (inRect(mx, my, 250, 156, 58, 30)) { sendPcCmd("/key?k=next"); return; }
            if (inRect(mx, my, 250, 190, 58, 34)) { sendPcCmd("/key?k=enter"); return; }
        } else {
            if (inRect(mx, my, 72, 56, 54, 34)) { sendPcCmd("/tv?c=up"); return; }
            if (inRect(mx, my, 72, 132, 54, 34)) { sendPcCmd("/tv?c=down"); return; }
            if (inRect(mx, my, 14, 94, 54, 34)) { sendPcCmd("/tv?c=left"); return; }
            if (inRect(mx, my, 130, 94, 54, 34)) { sendPcCmd("/tv?c=right"); return; }
            if (inRect(mx, my, 72, 94, 54, 34)) { sendPcCmd("/tv?c=ok"); return; }

            if (inRect(mx, my, 14, 176, 52, 34)) { sendPcCmd("/tv?c=back"); return; }
            if (inRect(mx, my, 72, 176, 52, 34)) { sendPcCmd("/tv?c=home"); return; }
            if (inRect(mx, my, 130, 176, 54, 34)) { sendPcCmd("/tv?c=power"); return; }

            if (inRect(mx, my, 198, 56, 110, 34)) { sendPcCmd("/tv?c=volup"); return; }
            if (inRect(mx, my, 198, 96, 110, 34)) { sendPcCmd("/tv?c=voldown"); return; }
            if (inRect(mx, my, 198, 136, 110, 34)) { sendPcCmd("/tv?c=play"); return; }
            if (inRect(mx, my, 198, 176, 110, 34)) { sendPcCmd("/tv?c=next"); return; }
        }
    }

    if (remoteTab == 0 && touchWasDown && inRect((int)mouseX, (int)mouseY, 12, 54, 228, 108)) {
        if (lastPadX != -1 && (millis() - lastRemoteSend > 45)) {
            int dx = ((int)mouseX - lastPadX) * 3;
            int dy = ((int)mouseY - lastPadY) * 3;
            if (abs(dx) > 1 || abs(dy) > 1) {
                sendPcCmd("/mouse?dx=" + String(dx) + "&dy=" + String(dy));
                lastRemoteSend = millis();
            }
        }
        lastPadX = (int)mouseX; lastPadY = (int)mouseY;
    } else {
        lastPadX = -1;
    }

    spr.fillSprite(0x1082);
    spr.fillRect(0, 0, 320, 22, TFT_NAVY);
    spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("DIEU KHIEN DA NANG", 8, 4, 1);
    drawHomeButton();

    spr.fillRoundRect(8, 26, 148, 22, 4, remoteTab == 0 ? TFT_BLUE : 0x2945);
    spr.setTextColor(TFT_WHITE, remoteTab == 0 ? TFT_BLUE : 0x2945);
    spr.setTextDatum(MC_DATUM); spr.drawString("LAPTOP PC", 82, 37, 1);

    spr.fillRoundRect(164, 26, 148, 22, 4, remoteTab == 1 ? TFT_DARKGREEN : 0x2945);
    spr.setTextColor(TFT_WHITE, remoteTab == 1 ? TFT_DARKGREEN : 0x2945);
    spr.drawString("SMART TV & DIEN THOAI", 238, 37, 1);
    spr.setTextDatum(TL_DATUM);

    auto drawBtn = [&](int x, int y, int w, int h, const char* txt, uint16_t col) {
        spr.fillRoundRect(x, y, w, h, 4, col);
        spr.setTextColor(TFT_WHITE, col);
        spr.setTextDatum(MC_DATUM); spr.drawString(txt, x + w / 2, y + h / 2, 1); spr.setTextDatum(TL_DATUM);
    };

    if (remoteTab == 0) {
        spr.fillRoundRect(12, 54, 228, 108, 6, 0x2124);
        spr.drawRoundRect(12, 54, 228, 108, 6, TFT_CYAN);
        spr.setTextColor(TFT_LIGHTGREY, 0x2124);
        spr.setTextDatum(MC_DATUM); spr.drawString("VUOT DAY DE DI CHUOT PC", 126, 108, 1); spr.setTextDatum(TL_DATUM);

        drawBtn(12, 168, 110, 32, "CHUOT TRAI", 0x2945);
        drawBtn(130, 168, 110, 32, "CHUOT PHAI", 0x2945);

        drawBtn(250, 54, 58, 30, "VOL +", TFT_DARKGREEN);
        drawBtn(250, 88, 58, 30, "VOL -", TFT_DARKGREEN);
        drawBtn(250, 122, 58, 30, "PLAY", TFT_BLUE);
        drawBtn(250, 156, 58, 30, "NEXT", TFT_BLUE);
        drawBtn(250, 190, 58, 34, "ENTER", TFT_MAROON);

        spr.setTextColor(TFT_YELLOW, 0x1082);
        spr.drawString("IP Hub: " + String(sysCfg.pcIp), 14, 208, 1);
    } else {
        drawBtn(72, 56, 54, 34, "LEN", 0x2945);
        drawBtn(72, 132, 54, 34, "XUONG", 0x2945);
        drawBtn(14, 94, 54, 34, "TRAI", 0x2945);
drawBtn(130, 94, 54, 34, "PHAI", 0x2945);
drawBtn(72, 94, 54, 34, "OK", TFT_BLUE);
drawBtn(14, 176, 52, 34, "BACK", 0x39E7);
drawBtn(72, 176, 52, 34, "HOME", TFT_NAVY);
drawBtn(130, 176, 54, 34, "NGUON", TFT_MAROON);
drawBtn(198, 56, 110, 34, "AM LUONG +", TFT_DARKGREEN);
drawBtn(198, 96, 110, 34, "AM LUONG -", TFT_DARKGREEN);
drawBtn(198, 136, 110, 34, "PLAY / PAUSE", TFT_BLUE);
drawBtn(198, 176, 110, 34, "KENH / BAI >", 0x4010);
spr.setTextColor(TFT_CYAN, 0x1082);
spr.drawString("Ho tro Android TV & Dien thoai qua ADB Wi-Fi", 14, 218, 1);
}
drawCursor(); spr.pushSprite(0, 0);
}

// ================= 3. MAN HINH THU 2 (NON-BLOCKING TCP STREAM) =================
#include <TJpg_Decoder.h>

WiFiClient mon2Client;
uint8_t mon2Buf[10240]; // Vung nho tinh 10KB, khong bao gio phan manh Heap
int mon2Index = 1;
bool mon2SpritePaused = false;
unsigned long lastMonConnectTry = 0;

bool mon2JpgCallback(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t* bitmap) {
    if (y >= 240) return 0;
    tft.pushImage(x, y, w, h, bitmap);
    return 1;
}

void exitSecondMonitor() {
    mon2Client.stop();
    if (mon2SpritePaused) {
        spr.createSprite(320, 240);
        mon2SpritePaused = false;
    }
    currentApp = APP_DESKTOP;
}

void runSecondMonitorApp() {
    if (!mon2SpritePaused) {
        spr.deleteSprite();
        mon2SpritePaused = true;
        tft.fillScreen(TFT_BLACK);
        tft.setTextColor(TFT_YELLOW, TFT_BLACK);
        tft.drawString("Dang ket noi toi PC: " + String(sysCfg.pcIp), 40, 110, 2);
    }

    // Luon kiem tra nut HOME va cam ung ngay lap tuc (khong bi chan)
    static int lastMonDir = moveDir;
    if (moveDir != lastMonDir) {
        lastMonDir = moveDir;
        exitSecondMonitor();
        return;
    }

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 0, 44, 24)) { exitSecondMonitor(); return; }
        if (inRect(mx, my, 0, 0, 60, 24)) {
            mon2Index = (mon2Index == 1) ? 2 : 1;
            mon2Client.stop();
            return;
        }
        sendPcCmd("/tap?x=" + String(mx) + "&y=" + String(my) + "&m=" + String(mon2Index));
    }

    // Ket noi lai neu chua co luong stream (chi thu moi 2 giay, timeout 300ms)
    if (!mon2Client.connected()) {
        if (millis() - lastMonConnectTry > 2000) {
            lastMonConnectTry = millis();
            if (mon2Client.connect(sysCfg.pcIp, 8080, 300)) {
                mon2Client.print("GET /stream?m=" + String(mon2Index) + " HTTP/1.1\r\nHost: " + String(sysCfg.pcIp) + "\r\n\r\n");
            }
        }
    } else {
        // Tim header 'CYD!' khi co san du lieu trong bo dem mang
        while (mon2Client.available() >= 6) {
            if (mon2Client.read() == 'C' && mon2Client.peek() == 'Y') {
                mon2Client.read(); // 'Y'
                if (mon2Client.read() == 'D' && mon2Client.read() == '!') {
                    uint16_t len = mon2Client.read() | (mon2Client.read() << 8);
                    if (len > 100 && len < sizeof(mon2Buf)) {
                        size_t got = 0;
                        unsigned long t0 = millis();
                        while (got < len && (millis() - t0 < 250)) {
                            if (mon2Client.available()) {
                                got += mon2Client.readBytes(mon2Buf + got, len - got);
                            }
                            yield();
                        }
                        if (got == len) {
                            TJpgDec.setJpgScale(1);
                            TJpgDec.setCallback(mon2JpgCallback);
                            TJpgDec.drawJpg(0, 0, mon2Buf, got);
                        }
                    }
                    break;
                }
            }
        }
    }

    tft.fillRoundRect(2, 2, 54, 18, 3, TFT_BLUE);
    tft.setTextColor(TFT_WHITE, TFT_BLUE);
    tft.drawString(mon2Index == 1 ? "MAN 1" : "MAN 2", 8, 5, 1);

    tft.fillRoundRect(276, 2, 40, 18, 3, TFT_MAROON);
    tft.setTextColor(TFT_WHITE, TFT_MAROON);
    tft.drawString("HOME", 282, 5, 1);
}
