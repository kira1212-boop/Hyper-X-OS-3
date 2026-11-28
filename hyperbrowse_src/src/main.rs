mod history;
use gtk::prelude::*; use gtk::{cairo, gdk, glib, Box as GBox, Button, DrawingArea, Entry, Label, Notebook, Orientation, Scale, Stack, Window, WindowType};
use std::{cell::RefCell, ffi::{CStr, CString}, fs, os::raw::c_char, process::Command, rc::Rc, time::Duration};
use webkit2gtk::{LoadEvent, SettingsExt, WebView, WebViewExt};

#[link(name = "engine3d")] extern "C" { fn render_hyper3d(ax: f64, ay: f64, w: i32, h: i32, bg: u32, fg: u32, fb: *mut u32); }
#[link(name = "ytsearch")] extern "C" { fn yt_search_html(query: *const c_char) -> *const c_char; }
const AD_JS: &str = "setInterval(()=>{document.querySelectorAll('.ytp-ad-module,ytd-ad-slot-renderer,#masthead-ad').forEach(e=>e.remove());let s=document.querySelector('.ytp-ad-skip-button');if(s)s.click();let v=document.querySelector('video');if(document.querySelector('.ad-showing')&&v&&v.duration)v.currentTime=v.duration;},400);";

fn pal(i: usize) -> (u32, String) {
    let (r,g,b) = if i==0 {(0x87,0xad,0x34)} else if i==1 {(0x1b,0x2a,0x09)} else if i<218 {let s=Vec::from([0u8,95,135,175,215,255]); let k=i-2; (s[(k/36)%6],s[(k/6)%6],s[k%6])} else {let v=(((i-218)*6).min(255)) as u8; (v,v,v)};
    (0xFF000000 | ((r as u32)<<16) | ((g as u32)<<8) | (b as u32), format!("#{:02x}{:02x}{:02x}",r,g,b))
}

