#include "dict_core.h"
#include <cstring>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>

// 前向声明：双数组 Trie（从大鹏输入法抽取）
namespace dict_trie {
    struct DoubleArrayTrie;
    DoubleArrayTrie* load_from_file(const char* path);
    int search(DoubleArrayTrie* trie, const char* key, int mode, int max_edit, 
               std::vector<std::string>& results);
    void destroy(DoubleArrayTrie* trie);
}

// 前向声明：mmap 加载（复用大鹏输入法的 ime_filemap.h）
namespace dict_mmap {
    void* map_file(const char* path, size_t* size_out);
    void unmap_file(void* ptr, size_t size);
}

// 引擎内部状态
struct DictEngine {
    dict_trie::DoubleArrayTrie* trie;
    std::string meta_path;
    std::string trie_path;
    int lang;  // 语言代码
};

// 线程局部错误信息
static thread_local std::string last_error;

const char* dict_last_error(void) {
    return last_error.c_str();
}

DictEngine* dict_open(const char* trie_path, const char* meta_path) {
    if (!trie_path || !meta_path) {
        last_error = "Invalid arguments: paths cannot be null";
        return nullptr;
    }

    DictEngine* eng = new DictEngine();
    eng->trie_path = trie_path;
    eng->meta_path = meta_path;
    eng->lang = 0;  // 默认英语

    // 加载双数组 Trie
    eng->trie = dict_trie::load_from_file(trie_path);
    if (!eng->trie) {
        last_error = "Failed to load trie from: " + std::string(trie_path);
        delete eng;
        return nullptr;
    }

    // TODO: 解析 meta_path 的 JSON，获取语言代码等信息
    // 暂时硬编码 lang=0

    return eng;
}

int dict_query(DictEngine* eng,
               const char* word,
               int mode,
               int max_edit,
               int max_results,
               DictEntry* out) {
    if (!eng || !word || !out) {
        last_error = "Invalid arguments";
        return 0;
    }

    if (max_results <= 0) {
        last_error = "max_results must be positive";
        return 0;
    }

    // 调用双数组 Trie 搜索
    std::vector<std::string> raw_results;
    int count = dict_trie::search(eng->trie, word, mode, max_edit, raw_results);

    // 限制结果数量
    if (count > max_results) {
        count = max_results;
    }

    // 转换结果到 DictEntry
    for (int i = 0; i < count; i++) {
        strncpy(out[i].headword, raw_results[i].c_str(), sizeof(out[i].headword) - 1);
        out[i].headword[sizeof(out[i].headword) - 1] = '\0';

        // TODO: 从 Trie 中获取释义、音标、词频
        // 暂时填充空值
        out[i].definition[0] = '\0';
        out[i].phonetic[0] = '\0';
        out[i].lang = eng->lang;
        out[i].weight = 1.0f;
    }

    return count;
}

int dict_query_multi(DictEngine** engines,
                     int count,
                     const char* word,
                     int mode,
                     int max_edit,
                     int max_results,
                     DictEntry* out) {
    if (!engines || count <= 0 || !word || !out) {
        last_error = "Invalid arguments";
        return 0;
    }

    int total = 0;
    for (int i = 0; i < count && total < max_results; i++) {
        int remaining = max_results - total;
        int n = dict_query(engines[i], word, mode, max_edit, remaining, out + total);
        total += n;
    }

    return total;
}

void dict_close(DictEngine* eng) {
    if (!eng) return;

    if (eng->trie) {
        dict_trie::destroy(eng->trie);
        eng->trie = nullptr;
    }

    delete eng;
}