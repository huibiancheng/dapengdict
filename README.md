# 大鹏词典 (dapengdict)

多语言离线词典引擎，基于大鹏输入法核心架构。

## 特性

- **纯离线**：所有词典数据本地存储，无网络请求，无遥测
- **多语言**：支持中英互译、日语、多语翻译，用户按需启用
- **快速搜索**：双数组 Trie + 编辑距离模糊搜索，前缀查询 ~50 µs
- **跨平台**：C++ 核心 + Flutter UI，支持 Windows/Linux/macOS/Android/iOS
- **轻量**：mmap 只读加载，冷启动快，内存占用低

## 架构

```
dapengdict/
├── core/                    # C++ 核心引擎（复用大鹏输入法底层）
│   ├── include/
│   │   └── dict_core.h      # C ABI 公开接口
│   └── src/
│       ├── dict_core.cpp    # 引擎实现
│       ├── dict_trie.cpp    # 双数组 Trie（从 ime_fst.cpp 抽取）
│       ├── dict_fuzzy.cpp   # 模糊搜索（从 ime_query.cpp 抽取）
│       └── dict_mmap.cpp    # mmap 加载（复用 ime_filemap.h）
├── apps/dict_flutter/       # Flutter UI
│   ├── lib/
│   │   ├── core/
│   │   │   ├── dict_ffi.dart    # FFI 绑定
│   │   │   └── dict_engine.dart
│   │   ├── ui/
│   │   │   ├── search_page.dart
│   │   │   └── dict_selector.dart
│   │   └── main.dart
│   └── pubspec.yaml
├── tools/                   # 数据构建工具
│   ├── build_dicts.py       # 词典数据转换
│   └── download_dicts.py    # 下载原始词典数据
├── data/                    # 词典数据（不随代码上传）
└── docs/                    # 文档
```

## 数据源

| 词典 | 方向 | 来源 | 许可 |
|---|---|---|---|
| ECDICT | 英→汉 | [skywind3000/ECDICT](https://github.com/skywind3000/ECDICT) | MIT |
| CC-CEDICT | 汉→英 | [MDBG](https://www.mdbg.net/chinese/dictionary) | CC BY-SA 4.0 |
| JMdict | 日→英 | [JMdict Project](https://www.edrdg.org/jmdict/edict_doc.html) | 自由/需署名 |
| kaikki.org | 中→多语 | [kaikki.org](https://kaikki.org/) | CC BY-SA 4.0 |

## 构建

### C++ 核心

```bash
mkdir -p build && cd build
cmake ..
make -j$(nproc)
```

### Flutter UI

```bash
cd apps/dict_flutter
flutter pub get
flutter build apk          # Android
flutter build windows      # Windows
flutter build macos        # macOS
```

## 数据下载

词典数据通过 GitHub Release Assets 分发，首次运行时自动下载：

```bash
python tools/download_dicts.py
```

或手动从 [Releases](https://github.com/huibiancheng/dapengdict/releases) 下载。

## 许可

本项目采用**双重授权**（Dual License）：

1. **GPL-3.0**（开源授权 · 默认）：个人、开源项目可免费使用、修改、分发
2. **商业授权**（企业/闭源使用）：需要闭源集成的企业须购买商业授权

详见 [LICENSE](LICENSE) 和 [LICENSES/COMMERCIAL.md](LICENSES/COMMERCIAL.md)。

词典数据各自遵循其原始许可证（MIT / CC BY-SA 4.0 / 公有领域等），见上表。

## 相关项目

- [大鹏输入法](https://github.com/huibiancheng/dapengime)：本项目的核心引擎来源