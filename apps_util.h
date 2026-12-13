#ifndef APPS_UTIL_H
#define APPS_UTIL_H

#include "config.h"
#include <math.h>

// ==========================================
// BAN PHIM AO DUNG CHUNG (CHO WEB & PIN)
// ==========================================
bool openVirtualKeyboard(char* buffer, int maxLen, const char* prompt) {
  setScreenOrientation(true);
  bool shift = false;
  const char* rows[3] = {
    "1234567890",
    "qwertyuiop",
    "asdfghjkl."
  };
  const char* row4 = "zxcvbnm/-:";

  while (true) {
    tft.fillScreen(0x18E3);
    tft.setTextColor(TFT_YELLOW, 0x18E3);
    tft.setTextSize(1);
    tft.setCursor(8, 6);
    tft.print(prompt);

    tft.fillRect(8, 20, 304, 26, TFT_WHITE);
    tft.setTextColor(TFT_BLACK, TFT_WHITE);
    tft.setTextSize(2);
    tft.setCursor(12, 25);
    tft.print(buffer);

    // Ve cac phim ky tu
    for (int r = 0; r < 3; r++) {
      for (int c = 0; c < 10; c++) {
        int bx = 6 + c * 31;
        int by = 54 + r * 34;
        tft.fillRoundRect(bx, by, 28, 30, 4, 0x39E7);
        tft.setTextColor(TFT_WHITE, 0x39E7);
        tft.setTextSize(2);
        tft.setCursor(bx + 8, by + 7);
        char ch = rows[r][c];
        if (shift && ch >= 'a' && ch <= 'z') ch -= 32;
        tft.print(ch);
      }
    }
    for (int c = 0; c < 10; c++) {
      int bx = 6 + c * 31;
      int by = 156;
      tft.fillRoundRect(bx, by, 28, 30, 4, 0x39E7);
      tft.setTextColor(TFT_WHITE, 0x39E7);
      tft.setTextSize(2);
      tft.setCursor(bx + 8, by + 7);
      char ch = row4[c];
      if (shift && ch >= 'a' && ch <= 'z') ch -= 32;
      tft.print(ch);
    }

    // Hang nut chuc nang: SHIFT, SPACE, DEL, OK, HUY
    tft.fillRoundRect(6, 194, 52, 36, 4, shift ? TFT_ORANGE : 0x528A);
    tft.setTextColor(TFT_WHITE); tft.setTextSize(1); tft.setCursor(14, 208); tft.print("SHIFT");

    tft.fillRoundRect(62, 194, 86, 36, 4, 0x528A);
    tft.setCursor(88, 208); tft.print("SPACE");

    tft.fillRoundRect(152, 194, 48, 36, 4, TFT_MAROON);
    tft.setCursor(166, 208); tft.print("DEL");

    tft.fillRoundRect(204, 194, 54, 36, 4, TFT_DARKGREEN);
    tft.setCursor(224, 208); tft.print("OK");

    tft.fillRoundRect(262, 194, 52, 36, 4, TFT_RED);
    tft.setCursor(276, 208); tft.print("HUY");

    // Vong lap cho nhap lieu
    while (true) {
      updateInput();
      if (inp.tapped) {
        int len = strlen(buffer);
        // Kiem tra 4 hang phim
        for (int r = 0; r < 4; r++) {
          int by = 54 + r * 34;
          if (inp.y >= by && inp.y <= by + 30) {
            int c = (inp.x - 6) / 31;
            if (c >= 0 && c < 10 && len < maxLen - 1) {
              char ch = (r < 3) ? rows[r][c] : row4[c];
              if (shift && ch >= 'a' && ch <= 'z') ch -= 32;
              buffer[len] = ch;
              buffer[len + 1] = '\0';
            }
          }
        }
        if (hitBox(6, 194, 52, 36)) shift = !shift;
        if (hitBox(62, 194, 86, 36) && len < maxLen - 1) {
          buffer[len] = ' '; buffer[len + 1] = '\0';
        }
        if (hitBox(152, 194, 48, 36) && len > 0) {
          buffer[len - 1] = '\0';
        }
        if (hitBox(204, 194, 54, 36)) return true;
        if (hitBox(262, 194, 52, 36)) return false;
        break; // Ve lai ban phim
      }
      if (cursorVisible) {
        // Ve lai nhanh neu chuot di chuyen
        static int lx = -1, ly = -1;
        if (lx != (int)curX || ly != (int)curY) {
          lx = (int)curX; ly = (int)curY;
          break;
        }
      }
      delay(15);
    }
  }
}

// ==========================================
// 1. WEB BROWSER (GOOGLE SEARCH + PROXY)
// ==========================================
String webHistory[8];
int webHistIdx = -1;
String webPageText = "";
int webScrollY = 0;
int webScrollX = 0;

