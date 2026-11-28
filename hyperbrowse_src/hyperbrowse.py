import ctypes, json, os, subprocess, urllib.parse, webview

c_lib = ctypes.CDLL("./url_validator.so")
rust_lib = ctypes.CDLL("./libsanitizer.so")
ad_lib = ctypes.CDLL("./adblocker.so")
c_lib.is_valid_protocol.restype, rust_lib.clean_query.restype, ad_lib.is_ad_url.restype = ctypes.c_int, ctypes.c_char_p, ctypes.c_int

HOME = "http://localhost:8000/index.php"
DATA_FILE = "hyperbrowse_school_profile.json"

class HyperAPI:
    def __init__(self):
        self.ads = 0
        self.profile = self.load_json()

    def load_json(self):
        default = {
            "bg": "#87ad34", "fg": "#1b2a09",
            "bookmarks": [
                {"name": "Home", "url": HOME},
                {"name": "YT", "url": "https://youtube.com"},
                {"name": "Games", "url": "https://poki.com"},
                {"name": "3D Cube", "url": "https://webgl.org"}
            ],
            "news": [{"title": "Nokia Mode Active!", "url": HOME}, {"title": "Offline JSON Sync Ready", "url": HOME}]
        }
        if os.path.exists(DATA_FILE):
            try:
                with open(DATA_FILE, "r") as f: return json.load(f)
            except: pass
        with open(DATA_FILE, "w") as f: json.dump(default, f, indent=2)
        return default

    def save_json(self):
        with open(DATA_FILE, "w") as f: json.dump(self.profile, f, indent=2)

    def get_state(self):
        return {"profile": self.profile, "ads": self.ads}

    def set_theme(self, bg, fg):
        self.profile["bg"], self.profile["fg"] = bg, fg
        self.save_json()
        return self.profile

    def add_bookmark(self, name, url):
        if name and url:
            self.profile["bookmarks"].append({"name": name[:14], "url": url})
            self.save_json()
        return self.profile

    def add_news(self, title, url):
        if title:
            u = url if url else HOME
            self.profile["news"].append({"title": title[:26], "url": u})
            self.save_json()
            subprocess.run(["perl", "news.pl", "add", title, u])
        return self.profile

    def navigate(self, raw_input):
        cleaned = rust_lib.clean_query(raw_input.encode()).decode()
        if ad_lib.is_ad_url(cleaned.encode()) == 1:
            self.ads += 1
            return {"blocked": True, "ads": self.ads}
        target = cleaned if c_lib.is_valid_protocol(cleaned.encode()) else (f"https://{cleaned}" if "." in cleaned and " " not in cleaned else f"{HOME}?q={urllib.parse.quote(cleaned)}")
        window.load_url(target)
        return {"blocked": False}

