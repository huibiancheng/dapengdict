import 'dart:ffi';
import 'dart:io';
import 'package:ffi/ffi.dart';

// C ABI 绑定
typedef DictOpenNative = Pointer<Void> Function(Pointer<Utf8>, Pointer<Utf8>);
typedef DictOpenDart = Pointer<Void> Function(Pointer<Utf8>, Pointer<Utf8>);

typedef DictQueryNative = Int32 Function(
    Pointer<Void>, Pointer<Utf8>, Int32, Int32, Int32, Pointer<DictEntry>);
typedef DictQueryDart = int Function(
    Pointer<Void>, Pointer<Utf8>, int, int, int, Pointer<DictEntry>);

typedef DictCloseNative = Void Function(Pointer<Void>);
typedef DictCloseDart = void Function(Pointer<Void>);

typedef DictLastErrorNative = Pointer<Utf8> Function();
typedef DictLastErrorDart = Pointer<Utf8> Function();

// 词典条目结构（对应 C 的 DictEntry）
final class DictEntry extends Struct {
  @Array(128)
  external Array<Uint8> headword;

  @Array(512)
  external Array<Uint8> definition;

  @Array(64)
  external Array<Uint8> phonetic;

  @Int32()
  external int lang;

  @Float()
  external double weight;
}

// 查询模式
const int kDictQueryExact = 0;
const int kDictQueryPrefix = 1;
const int kDictQueryFuzzy = 2;

class DictEngine {
  late final DictOpenDart _open;
  late final DictQueryDart _query;
  late final DictCloseDart _close;
  late final DictLastErrorDart _lastError;

  Pointer<Void>? _handle;

  DictEngine() {
    final lib = _loadLibrary();

    _open = lib
        .lookupFunction<DictOpenNative, DictOpenDart>('dict_open');
    _query = lib
        .lookupFunction<DictQueryNative, DictQueryDart>('dict_query');
    _close = lib
        .lookupFunction<DictCloseNative, DictCloseDart>('dict_close');
    _lastError = lib
        .lookupFunction<DictLastErrorNative, DictLastErrorDart>(
            'dict_last_error');
  }

  DynamicLibrary _loadLibrary() {
    if (Platform.isAndroid) {
      return DynamicLibrary.open('libdict_core.so');
    } else if (Platform.isIOS || Platform.isMacOS) {
      return DynamicLibrary.process();
    } else if (Platform.isWindows) {
      return DynamicLibrary.open('dict_core.dll');
    } else if (Platform.isLinux) {
      return DynamicLibrary.open('libdict_core.so');
    } else {
      throw UnsupportedError('Unsupported platform');
    }
  }

  /// 打开词典引擎
  bool open(String triePath, String metaPath) {
    final triePtr = triePath.toNativeUtf8();
    final metaPtr = metaPath.toNativeUtf8();

    _handle = _open(triePtr, metaPtr);

    calloc.free(triePtr);
    calloc.free(metaPtr);

    return _handle != nullptr;
  }

  /// 查询词条
  List<DictEntryResult> query(String word,
      {int mode = kDictQueryExact, int maxEdit = 0, int maxResults = 20}) {
    if (_handle == nullptr) return [];

    final wordPtr = word.toNativeUtf8();
    final results = <DictEntryResult>[];
    final entries = calloc<DictEntry>(maxResults);

    try {
      final count = _query(
          _handle!, wordPtr, mode, maxEdit, maxResults, entries);

      for (var i = 0; i < count; i++) {
        final entry = entries[i];
        results.add(DictEntryResult(
          headword: _utf8ArrayToString(entry.headword),
          definition: _utf8ArrayToString(entry.definition),
          phonetic: _utf8ArrayToString(entry.phonetic),
          lang: entry.lang,
          weight: entry.weight,
        ));
      }
    } finally {
      calloc.free(wordPtr);
      calloc.free(entries);
    }

    return results;
  }

  /// 关闭引擎
  void close() {
    if (_handle != nullptr) {
      _close(_handle!);
      _handle = nullptr;
    }
  }

  /// 获取最后错误
  String lastError() {
    final ptr = _lastError();
    return ptr.toDartString();
  }

  String _utf8ArrayToString(Array<Uint8> array) {
    final bytes = <int>[];
    for (var i = 0; i < array.length; i++) {
      if (array[i] == 0) break;
      bytes.add(array[i]);
    }
    return String.fromCharCodes(bytes);
  }
}

class DictEntryResult {
  final String headword;
  final String definition;
  final String phonetic;
  final int lang;
  final double weight;

  DictEntryResult({
    required this.headword,
    required this.definition,
    required this.phonetic,
    required this.lang,
    required this.weight,
  });
}