String urlEncode(String str) {
  String encoded = "";
  for (unsigned int i = 0; i < str.length(); i++) {
    char c = str.charAt(i);
    if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
      encoded += c;
    } else if (c == ' ') {
      encoded += "%20";
    } else {
      char buf[5];
      sprintf(buf, "%%%02X", (uint8_t)c);
      encoded += buf;
    }
  }
  return encoded;
}

void fetchWebFromProxy(String queryOrUrl, bool pushHist = true) {
  String targetUrl = queryOrUrl;
  targetUrl.trim();
  // Tu dong phan biet link web va tu khoa Google
  if (targetUrl.indexOf('.') == -1 || targetUrl.indexOf(' ') != -1) {
    targetUrl = "https://www.google.com/search?q=" + urlEncode(targetUrl);
  } else if (!targetUrl.startsWith("http://") && !targetUrl.startsWith("https://")) {
    targetUrl = "http://" + targetUrl;
  }

  if (pushHist && webHistIdx < 7) {
    webHistory[++webHistIdx] = targetUrl;
  }
  webScrollY = 0;
  webScrollX = 0;

  int w = isLandscape ? 320 : 240;
  int h = isLandscape ? 240 : 320;
  tft.fillRect(0, 52, w, h - 52, TFT_WHITE);
  tft.setTextColor(TFT_BLUE, TFT_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 70);
  tft.print("Dang tai qua Proxy Ubuntu...");

  if (WiFi.status() != WL_CONNECTED) {
    webPageText = "[LOI MANG] Chua ket noi Wi-Fi FPT DUC.\nHay kiem tra lai mang!";
    return;
  }

  HTTPClient http;
  String api = String("http://") + PROXY_HOST + ":" + String(PROXY_PORT) + "/fetch?url=" + urlEncode(targetUrl);
  http.begin(api);
  http.setTimeout(6000);
  int code = http.GET();
  if (code == 200) {
    webPageText = http.getString();
    if (webPageText.length() == 0) webPageText = "(Trang trong)";
  } else {
    webPageText = "[LOI PROXY] Ma HTTP: " + String(code) + "\nKiem tra ~/cyd_proxy.py tren Ubuntu (Cong 8080).";
  }
  http.end();
}

void runWebBrowser() {
  if (!sysCfg.forceLandscape) setScreenOrientation(false); // Tu dong xoay doc
  webHistIdx = -1;
  webPageText = "=== GOOGLE SEARCH ===\nCham vao thanh dia chi phia tren de nhap tu khoa tim kiem hoac URL trang web.\n\nMeo: Di chuot cham 4 mep man hinh de cuon trang!";
  webScrollY = 0;
  webScrollX = 0;

  bool redraw = true;
  while (currentApp == 1) {
    int w = isLandscape ? 320 : 240;
    int h = isLandscape ? 240 : 320;

    if (redraw) {
      tft.fillScreen(TFT_WHITE);
      drawTopBar("Web Browser", true);

      // Thanh cong cu: Nut BACK + Thanh dia chi Google
      tft.fillRect(0, 25, w, 26, 0xE71C);
      tft.fillRoundRect(4, 28, 38, 20, 3, webHistIdx > 0 ? TFT_BLUE : TFT_DARKGREY);
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(11, 34); tft.print("BACK");

      tft.fillRoundRect(46, 28, w - 50, 20, 4, TFT_WHITE);
      tft.drawRoundRect(46, 28, w - 50, 20, 4, TFT_DARKGREY);
      tft.setTextColor(TFT_BLACK, TFT_WHITE);
      tft.setCursor(52, 34);
      if (webHistIdx >= 0) {
        String shortUrl = webHistory[webHistIdx];
        if (shortUrl.length() > (w - 60) / 6) shortUrl = shortUrl.substring(0, (w - 60) / 6) + "..";
        tft.print(shortUrl);
      } else {
        tft.setTextColor(TFT_DARKGREY, TFT_WHITE);
        tft.print("Tim kiem Google / URL...");
      }

      // Hien thi noi dung trang web
      tft.setTextColor(TFT_BLACK, TFT_WHITE);
      tft.setTextSize(1);
      int lineY = 56 - webScrollY;
      int lineStart = 0;
      for (unsigned int i = 0; i <= webPageText.length(); i++) {
        if (i == webPageText.length() || webPageText.charAt(i) == '\n') {
          String line = webPageText.substring(lineStart, i);
          if (lineY >= 52 && lineY < h - 8) {
            tft.setCursor(6 - webScrollX, lineY);
            tft.print(line);
          }
          lineY += 12;
          lineStart = i + 1;
        }
      }
      drawVirtualCursor();
      redraw = false;
    }

    updateInput();
    if (checkHomeButton()) return;

    // Bam nut BACK
    if (hitBox(4, 28, 38, 20) && webHistIdx > 0) {
      webHistIdx--;
      fetchWebFromProxy(webHistory[webHistIdx], false);
      redraw = true;
    }

    // Cham thanh dia chi de nhap Google Search / URL
    if (hitBox(46, 28, w - 50, 20)) {
      char inputBuf[128] = "";
      bool prevLand = isLandscape;
      if (openVirtualKeyboard(inputBuf, 128, "Nhap tu khoa Google hoac URL:")) {
        if (!sysCfg.forceLandscape) setScreenOrientation(false);
        else setScreenOrientation(prevLand);
        if (strlen(inputBuf) > 0) {
          fetchWebFromProxy(String(inputBuf), true);
        }
      } else {
        if (!sysCfg.forceLandscape) setScreenOrientation(false);
        else setScreenOrientation(prevLand);
      }
      redraw = true;
    }

    // Cuon mo rong 4 canh khi chuot cham mep hoac cham mep
    int px = cursorVisible ? (int)curX : (inp.touching ? inp.x : -1);
    int py = cursorVisible ? (int)curY : (inp.touching ? inp.y : -1);
    if (px >= 0 && py > 52) {
      if (py > h - 14) { webScrollY += 12; redraw = true; }
      else if (py < 64 && webScrollY > 0) { webScrollY = max(0, webScrollY - 12); redraw = true; }
      if (px > w - 14) { webScrollX += 12; redraw = true; }
      else if (px < 14 && webScrollX > 0) { webScrollX = max(0, webScrollX - 12); redraw = true; }
    }

    if (cursorVisible && inp.bootHolding) redraw = true;
    delay(20);
  }
}

