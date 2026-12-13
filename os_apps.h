#pragma once
#include <SD.h>
#include <LittleFS.h>
#include <cmath>
#include "os_core.h"

// ================= 0. MÀN HÌNH KHÓA =================
String lockPinInput = "";
bool lockWrong = false;

void runLockScreen() {
    const char* numKeys[4][3] = {
        {"1", "2", "3"},
        {"4", "5", "6"},
        {"7", "8", "9"},
        {"XOA", "0", "MO"}
    };

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 3; c++) {
                int bx = 55 + c * 72, by = 76 + r * 38;
                if (inRect(mx, my, bx, by, 66, 33)) {
                    String k = numKeys[r][c];
                    lockWrong = false;
                    if (k == "XOA") {
                        if (lockPinInput.length() > 0) lockPinInput.remove(lockPinInput.length() - 1);
                    } else if (k == "MO") {
                        if (lockPinInput == String(sysCfg.password)) {
                            lockPinInput = ""; currentApp = APP_DESKTOP; return;
                        } else { lockWrong = true; lockPinInput = ""; }
                    } else if (lockPinInput.length() < 6) {
                        lockPinInput += k;
                        if (lockPinInput == String(sysCfg.password)) {
                            lockPinInput = ""; currentApp = APP_DESKTOP; return;
                        }
                    }
                }
            }
        }
    }

    spr.fillSprite(0x0841);
    spr.setTextDatum(MC_DATUM);
    spr.setTextColor(TFT_CYAN, 0x0841);
    spr.drawString("CYD OS - MAN HINH KHOA", 160, 18, 2);

    spr.fillRoundRect(75, 36, 170, 30, 5, TFT_BLACK);
    spr.drawRoundRect(75, 36, 170, 30, 5, lockWrong ? TFT_RED : TFT_CYAN);

    String dots = "";
    for (unsigned int i = 0; i < lockPinInput.length(); i++) dots += "* ";
    spr.setTextColor(lockWrong ? TFT_RED : TFT_YELLOW, TFT_BLACK);
    spr.drawString(lockWrong ? "SAI MAT KHAU!" : (dots.length() > 0 ? dots : "Nhap PIN (Mac dinh: 1234)"), 160, 51, 2);

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 3; c++) {
            int bx = 55 + c * 72, by = 76 + r * 38;
            String k = numKeys[r][c];
            bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, bx, by, 66, 33);
            uint16_t bg = (k == "XOA") ? TFT_MAROON : ((k == "MO") ? TFT_DARKGREEN : 0x2945);
            if (hov) bg = TFT_BLUE;
            spr.fillRoundRect(bx, by, 66, 33, 5, bg);
            spr.drawRoundRect(bx, by, 66, 33, 5, TFT_LIGHTGREY);
            spr.setTextColor(TFT_WHITE, bg);
            spr.drawString(k, bx + 33, by + 16, 2);
        }
    }
    spr.setTextDatum(TL_DATUM);
    drawCursor(); spr.pushSprite(0, 0);
}

// ================= 4. CASIO CALCULATOR =================
String casioExpr = "";
String casioResult = "0";

