import http.server
import socketserver
import urllib.parse
import subprocess
import io
import time
import struct
import requests
import pyautogui
import mss
from PIL import Image

GEMINI_API_KEY = ""
pyautogui.FAILSAFE = False
sct = mss.mss()

def ask_ai(prompt):
    if not GEMINI_API_KEY:
        return f"[AI Offline]: Ban vua hoi '{prompt}'. Hay dien GEMINI_API_KEY vao ~/cyd_hub.py!"
    try:
        url = f"https://googleapis.com{GEMINI_API_KEY}"
        data = {"contents": [{"parts": [{"text": f"Tra loi ngan gon duoi 40 tu, tieng Viet khong dau: {prompt}"}]}]}
        res = requests.post(url, json=data, timeout=10).json()
        txt = res['candidates'][0]['content']['parts'][0]['text']
        import unicodedata
        txt = ''.join(c for c in unicodedata.normalize('NFD', txt) if unicodedata.category(c) != 'Mn')
        return txt.replace('đ', 'd').replace('Đ', 'D')
    except Exception as e:
        return f"Loi AI: {str(e)}"

def send_adb_key(keycode):
    subprocess.Popen(["adb", "shell", "input", "keyevent", str(keycode)], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

class Handler(http.server.SimpleHTTPRequestHandler):
    def log_message(self, format, *args):
        pass

    def do_GET(self):
        parsed = urllib.parse.urlparse(self.path)
        params = urllib.parse.parse_qs(parsed.query)

        if parsed.path == '/stream':
            mon_idx = int(params.get('m', [1])[0])
            if mon_idx >= len(sct.monitors):
                mon_idx = 1
            self.send_response(200)
            self.send_header("Content-Type", "application/octet-stream")
            self.end_headers()
            try:
                while True:
                    raw = sct.grab(sct.monitors[mon_idx])
                    img = Image.frombytes("RGB", raw.size, raw.bgra, "raw", "BGRX")
                    img = img.resize((320, 240), Image.Resampling.BILINEAR)
                    buf = io.BytesIO()
                    img.save(buf, format="JPEG", quality=26, optimize=False, progressive=False)
                    data = buf.getvalue()
                    if len(data) < 10000:
                        # Gui 4 byte magic 'CYD!' + 2 byte do dai + du lieu JPEG
                        header = b'CYD!' + struct.pack('<H', len(data))
                        self.wfile.write(header + data)
                        self.wfile.flush()
                    time.sleep(0.14) # ~7 FPS muot ma, khong nghen mang
            except Exception:
                pass

        elif parsed.path == '/tap':
            cx = int(params.get('x', [0])[0])
            cy = int(params.get('y', [0])[0])
            mon_idx = int(params.get('m', [1])[0])
            if mon_idx >= len(sct.monitors):
                mon_idx = 1
            mon = sct.monitors[mon_idx]
            pyautogui.click(mon["left"] + int(cx * mon["width"] / 320), mon["top"] + int(cy * mon["height"] / 240))
            self.send_response(200); self.end_headers(); self.wfile.write(b"OK")

        elif parsed.path == '/ai':
            q = params.get('q', [''])[0]
            ans = ask_ai(q)
            self.send_response(200); self.end_headers(); self.wfile.write(ans.encode('utf-8'))

        elif parsed.path == '/mouse':
            dx = int(params.get('dx', [0])[0])
            dy = int(params.get('dy', [0])[0])
            btn = params.get('btn', [''])[0]
            if dx != 0 or dy != 0: pyautogui.moveRel(dx, dy)
            if btn == 'left': pyautogui.click(button='left')
            elif btn == 'right': pyautogui.click(button='right')
            self.send_response(200); self.end_headers(); self.wfile.write(b"OK")

        elif parsed.path == '/key':
            k = params.get('k', [''])[0]
            if k == 'play': pyautogui.press('playpause')
            elif k == 'next': pyautogui.press('nexttrack')
            elif k == 'volup': pyautogui.press('volumeup')
            elif k == 'voldown': pyautogui.press('volumedown')
            elif k == 'enter': pyautogui.press('enter')
            self.send_response(200); self.end_headers(); self.wfile.write(b"OK")

        elif parsed.path == '/tv':
            cmd = params.get('c', [''])[0]
            adb_map = {'up': 19, 'down': 20, 'left': 21, 'right': 22, 'ok': 23, 'back': 4, 'home': 3, 'volup': 24, 'voldown': 25, 'play': 85, 'next': 87, 'power': 26}
            if cmd in adb_map: send_adb_key(adb_map[cmd])
            self.send_response(200); self.end_headers(); self.wfile.write(b"OK")

class ThreadedTCPServer(socketserver.ThreadingMixIn, socketserver.TCPServer):
    allow_reuse_address = True

with ThreadedTCPServer(("", 8080), Handler) as httpd:
    print("CYD Persistent Stream Server dang chay tai cong 8080...")
    httpd.serve_forever()
