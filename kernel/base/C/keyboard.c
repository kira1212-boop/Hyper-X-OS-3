#include <stdint.h>
extern int32_t asm_kbd_poll_raw(void);
static int kbd_layout = 0, shift = 0, caps = 0, ctrl = 0;

static const char us[60] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=','\b','\t',
    'q','w','e','r','t','y','u','i','o','p','[',']','\n',0,'a','s',
    'd','f','g','h','j','k','l',';','\'','`',0,'\\','z','x','c','v',
    'b','n','m',',','.','/',0,'*',0,' '
};
static const char sh[60] = {
    0,27,'!','@','#','$','%','^','&','*','(',')','_','+','\b','\t',
    'Q','W','E','R','T','Y','U','I','O','P','{','}','\n',0,'A','S',
    'D','F','G','H','J','K','L',':','"','~',0,'|','Z','X','C','V',
    'B','N','M','<','>','?',0,'*',0,' '
};

void c_kbd_set_layout(int id) { kbd_layout = id & 3; }
const char* c_kbd_layout_name(void) {
    if (kbd_layout == 1) return "UK";
    if (kbd_layout == 2) return "FR";
    if (kbd_layout == 3) return "DE";
    return "US";
}

char kernel_keyboard_poll(void) {
    int32_t sc;
    while ((sc = asm_kbd_poll_raw()) >= 0) {
    uint8_t c = (uint8_t)sc;
    if (c == 0x2A || c == 0x36) { shift = 1; continue; }
    if (c == 0xAA || c == 0xB6) { shift = 0; continue; }
    if (c == 0x1D) { ctrl = 1; continue; }
    if (c == 0x9D) { ctrl = 0; continue; }
    if (c == 0x3A) { caps = !caps; continue; }
    if (c == 0x58) { kbd_layout = (kbd_layout + 1) & 3; continue; }
    if ((c & 0x80) || c >= 58) continue;

    char ch = shift ? sh[c] : us[c];
    if (kbd_layout == 1 && shift && ch == '@') ch = '"';
    if (kbd_layout == 2) { if (ch=='q') ch='a'; else if (ch=='a') ch='q'; else if (ch=='w') ch='z'; else if (ch=='z') ch='w'; }
    if (kbd_layout == 3) { if (ch=='y') ch='z'; else if (ch=='z') ch='y'; }
    if (caps && ch >= 'a' && ch <= 'z') ch -= 32;
    if (ctrl && ch >= 'a' && ch <= 'z') c = (char)(ch - 'a' + 1);
    return ch;
}
    return 0;
}