double evalSimple(String expr) {
    expr.replace("pi", "3.14159265");
    expr.replace("x", "M");
    expr.replace(":", "D");

    if (expr.startsWith("sin(") && expr.endsWith(")")) return sin(expr.substring(4, expr.length() - 1).toDouble() * DEG_TO_RAD);
    if (expr.startsWith("cos(") && expr.endsWith(")")) return cos(expr.substring(4, expr.length() - 1).toDouble() * DEG_TO_RAD);
    if (expr.startsWith("tan(") && expr.endsWith(")")) return tan(expr.substring(4, expr.length() - 1).toDouble() * DEG_TO_RAD);
if (expr.startsWith("sqrt(") && expr.endsWith(")")) return sqrt(expr.substring(5, expr.length() - 1).toDouble());
if (expr.startsWith("log(") && expr.endsWith(")")) return log10(expr.substring(4, expr.length() - 1).toDouble());
if (expr.startsWith("ln(") && expr.endsWith(")")) return log(expr.substring(3, expr.length() - 1).toDouble());
double nums[24];
char ops[24];
int nCount = 0, oCount = 0;
String numStr = "";
for (unsigned int i = 0; i < expr.length(); i++) {
char c = expr[i];
if ((c >= '0' && c <= '9') || c == '.' || (c == '-' && i == 0)) numStr += c;
else if (c == '+' || c == '-' || c == 'M' || c == 'D' || c == '^') {
if (nCount < 24) nums[nCount++] = numStr.toDouble();
numStr = "";
if (oCount < 24) ops[oCount++] = c;
}
}
if (numStr.length() > 0 && nCount < 24) nums[nCount++] = numStr.toDouble();
if (nCount == 0) return 0.0;
for (int i = 0; i < oCount; ) {
if (ops[i] == '^' || ops[i] == 'M' || ops[i] == 'D') {
double a = nums[i], b = (i + 1 < nCount) ? nums[i + 1] : 1.0, r = 0.0;
if (ops[i] == '^') r = pow(a, b);
else if (ops[i] == 'M') r = a * b;
else r = (b != 0.0) ? (a / b) : 0.0;
nums[i] = r;
for (int j = i + 1; j + 1 < nCount; j++) nums[j] = nums[j + 1];
nCount--;
for (int j = i; j + 1 < oCount; j++) ops[j] = ops[j + 1];
oCount--;
} else i++;
}
double total = nums[0];
for (int i = 0; i < oCount; i++) {
if (i + 1 < nCount) {
if (ops[i] == '+') total += nums[i + 1];
else if (ops[i] == '-') total -= nums[i + 1];
}
}
return total;
}
void runCasioApp() {
static const char* keys[5][6] = {
{"sin(", "cos(", "tan(", "sqrt(", "(", ")"},
{"7",    "8",    "9",    "DEL",   "AC", "log("},
{"4",    "5",    "6",    "x",     ":",  "ln("},
{"1",    "2",    "3",    "+",     "-",  "^"},
{"0",    ".",    "pi",   "Ans",   "=",  "HOME"}
};
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
for (int r = 0; r < 5; r++) {
for (int c = 0; c < 6; c++) {
int bx = 6 + c * 52, by = 68 + r * 33;
if (inRect(mx, my, bx, by, 49, 30)) {
String k = keys[r][c];
if (k == "HOME") { currentApp = APP_DESKTOP; return; }
else if (k == "AC") { casioExpr = ""; casioResult = "0"; }
else if (k == "DEL") { if (casioExpr.length() > 0) casioExpr.remove(casioExpr.length() - 1); }
else if (k == "Ans") { casioExpr += casioResult; }
else if (k == "=") {
double res = evalSimple(casioExpr);
casioResult = String(res, 4);
while (casioResult.endsWith("0")) casioResult.remove(casioResult.length() - 1);
if (casioResult.endsWith(".")) casioResult.remove(casioResult.length() - 1);
} else casioExpr += k;
return;
}
}
}
}
spr.fillSprite(0x2124);
spr.fillRect(0, 0, 320, 22, 0x1082);
spr.setTextColor(TFT_WHITE, 0x1082); spr.drawString("CASIO fx-580VN CYD [COMP]", 8, 4, 1);
drawHomeButton();
spr.fillRoundRect(6, 25, 308, 38, 4, 0x9E73);
spr.drawRoundRect(6, 25, 308, 38, 4, TFT_BLACK);
spr.setTextColor(TFT_BLACK, 0x9E73);
spr.drawString(casioExpr, 12, 28, 1);
spr.setTextDatum(TR_DATUM);
spr.drawString(casioResult, 308, 43, 2);
spr.setTextDatum(TL_DATUM);
for (int r = 0; r < 5; r++) {
for (int c = 0; c < 6; c++) {
int bx = 6 + c * 52, by = 68 + r * 33;
String k = keys[r][c];
bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, bx, by, 49, 30);
uint16_t btnBg = 0x39E7;
if (k == "DEL" || k == "AC") btnBg = TFT_MAROON;
else if (k == "=") btnBg = TFT_DARKGREEN;
else if (k == "HOME") btnBg = TFT_NAVY;
else if (r == 0 || c == 5) btnBg = 0x18E3;
if (hov) btnBg = TFT_BLUE;
spr.fillRoundRect(bx, by, 49, 30, 4, btnBg);
spr.drawRoundRect(bx, by, 49, 30, 4, TFT_LIGHTGREY);
spr.setTextColor(TFT_WHITE, btnBg);
spr.setTextDatum(MC_DATUM); spr.drawString(k, bx + 24, by + 15, 1); spr.setTextDatum(TL_DATUM);
}
}
drawCursor(); spr.pushSprite(0, 0);
}
// ================= 5. QUẢN LÝ FILE & TRÌNH CHẠY C++ =================
bool hasSD = false;
String fileNames[20];
int fileCount = 0;
int fileMode = 0;
String activeFileName = "";
String activeFileCode = "";
void initStorageAndSamples() {
LittleFS.begin(true);
hasSD = SD.begin(SD_CS_PIN);
if (!LittleFS.exists("/hello_iostream.cpp")) {
File f1 = LittleFS.open("/hello_iostream.cpp", "w");
if (f1) {
f1.println("#include <iostream>");
f1.println("using namespace std;");
f1.println("int main() {");
f1.println("  cout << \"Xin chao CYD OS!\" << endl;");
f1.println("  int tong = 15 + 27;");
f1.println("  cout << \"Ket qua 15 + 27 = \" << tong << endl;");
f1.println("  for(int i=1; i<=5; i++) {");
f1.println("    cout << \"Dong lap thu: \" << i << endl;");
f1.println("  }");
f1.println("  return 0;");
f1.println("}");
f1.close();
}
}
if (!LittleFS.exists("/demo_ncurses.cpp")) {
File f2 = LittleFS.open("/demo_ncurses.cpp", "w");
if (f2) {
f2.println("#include <ncurses.h>");
f2.println("int main() {");
f2.println("  initscr();");
f2.println("  mvprintw(2, 5, \"=== NCURSES TERMINAL ON CYD ===\");");
f2.println("  mvprintw(4, 5, \"Toa do Y=4, X=5 hoat dong OK!\");");
f2.println("  mvprintw(6, 8, \"[O]---> Muc tieu C++\");");
f2.println("  mvprintw(9, 5, \"Nhan HOME de thoat trinh chay.\");");
f2.println("  refresh();");
f2.println("  getch();");
f2.println("  endwin();");
f2.println("  return 0;");
f2.println("}");
f2.close();
}
}
}
void scanFiles() {
fileCount = 0;
hasSD = SD.begin(SD_CS_PIN);
fs::FS& fs = hasSD ? (fs::FS&)SD : (fs::FS&)LittleFS;
File root = fs.open("/");
if (!root) return;
File entry = root.openNextFile();
while (entry && fileCount < 20) {
if (!entry.isDirectory()) {
String n = String(entry.name());
if (!n.startsWith("/")) n = "/" + n;
fileNames[fileCount++] = n;
}
entry = root.openNextFile();
}
}
void executeCppCode(String code) {
spr.fillSprite(TFT_BLACK);
spr.fillRect(0, 0, 320, 22, 0x18E3);
spr.setTextColor(TFT_CYAN, 0x18E3);
spr.drawString("g++ run: " + activeFileName, 6, 4, 1);
drawHomeButton();
spr.setTextColor(TFT_GREEN, TFT_BLACK);
int curY = 28;
int varsInt[16] = {0};
String varNames[16];
int varCount = 0;
auto getVarVal = [&](String name) -> int {
name.trim();
for (int i = 0; i < varCount; i++) if (varNames[i] == name) return varsInt[i];
return name.toInt();
};
auto setVarVal = [&](String name, int val) {
name.trim();
for (int i = 0; i < varCount; i++) if (varNames[i] == name) { varsInt[i] = val; return; }
if (varCount < 16) { varNames[varCount] = name; varsInt[varCount++] = val; }
};
int pos = 0;
int loopStartPos = -1, loopVarIdx = -1, loopEndVal = 0;
while (pos < (int)code.length()) {
int nl = code.indexOf('\n', pos);
if (nl == -1) nl = code.length();
String line = code.substring(pos, nl);
line.trim();
int nextPos = nl + 1;
if (line.startsWith("for")) {
int p1 = line.indexOf("int "), p2 = line.indexOf('='), p3 = line.indexOf(';');
int p4 = line.indexOf("<="), p5 = line.indexOf(';', p3 + 1);
if (p1 != -1 && p2 != -1 && p3 != -1 && p4 != -1 && p5 != -1) {
String vName = line.substring(p1 + 4, p2); vName.trim();
int startV = line.substring(p2 + 1, p3).toInt();
loopEndVal = line.substring(p4 + 2, p5).toInt();
setVarVal(vName, startV);
for (int k = 0; k < varCount; k++) if (varNames[k] == vName) loopVarIdx = k;
loopStartPos = nextPos;
}
} else if (line == "}" && loopStartPos != -1 && loopVarIdx != -1) {
varsInt[loopVarIdx]++;
if (varsInt[loopVarIdx] <= loopEndVal) nextPos = loopStartPos;
else loopStartPos = -1;
} else if (line.startsWith("int ") && !line.startsWith("int main")) {
int eq = line.indexOf('='), sc = line.indexOf(';');
if (eq != -1 && sc != -1) {
String vName = line.substring(4, eq);
String expr = line.substring(eq + 1, sc); expr.trim();
int plus = expr.indexOf('+');
int val = (plus != -1) ? (getVarVal(expr.substring(0, plus)) + getVarVal(expr.substring(plus + 1))) : getVarVal(expr);
setVarVal(vName, val);
}
} else if (line.startsWith("cout")) {
String outLine = "";
int p = 4;
while (p < (int)line.length()) {
int sh = line.indexOf("<<", p);
if (sh == -1) break;
int nxt = line.indexOf("<<", sh + 2);
if (nxt == -1) nxt = line.indexOf(';', sh + 2);
if (nxt == -1) nxt = line.length();
String token = line.substring(sh + 2, nxt); token.trim();
if (token == "endl") {
} else if (token.startsWith("\"") && token.endsWith("\"")) {
outLine += token.substring(1, token.length() - 1);
} else {
outLine += String(getVarVal(token));
}
p = nxt;
}
if (curY < 228) { spr.drawString(outLine, 8, curY, 2); curY += 18; }
} else if (line.startsWith("mvprintw(")) {
int c1 = line.indexOf(','), c2 = line.indexOf(',', c1 + 1), q1 = line.indexOf('"', c2), q2 = line.lastIndexOf('"');
if (c1 != -1 && c2 != -1 && q1 != -1 && q2 > q1) {
int ny = line.substring(9, c1).toInt();
int nx = line.substring(c1 + 1, c2).toInt();
String msg = line.substring(q1 + 1, q2);
spr.drawString(msg, 6 + nx * 6, 26 + ny * 16, 1);
}
} else if (line.startsWith("printw(")) {
int q1 = line.indexOf('"'), q2 = line.lastIndexOf('"');
if (q1 != -1 && q2 > q1 && curY < 228) {
spr.drawString(line.substring(q1 + 1, q2), 8, curY, 1); curY += 14;
}
} else if (line.startsWith("clear(")) {
spr.fillRect(0, 24, 320, 216, TFT_BLACK); curY = 28;
}
pos = nextPos;
}
}

