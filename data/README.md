# 词典数据目录

本目录存放词典数据文件，**不随代码上传**。

## 数据分发方式

词典数据通过 GitHub Release Assets 分发，用户首次运行时按需下载。

## 数据文件清单

| 文件 | 说明 | 来源 | 许可 |
|---|---|---|---|
| `ecdict.trie` | 英→汉词典 | ECDICT (skywind3000) | MIT |
| `cc_cedict.trie` | 汉→英词典 | CC-CEDICT (MDBG) | CC BY-SA 4.0 |
| `jmdict.trie` | 日→英词典 | JMdict | 自由/需署名 |
| `kaikki_zh.trie` | 中→多语翻译 | kaikki.org | CC BY-SA 4.0 |

## 数据构建

运行 `tools/build_dicts.py` 从原始数据生成 `.trie` 文件：

```bash
python tools/build_dicts.py --source ecdict --input ecdict.csv --output data/ecdict.trie
```

## 数据格式

使用双数组 Trie（Double-Array Trie），格式参考大鹏输入法的 `base.fst`。