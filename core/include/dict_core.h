#ifndef DICT_CORE_H
#define DICT_CORE_H

/*
 * Dict Core - C ABI
 * 多语言离线词典引擎：双数组 Trie 查询 + 模糊搜索
 *
 * 参考大鹏输入法的 ime_core.h 设计，纯 C 接口，Flutter FFI 可直接调用。
 */

#ifdef _WIN32
#  define DICT_API __declspec(dllexport)
#else
#  define DICT_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* 查询模式 */
#define DICT_QUERY_EXACT  0   /* 精确查询：只返回完全匹配的词条 */
#define DICT_QUERY_PREFIX 1   /* 前缀查询：返回以输入开头的所有词条 */
#define DICT_QUERY_FUZZY  2   /* 模糊查询：编辑距离 <= max_edit 的所有词条 */

/* 词典条目结构（纯 C 布局，固定大小，方便跨语言传递） */
typedef struct DictEntry {
    char  headword[128];     /* UTF-8 编码的词头 */
    char  definition[512];   /* UTF-8 编码的释义 */
    char  phonetic[64];      /* 音标/拼音（可选） */
    int   lang;              /* 语言代码：0=en, 1=zh, 2=ja, 3=ko, ... */
    float weight;            /* 词频/常用度，越大越靠前 */
} DictEntry;

/* 不透明引擎句柄 */
typedef struct DictEngine DictEngine;

/*
 * 打开词典引擎
 *   trie_path   : 双数组 Trie 文件（如 ecdict.trie）
 *   meta_path   : 元数据文件（JSON，包含词典信息、语言、版本）
 * 返回 NULL 表示失败，可用 dict_last_error() 查看原因
 */
DICT_API DictEngine* dict_open(const char* trie_path, const char* meta_path);

/*
 * 查询词条
 *   word        : 查询词（UTF-8）
 *   mode        : DICT_QUERY_*
 *   max_edit    : 仅 FUZZY 模式有效，0/1/2/3
 *   max_results : 最多返回多少条
 *   out         : 调用者分配的数组
 * 返回实际写入 out 的条数（<= max_results）
 */
DICT_API int dict_query(DictEngine* eng,
                        const char* word,
                        int mode,
                        int max_edit,
                        int max_results,
                        DictEntry* out);

/*
 * 多词典联合查询
 *   engines     : 引擎句柄数组
 *   count       : 引擎数量
 *   word        : 查询词
 *   mode        : DICT_QUERY_*
 *   max_edit    : 仅 FUZZY 模式有效
 *   max_results : 最多返回多少条
 *   out         : 调用者分配的数组
 * 返回实际写入 out 的条数
 */
DICT_API int dict_query_multi(DictEngine** engines,
                              int count,
                              const char* word,
                              int mode,
                              int max_edit,
                              int max_results,
                              DictEntry* out);

/* 关闭引擎，释放资源 */
DICT_API void dict_close(DictEngine* eng);

/* 获取最后一次错误的描述（线程局部） */
DICT_API const char* dict_last_error(void);

#ifdef __cplusplus
}
#endif

#endif /* DICT_CORE_H */