// ================= TRINH TAO & SOAN THAO FILE C++ TRUC TIEP =================
bool fileEditorOpen = false;
int editorStep = 0; // 0: Nhap ten file, 1: Go code C++
String edFileName = "";
String edFileContent = "";
bool edShift = false;

void runFileEditor() {
    const char* rowsLow[4] = {"1234567890", "qwertyuiop", "asdfghjkl;", "zxcvbnm.()"};
    const char* rowsUp[4]  = {"!@#$%^&*{}", "QWERTYUIOP", "ASDFGHJKL:", "ZXCVBNM<>\""};
    const char** rows = edShift ? rowsUp : rowsLow;

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        for (int r = 0; r < 4; r++) {
            for (int c = 0; c < 10; c++) {
                if (inRect(mx, my, 10 + c * 30, 56 + r * 32, 28, 28)) {
                    if (editorStep == 0) edFileName += rows[r][c];
                    else edFileContent += rows[r][c];
                    return;
                }
            }
        }
        // Hang phim chuc nang duoi cung
        if (inRect(mx, my, 8, 188, 52, 34)) { edShift = !edShift; return; }
        if (inRect(mx, my, 64, 188, 52, 34)) {
            if (editorStep == 0) edFileName += " "; else edFileContent += " ";
            return;
        }
        if (inRect(mx, my, 120, 188, 56, 34)) {
            if (editorStep == 1) edFileContent += "\n";
            return;
        }
        if (inRect(mx, my, 180, 188, 46, 34)) {
            if (editorStep == 0 && edFileName.length() > 0) edFileName.remove(edFileName.length() - 1);
            else if (editorStep == 1 && edFileContent.length() > 0) edFileContent.remove(edFileContent.length() - 1);
            return;
        }
        if (inRect(mx, my, 230, 188, 44, 34)) {
            if (editorStep == 0) {
                if (edFileName.length() == 0) edFileName = "code.cpp";
                if (!edFileName.startsWith("/")) edFileName = "/" + edFileName;
                editorStep = 1;
            } else {
                fs::FS& fs = hasSD ? (fs::FS&)SD : (fs::FS&)LittleFS;
                File f = fs.open(edFileName, "w");
                if (f) { f.print(edFileContent); f.close(); }
                fileEditorOpen = false;
                scanFiles();
            }
            return;
        }
        if (inRect(mx, my, 278, 188, 36, 34)) { fileEditorOpen = false; return; }
    }

    spr.fillSprite(0x18E3);
    spr.fillRect(6, 4, 308, 46, TFT_BLACK);
    spr.drawRect(6, 4, 308, 46, TFT_CYAN);

    if (editorStep == 0) {
        spr.setTextColor(TFT_YELLOW, TFT_BLACK); spr.drawString("NHAP TEN FILE MOI (VD: test.cpp):", 12, 8, 1);
        spr.setTextColor(TFT_CYAN, TFT_BLACK); spr.drawString(edFileName + "_", 12, 24, 2);
    } else {
        spr.setTextColor(TFT_YELLOW, TFT_BLACK); spr.drawString("SOAN CODE: " + edFileName, 12, 6, 1);
        int lastNl = edFileContent.lastIndexOf('\n');
        String curLine = (lastNl == -1) ? edFileContent : edFileContent.substring(lastNl + 1);
        if (curLine.length() > 36) curLine = curLine.substring(curLine.length() - 36);
        spr.setTextColor(TFT_GREEN, TFT_BLACK); spr.drawString(curLine + "_", 12, 22, 2);
    }

    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 10; c++) {
            int kx = 10 + c * 30, ky = 56 + r * 32;
            char ch[2] = {rows[r][c], '\0'};
            bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, kx, ky, 28, 28);
            spr.fillRoundRect(kx, ky, 28, 28, 3, hov ? TFT_BLUE : TFT_DARKGREY);
            spr.setTextColor(TFT_WHITE, hov ? TFT_BLUE : TFT_DARKGREY);
            spr.drawString(ch, kx + 10, ky + 6, 2);
        }
    }

    spr.fillRoundRect(8, 188, 52, 34, 4, edShift ? TFT_ORANGE : TFT_DARKGREY); spr.setTextColor(TFT_WHITE, edShift ? TFT_ORANGE : TFT_DARKGREY); spr.drawString("KY TU", 14, 199, 1);
    spr.fillRoundRect(64, 188, 52, 34, 4, 0x2945); spr.setTextColor(TFT_WHITE, 0x2945); spr.drawString("SPACE", 72, 199, 1);
    spr.fillRoundRect(120, 188, 56, 34, 4, TFT_NAVY); spr.setTextColor(TFT_WHITE, TFT_NAVY); spr.drawString("XUONG", 128, 199, 1);
    spr.fillRoundRect(180, 188, 46, 34, 4, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("XOA", 191, 199, 1);
    spr.fillRoundRect(230, 188, 44, 34, 4, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString(editorStep == 0 ? "TIEP" : "LUU", 238, 199, 1);
    spr.fillRoundRect(278, 188, 36, 34, 4, TFT_RED); spr.setTextColor(TFT_WHITE, TFT_RED); spr.drawString("HUY", 285, 199, 1);

    drawCursor(); spr.pushSprite(0, 0);
}

void runFilesApp() {
    if (fileEditorOpen) { runFileEditor(); return; }
if (fileMode == 0) {
if (fileCount == 0) scanFiles();
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 215, 2, 56, 20)) { scanFiles(); return; }
            if (inRect(mx, my, 152, 2, 58, 20)) { fileEditorOpen = true; editorStep = 0; edFileName = ""; edFileContent = "#include <iostream>\nusing namespace std;\nint main() {\n  cout << \"Hello!\" << endl;\n  return 0;\n}"; return; }
for (int i = 0; i < fileCount && i < 7; i++) {
int ry = 32 + i * 28;
if (inRect(mx, my, 10, ry, 300, 24)) {
activeFileName = fileNames[i];
fs::FS& fs = hasSD ? (fs::FS&)SD : (fs::FS&)LittleFS;
File f = fs.open(activeFileName, "r");
activeFileCode = "";
if (f) {
while (f.available() && activeFileCode.length() < 3000) activeFileCode += (char)f.read();
f.close();
}
fileMode = 1;
return;
}
}
}
spr.fillSprite(0x10A2);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY);
spr.drawString(hasSD ? "FILE [THE NHO SD]" : "FILE [BO NHO FLASH]", 8, 4, 2);
spr.fillRoundRect(152, 2, 58, 20, 3, TFT_BLUE); spr.setTextColor(TFT_WHITE, TFT_BLUE); spr.drawString("+TAO FILE", 156, 5, 1);
        spr.fillRoundRect(215, 2, 56, 20, 3, TFT_DARKGREEN);
spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("QUET SD", 220, 5, 1);
drawHomeButton();
for (int i = 0; i < fileCount && i < 7; i++) {
int ry = 32 + i * 28;
bool hov = cursorVisible && inRect((int)mouseX, (int)mouseY, 10, ry, 300, 24);
spr.fillRoundRect(10, ry, 300, 24, 4, hov ? TFT_BLUE : 0x2945);
spr.setTextColor(TFT_WHITE, hov ? TFT_BLUE : 0x2945);
spr.drawString(fileNames[i], 18, ry + 4, 2);
}
drawCursor(); spr.pushSprite(0, 0);
} else {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { fileMode = 0; currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 220, 2, 52, 20)) { fileMode = 0; return; }
}
if (activeFileName.endsWith(".cpp") || activeFileName.endsWith(".c")) {
executeCppCode(activeFileCode);
} else {
spr.fillSprite(TFT_BLACK);
spr.fillRect(0, 0, 320, 22, 0x18E3);
spr.setTextColor(TFT_WHITE, 0x18E3); spr.drawString(activeFileName, 8, 4, 1);
drawHomeButton();
spr.setTextColor(TFT_WHITE, TFT_BLACK);
spr.drawString(activeFileCode.substring(0, 400), 8, 28, 1);
}
spr.fillRoundRect(220, 2, 52, 20, 3, TFT_DARKGREY);
spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString("QUAY LAI", 223, 5, 1);
drawCursor(); spr.pushSprite(0, 0);
}
}
// ================= 6. CAI DAT CHINH (GON GANG) & MENU AN (15x BOOT) =================
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;
bool btEnabled = false;

