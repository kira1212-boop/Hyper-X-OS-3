#include <stdint.h>
#include <stddef.h>

extern "C" void* rust_kmalloc(size_t size);

struct HxFileEntry {
    bool used;
    bool is_dir;
    char* name;
    char* content;
};

#define MAX_HX_FILES 16
static HxFileEntry* fs_entries = nullptr;

static void str_copy(char* dst, const char* src, int max_len) {
    int i = 0;
    for (; i < max_len - 1 && *(src + i) != '\0'; i++) {
        *(dst + i) = *(src + i);
    }
    *(dst + i) = '\0';
}

extern "C" int hxfs_add_entry(const char* name, const char* content, bool is_dir) {
    if (!fs_entries) {
        fs_entries = (HxFileEntry*)rust_kmalloc(sizeof(HxFileEntry) * MAX_HX_FILES);
        for (int i = 0; i < MAX_HX_FILES; i++) {
            (fs_entries + i)->used = false;
        }
        hxfs_add_entry("SYSTEM", "DIR", true);
        hxfs_add_entry("README.DOC", "WELCOME TO HXOS3", false);
    }

    for (int i = 0; i < MAX_HX_FILES; i++) {
        HxFileEntry* e = fs_entries + i;
        if (!e->used) {
            e->used = true;
            e->is_dir = is_dir;
            e->name = (char*)rust_kmalloc(24);
            e->content = (char*)rust_kmalloc(128);
            str_copy(e->name, name, 24);
            str_copy(e->content, content, 128);
            return i;
        }
    }
    return -1;
}

int hxfs_get_count() {
    if (!fs_entries) hxfs_add_entry("INIT.LOG", "HXFS2.0 OK", false);
    int c = 0;
    for (int i = 0; i < MAX_HX_FILES; i++) {
        if ((fs_entries + i)->used) c++;
    }
    return c;
}

const char* hxfs_get_name(int index) {
    if (!fs_entries) hxfs_add_entry("INIT.LOG", "HXFS2.0 OK", false);
    int seen = 0;
    for (int i = 0; i < MAX_HX_FILES; i++) {
        if ((fs_entries + i)->used) {
            if (seen == index) return (fs_entries + i)->name;
            seen++;
        }
    }
    return "";
}

const char* hxfs_get_content(int index) {
    if (!fs_entries) hxfs_add_entry("INIT.LOG", "HXFS2.0 OK", false);
    int seen = 0;
    for (int i = 0; i < MAX_HX_FILES; i++) {
        if ((fs_entries + i)->used) {
            if (seen == index) return (fs_entries + i)->content;
            seen++;
        }
    }
    return "";
}

void hxfs_del(int idx) { if (fs_entries && idx > 0 && idx < 16) fs_entries[idx].used = false; }
void hxfs_delete_index(int idx) { hxfs_del(idx); }
