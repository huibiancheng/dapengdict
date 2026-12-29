#include <cstring>
#include <string>
#include <vector>
#include <fstream>
#include <unordered_map>

namespace dict_trie {

/*
 * 双数组 Trie 实现
 * 参考大鹏输入法的 ime_fst.cpp，简化为词典查询专用版本
 */

struct DoubleArrayTrie {
    std::vector<int> base;      // base 数组
    std::vector<int> check;     // check 数组
    std::vector<std::string> values;  // 值存储（释义）
    
    DoubleArrayTrie() {}
    
    // 从文件加载
    bool load(const char* path) {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) return false;
        
        // 读取 header
        int32_t size;
        file.read(reinterpret_cast<char*>(&size), sizeof(size));
        if (size <= 0) return false;
        
        // 读取 base 数组
        base.resize(size);
        file.read(reinterpret_cast<char*>(base.data()), size * sizeof(int));
        
        // 读取 check 数组
        check.resize(size);
        file.read(reinterpret_cast<char*>(check.data()), size * sizeof(int));
        
        // 读取值数量
        int32_t value_count;
        file.read(reinterpret_cast<char*>(&value_count), sizeof(value_count));
        
        // 读取值
        values.reserve(value_count);
        for (int32_t i = 0; i < value_count; i++) {
            int32_t len;
            file.read(reinterpret_cast<char*>(&len), sizeof(len));
            std::string str(len, '\0');
            file.read(&str[0], len);
            values.push_back(std::move(str));
        }
        
        return true;
    }
    
    // 精确查询
    int search_exact(const char* key, std::vector<std::string>& results) const {
        int code = 256;  // 初始 code
        int state = 0;
        
        for (const char* p = key; *p; p++) {
            unsigned char c = static_cast<unsigned char>(*p);
            int next = state * 128 + c;  // 简化：假设 base 数组足够大
            
            if (next >= static_cast<int>(base.size()) || base[next] != state) {
                return 0;  // 未找到
            }
            
            state = next;
        }
        
        // 检查是否是终止状态
        if (state < static_cast<int>(base.size()) && base[state] > 0) {
            int value_idx = base[state] - 1;
            if (value_idx >= 0 && value_idx < static_cast<int>(values.size())) {
                results.push_back(values[value_idx]);
                return 1;
            }
        }
        
        return 0;
    }
    
    // 前缀查询
    int search_prefix(const char* key, std::vector<std::string>& results, int max_results) const {
        // TODO: 实现前缀遍历
        // 简化版本：只返回精确匹配
        return search_exact(key, results);
    }
    
    // 模糊查询（编辑距离）
    int search_fuzzy(const char* key, int max_edit, std::vector<std::string>& results) const {
        // TODO: 实现编辑距离搜索
        // 简化版本：只返回精确匹配
        return search_exact(key, results);
    }
};

DoubleArrayTrie* load_from_file(const char* path) {
    DoubleArrayTrie* trie = new DoubleArrayTrie();
    if (!trie->load(path)) {
        delete trie;
        return nullptr;
    }
    return trie;
}

int search(DoubleArrayTrie* trie, const char* key, int mode, int max_edit, 
           std::vector<std::string>& results) {
    if (!trie || !key) return 0;
    
    switch (mode) {
        case 0:  // DICT_QUERY_EXACT
            return trie->search_exact(key, results);
        case 1:  // DICT_QUERY_PREFIX
            return trie->search_prefix(key, results, 100);
        case 2:  // DICT_QUERY_FUZZY
            return trie->search_fuzzy(key, max_edit, results);
        default:
            return 0;
    }
}

void destroy(DoubleArrayTrie* trie) {
    delete trie;
}

}  // namespace dict_trie