fn spawn_tab(nb: &Notebook, home: &str, url_bar: &Entry, st: &Stack) -> WebView {
    let w = WebView::new();
    if let Some(s) = WebViewExt::settings(&w) { s.set_enable_webgl(false); s.set_enable_javascript(true); s.set_enable_developer_extras(true); s.set_user_agent(Some("Mozilla/5.0 (X11; Linux x86_64; rv:130.0) Gecko/20100101 Firefox/130.0")); }
    w.load_uri(home);
    let (hdr, lbl, cls) = (GBox::new(Orientation::Horizontal, 4), Label::new(Some("Tab")), Button::with_label("×"));
    hdr.add(&lbl); hdr.add(&cls); hdr.show_all();
    nb.set_current_page(Some(nb.append_page(&w, Some(&hdr)))); w.show();
    let (nc, wc) = (nb.clone(), w.clone()); cls.connect_clicked(move |_| { if nc.n_pages() > 1 { if let Some(p) = nc.page_num(&wc) { nc.remove_page(Some(p)); } } });
    let (uc, lc, sc) = (url_bar.clone(), lbl.clone(), st.clone());
    w.connect_load_changed(move |wv, e| {
        if e == LoadEvent::Committed { sc.set_visible_child_name("w"); if let Some(u) = wv.uri() { let us = u.as_str(); uc.set_text(us); history::add(us); let h = us.split('/').nth(2).unwrap_or("Tab"); lc.set_text(&h[..h.len().min(12)]); } }
        if e == LoadEvent::Finished { wv.run_javascript(AD_JS, None::<&gtk::gio::Cancellable>, |_| {}); }
    });
    w
}
fn main() {
    gtk::init().unwrap();
    let home = ["http://", "localhost:8000/index.php"].concat();
    let win = Window::new(WindowType::Toplevel); win.set_title("HyperROOT v0.10 [history.rs + search.cpp + C++ 3D]"); win.set_default_size(1240, 780);
    let (vb, b1, b2, st) = (GBox::new(Orientation::Vertical, 2), GBox::new(Orientation::Horizontal, 3), GBox::new(Orientation::Horizontal, 3), Stack::new());
    let (nb, url) = (Notebook::new(), Entry::new()); nb.set_scrollable(true); url.set_text(&home); url.set_hexpand(true);
    spawn_tab(&nb, &home, &url, &st);
    let cw = { let n = nb.clone(); move || n.nth_page(n.current_page()).and_then(|w| w.downcast::<WebView>().ok()) };

    let (c3d, ang, thm, buf) = (DrawingArea::new(), Rc::new(RefCell::new((0.5f64, 0.4f64))), Rc::new(RefCell::new((0usize, 1usize))), Rc::new(RefCell::new(Vec::<u32>::new())));
    let (ad, td, bd) = (ang.clone(), thm.clone(), buf.clone());
    c3d.connect_draw(move |da, cr| {
        let (w, h, (bi, fi), (ax, ay)) = (da.allocated_width(), da.allocated_height(), *td.borrow(), *ad.borrow());
        if w > 0 && h > 0 { let mut fb = bd.borrow_mut(); fb.resize((w*h) as usize, 0); unsafe { render_hyper3d(ax, ay, w, h, pal(bi).0, pal(fi).0, fb.as_mut_ptr()); } let bytes: &[u8] = unsafe { std::slice::from_raw_parts(fb.as_ptr() as *const u8, fb.len()*4) }; if let Ok(s) = cairo::ImageSurface::create_for_data(bytes.to_vec(), cairo::Format::ARgb32, w, h, w*4) { let _ = cr.set_source_surface(&s, 0.0, 0.0); let _ = cr.paint(); } }
        glib::Propagation::Proceed
    });
    let (at, ct) = (ang.clone(), c3d.clone()); glib::timeout_add_local(Duration::from_millis(16), move || { let mut a = at.borrow_mut(); a.0 += 0.035; a.1 += 0.025; ct.queue_draw(); glib::ControlFlow::Continue });
    st.add_named(&nb, "w"); st.add_named(&c3d, "3");

    let mk = |l: &str| Button::with_label(l);
    let (bk, hm, nt, yt, gm, cu, go, sv, hs, nw, cf) = (mk("◄"), mk("Home"), mk("+Tab"), mk("YT"), mk("Games"), mk("🧊3D"), mk("GO"), mk("★JSON"), mk("📜Hist"), mk("📰News"), mk("⚙500"));
    let (s, c) = (st.clone(), cw.clone()); bk.connect_clicked(move |_| { s.set_visible_child_name("w"); if let Some(w) = c() { w.go_back(); } });
    let (s, c, h) = (st.clone(), cw.clone(), home.clone()); hm.connect_clicked(move |_| { s.set_visible_child_name("w"); if let Some(w) = c() { w.load_uri(&h); } });
    let (s, n, h, u) = (st.clone(), nb.clone(), home.clone(), url.clone()); nt.connect_clicked(move |_| { s.set_visible_child_name("w"); spawn_tab(&n, &h, &u, &s); });
    let (s, c) = (st.clone(), cw.clone()); yt.connect_clicked(move |_| { s.set_visible_child_name("w"); if let Some(w) = c() { let cq = CString::new("coding music").unwrap(); let html = unsafe { CStr::from_ptr(yt_search_html(cq.as_ptr())).to_string_lossy().into_owned() }; w.load_html(&html, Some("https://youtube.com")); } });
    let (s, c) = (st.clone(), cw.clone()); gm.connect_clicked(move |_| { s.set_visible_child_name("w"); if let Some(w) = c() { w.load_uri(&["https://","poki.com"].concat()); } });
    let (s, u) = (st.clone(), url.clone()); cu.connect_clicked(move |_| { u.set_text("hyperroot3d://engine"); s.set_visible_child_name("3"); });
    let (s, c) = (st.clone(), cw.clone()); hs.connect_clicked(move |_| { s.set_visible_child_name("w"); if let Some(w) = c() { w.load_html(&history::render_page(), None); } });
    let (s, c) = (st.clone(), cw.clone()); nw.connect_clicked(move |_| { s.set_visible_child_name("w"); let o: String = Command::new("perl").args(["../news.pl","list"]).output().map(|x| String::from_utf8_lossy(&x.stdout).into()).unwrap_or_default(); if let Some(w) = c() { w.load_html(&format!("<pre>{}</pre>",o), None); } });
    let (s, c) = (st.clone(), cw.clone()); cf.connect_clicked(move |_| { s.set_visible_child_name("w"); let l: String = (1..=500).map(|i| format!("linux.hyperroot.flag_{:03}=1\n",i)).collect(); if let Some(w) = c() { w.load_html(&format!("<pre>{}</pre>",l), None); } });

    let nav = { let (s, c, u) = (st.clone(), cw.clone(), url.clone()); move || { let q = u.text().to_string(); if q == "hyperroot3d://engine" { s.set_visible_child_name("3"); return; } s.set_visible_child_name("w"); if let Some(w) = c() { if q.starts_with("yt ") { let cq = CString::new(&q[3..]).unwrap_or_default(); let html = unsafe { CStr::from_ptr(yt_search_html(cq.as_ptr())).to_string_lossy().into_owned() }; w.load_html(&html, Some("https://youtube.com")); } else { w.load_uri(&if q.starts_with("http") {q} else if q.contains('.') {format!("https://{q}")} else {format!("http://localhost:8000/index.php?m=web&q={}",q.replace(' ',"+"))}); } } }};
    let ng = nav.clone(); go.connect_clicked(move |_| ng()); url.connect_activate(move |_| nav());
    let ub = url.clone(); sv.connect_clicked(move |_| { let _ = fs::write("../hyperbrowse_school_profile.json", format!("{{\"bm\":\"{}\"}}", ub.text())); });

    for x in [&bk,&hm,&nt,&yt,&gm,&cu] { b1.add(x); } b1.add(&url); for x in [&go,&sv,&hs,&nw,&cf] { b1.add(x); }
    let css = gtk::CssProvider::new(); gtk::StyleContext::add_provider_for_screen(&gdk::Screen::default().unwrap(), &css, 800);
    let (sb, sf) = (Scale::with_range(Orientation::Horizontal, 0.0, 254.0, 1.0), Scale::with_range(Orientation::Horizontal, 0.0, 254.0, 1.0));
    sb.set_width_request(110); sf.set_width_request(110); sb.set_value(0.0); sf.set_value(1.0);
    let paint = { let (cs,b,f,t,c) = (css.clone(), sb.clone(), sf.clone(), thm.clone(), cw.clone()); move || { let (bi,fi) = (b.value() as usize, f.value() as usize); *t.borrow_mut() = (bi,fi); let _ = cs.load_from_data(format!("window,box,entry,button,notebook{{background:{};color:{};font:11px monospace}}", pal(bi).1, pal(fi).1).as_bytes()); if let Some(w) = c() { w.run_javascript(&format!("if(typeof setHBColors==='function')setHBColors('{}','{}');", pal(bi).1, pal(fi).1), None::<&gtk::gio::Cancellable>, |_| {}); } }};
    paint(); let p1 = paint.clone(); sb.connect_value_changed(move |_| p1()); let p2 = paint.clone(); sf.connect_value_changed(move |_| p2());
    b2.add(&sb); b2.add(&sf);

    vb.pack_start(&b1, false, false, 0); vb.pack_start(&b2, false, false, 0); vb.pack_start(&st, true, true, 0);
    win.add(&vb); win.connect_delete_event(|_,_| { gtk::main_quit(); glib::Propagation::Stop }); win.show_all(); gtk::main();
}