int mainSetSub = 0;   // 0: Menu Cai Dat Chinh, 1: Gioi Thieu May, 2: Huong Dan Su Dung
int secretSub = 0;    // 0: Menu An Chinh, 1: Doi Pass, 2: Wi-Fi List, 3: Wi-Fi Pass
String newPassBuf = "";

String scannedSsids[10];
int scannedRssi[10];
int scannedCount = 0;
String selectedSsid = "";
String wifiPassInput = "";
bool wifiShift = false;

void startWifiScan() {
    spr.fillSprite(0x10A2);
    spr.setTextColor(TFT_CYAN, 0x10A2);
    spr.setTextDatum(MC_DATUM); spr.drawString("Dang quet mang Wi-Fi...", 160, 110, 2); spr.setTextDatum(TL_DATUM);
    spr.pushSprite(0, 0);

    WiFi.mode(WIFI_STA);
    int n = WiFi.scanNetworks();
    scannedCount = min(n, 7);
    for (int i = 0; i < scannedCount; i++) {
        scannedSsids[i] = WiFi.SSID(i);
        scannedRssi[i] = WiFi.RSSI(i);
    }
    WiFi.scanDelete();
}

void toggleBluetooth() {
    if (!btEnabled) {
        if (SerialBT.begin("CYD_OS_Device")) btEnabled = true;
    } else {
        SerialBT.end();
        btEnabled = false;
    }
}

