#include <string>
#include <cstring>

extern "C" {
    const char* strip_html(const char* raw_html) {
        static std::string result;
        result.clear();
        bool in_tag = false;
        bool in_script = false;

        std::string html(raw_html);
        for (size_t i = 0; i < html.length(); ++i) {
            if (html.substr(i, 7) == "<script" || html.substr(i, 6) == "<style") {
                in_script = true;
            }
            if (html.substr(i, 9) == "</script>" || html.substr(i, 8) == "</style>") {
                in_script = false;
            }
            if (html[i] == '<') {
                in_tag = true;
            } else if (html[i] == '>') {
                in_tag = false;
            } else if (!in_tag && !in_script) {
                result += html[i];
            }
        }
        return result.c_str();
    }
}
