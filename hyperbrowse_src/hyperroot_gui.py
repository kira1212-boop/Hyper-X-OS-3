import ctypes, json, os, subprocess, math, tkinter as tk
from tkinter import scrolledtext

c_3d = ctypes.CDLL("./hyperbrowse_rs/libengine3d.so") if os.path.exists("./hyperbrowse_rs/libengine3d.so") else None
if c_3d: c_3d.render_hyper3d.argtypes = [ctypes.c_double, ctypes.c_double, ctypes.c_int, ctypes.c_int, ctypes.c_uint, ctypes.c_uint, ctypes.POINTER(ctypes.c_uint)]

PAL = ["#87ad34", "#1b2a09"] + [f"#{r:02x}{g:02x}{b:02x}" for r in (0,95,135,175,215,255) for g in (0,95,135,175,215,255) for b in (0,95,135,175,215,255)] + [f"#{i*6:02x}{i*6:02x}{i*6:02x}" for i in range(37)]
DB = "hyperroot_profile.json"

class HyperROOT:
    def __init__(self, r):
        self.r, self.ang = r, 0.4
        self.cfg = json.load(open(DB)) if os.path.exists(DB) else {"bg": 0, "fg": 1, "bm": ["https://wikipedia.org", "https://youtube.com"]}
        r.title("HyperROOT v0.10 [Lightweight Multi-Resolution GUI]")
        r.geometry(f"{int(r.winfo_screenwidth()*0.75)}x{int(r.winfo_screenheight()*0.75)}")
        r.minsize(420, 300)

        # Top Responsive Bar
        t1 = tk.Frame(r, pady=3, padx=4); t1.pack(fill=tk.X)
        for lbl, cmd in [("Home", self.home), ("YT Search", self.yt_search), ("🧊 3D Cube", self.toggle_3d), ("📜 Hist", self.show_hist), ("★ Save", self.save_bm)]:
            tk.Button(t1, text=lbl, font=("Courier", 9, "bold"), command=cmd).pack(side=tk.LEFT, padx=2)
        self.q = tk.Entry(t1, font=("Courier", 10, "bold")); self.q.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=4)
        self.q.bind("<Return>", lambda e: self.search())
        tk.Button(t1, text="GO", font=("Courier", 9, "bold"), command=self.search).pack(side=tk.LEFT)

        # Row 2: 255-Color Sliders + Presets
        t2 = tk.Frame(r, pady=2, padx=4); t2.pack(fill=tk.X)
        for n, b, f in [("Nokia", 0, 1), ("Matrix", 2, 32), ("Amber", 2, 200), ("Paper", 217, 2)]:
            tk.Button(t2, text=n, font=("Courier", 8, "bold"), command=lambda b=b, f=f: self.set_c(b, f)).pack(side=tk.LEFT, padx=2)
        self.sb = tk.Scale(t2, from_=0, to=254, orient=tk.HORIZONTAL, showvalue=0, command=self.paint)
        self.sf = tk.Scale(t2, from_=0, to=254, orient=tk.HORIZONTAL, showvalue=0, command=self.paint)
        self.sb.set(self.cfg["bg"]); self.sf.set(self.cfg["fg"])
        tk.Label(t2, text="BG:", font=("Courier", 8)).pack(side=tk.LEFT); self.sb.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=3)
        tk.Label(t2, text="FG:", font=("Courier", 8)).pack(side=tk.LEFT); self.sf.pack(side=tk.LEFT, fill=tk.X, expand=True, padx=3)

        # Main Auto-Scaling Viewport (Text Reader + Native 3D Canvas)
        self.out = scrolledtext.ScrolledText(r, font=("Courier", 11), wrap=tk.WORD, padx=10, pady=10)
        self.out.pack(fill=tk.BOTH, expand=True)
        self.cv = tk.Canvas(r, highlightthickness=0)
        self.mode_3d = False

        self.ws = [r, t1, t2, self.q, self.out, self.cv]
        self.paint(); self.home()

    def set_c(self, b, f): self.sb.set(b); self.sf.set(f); self.paint()
    def paint(self, _=None):
        bg, fg = PAL[self.sb.get()], PAL[self.sf.get()]
        self.cfg["bg"], self.cfg["fg"] = self.sb.get(), self.sf.get()
        json.dump(self.cfg, open(DB, "w"))
        for w in self.ws:
            try: w.configure(bg=bg, fg=fg, insertbackground=fg)
            except: w.configure(bg=bg)

    def show_text(self, txt):
        if self.mode_3d: self.cv.pack_forget(); self.out.pack(fill=tk.BOTH, expand=True); self.mode_3d = False
        self.out.delete("1.0", tk.END); self.out.insert(tk.END, txt)

    def home(self):
        bms = "\n".join(f"  * {u}" for u in self.cfg["bm"])
        self.show_text(f"=== HYPERROOT v0.10 (UNIVERSAL LIGHTWEIGHT GUI) ===\nFits ANY Resolution (420x300 up to 4K) | Zero WebGL Bloat\n\n[SAVED JSON BOOKMARKS]\n{bms}\n\nType any search query or URL above and press Enter.")

    def search(self):
        term = self.q.get().strip()
        if not term: return
        res = subprocess.getoutput(f'perl search.pl "{term}" web')
        self.show_text(f"=== HYPERROOT RESULTS FOR: {term} ===\n\n{res or 'No results found.'}")

    def yt_search(self):
        term = self.q.get().strip() or "coding music"
        res = subprocess.getoutput(f'curl -sA "Mozilla/5.0" "https://youtube.com/results?search_query={term.replace(" ", "+")}" | grep -oE \'"videoId":"[a-zA-Z0-9_-]{{11}}"\' | head -n 10')
        vids = sorted(set(x.split(":")[1].strip('"') for x in res.splitlines()))
        lines = "\n".join(f"  ▶ https://youtube.com/watch?v={v}" for v in vids)
        self.show_text(f"=== HYPERROOT ZERO-BLOAT YOUTUBE LINKS ({term}) ===\n\n{lines or 'Offline or no videos found.'}")

    def show_hist(self):
        h = open("hyperroot_history.json").read() if os.path.exists("hyperroot_history.json") else "[]"
        self.show_text(f"=== COMPACT JSON HISTORY ({len(h)} bytes) ===\n\n{h}")

    def save_bm(self):
        u = self.q.get().strip()
        if u and u not in self.cfg["bm"]: self.cfg["bm"].append(u); self.paint(); self.home()

    def toggle_3d(self):
        if not self.mode_3d:
            self.out.pack_forget(); self.cv.pack(fill=tk.BOTH, expand=True); self.mode_3d = True
            self.draw_3d()
        else: self.home()

    def draw_3d(self):
        if not self.mode_3d: return
        self.cv.delete("all")
        w, h = max(100, self.cv.winfo_width()), max(100, self.cv.winfo_height())
        fg = PAL[self.sf.get()]
        verts = [(-1,-1,-1),(1,-1,-1),(1,1,-1),(-1,1,-1),(-1,-1,1),(1,-1,1),(1,1,1),(-1,1,1)]
        pts = []
        c, s, sc = math.cos(self.ang), math.sin(self.ang), min(w, h) * 0.25
        for x, y, z in verts:
            x1, z1 = x*c + z*s, -x*s + z*c
            y1, z2 = y*c - z1*s, y*s + z1*c
            f = 3.5 / (3.5 + z2)
            pts.append((w/2 + x1*sc*f, h/2 + y1*sc*f))
        for a, b in [(0,1),(1,2),(2,3),(3,0),(4,5),(5,6),(6,7),(7,4),(0,4),(1,5),(2,6),(3,7)]:
            self.cv.create_line(pts[a][0], pts[a][1], pts[b][0], pts[b][1], fill=fg, width=3)
        self.cv.create_text(w/2, 24, text=f"HYPERROOT 3D WIREFRAME ({w}x{h} Auto-Fit)", fill=fg, font=("Courier", 12, "bold"))
        self.ang += 0.04
        self.r.after(16, self.draw_3d)

if __name__ == "__main__":
    root = tk.Tk()
    HyperROOT(root)
    root.mainloop()
