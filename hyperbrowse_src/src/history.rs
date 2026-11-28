use std::fs;

const FILE: &str = "../hyperroot_history.json";

pub fn add(url: &str) {
    if url.starts_with("about:") || url.starts_with("data:") || url.is_empty() {
        return;
    }
    let raw = fs::read_to_string(FILE).unwrap_or_else(|_| "[]".into());
    let mut items: Vec<String> = raw
        .trim_matches(|c| c == '[' || c == ']')
        .split(',')
        .map(|s| s.trim().trim_matches('"').to_string())
        .filter(|s| !s.is_empty() && s != url)
        .collect();
    items.push(url.replace('"', ""));
    if items.len() > 60 {
        items.drain(0..items.len() - 60);
    }
    let json = format!(
        "[{}]",
        items.iter().map(|u| format!("\"{}\"", u)).collect::<Vec<_>>().join(",")
    );
    let _ = fs::write(FILE, json);
}

pub fn render_page() -> String {
    let raw = fs::read_to_string(FILE).unwrap_or_else(|_| "[]".into());
    let bytes = raw.len();
    let list: String = raw
        .trim_matches(|c| c == '[' || c == ']')
        .split(',')
        .map(|s| s.trim().trim_matches('"'))
        .filter(|s| !s.is_empty())
        .rev()
        .map(|u| format!("<li style='margin:6px 0'><a href='{}' style='color:#1b2a09'>{}</a></li>", u, u))
        .collect();
    format!(
        "<body style='background:#87ad34;color:#1b2a09;font:13px monospace;padding:20px'>\
         <h2 style='border-bottom:2px solid #1b2a09'>📜 HYPERROOT JSON HISTORY ({} bytes / Max 60 URLs)</h2>\
         <ul>{}</ul></body>",
        bytes,
        if list.is_empty() { "<li>No history recorded yet.</li>".into() } else { list }
    )
}