void runSettingsApp() {
    if (mainSetSub == 1) {
        if (leftClickEvent && inRect((int)mouseX, (int)mouseY, 276, 2, 40, 20)) { mainSetSub = 0; return; }
        spr.fillSprite(0x10A2);
        spr.fillRect(0, 0, 320, 24, TFT_NAVY);
        spr.setTextColor(TFT_CYAN, TFT_NAVY); spr.drawString("GIOI THIEU THIET BI", 10, 4, 2);
        spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("BACK", 282, 5, 1);

        bool sdReady = SD.begin(SD_CS_PIN);
        String sdStatus = "Chua lap the nho (Bo nho trong)";
        if (sdReady) sdStatus = "Da lap SD (" + String((unsigned long)(SD.cardSize() / (1024 * 1024))) + " MB)";

        unsigned long upSec = millis() / 1000;
        char upBuf[36];
        snprintf(upBuf, sizeof(upBuf), "%02lu gio %02lu phut %02lu giay", upSec / 3600, (upSec % 3600) / 60, upSec % 60);

        spr.fillRoundRect(10, 32, 300, 198, 6, 0x18E3);
        spr.setTextColor(TFT_YELLOW, 0x18E3); spr.drawString("1. Ten may:", 20, 40, 2);
        spr.setTextColor(TFT_WHITE, 0x18E3);  spr.drawString("ESP32-2432S024R (CYD 2.4R)", 30, 58, 1);
        spr.setTextColor(TFT_YELLOW, 0x18E3); spr.drawString("2. Trang thai the nho:", 20, 78, 2);
        spr.setTextColor(sdReady ? TFT_GREEN : TFT_ORANGE, 0x18E3); spr.drawString(sdStatus, 30, 96, 1);
        spr.setTextColor(TFT_YELLOW, 0x18E3); spr.drawString("3. Thoi gian su dung:", 20, 116, 2);
        spr.setTextColor(TFT_CYAN, 0x18E3);   spr.drawString(upBuf, 30, 134, 1);
        spr.setTextColor(TFT_YELLOW, 0x18E3); spr.drawString("4. Phien ban he dieu hanh:", 20, 154, 2);
        spr.setTextColor(TFT_WHITE, 0x18E3);  spr.drawString("CYD OS v6.0 (Windows 11 Edition)", 30, 172, 1);
        drawCursor(); spr.pushSprite(0, 0); return;
    }

    if (mainSetSub == 2) {
        static int guidePage = 0;
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            if (inRect(mx, my, 276, 2, 40, 20)) { mainSetSub = 0; return; }
            if (inRect(mx, my, 180, 2, 90, 20)) { guidePage = 1 - guidePage; return; }
        }
        spr.fillSprite(0x0841);
        spr.fillRect(0, 0, 320, 24, TFT_NAVY);
        spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("HUONG DAN SU DUNG", 8, 4, 2);
        spr.fillRoundRect(180, 2, 90, 20, 3, TFT_BLUE); spr.setTextColor(TFT_WHITE, TFT_BLUE);
        spr.drawString(guidePage == 0 ? "TRANG 2 >" : "< TRANG 1", 192, 5, 1);
        spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("BACK", 282, 5, 1);

        spr.setTextColor(TFT_CYAN, 0x0841);
        if (guidePage == 0) {
            spr.drawString("=== PHIM TAT NUT CUNG BOOT ===", 12, 32, 1);
            spr.setTextColor(TFT_WHITE, 0x0841);
            spr.drawString("- Cham man hinh: An chuot, bam truc tiep.", 12, 48, 1);
            spr.drawString("- Nhan giu BOOT: Di chuyen chuot / Chay game.", 12, 64, 1);
            spr.drawString("- Bam 1 lan BOOT: Click chuot / Nhay / Re.", 12, 80, 1);
            spr.drawString("- Bam 1 lan + Giu BOOT: Quay NHANH cung chieu KDH.", 12, 96, 1);
            spr.drawString("- Bam 2 lan + Giu BOOT: Quay NHANH nguoc chieu KDH.", 12, 112, 1);
            spr.drawString("- Bam 4 lan BOOT: Mo/Dong Start Menu Win 11.", 12, 128, 1);
            spr.drawString("- Bam 5 lan BOOT: Vao nhanh Geometry Dash.", 12, 144, 1);
            spr.drawString("- Bam 6 lan BOOT: Mo nhanh Kho Game Hub.", 12, 160, 1);
            spr.drawString("- Bam 7 lan BOOT: Bat/Tat nhanh Den Pin.", 12, 176, 1);
            spr.drawString("- Bam 8 lan BOOT: Khoa man hinh khan cap.", 12, 192, 1);
            spr.drawString("- Bam 10 lan BOOT: Xoay man hinh 4 chieu.", 12, 208, 1);
        } else {
            spr.drawString("=== CAC UNG DUNG & GAME CHINH ===", 12, 32, 1);
            spr.setTextColor(TFT_WHITE, 0x0841);
            spr.drawString("- Game Hub: Chua 9 game (GD v2.5, TapTap 8 chieu,", 12, 48, 1);
            spr.drawString("  Co Caro, Co Ca Ngua, Square, Flappy, Snake...).", 12, 62, 1);
            spr.drawString("- GeoDash v2.5: Co Level Editor 3 tab, Skin Kit,", 12, 78, 1);
            spr.drawString("  Bossfight & mo khoa Ca Map khi pha dao 10 man.", 12, 92, 1);
            spr.drawString("- FileC++: Soan thao & chay code C++ iostream/ncurses.", 12, 108, 1);
            spr.drawString("- Nhac Online: Phat radio qua loa GPIO 26 chay nen.", 12, 124, 1);
            spr.drawString("- TroLyAI & RemotePC: Hoi AI, dieu khien PC/TV/DT,", 12, 140, 1);
            spr.drawString("  va Man Hinh Thu 2 qua server cyd_hub.py.", 12, 154, 1);
            spr.drawString("- Square Platformer: Giu lan le Trai, lan chan Phai.", 12, 170, 1);
        }
        drawCursor(); spr.pushSprite(0, 0); return;
    }

    if (leftClickEvent) {
        int mx = (int)mouseX, my = (int)mouseY;
        if (inRect(mx, my, 276, 2, 40, 20)) { saveConfig(); currentApp = APP_DESKTOP; return; }
        if (inRect(mx, my, 175, 42, 135, 34)) {
            sysCfg.brightness += 20; if (sysCfg.brightness > 100) sysCfg.brightness = 20;
            applyBrightness(); saveConfig();
        } else if (inRect(mx, my, 175, 86, 135, 34)) {
            sysCfg.soundBeep = !sysCfg.soundBeep; saveConfig();
        } else if (inRect(mx, my, 175, 130, 135, 34)) {
            mainSetSub = 1; return;
        } else if (inRect(mx, my, 175, 174, 135, 34)) {
            mainSetSub = 2; return;
        }
    }

    spr.fillSprite(0x10A2);
    spr.fillRect(0, 0, 320, 24, TFT_NAVY);
    spr.setTextColor(TFT_WHITE, TFT_NAVY); spr.drawString("CAI DAT HE THONG", 10, 4, 2);
    drawHomeButton();

    spr.setTextColor(TFT_WHITE, 0x10A2);
    spr.drawString("1. Do sang man hinh:", 12, 50, 2);
    spr.drawString("2. Am thanh / Loa:", 12, 94, 2);
    spr.drawString("3. Thong tin may:", 12, 138, 2);
    spr.drawString("4. Huong dan su dung:", 12, 182, 2);

    auto drawMainOpt = [&](int y, String txt, uint16_t col) {
        spr.fillRoundRect(175, y, 135, 34, 5, col);
        spr.setTextColor(TFT_WHITE, col);
        spr.setTextDatum(MC_DATUM); spr.drawString(txt, 242, y + 17, 2); spr.setTextDatum(TL_DATUM);
    };

    drawMainOpt(42, String(sysCfg.brightness) + "%", TFT_DARKGREEN);
    drawMainOpt(86, sysCfg.soundBeep ? "DANG BAT" : "DA TAT", sysCfg.soundBeep ? TFT_BLUE : TFT_DARKGREY);
    drawMainOpt(130, "Xem chi tiet >", 0x4010);
    drawMainOpt(174, "Mo tai lieu >", TFT_MAROON);

    drawCursor(); spr.pushSprite(0, 0);
}

