#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif

namespace dict_mmap {

/*
 * mmap 文件加载
 * 参考大鹏输入法的 ime_filemap.h，简化为词典数据加载
 */

void* map_file(const char* path, size_t* size_out) {
    if (!path || !size_out) return nullptr;
    
#ifdef _WIN32
    // Windows: 使用 CreateFileMapping
    HANDLE hFile = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, nullptr, 
                               OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) return nullptr;
    
    LARGE_INTEGER liFileSize;
    if (!GetFileSizeEx(hFile, &liFileSize)) {
        CloseHandle(hFile);
        return nullptr;
    }
    
    HANDLE hMap = CreateFileMappingA(hFile, nullptr, PAGE_READONLY, 
                                     liFileSize.HighPart, liFileSize.LowPart, nullptr);
    if (!hMap) {
        CloseHandle(hFile);
        return nullptr;
    }
    
    void* ptr = MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(hMap);
    CloseHandle(hFile);
    
    if (ptr) {
        *size_out = liFileSize.QuadPart;
    }
    
    return ptr;
#else
    // Unix: 使用 mmap
    int fd = open(path, O_RDONLY);
    if (fd < 0) return nullptr;
    
    struct stat sb;
    if (fstat(fd, &sb) < 0) {
        close(fd);
        return nullptr;
    }
    
    void* ptr = mmap(nullptr, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    close(fd);
    
    if (ptr == MAP_FAILED) return nullptr;
    
    *size_out = sb.st_size;
    return ptr;
#endif
}

void unmap_file(void* ptr, size_t size) {
    if (!ptr || size == 0) return;
    
#ifdef _WIN32
    UnmapViewOfFile(ptr);
#else
    munmap(ptr, size);
#endif
}

}  // namespace dict_mmap