// ==========================================
// 2. CASIO CALCULATOR (30 PHIM COMP MODE)
// ==========================================
double calcAns = 0.0;

// Bo phan tich bieu thuc toan hoc ho tro ngoac, ham khoa hoc, uu tien phep tinh
double parseExpr(const char* &s);
double parseFactor(const char* &s) {
  while (*s == ' ') s++;
  if (*s == '+') { s++; return parseFactor(s); }
  if (*s == '-') { s++; return -parseFactor(s); }
  if (*s == '(') {
    s++;
    double val = parseExpr(s);
    if (*s == ')') s++;
    return val;
  }
  if (strncmp(s, "sin(", 4) == 0) { s += 4; double v = parseExpr(s); if (*s == ')') s++; return sin(v * PI / 180.0); }
  if (strncmp(s, "cos(", 4) == 0) { s += 4; double v = parseExpr(s); if (*s == ')') s++; return cos(v * PI / 180.0); }
  if (strncmp(s, "tan(", 4) == 0) { s += 4; double v = parseExpr(s); if (*s == ')') s++; return tan(v * PI / 180.0); }
  if (strncmp(s, "sqrt(", 5) == 0) { s += 5; double v = parseExpr(s); if (*s == ')') s++; return v >= 0 ? sqrt(v) : NAN; }
  if (strncmp(s, "log(", 4) == 0) { s += 4; double v = parseExpr(s); if (*s == ')') s++; return v > 0 ? log10(v) : NAN; }
  if (strncmp(s, "ln(", 3) == 0) { s += 3; double v = parseExpr(s); if (*s == ')') s++; return v > 0 ? log(v) : NAN; }
  if (strncmp(s, "pi", 2) == 0) { s += 2; return PI; }
  if (strncmp(s, "Ans", 3) == 0) { s += 3; return calcAns; }

  char* endPtr;
  double num = strtod(s, &endPtr);
  if (endPtr != s) {
    s = endPtr;
    return num;
  }
  return 0;
}

double parsePower(const char* &s) {
  double base = parseFactor(s);
  while (*s == ' ') s++;
  if (*s == '^') {
    s++;
    double expVal = parseFactor(s);
    base = pow(base, expVal);
  }
  return base;
}

double parseTerm(const char* &s) {
  double val = parsePower(s);
  while (true) {
    while (*s == ' ') s++;
    if (*s == '*') { s++; val *= parsePower(s); }
    else if (*s == '/') {
      s++;
      double d = parsePower(s);
      val = (d == 0) ? NAN : (val / d);
    } else break;
  }
  return val;
}

double parseExpr(const char* &s) {
  double val = parseTerm(s);
  while (true) {
    while (*s == ' ') s++;
    if (*s == '+') { s++; val += parseTerm(s); }
    else if (*s == '-') { s++; val -= parseTerm(s); }
    else break;
  }
  return val;
}

