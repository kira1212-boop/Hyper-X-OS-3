#include <string>
#include <vector>

extern "C" {
    int is_ad_url(const char* url) {
        std::string u(url);
        std::vector<std::string> blocked = {
            "doubleclick.net", "googlesyndication.com", "googleadservices.com",
            "adservice.google", "://youtube.com", "://youtube.com",
            "ads.", "/ads/", "tracker", "analytics", "telemetry"
        };
        for (const auto& b : blocked) {
            if (u.find(b) != std::string::npos) return 1;
        }
        return 0;
    }
}
