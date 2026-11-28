#include <stdint.h>
#include <stddef.h>

extern "C" void* rust_kmalloc(size_t size);
extern "C" size_t rust_fs_register_file();

struct HXFile {
    char name[32];
    uint32_t size;
    uint8_t* data;
};

extern "C" HXFile* cpp_create_file(const char* name, uint32_t size) {
    HXFile* file = (HXFile*)rust_kmalloc(sizeof(HXFile));
    if (!file) return nullptr;

    for (int i = 0; i < 31 && name[i] != '\0'; i++) {
        file->name[i] = name[i];
        file->name[i + 1] = '\0';
    }
    file->size = size;
    file->data = (uint8_t*)rust_kmalloc(size);
    rust_fs_register_file();
    return file;
}