void runCasioCalc() {
  setScreenOrientation(true);
  String expr = "";
  String resultStr = "0";

  // 5 hang x 6 cot = 30 phim khoa hoc & so
  const char* keys[5][6] = {
    {"sin", "cos", "tan", "(", ")", "DEL"},
    {"sqrt", "log", "ln", "^", "pi", "AC"},
    {"7", "8", "9", "/", "*", "Ans"},
    {"4", "5", "6", "-", "+", "="},
    {"1", "2", "3", "0", ".", "00"}
  };

  bool redraw = true;
  while (currentApp == 2) {
    if (redraw) {
      tft.fillScreen(0x2124);
      drawTopBar("Casio fx-580VN [COMP]", true);

      // Man hinh LCD xanh dac trung cua Casio
      tft.fillRoundRect(8, 28, 304, 48, 4, 0x9E75);
      tft.drawRoundRect(8, 28, 304, 48, 4, TFT_BLACK);
      tft.setTextColor(TFT_BLACK, 0x9E75);
      tft.setTextSize(1);
      tft.setCursor(14, 33);
      tft.print(expr.length() > 46 ? expr.substring(expr.length() - 46) : expr);

      tft.setTextSize(2);
      int resW = resultStr.length() * 12;
      tft.setCursor(max(14, 304 - resW), 54);
      tft.print(resultStr);

      // Ve 30 phim bam
      for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 6; c++) {
          int bx = 6 + c * 52;
          int by = 82 + r * 31;
          uint16_t btnCol = 0x4A69;
          if (strcmp(keys[r][c], "DEL") == 0 || strcmp(keys[r][c], "AC") == 0) btnCol = TFT_ORANGE;
          else if (strcmp(keys[r][c], "=") == 0) btnCol = TFT_DARKGREEN;
          else if (r >= 2 && c <= 2 || (r == 4 && c >= 3)) btnCol = 0x7BEF;

          tft.fillRoundRect(bx, by, 48, 27, 4, btnCol);
          tft.setTextColor(btnCol == 0x7BEF ? TFT_BLACK : TFT_WHITE, btnCol);
          tft.setTextSize(1);
          int tw = strlen(keys[r][c]) * 6;
          tft.setCursor(bx + (48 - tw) / 2, by + 10);
          tft.print(keys[r][c]);
        }
      }
      drawVirtualCursor();
      redraw = false;
    }

    updateInput();
    if (checkHomeButton()) return;

    if (inp.tapped) {
      for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 6; c++) {
          int bx = 6 + c * 52;
          int by = 82 + r * 31;
          if (hitBox(bx, by, 48, 27)) {
            const char* k = keys[r][c];
            if (strcmp(k, "AC") == 0) {
              expr = ""; resultStr = "0";
            } else if (strcmp(k, "DEL") == 0) {
              if (expr.length() > 0) expr.remove(expr.length() - 1);
            } else if (strcmp(k, "=") == 0) {
              if (expr.length() > 0) {
                const char* p = expr.c_str();
                double val = parseExpr(p);
                if (isnan(val) || isinf(val)) resultStr = "Math ERROR";
                else {
                  calcAns = val;
                  char buf[32];
                  dtostrf(val, 1, 6, buf);
                  resultStr = String(buf);
                  // Xoa so 0 thua sau dau phay
                  while (resultStr.indexOf('.') != -1 && (resultStr.endsWith("0") || resultStr.endsWith("."))) {
                    resultStr.remove(resultStr.length() - 1);
                  }
                }
              }
            } else if (strcmp(k, "sin") == 0 || strcmp(k, "cos") == 0 || strcmp(k, "tan") == 0 ||
                       strcmp(k, "sqrt") == 0 || strcmp(k, "log") == 0 || strcmp(k, "ln") == 0) {
              expr += String(k) + "(";
            } else {
              expr += String(k);
            }
            redraw = true;
          }
        }
      }
    }
    if (cursorVisible && inp.bootHolding) redraw = true;
    delay(20);
  }
}

// ==========================================
// 3. FILE MANAGER & TRINH THONG DICH C++
// ==========================================
void initSampleCppFiles() {
  if (!LittleFS.begin(true)) return;
  if (!LittleFS.exists("/hello.cpp")) {
    File f = LittleFS.open("/hello.cpp", "w");
    if (f) {
      f.println("#include <iostream>");
      f.println("using namespace std;");
      f.println("int main() {");
      f.println("  cout << \"=== CYD OS C++ TERMINAL ===\" << endl;");
      f.println("  for (int i = 1; i <= 5; i++) {");
      f.println("    cout << \"Dong thu: \" << i << endl;");
      f.println("  }");
      f.println("  return 0;");
      f.println("}");
      f.close();
    }
  }
  if (!LittleFS.exists("/ncurses_demo.cpp")) {
    File f = LittleFS.open("/ncurses_demo.cpp", "w");
    if (f) {
      f.println("#include <ncurses.h>");
      f.println("int main() {");
      f.println("  initscr();");
      f.println("  clear();");
      f.println("  mvprintw(2, 4, \"[NCURSES TREN ESP32]\");");
      f.println("  mvprintw(4, 4, \"Toa do Y=4, X=4 hoat dong!\");");
      f.println("  for (int i = 0; i < 6; i++) {");
      f.println("    mvprintw(6 + i, 6, \"# Block loop\");");
      f.println("  }");
      f.println("  return 0;");
      f.println("}");
      f.close();
    }
  }
}

