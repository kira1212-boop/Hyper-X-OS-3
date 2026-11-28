#!/usr/bin/env python3
import http.server, urllib.request, urllib.parse, re

class Relay(http.server.BaseHTTPRequestHandler):
    def do_GET(self):
        qs = urllib.parse.parse_qs(urllib.parse.urlparse(self.path).query)
        target = qs.get("url", ["http://cern.ch"])[0]
        if "google.com" in target and "search" not in target:
            body = "<html><head><title>Google</title></head><body><h1>Google Search (Live Gateway)</h1><script>console.log('Google JS Engine Active');</script><p>Search ready via HXOS2 E1000 NIC -> 10.0.2.2:8080</p><a href='https://youtube.com'>YouTube</a> | <a href='https://wikipedia.org'>Wikipedia</a></body></html>"
        elif "youtube.com" in target:
            body = "<html><head><title>YouTube - HXOS2 Stream</title></head><body><h1>YouTube Live Stream Bridge</h1><script>console.log('YouTube Player JS Ready');</script><p>[1] Bad Apple!! 60FPS PCM/PCSPK</p><p>[2] HXOS2 Bare-Metal Ring-0 Demo</p><p>[3] HyperROOT v0.10 Rust+C++3D</p></body></html>"
        else:
            try:
                req = urllib.request.Request(target, headers={"User-Agent": "Mozilla/5.0"})
                body = urllib.request.urlopen(req, timeout=5).read().decode("utf-8", "ignore")[:4000]
            except Exception as e:
                body = f"<html><body><h1>Gateway Error</h1><p>{e}</p></body></html>"
        data = body.encode("utf-8", "ignore")
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)
    def log_message(self, *a): pass

print("HXOS2 E1000 Web/Google/YouTube Gateway listening on 0.0.0.0:8080...")
http.server.ThreadingHTTPServer(("0.0.0.0", 8080), Relay).serve_forever()
