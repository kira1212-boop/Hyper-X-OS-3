/* HyperROOT v0.10 Universal Responsive GUI (Win95+ GDI & Linux/Unix GTK3) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
  #include <windows.h>
  #include <winsock.h>
  #pragma comment(lib, "wsock32.lib")
  #pragma comment(lib, "user32.lib")
  #pragma comment(lib, "gdi32.lib")
  #define CLOSE_SOCK closesocket
#else
  #include <unistd.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <netdb.h>
  #include <gtk/gtk.h>
  #define CLOSE_SOCK close
#endif

static char g_buf;
static char g_out;

void strip_tags(const char *in, char *out, int max_len) {
    int tag = 0, j = 0, i = 0;
    while (in[i] && j < max_len - 1) {
        if (in[i] == '<') tag = 1;
        else if (in[i] == '>') { tag = 0; if (j > 0 && out[j-1] != '\n') out[j++] = ' '; }
        else if (!tag) out[j++] = in[i];
        i++;
    }
    out[j] = '\0';
}

const char* query_gateway(const char *host, const char *q) {
    struct sockaddr_in addr;
    struct hostent *he;
    int sock, n, tot = 0;
    char req, enc;
    int ei = 0, qi = 0;

    while (q[qi] && ei < 480) {
        if (q[qi] == ' ') enc[ei++] = '+';
        else enc[ei++] = q[qi];
        qi++;
    }
    enc[ei] = '\0';

#ifdef _WIN32
    WSADATA wsa; WSAStartup(MAKEWORD(1, 1), &wsa);
#endif
    he = gethostbyname(host);
    if (!he) return "Error: Gateway host not found.";

    sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8000);
    memcpy(&addr.sin_addr, he->h_addr_list, he->h_length);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        CLOSE_SOCK(sock);
        return "Error: Start PHP gateway (php -S 0.0.0.0:8000) first.";
    }

    sprintf(req, "GET /index.php?m=web&q=%s HTTP/1.0\r\nHost: %s\r\n\r\n", enc, host);
    send(sock, req, (int)strlen(req), 0);
    while ((n = recv(sock, g_buf + tot, sizeof(g_buf) - tot - 1, 0)) > 0) {
        tot += n;
        if (tot >= (int)sizeof(g_buf) - 1) break;
    }
    g_buf[tot] = '\0';
    CLOSE_SOCK(sock);
#ifdef _WIN32
    WSACleanup();
#endif
    strip_tags(g_buf, g_out, sizeof(g_out));
    return g_out;
}

#ifdef _WIN32
HWND hEdit, hBtn, hView;
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_CREATE) {
        hEdit = CreateWindowA("EDIT", "youtube", WS_CHILD|WS_VISIBLE|WS_BORDER|ES_AUTOHSCROLL, 0,0,0,0, hwnd, (HMENU)1, NULL, NULL);
        hBtn  = CreateWindowA("BUTTON", "GO", WS_CHILD|WS_VISIBLE|BS_PUSHBUTTON, 0,0,0,0, hwnd, (HMENU)2, NULL, NULL);
        hView = CreateWindowA("EDIT", "HyperROOT v0.10 Ready (Auto-Scaling Win95+ GUI)", WS_CHILD|WS_VISIBLE|WS_BORDER|WS_VSCROLL|ES_MULTILINE|ES_READONLY, 0,0,0,0, hwnd, (HMENU)3, NULL, NULL);
    } else if (msg == WM_SIZE) {
        int w = LOWORD(lp), h = HIWORD(lp);
        int bh = (h / 14 < 26) ? 26 : (h / 14 > 44 ? 44 : h / 14);
        int bw = (w / 6 < 55) ? 55 : (w / 6 > 110 ? 110 : w / 6);
        MoveWindow(hEdit, 6, 6, w - bw - 18, bh, TRUE);
        MoveWindow(hBtn, w - bw - 6, 6, bw, bh, TRUE);
        MoveWindow(hView, 6, bh + 12, w - 12, h - bh - 18, TRUE);
    } else if (msg == WM_COMMAND && LOWORD(wp) == 2) {
        char q; GetWindowTextA(hEdit, q, sizeof(q));
        SetWindowTextA(hView, query_gateway("127.0.0.1", q));
    } else if (msg == WM_DESTROY) PostQuitMessage(0);
    return DefWindowProcA(hwnd, msg, wp, lp);
}
int WINAPI WinMain(HINSTANCE hi, HINSTANCE hp, LPSTR cmd, int show) {
    WNDCLASSA wc = {0}; wc.lpfnWndProc = WndProc; wc.hInstance = hi; wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1); wc.lpszClassName = "HR95";
    RegisterClassA(&wc);
    HWND hw = CreateWindowA("HR95", "HyperROOT v0.10 [Universal Win95+ GUI]", WS_OVERLAPPEDWINDOW|WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT, 640, 480, NULL, NULL, hi, NULL);
    MSG m; while (GetMessage(&m, NULL, 0, 0)) { TranslateMessage(&m); DispatchMessage(&m); }
    return 0;
}
#else
static GtkWidget *entry, *tview;
static void on_go(GtkWidget *w, gpointer d) {
    (void)w; (void)d;
    const char *res = query_gateway("127.0.0.1", gtk_entry_get_text(GTK_ENTRY(entry)));
    gtk_text_buffer_set_text(gtk_text_view_get_buffer(GTK_TEXT_VIEW(tview)), res, -1);
}
int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    GtkWidget *win = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(win), "HyperROOT v0.10 [Universal Responsive GUI]");
    gtk_window_set_default_size(GTK_WINDOW(win), 800, 520);
    g_signal_connect(win, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vb = gtk_box_new(GTK_ORIENTATION_VERTICAL, 6);
    GtkWidget *hb = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 6);
    gtk_container_set_border_width(GTK_CONTAINER(vb), 8);

    entry = gtk_entry_new(); gtk_entry_set_text(GTK_ENTRY(entry), "youtube");
    GtkWidget *btn = gtk_button_new_with_label("Search / GO");
    g_signal_connect(btn, "clicked", G_CALLBACK(on_go), NULL);
    g_signal_connect(entry, "activate", G_CALLBACK(on_go), NULL);

    gtk_box_pack_start(GTK_BOX(hb), entry, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(hb), btn, FALSE, FALSE, 0);

    GtkWidget *scr = gtk_scrolled_window_new(NULL, NULL);
    tview = gtk_text_view_new();
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(tview), GTK_WRAP_WORD_CHAR);
    gtk_text_view_set_editable(GTK_TEXT_VIEW(tview), FALSE);
    gtk_container_add(GTK_CONTAINER(scr), tview);

    gtk_box_pack_start(GTK_BOX(vb), hb, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(vb), scr, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(win), vb);
    gtk_widget_show_all(win);
    gtk_main();
    return 0;
}
#endif