// Trinh thong dich C++ & ncurses mini chay truc tiep tren Terminal den chu xanh la
void executeCppTerminal(fs::FS &fsObj, const char* path) {
  tft.fillScreen(TFT_BLACK);
  tft.drawRect(0, 0, 320, 240, TFT_GREEN);
  tft.setTextColor(TFT_BLACK, TFT_GREEN);
  tft.setTextSize(1);
  tft.fillRect(0, 0, 320, 16, TFT_GREEN);
  tft.setCursor(4, 4);
  tft.print("TERMINAL C++: "); tft.print(path);
  tft.setCursor(240, 4); tft.print("[CHAM DE THOAT]");

  File f = fsObj.open(path, "r");
  if (!f) {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.setCursor(10, 30);
    tft.print("Khong mo duoc file!");
    delay(1500);
    return;
  }

  // Doc toan bo cac dong code vao bo nho tinh
  String lines[60];
  int lineCount = 0;
  while (f.available() && lineCount < 60) {
    String l = f.readStringUntil('\n');
    l.trim();
    if (l.length() > 0) lines[lineCount++] = l;
  }
  f.close();

  // Bien cuc bo cho trinh thong dich
  String varNames[16];
  int varVals[16];
  int varCount = 0;

  auto getVar = [&](String name) -> int {
    name.trim();
    for (int i = 0; i < varCount; i++) if (varNames[i] == name) return varVals[i];
    return name.toInt();
  };
  auto setVar = [&](String name, int val) {
    name.trim();
    for (int i = 0; i < varCount; i++) {
      if (varNames[i] == name) { varVals[i] = val; return; }
    }
    if (varCount < 16) { varNames[varCount] = name; varVals[varCount] = val; varCount++; }
  };

  int curOutX = 6, curOutY = 22;
  tft.setTextColor(TFT_GREEN, TFT_BLACK);

  auto runLine = [&](String stmt) {
    stmt.trim();
    if (stmt.endsWith(";")) stmt.remove(stmt.length() - 1);

    // Khai bao bien int x = ...;
    if (stmt.startsWith("int ") && stmt.indexOf('(') == -1) {
      String decl = stmt.substring(4);
      int eq = decl.indexOf('=');
      if (eq != -1) setVar(decl.substring(0, eq), getVar(decl.substring(eq + 1)));
      else setVar(decl, 0);
    }
    // ncurses: initscr() / clear()
    else if (stmt.startsWith("initscr") || stmt.startsWith("clear")) {
      tft.fillRect(2, 18, 316, 220, TFT_BLACK);
      curOutX = 6; curOutY = 22;
    }
    // ncurses: mvprintw(y, x, "text")
    else if (stmt.startsWith("mvprintw(")) {
      int p1 = stmt.indexOf(',');
      int p2 = stmt.indexOf(',', p1 + 1);
      if (p1 != -1 && p2 != -1) {
        String yExpr = stmt.substring(9, p1);
        int row = 0;
        int plusIdx = yExpr.indexOf('+');
        if (plusIdx != -1) row = getVar(yExpr.substring(0, plusIdx)) + getVar(yExpr.substring(plusIdx + 1));
        else row = getVar(yExpr);

        int col = getVar(stmt.substring(p1 + 1, p2));
        int q1 = stmt.indexOf('\"', p2);
        int q2 = stmt.lastIndexOf('\"');
        if (q1 != -1 && q2 > q1) {
          tft.setCursor(4 + col * 6, 20 + row * 10);
          tft.print(stmt.substring(q1 + 1, q2));
        }
      }
    }
    // ncurses: printw("text")
    else if (stmt.startsWith("printw(")) {
      int q1 = stmt.indexOf('\"');
      int q2 = stmt.lastIndexOf('\"');
      if (q1 != -1 && q2 > q1) {
        tft.setCursor(curOutX, curOutY);
        tft.print(stmt.substring(q1 + 1, q2));
        curOutY += 12;
      }
    }
    // iostream: cout << ... << endl
    else if (stmt.startsWith("cout")) {
      int pos = 4;
      tft.setCursor(curOutX, curOutY);
      while (pos < (int)stmt.length()) {
        int nextShift = stmt.indexOf("<<", pos);
        if (nextShift == -1) break;
        int endToken = stmt.indexOf("<<", nextShift + 2);
        String tok = (endToken == -1) ? stmt.substring(nextShift + 2) : stmt.substring(nextShift + 2, endToken);
        tok.trim();
        if (tok == "endl") {
          curOutX = 6;
          curOutY += 12;
          tft.setCursor(curOutX, curOutY);
        } else if (tok.startsWith("\"") && tok.endsWith("\"")) {
          String txt = tok.substring(1, tok.length() - 1);
          tft.print(txt);
          curOutX += txt.length() * 6;
        } else {
          int v = getVar(tok);
          tft.print(v);
          curOutX += String(v).length() * 6;
        }
        pos = (endToken == -1) ? stmt.length() : endToken;
      }
    }
  };

  // Thuc thi tuan tu ho tro vong lap for (int i = a; i <= b; i++)
  for (int i = 0; i < lineCount; i++) {
    String l = lines[i];
    if (l.startsWith("#") || l.startsWith("using ") || l.startsWith("int main") || l == "{" || l == "}" || l.startsWith("return")) continue;

    if (l.startsWith("for")) {
      int p1 = l.indexOf('(');
      int p2 = l.lastIndexOf(')');
      if (p1 != -1 && p2 > p1) {
        String header = l.substring(p1 + 1, p2);
        int s1 = header.indexOf(';');
        int s2 = header.indexOf(';', s1 + 1);
        String initPart = header.substring(0, s1);
        String condPart = header.substring(s1 + 1, s2);
        initPart.trim(); condPart.trim();
        if (initPart.startsWith("int ")) initPart = initPart.substring(4);
        int eq = initPart.indexOf('=');
        String loopVar = initPart.substring(0, eq);
        loopVar.trim();
        int startVal = getVar(initPart.substring(eq + 1));

        bool isLE = (condPart.indexOf("<=") != -1);
        int opPos = isLE ? condPart.indexOf("<=") : condPart.indexOf('<');
        int endVal = getVar(condPart.substring(opPos + (isLE ? 2 : 1)));

        // Tim pham vi khoi lenh ben trong vong for
        int bodyStart = i + 1;
        int bodyEnd = bodyStart;
        while (bodyEnd < lineCount && lines[bodyEnd] != "}") bodyEnd++;

        for (int val = startVal; isLE ? (val <= endVal) : (val < endVal); val++) {
          setVar(loopVar, val);
          for (int b = bodyStart; b < bodyEnd; b++) {
            runLine(lines[b]);
          }
        }
        i = bodyEnd;
      }
    } else {
      runLine(l);
    }
  }

  // Cho nguoi dung xem ket qua va cham de thoat
  delay(300);
  while (true) {
    updateInput();
    if (inp.tapped || inp.bootClick1) break;
    delay(20);
  }
}