void runSecretMenuApp() {
    if (secretSub == 1) {
        const char* numKeys[4][3] = {{"1", "2", "3"}, {"4", "5", "6"}, {"7", "8", "9"}, {"XOA", "0", "LUU"}};
        if (leftClickEvent) {
            int mx = (int)mouseX, my = (int)mouseY;
            for (int r = 0; r < 4; r++) {
                for (int c = 0; c < 3; c++) {
                    int bx = 55 + c * 72, by = 76 + r * 38;
                    if (inRect(mx, my, bx, by, 66, 33)) {
                        String k = numKeys[r][c];
                        if (k == "XOA") { if (newPassBuf.length() > 0) newPassBuf.remove(newPassBuf.length() - 1); }
else if (k == "LUU") {
if (newPassBuf.length() >= 4) { strncpy(sysCfg.password, newPassBuf.c_str(), 7); sysCfg.password[7] = '\0'; saveConfig(); }
secretSub = 0; newPassBuf = ""; return;
} else if (newPassBuf.length() < 6) newPassBuf += k;
}
}
}
}
spr.fillSprite(0x10A2);
spr.setTextDatum(MC_DATUM); spr.setTextColor(TFT_YELLOW, 0x10A2); spr.drawString("DOI MAT KHAU PIN", 160, 18, 2);
spr.fillRoundRect(75, 36, 170, 30, 5, TFT_BLACK); spr.setTextColor(TFT_CYAN, TFT_BLACK); spr.drawString(newPassBuf + "_", 160, 51, 2);
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 3; c++) {
int bx = 55 + c * 72, by = 76 + r * 38;
String k = numKeys[r][c];
uint16_t bg = (k == "XOA") ? TFT_MAROON : ((k == "LUU") ? TFT_DARKGREEN : 0x2945);
spr.fillRoundRect(bx, by, 66, 33, 5, bg); spr.setTextColor(TFT_WHITE, bg); spr.drawString(k, bx + 33, by + 16, 2);
}
}
spr.setTextDatum(TL_DATUM); drawCursor(); spr.pushSprite(0, 0); return;
}
if (secretSub == 2) {
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { secretSub = 0; return; }
if (inRect(mx, my, 210, 2, 60, 20)) { startWifiScan(); return; }
for (int i = 0; i < scannedCount; i++) {
int ry = 32 + i * 28;
if (inRect(mx, my, 10, ry, 300, 24)) { selectedSsid = scannedSsids[i]; wifiPassInput = ""; secretSub = 3; return; }
}
}
spr.fillSprite(0x10A2);
spr.fillRect(0, 0, 320, 24, TFT_NAVY);
spr.setTextColor(TFT_YELLOW, TFT_NAVY); spr.drawString("CHON MANG WI-FI", 8, 4, 2);
spr.fillRoundRect(210, 2, 60, 20, 3, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("QUET LAI", 215, 5, 1);
spr.fillRoundRect(276, 2, 40, 20, 3, TFT_MAROON); spr.drawString("THOAT", 280, 5, 1);
for (int i = 0; i < scannedCount; i++) {
int ry = 32 + i * 28;
spr.fillRoundRect(10, ry, 300, 24, 4, 0x2945);
spr.setTextColor(TFT_WHITE, 0x2945); spr.drawString(scannedSsids[i] + " (" + String(scannedRssi[i]) + "dB)", 16, ry + 4, 2);
}
drawCursor(); spr.pushSprite(0, 0); return;
}
if (secretSub == 3) {
const char* rowsLow[4] = {"1234567890", "qwertyuiop", "asdfghjkl@", "zxcvbnm.-"};
const char* rowsUp[4]  = {"!@#$%^&*()", "QWERTYUIOP", "ASDFGHJKL+", "ZXCVBNM?/ "};
const char** rows = wifiShift ? rowsUp : rowsLow;
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
for (int r = 0; r < 4; r++) for (int c = 0; c < 10; c++) if (inRect(mx, my, 10 + c * 30, 44 + r * 34, 28, 30)) { wifiPassInput += rows[r][c]; return; }
if (inRect(mx, my, 10, 186, 65, 36)) { wifiShift = !wifiShift; return; }
if (inRect(mx, my, 80, 186, 65, 36) && wifiPassInput.length() > 0) { wifiPassInput.remove(wifiPassInput.length() - 1); return; }
if (inRect(mx, my, 150, 186, 95, 36)) {
strncpy(sysCfg.wifiSsid, selectedSsid.c_str(), 35); sysCfg.wifiSsid[35] = '\0';
strncpy(sysCfg.wifiPass, wifiPassInput.c_str(), 35); sysCfg.wifiPass[35] = '\0';
saveConfig();
WiFi.disconnect(); WiFi.begin(sysCfg.wifiSsid, sysCfg.wifiPass);
int retry = 0; while (WiFi.status() != WL_CONNECTED && retry < 25) { delay(350); retry++; }
secretSub = 0; return;
}
if (inRect(mx, my, 250, 186, 60, 36)) { secretSub = 2; return; }
}
spr.fillSprite(0x18E3);
spr.fillRect(10, 6, 300, 30, TFT_BLACK); spr.drawRect(10, 6, 300, 30, TFT_CYAN);
spr.setTextColor(TFT_YELLOW, TFT_BLACK); spr.drawString("WiFi: " + selectedSsid, 14, 8, 1);
spr.setTextColor(TFT_CYAN, TFT_BLACK); spr.drawString("Pass: " + wifiPassInput + "", 14, 21, 1);
for (int r = 0; r < 4; r++) {
for (int c = 0; c < 10; c++) {
int kx = 10 + c * 30, ky = 44 + r * 34;
char ch[2] = {rows[r][c], '\0'};
spr.fillRoundRect(kx, ky, 28, 30, 3, TFT_DARKGREY);
spr.setTextColor(TFT_WHITE, TFT_DARKGREY); spr.drawString(ch[0] == ' ' ? "SP" : ch, ch[0] == ' ' ? kx + 6 : kx + 10, ky + 7, 2);
}
}
spr.fillRoundRect(10, 186, 65, 36, 4, wifiShift ? TFT_ORANGE : TFT_DARKGREY); spr.setTextColor(TFT_WHITE, wifiShift ? TFT_ORANGE : TFT_DARKGREY); spr.drawString("HOA/TH", 15, 198, 1);
spr.fillRoundRect(80, 186, 65, 36, 4, TFT_MAROON); spr.setTextColor(TFT_WHITE, TFT_MAROON); spr.drawString("XOA", 98, 196, 2);
spr.fillRoundRect(150, 186, 95, 36, 4, TFT_DARKGREEN); spr.setTextColor(TFT_WHITE, TFT_DARKGREEN); spr.drawString("KET NOI", 166, 196, 2);
spr.fillRoundRect(250, 186, 60, 36, 4, TFT_NAVY); spr.setTextColor(TFT_WHITE, TFT_NAVY); spr.drawString("HUY", 266, 196, 2);
drawCursor(); spr.pushSprite(0, 0); return;
}
if (leftClickEvent) {
int mx = (int)mouseX, my = (int)mouseY;
if (inRect(mx, my, 276, 2, 40, 20)) { saveConfig(); currentApp = APP_DESKTOP; return; }
if (inRect(mx, my, 8, 26, 148, 24)) { startWifiScan(); secretSub = 2; return; }
if (inRect(mx, my, 8, 54, 148, 24)) { toggleBluetooth(); }
if (inRect(mx, my, 8, 82, 148, 24)) {
uint8_t nextR = (sysCfg.screenRot == 1) ? 3 : ((sysCfg.screenRot == 3) ? 0 : ((sysCfg.screenRot == 0) ? 2 : 1));
applyScreenRotation(nextR); saveConfig(); return;
}
if (inRect(mx, my, 8, 110, 148, 24)) { sysCfg.autoLockOnBoot = !sysCfg.autoLockOnBoot; saveConfig(); }
if (inRect(mx, my, 8, 138, 148, 24)) { secretSub = 1; newPassBuf = ""; return; }
if (inRect(mx, my, 8, 166, 148, 24)) { sysCfg.cursorSkin = (sysCfg.cursorSkin + 1) % 4; saveConfig(); }
if (inRect(mx, my, 164, 26, 148, 24)) { sysCfg.uiTheme = (sysCfg.uiTheme + 1) % 6; saveConfig(); }
if (inRect(mx, my, 164, 54, 148, 24)) { sysCfg.bgShape = (sysCfg.bgShape + 1) % 5; saveConfig(); }
if (inRect(mx, my, 164, 82, 148, 24)) { sysCfg.autoColor2m = !sysCfg.autoColor2m; saveConfig(); }
if (inRect(mx, my, 164, 110, 148, 24)) { sysCfg.cursorSize = (sysCfg.cursorSize + 1) % 3; saveConfig(); }
if (inRect(mx, my, 164, 138, 148, 24)) { sysCfg.cursorSpeed += 2; if (sysCfg.cursorSpeed > 8) sysCfg.cursorSpeed = 2; saveConfig(); }
if (inRect(mx, my, 164, 166, 148, 24)) { sysCfg.cursorColor = (sysCfg.cursorColor + 1) % 6; saveConfig(); }
}
spr.fillSprite(0x0808);
spr.fillRect(0, 0, 320, 22, 0x4010);
spr.setTextColor(TFT_YELLOW, 0x4010); spr.drawString("SECRET MENU (15x BOOT)", 8, 4, 1);
drawHomeButton();
auto drawSecBtn = [&](int x, int y, String txt, uint16_t col) {
spr.fillRoundRect(x, y, 148, 24, 4, col);
spr.setTextColor(TFT_WHITE, col);
spr.setTextDatum(MC_DATUM); spr.drawString(txt, x + 74, y + 12, 1); spr.setTextDatum(TL_DATUM);
};
const char* rotNames[4] = {"Doc 1", "Ngang 1", "Doc Nguoc", "Ngang Nguoc"};
const char* themeNames[6] = {"Xanh Win11", "Toi Mica", "Tim Cyber", "Xanh Ngoc", "Do Ruby", "Vang Gold"};
const char* shapeNames[5] = {"Hoa Bloom", "Cyber Grid", "Vu Tru", "Song Neon", "Nen Tron"};
const char* cSkinNames[4] = {"Mui Ten", "Tam Ngam", "Ban Tay", "Phi Thuyen"};
const char* cColNames[6]  = {"Trang", "Xanh Cyan", "Vang Gold", "Xanh La", "Hong Neon", "Cam Lua"};
drawSecBtn(8, 26, "WiFi: " + String(sysCfg.wifiSsid).substring(0, 11), TFT_BLUE);
drawSecBtn(8, 54, btEnabled ? "BT: BAT (CYD_OS)" : "BT: TAT", btEnabled ? 0x0339 : TFT_DARKGREY);
drawSecBtn(8, 82, "Xoay: " + String(rotNames[sysCfg.screenRot]), TFT_ORANGE);
drawSecBtn(8, 110, sysCfg.autoLockOnBoot ? "Khoa mo may: ON" : "Khoa mo may: OFF", sysCfg.autoLockOnBoot ? TFT_DARKGREEN : TFT_DARKGREY);
drawSecBtn(8, 138, "Doi PIN (" + String(sysCfg.password) + ")", TFT_MAROON);
drawSecBtn(8, 166, "Skin chuot: " + String(cSkinNames[sysCfg.cursorSkin % 4]), 0x0339);
drawSecBtn(164, 26, "Mau nen: " + String(themeNames[sysCfg.uiTheme]), 0x4010);
drawSecBtn(164, 54, "Hinh nen: " + String(shapeNames[sysCfg.bgShape]), 0x0255);
drawSecBtn(164, 82, sysCfg.autoColor2m ? "Doi mau 2p: ON" : "Doi mau 2p: OFF", sysCfg.autoColor2m ? TFT_DARKGREEN : TFT_DARKGREY);
drawSecBtn(164, 110, "Co chuot: " + String(sysCfg.cursorSize == 0 ? "Nho" : (sysCfg.cursorSize == 1 ? "Vua" : "Lon")), 0x2945);
drawSecBtn(164, 138, "Toc do: " + String(sysCfg.cursorSpeed) + "x", 0x2945);
drawSecBtn(164, 166, "Mau chuot: " + String(cColNames[sysCfg.cursorColor % 6]), 0x4010);
spr.setTextColor(TFT_CYAN, 0x0808);
spr.drawString("Tat ca thay doi duoc luu vinh vien vao Flash!", 26, 198, 1);
drawCursor(); spr.pushSprite(0, 0);
}