IMMORTAL_BAR_JS = """
(function() {
    function el(tag, props, styles) {
        const node = document.createElement(tag);
        if (props) Object.assign(node, props);
        if (styles) Object.assign(node.style, styles);
        return node;
    }

    function mountNokiaBar() {
        if (document.getElementById('hb-nokia-dock') || !window.pywebview) return;
        window.pywebview.api.get_state().then(state => {
            if (document.getElementById('hb-nokia-dock')) return;
            const p = state.profile;
            document.documentElement.style.marginTop = '88px';

            const dock = el('div', { id: 'hb-nokia-dock' }, {
                position: 'fixed', top: '0', left: '0', right: '0', height: '86px',
                backgroundColor: p.bg, color: p.fg, fontFamily: 'monospace',
                zIndex: '2147483647', borderBottom: '3px solid ' + p.fg,
                boxSizing: 'border-box', padding: '4px 8px',
                display: 'flex', flexDirection: 'column', gap: '4px'
            });

            const btnStyle = {
                backgroundColor: p.fg, color: p.bg, border: '1px solid ' + p.fg,
                fontFamily: 'monospace', fontWeight: 'bold', cursor: 'pointer',
                padding: '2px 6px', fontSize: '11px'
            };

            function makeBtn(label, fn) {
                const b = el('button', { textContent: label }, btnStyle);
                b.onclick = fn;
                return b;
            }

            // Row 1: Navigation + URL + Save JSON
            const r1 = el('div', {}, { display: 'flex', alignItems: 'center', gap: '5px', fontSize: '12px' });
            r1.append(
                el('b', { textContent: '[NOKIA-HB v0.10]' }),
                makeBtn('◄', () => history.back()),
                makeBtn('Home', () => location.href = 'http://localhost:8000/index.php'),
                makeBtn('YT', () => location.href = 'https://youtube.com'),
                makeBtn('Games', () => location.href = 'https://poki.com'),
                makeBtn('3D Cube', () => location.href = 'https://webgl.org')
            );

            const urlIn = el('input', { type: 'text', value: location.href }, {
                flex: '1', backgroundColor: p.bg, color: p.fg, border: '2px solid ' + p.fg,
                fontFamily: 'monospace', fontWeight: 'bold', padding: '2px 6px', fontSize: '12px'
            });
            const go = () => window.pywebview.api.navigate(urlIn.value);
            urlIn.onkeydown = (e) => { if (e.key === 'Enter') go(); };

            r1.append(
                urlIn,
                makeBtn('GO', go),
                makeBtn('★ Save JSON', () => {
                    const name = prompt('Bookmark Name (Offline JSON):');
                    if (name) window.pywebview.api.add_bookmark(name, location.href).then(() => location.reload());
                }),
                el('span', { textContent: '🛡 Ads:' + state.ads })
            );

            // Row 2: Themes + Custom Color Pickers + JSON Bookmarks
            const r2 = el('div', {}, { display: 'flex', alignItems: 'center', gap: '5px', fontSize: '11px' });
            const setTheme = (bg, fg) => window.pywebview.api.set_theme(bg, fg).then(() => location.reload());
            const bgPick = el('input', { type: 'color', value: p.bg, title: 'BG Color' }, { width: '24px', height: '20px', border: 'none' });
            const fgPick = el('input', { type: 'color', value: p.fg, title: 'Text Color' }, { width: '24px', height: '20px', border: 'none' });
            bgPick.onchange = (e) => setTheme(e.target.value, p.fg);
            fgPick.onchange = (e) => setTheme(p.bg, e.target.value);

            r2.append(
                el('span', { textContent: 'Themes:' }),
                makeBtn('Nokia', () => setTheme('#87ad34', '#1b2a09')),
                makeBtn('Matrix', () => setTheme('#000000', '#00ff66')),
                makeBtn('Amber', () => setTheme('#000000', '#ffb000')),
                makeBtn('Cyber', () => setTheme('#0d0221', '#ff00ff')),
                makeBtn('Paper', () => setTheme('#ffffff', '#000000')),
                bgPick, fgPick,
                el('span', { textContent: '| JSON:' })
            );
            p.bookmarks.slice(-5).forEach(b => r2.append(makeBtn(b.name, () => location.href = b.url)));

            // Row 3: Modifiable School News Ticker
            const r3 = el('div', {}, { display: 'flex', alignItems: 'center', gap: '5px', fontSize: '11px' });
            r3.append(makeBtn('+ School News', () => {
                const t = prompt('School News Headline:');
                if (t) {
                    const u = prompt('News URL (leave blank for Home):') || 'http://localhost:8000/index.php';
                    window.pywebview.api.add_news(t, u).then(() => location.reload());
                }
            }));
            p.news.slice(-4).forEach(n => r3.append(makeBtn('📰 ' + n.title, () => location.href = n.url)));

            dock.append(r1, r2, r3);
            document.documentElement.appendChild(dock);
        });
    }

    if (window.pywebview) mountNokiaBar();
    else window.addEventListener('pywebviewready', mountNokiaBar);

    setInterval(() => {
        if (!document.getElementById('hb-nokia-dock')) mountNokiaBar();
        document.querySelectorAll('.ytp-ad-module, ytd-ad-slot-renderer, #masthead-ad').forEach(e => e.style.display = 'none');
        const skip = document.querySelector('.ytp-ad-skip-button, .ytp-skip-ad-button');
        if (skip) skip.click();
        const v = document.querySelector('video');
        if (document.querySelector('.ad-showing') && v && v.duration) v.currentTime = v.duration;
    }, 400);
})();
"""

def on_loaded():
    window.evaluate_js(IMMORTAL_BAR_JS)

if __name__ == "__main__":
    api = HyperAPI()
    window = webview.create_window("HyperBrowse v0.10 [Nokia Edition]", HOME, width=1280, height=800, js_api=api)
    window.events.loaded += on_loaded
    webview.start(debug=True)