void runFileManager() {
  setScreenOrientation(true);
  initSampleCppFiles();
  bool useSD = false;
  bool sdReady = SD.begin(SD_CS);

  String fileList[16];
  int fileCount = 0;

  auto scanFiles = [&]() {
    fileCount = 0;
    File root = useSD ? SD.open("/") : LittleFS.open("/");
    if (!root) return;
    File file = root.openNextFile();
    while (file && fileCount < 16) {
      if (!file.isDirectory()) {
        String fn = String(file.name());
        if (!fn.startsWith("/")) fn = "/" + fn;
        fileList[fileCount++] = fn;
      }
      file = root.openNextFile();
    }
  };

  scanFiles();
  bool redraw = true;

  while (currentApp == 3) {
    if (redraw) {
      tft.fillScreen(0x10A2);
      drawTopBar("Quan Ly File & C++ Runner", true);

      // Tab chuyen LittleFS / MicroSD
      tft.fillRoundRect(8, 28, 148, 24, 4, !useSD ? TFT_BLUE : 0x4208);
      tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
      tft.setCursor(38, 36); tft.print("LittleFS (Flash)");

      tft.fillRoundRect(164, 28, 148, 24, 4, useSD ? TFT_BLUE : 0x4208);
      tft.setCursor(192, 36); tft.print(sdReady ? "The MicroSD" : "SD (Chua cam)");

      if (fileCount == 0) {
        tft.setTextColor(TFT_LIGHTGREY);
        tft.setCursor(20, 80);
        tft.print("Thu muc trong!");
      } else {
        for (int i = 0; i < min(fileCount, 6); i++) {
          int fy = 58 + i * 29;
          tft.fillRoundRect(8, fy, 304, 25, 4, 0x2965);
          tft.setTextColor(TFT_CYAN);
          tft.setCursor(16, fy + 8);
          tft.print(fileList[i]);

          if (fileList[i].endsWith(".cpp")) {
            tft.fillRoundRect(248, fy + 3, 58, 19, 3, TFT_DARKGREEN);
            tft.setTextColor(TFT_WHITE);
            tft.setCursor(256, fy + 8);
            tft.print("RUN C++");
          }
        }
      }
      drawVirtualCursor();
      redraw = false;
    }

    updateInput();
    if (checkHomeButton()) return;

    if (hitBox(8, 28, 148, 24) && useSD) {
      useSD = false; scanFiles(); redraw = true;
    }
    if (hitBox(164, 28, 148, 24) && sdReady && !useSD) {
      useSD = true; scanFiles(); redraw = true;
    }

    for (int i = 0; i < min(fileCount, 6); i++) {
      int fy = 58 + i * 29;
      if (hitBox(8, fy, 304, 25)) {
        if (fileList[i].endsWith(".cpp")) {
          executeCppTerminal(useSD ? (fs::FS&)SD : (fs::FS&)LittleFS, fileList[i].c_str());
          redraw = true;
        }
      }
    }
    if (cursorVisible && inp.bootHolding) redraw = true;
    delay(20);
  }
}

