#include <stdint.h>
#include <stddef.h>

extern "C" void* rust_kmalloc(size_t size);
extern "C" size_t rust_fs_register_dir();

struct HXDirectory {
    char name[32];
    uint32_t id;
};

extern "C" HXDirectory* cpp_create_directory(const char* name) {
    HXDirectory* dir = (HXDirectory*)rust_kmalloc(sizeof(HXDirectory));
    if (!dir) return nullptr;

    for (int i = 0; i < 31 && name[i] != '\0'; i++) {
        dir->name[i] = name[i];
        dir->name[i + 1] = '\0';
    }
    dir->id = (uint32_t)rust_fs_register_dir();
    return dir;
}
