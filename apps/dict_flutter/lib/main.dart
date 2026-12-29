import 'package:flutter/material.dart';
import 'ui/search_page.dart';

void main() {
  runApp(const DictApp());
}

class DictApp extends StatelessWidget {
  const DictApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: '大鹏词典',
      theme: ThemeData(
        colorScheme: ColorScheme.fromSeed(seedColor: Colors.blue),
        useMaterial3: true,
      ),
      home: const SearchPage(),
    );
  }
}