// ==========================================
// 4. DONG HO NTP VN/QUOC TE + BAM GIO + DEN PIN
// ==========================================
void runClockAndTools() {
  setScreenOrientation(true);
  int tab = 0; // 0: Dong ho the gioi, 1: Bam gio, 2: Den pin
  bool swRunning = false;
  unsigned long swStart = 0;
  unsigned long swElapsed = 0;
  bool ntpSynced = false;

  if (WiFi.status() == WL_CONNECTED) {
    configTime(7 * 3600, 0, "pool.ntp.org", "time.nist.gov");
    ntpSynced = true;
  }

  unsigned long lastDraw = 0;
  while (currentApp == 4) {
    unsigned long now = millis();
    if (now - lastDraw > 120 || inp.tapped) {
      lastDraw = now;
      if (tab == 2) {
        // DEN PIN: Man hinh trang sang toi da
        tft.fillScreen(TFT_WHITE);
        tft.setTextColor(TFT_BLACK, TFT_WHITE);
        tft.setTextSize(2);
        tft.setCursor(70, 100);
        tft.print("DEN PIN MAX SANG");
        tft.setTextSize(1);
        tft.setCursor(75, 130);
        tft.print("Cham man hinh de quay lai");
        drawVirtualCursor();
      } else {
        tft.fillScreen(0x0841);
        drawTopBar("Dong Ho & Tien Ich", true);

        // 3 Tab chuc nang
        tft.fillRoundRect(6, 28, 98, 24, 4, tab == 0 ? TFT_BLUE : 0x3186);
        tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
        tft.setCursor(22, 36); tft.print("Gio Quoc Te");

        tft.fillRoundRect(110, 28, 98, 24, 4, tab == 1 ? TFT_BLUE : 0x3186);
        tft.setCursor(136, 36); tft.print("Bam Gio");

        tft.fillRoundRect(214, 28, 98, 24, 4, TFT_ORANGE);
        tft.setTextColor(TFT_BLACK);
        tft.setCursor(242, 36); tft.print("DEN PIN");

        if (tab == 0) {
          struct tm timeinfo;
          if (ntpSynced && getLocalTime(&timeinfo, 10)) {
            char buf[32];
            strftime(buf, sizeof(buf), "%H:%M:%S", &timeinfo);
            tft.setTextColor(TFT_YELLOW, 0x0841);
            tft.setTextSize(3);
            tft.setCursor(86, 66);
            tft.print(buf);

            strftime(buf, sizeof(buf), "Viet Nam (UTC+7): %d/%m/%Y", &timeinfo);
            tft.setTextColor(TFT_CYAN, 0x0841);
            tft.setTextSize(1);
            tft.setCursor(66, 98);
            tft.print(buf);

            // Tinh gio Quoc Te tu UTC
            time_t rawNow;
            time(&rawNow);
            time_t utcNow = rawNow - 7 * 3600;

            auto printZone = [&](const char* city, int offsetH, int yPos) {
              time_t zt = utcNow + offsetH * 3600;
              struct tm *ztm = gmtime(&zt);
              char zbuf[40];
              sprintf(zbuf, "%-16s %02d:%02d (%02d/%02d)", city, ztm->tm_hour, ztm->tm_min, ztm->tm_mday, ztm->tm_mon + 1);
              tft.setTextColor(TFT_WHITE, 0x0841);
              tft.setCursor(36, yPos);
              tft.print(zbuf);
            };
            tft.drawFastHLine(20, 116, 280, TFT_DARKGREY);
            printZone("Tokyo (UTC+9):", 9, 128);
            printZone("London (UTC+0):", 0, 150);
            printZone("New York (UTC-5):", -5, 172);
          } else {
            tft.setTextColor(TFT_ORANGE);
            tft.setCursor(40, 100);
            tft.print("Dang cho dong bo gio NTP tu Internet...");
            unsigned long sec = millis() / 1000;
            char upBuf[32];
            sprintf(upBuf, "Uptime he thong: %02lu:%02lu:%02lu", sec / 3600, (sec % 3600) / 60, sec % 60);
            tft.setCursor(60, 125);
            tft.print(upBuf);
          }
        } else if (tab == 1) {
          unsigned long curSw = swElapsed + (swRunning ? (millis() - swStart) : 0);
          unsigned long mins = curSw / 60000;
          unsigned long secs = (curSw % 60000) / 1000;
          unsigned long ms = (curSw % 1000) / 10;
          char swBuf[24];
          sprintf(swBuf, "%02lu:%02lu.%02lu", mins, secs, ms);

          tft.setTextColor(TFT_GREEN, 0x0841);
          tft.setTextSize(3);
          tft.setCursor(82, 85);
          tft.print(swBuf);

          tft.fillRoundRect(45, 145, 105, 36, 6, swRunning ? TFT_RED : TFT_DARKGREEN);
          tft.setTextColor(TFT_WHITE); tft.setTextSize(2);
          tft.setCursor(62, 155);
          tft.print(swRunning ? "DUNG" : "CHAY");

          tft.fillRoundRect(170, 145, 105, 36, 6, 0x528A);
          tft.setCursor(192, 155);
          tft.print("DAT LAI");
        }
        drawVirtualCursor();
      }
    }

    updateInput();
    if (tab == 2) {
      if (inp.tapped || inp.bootClick1) tab = 0;
      delay(20);
      continue;
    }
    if (checkHomeButton()) return;

    if (hitBox(6, 28, 98, 24)) tab = 0;
    if (hitBox(110, 28, 98, 24)) tab = 1;
    if (hitBox(214, 28, 98, 24)) tab = 2;

    if (tab == 1) {
      if (hitBox(45, 145, 105, 36)) {
        if (swRunning) {
          swElapsed += millis() - swStart;
          swRunning = false;
        } else {
          swStart = millis();
          swRunning = true;
        }
      }
      if (hitBox(170, 145, 105, 36)) {
        swRunning = false;
        swElapsed = 0;
      }
    }
    delay(15);
  }
}

