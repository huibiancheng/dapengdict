import 'package:flutter/material.dart';
import '../core/dict_ffi.dart';

class SearchPage extends StatefulWidget {
  const SearchPage({super.key});

  @override
  State<SearchPage> createState() => _SearchPageState();
}

class _SearchPageState extends State<SearchPage> {
  final _controller = TextEditingController();
  final _engine = DictEngine();
  List<DictEntryResult> _results = [];
  bool _isLoading = false;
  String? _error;

  @override
  void initState() {
    super.initState();
    // TODO: 打开词典引擎
    // _engine.open('data/ecdict.trie', 'data/ecdict.meta.json');
  }

  @override
  void dispose() {
    _controller.dispose();
    _engine.close();
    super.dispose();
  }

  void _search(String query) async {
    if (query.isEmpty) {
      setState(() {
        _results = [];
        _error = null;
      });
      return;
    }

    setState(() {
      _isLoading = true;
      _error = null;
    });

    try {
      final results = _engine.query(query, mode: kDictQueryPrefix);
      setState(() {
        _results = results;
        _isLoading = false;
      });
    } catch (e) {
      setState(() {
        _error = e.toString();
        _isLoading = false;
      });
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(
        title: const Text('大鹏词典'),
        actions: [
          IconButton(
            icon: const Icon(Icons.settings),
            onPressed: () {
              // TODO: 打开词典选择页面
            },
          ),
        ],
      ),
      body: Column(
        children: [
          Padding(
            padding: const EdgeInsets.all(16.0),
            child: TextField(
              controller: _controller,
              decoration: const InputDecoration(
                labelText: '输入单词或汉字',
                border: OutlineInputBorder(),
                prefixIcon: Icon(Icons.search),
              ),
              onChanged: _search,
            ),
          ),
          Expanded(
            child: _buildResults(),
          ),
        ],
      ),
    );
  }

  Widget _buildResults() {
    if (_isLoading) {
      return const Center(child: CircularProgressIndicator());
    }

    if (_error != null) {
      return Center(
        child: Text('错误: $_error', style: TextStyle(color: Colors.red)),
      );
    }

    if (_results.isEmpty) {
      return const Center(child: Text('请输入查询词'));
    }

    return ListView.builder(
      itemCount: _results.length,
      itemBuilder: (context, index) {
        final result = _results[index];
        return Card(
          margin: const EdgeInsets.symmetric(horizontal: 16, vertical: 4),
          child: ListTile(
            title: Text(result.headword,
                style: const TextStyle(fontWeight: FontWeight.bold)),
            subtitle: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                if (result.phonetic.isNotEmpty)
                  Text(result.phonetic,
                      style: const TextStyle(fontStyle: FontStyle.italic)),
                if (result.definition.isNotEmpty) Text(result.definition),
              ],
            ),
            trailing: Text(_langName(result.lang)),
          ),
        );
      },
    );
  }

  String _langName(int lang) {
    switch (lang) {
      case 0:
        return 'EN';
      case 1:
        return 'ZH';
      case 2:
        return 'JA';
      case 3:
        return 'KO';
      default:
        return '??';
    }
  }
}