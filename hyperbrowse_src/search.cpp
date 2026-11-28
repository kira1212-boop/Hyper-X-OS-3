#include <cstdio>
#include <string>
#include <set>

static std::string url_encode(const std::string& s) {
    const char* digits = "0123456789ABCDEF";
    std::string out;
    for (unsigned char c : s) {
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += c;
        else if (c == ' ') out += '+';
        else { out += '%'; out += digits[c >> 4]; out += digits[c & 0x0F]; }
    }
    return out;
}

extern "C" const char* yt_search_html(const char* query) {
    static std::string html_out;
    std::string q(query ? query : "");
    std::string cmd = "curl -sA \"Mozilla/5.0\" \"https://youtube.com" + url_encode(q) + "\"";
    
    FILE* pipe = popen(cmd.c_str(), "r");
    std::string raw;
    if (pipe) {
        int ch;
        while ((ch = fgetc(pipe)) != EOF) raw += static_cast<char>(ch);
        pclose(pipe);
    }

    html_out = "<body style='background:#87ad34;color:#1b2a09;font:13px monospace;max-width:860px;margin:20px auto;padding:14px'>";
    html_out += "<h2 style='border-bottom:2px solid #1b2a09;padding-bottom:6px'>▶ HYPERROOT C++ YOUTUBE SEARCH: " + q + "</h2>";

    std::set<std::string> seen;
    size_t pos = 0;
    while ((pos = raw.find("\"videoId\":\"", pos)) != std::string::npos && seen.size() < 12) {
        pos += 11;
        if (pos + 11 >= raw.size()) break;
        std::string vid = raw.substr(pos, 11);
        if (seen.count(vid)) continue;

        size_t tpos = raw.find("\"title\":{\"runs\":[{\"text\":\"", pos);
        if (tpos == std::string::npos || tpos - pos > 1500) continue;
        tpos += 26;
        size_t tend = raw.find("\"", tpos);
        if (tend == std::string::npos) continue;
        std::string title = raw.substr(tpos, tend - tpos);

        seen.insert(vid);
        std::string link = "https://youtube.com" + vid;
        std::string thumb = "https://ytimg.com" + vid + "/mqdefault.jpg";

        html_out += "<div style='display:flex;gap:12px;border:2px solid #1b2a09;padding:8px;margin-bottom:10px;align-items:center'>";
        html_out += "<a href='" + link + "'><img src='" + thumb + "' width='160' height='90' style='border:2px solid #1b2a09'></a>";
        html_out += "<div><a href='" + link + "' style='color:#1b2a09;font-size:15px;font-weight:bold'>" + title + "</a><br><small>" + link + "</small></div></div>";
    }

    if (seen.empty()) html_out += "<p>No videos parsed. Check your connection.</p>";
    html_out += "</body>";
    return html_out.c_str();
}