// ==========================================
// 5. CAI DAT HE THONG (LUU FLASH)
// ==========================================
void runSettingsApp() {
  setScreenOrientation(true);
  const char* themeNames[4] = {"Xanh Bien", "Toi (Dark)", "Cyberpunk", "Xanh La"};
  bool redraw = true;

  while (currentApp == 5) {
    if (redraw) {
      tft.fillScreen(getBgColor());
      drawTopBar("Cai Dat He Thong (Flash)", true);

      auto drawSettingRow = [&](int idx, const char* label, const char* val) {
        int y = 32 + idx * 33;
        tft.fillRoundRect(10, y, 300, 28, 4, 0x2104);
        tft.setTextColor(TFT_WHITE); tft.setTextSize(1);
        tft.setCursor(18, y + 10); tft.print(label);
        tft.fillRoundRect(195, y + 3, 108, 22, 3, TFT_BLUE);
        tft.setCursor(203, y + 10); tft.print(val);
      };

      char cSizeBuf[16]; sprintf(cSizeBuf, "Muc %d", sysCfg.cursorSize);
      char cSpdBuf[16]; sprintf(cSpdBuf, "%d px/f", sysCfg.cursorSpeed);
      char iSizeBuf[16]; sprintf(iSizeBuf, sysCfg.iconSize == 0 ? "Tieu chuan" : "Lon");
      char rotBuf[16]; sprintf(rotBuf, sysCfg.forceLandscape ? "Ngang het" : "Web doc");

      drawSettingRow(0, "Kich thuoc con tro chuot:", cSizeBuf);
      drawSettingRow(1, "Toc do di chuyen chuot:", cSpdBuf);
      drawSettingRow(2, "Giao dien mau nen (Theme):", themeNames[sysCfg.uiTheme]);
      drawSettingRow(3, "Kich thuoc Icon Desktop:", iSizeBuf);
      drawSettingRow(4, "Che do xoay man hinh:", rotBuf);
      drawSettingRow(5, "Doi mat khau Lock Screen:", "Bam de doi >");

      drawVirtualCursor();
      redraw = false;
    }

    updateInput();
    if (checkHomeButton()) return;

    if (inp.tapped) {
      if (hitBox(195, 32, 108, 28)) {
        sysCfg.cursorSize = (sysCfg.cursorSize % 3) + 1;
        saveSettings(); redraw = true;
      } else if (hitBox(195, 65, 108, 28)) {
        sysCfg.cursorSpeed += 2;
        if (sysCfg.cursorSpeed > 8) sysCfg.cursorSpeed = 2;
        saveSettings(); redraw = true;
      } else if (hitBox(195, 98, 108, 28)) {
        sysCfg.uiTheme = (sysCfg.uiTheme + 1) % 4;
        saveSettings(); redraw = true;
      } else if (hitBox(195, 131, 108, 28)) {
        sysCfg.iconSize = 1 - sysCfg.iconSize;
        saveSettings(); redraw = true;
      } else if (hitBox(195, 164, 108, 28)) {
        sysCfg.forceLandscape = !sysCfg.forceLandscape;
        saveSettings(); redraw = true;
      } else if (hitBox(195, 197, 108, 28)) {
        char newPin[8] = "";
        if (openVirtualKeyboard(newPin, 7, "Nhap mat khau PIN moi (4-6 ky tu):")) {
          if (strlen(newPin) >= 4) {
            strcpy(sysCfg.pin, newPin);
            saveSettings();
          }
        }
        redraw = true;
      }
    }
    if (cursorVisible && inp.bootHolding) redraw = true;
    delay(20);
  }
}

#endif
