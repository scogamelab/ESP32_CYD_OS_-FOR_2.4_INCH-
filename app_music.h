#pragma once
#include "os_core.h"
#include "AudioFileSourceICYStream.h"
#include "AudioFileSourceBuffer.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSourceICYStream *fileStream = nullptr;
AudioFileSourceBuffer *buffStream = nullptr;
AudioOutputI2S *audioOut = nullptr;

struct RadioStation {
    const char* name;
    const char* genre;
    const char* url;
};

const RadioStation stations[4] = {
    {"Lofi Chill Beats", "Lofi / Study",  "http://zeno.fm"},
    {"Top Hits Pop",     "Pop / Dance",   "http://zeno.fm"},
    {"Piano & Relax",    "Instrumental",  "http://zeno.fm"},
    {"Synthwave 80s",    "Retro / Synth", "http://zeno.fm"}
};

int curStation = 0;
bool isPlayingMusic = false;
float musicVolume = 0.6f;
String musicStatus = "San sang phat nhac";

void stopMusicStream() {
    isPlayingMusic = false; globalMusicActive = false;
    if (mp3) { mp3->stop(); delete mp3; mp3 = nullptr; }
    if (buffStream) { delete buffStream; buffStream = nullptr; }
    if (fileStream) { delete fileStream; fileStream = nullptr; }
    musicStatus = "Da tam dung";
}

void startMusicStream(int idx) {
    stopMusicStream();
    if (WiFi.status() != WL_CONNECTED) {
        musicStatus = "Loi: Chua ket noi Wi-Fi!";
        return;
    }

    spr.fillSprite(0x1082);
    spr.setTextColor(TFT_CYAN, 0x1082);
    spr.setTextDatum(MC_DATUM);
    spr.drawString("Dang ket noi kenh nhac...", 160, 110, 2);
    spr.setTextDatum(TL_DATUM);
    spr.pushSprite(0, 0);

    if (!audioOut) {
        audioOut = new AudioOutputI2S(0, 1);
    }
    audioOut->SetGain(musicVolume);

    fileStream = new AudioFileSourceICYStream(stations[idx].url);
    buffStream = new AudioFileSourceBuffer(fileStream, 4096);
    mp3 = new AudioGeneratorMP3();

    if (mp3->begin(buffStream, audioOut)) {
        isPlayingMusic = true; globalMusicActive = true;
        musicStatus = "Dang phat truc tuyen...";
    } else {
        stopMusicStream();
        musicStatus = "Khong tai duoc luong nhac!";
    }
}

void tickMusicBackground() {
    if (isPlayingMusic && mp3 && mp3->isRunning()) {
        if (!mp3->loop()) stopMusicStream();
    }
}

void runMusicApp() {
    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
        if (inRect(mx, my, 25, 145, 65, 36)) {
            curStation = (curStation + 3) % 4;
            if (isPlayingMusic) startMusicStream(curStation);
        } else if (inRect(mx, my, 105, 145, 110, 36)) {
            if (isPlayingMusic) stopMusicStream();
            else startMusicStream(curStation);
        } else if (inRect(mx, my, 230, 145, 65, 36)) {
            curStation = (curStation + 1) % 4;
            if (isPlayingMusic) startMusicStream(curStation);
        } else if (inRect(mx, my, 45, 195, 55, 28)) {
            musicVolume = max(0.1f, musicVolume - 0.15f);
            if (audioOut) audioOut->SetGain(musicVolume);
        } else if (inRect(mx, my, 220, 195, 55, 28)) {
            musicVolume = min(1.5f, musicVolume + 0.15f);
            if (audioOut) audioOut->SetGain(musicVolume);
        }
    }

    spr.fillSprite(0x1082);
    spr.fillRect(0, 0, 320, 24, 0x4010);
    spr.setTextColor(TFT_CYAN, 0x4010);
    spr.drawString("CYD ONLINE MUSIC PLAYER", 8, 4, 2);
    drawHomeButton();

    spr.fillRoundRect(16, 32, 288, 66, 6, 0x2104);
    spr.drawRoundRect(16, 32, 288, 66, 6, TFT_MAGENTA);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TFT_YELLOW, 0x2104); spr.drawString(stations[curStation].name, 160, 50, 2);
    spr.setTextColor(TFT_LIGHTGREY, 0x2104); spr.drawString(stations[curStation].genre, 160, 70, 1);
    spr.setTextColor(isPlayingMusic ? TFT_GREEN : TFT_ORANGE, 0x2104); spr.drawString(musicStatus, 160, 86, 1);
    spr.setTextDatum(TL_DATUM);

    for (int i = 0; i < 16; i++) {
        int barH = isPlayingMusic ? random(4, 32) : 4;
        uint16_t barCol = (barH > 22) ? TFT_MAGENTA : ((barH > 12) ? TFT_CYAN : TFT_BLUE);
        spr.fillRect(28 + i * 17, 136 - barH, 12, barH, barCol);
    }

    auto drawBtn = [&](int x, int y, int w, int h, const char* txt, uint16_t col) {
        bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, x, y, w, h);
        spr.fillRoundRect(x, y, w, h, 5, hov ? TFT_BLUE : col);
        spr.drawRoundRect(x, y, w, h, 5, TFT_WHITE);
        spr.setTextColor(TFT_WHITE, hov ? TFT_BLUE : col);
        spr.setTextDatum(MC_DATUM); spr.drawString(txt, x + w / 2, y + h / 2, 2); spr.setTextDatum(TL_DATUM);
    };

    drawBtn(25, 145, 65, 36, "< KENH", TFT_DARKGREY);
    drawBtn(105, 145, 110, 36, isPlayingMusic ? "TAM DUNG" : "PHAT NHAC", isPlayingMusic ? TFT_MAROON : TFT_DARKGREEN);
    drawBtn(230, 145, 65, 36, "KENH >", TFT_DARKGREY);

    drawBtn(45, 195, 55, 28, "VOL -", 0x2945);
    spr.setTextDatum(MC_DATUM); spr.setTextColor(TFT_WHITE, 0x1082);
    spr.drawString("Am luong: " + String((int)(musicVolume * 100 / 1.5f)) + "%", 160, 209, 2);
    spr.setTextDatum(TL_DATUM);
    drawBtn(220, 195, 55, 28, "VOL +", 0x2945);

    drawCursor(); spr.pushSprite(0, 0);
}
