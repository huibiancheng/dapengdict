#!/usr/bin/env python3
"""
下载原始词典数据到 data/ 目录

支持的数据源：
- ECDICT: 英→汉词典 (MIT)
- CC-CEDICT: 汉→英词典 (CC BY-SA 4.0)
- JMdict: 日→英词典 (自由/需署名)
"""

import os
import sys
import urllib.request
import zipfile
import tarfile
from pathlib import Path

DATA_DIR = Path(__file__).parent.parent / "data"

# 数据源配置
DICT_SOURCES = {
    "ecdict": {
        "name": "ECDICT 英汉词典",
        "url": "https://github.com/skywind3000/ECDICT/releases/download/1.0.28/stardict.7z",
        "filename": "ecdict.7z",
        "extract": "ecdict.csv",
        "license": "MIT",
    },
    "cc_cedict": {
        "name": "CC-CEDICT 汉英词典",
        "url": "https://www.mdbg.net/chinese/dictionary?page=cc-cedict&ccc=1&ccc2=1",
        "filename": "cedict_ts.u8",
        "extract": None,
        "license": "CC BY-SA 4.0",
    },
}

def download_file(url, dest):
    """下载文件，显示进度"""
    print(f"下载 {url} ...")
    try:
        urllib.request.urlretrieve(url, dest)
        print(f"✓ 已保存到 {dest}")
        return True
    except Exception as e:
        print(f"✗ 下载失败: {e}")
        return False

def extract_archive(archive_path, extract_file):
    """解压归档文件"""
    print(f"解压 {archive_path} ...")
    try:
        if archive_path.suffix == ".7z":
            # 需要 py7zr 库
            try:
                import py7zr
                with py7zr.SevenZipFile(archive_path, 'r') as z:
                    z.extractall(path=DATA_DIR)
            except ImportError:
                print("✗ 需要安装 py7zr: pip install py7zr")
                return False
        elif archive_path.suffix == ".zip":
            with zipfile.ZipFile(archive_path, 'r') as z:
                z.extractall(path=DATA_DIR)
        elif archive_path.suffix == ".gz":
            import gzip
            import shutil
            with gzip.open(archive_path, 'rb') as f_in:
                with open(DATA_DIR / extract_file, 'wb') as f_out:
                    shutil.copyfileobj(f_in, f_out)
        
        print(f"✓ 已解压到 {DATA_DIR}")
        return True
    except Exception as e:
        print(f"✗ 解压失败: {e}")
        return False

def download_dict(key):
    """下载指定词典"""
    if key not in DICT_SOURCES:
        print(f"✗ 未知词典: {key}")
        print(f"可用词典: {', '.join(DICT_SOURCES.keys())}")
        return False
    
    source = DICT_SOURCES[key]
    print(f"\n=== {source['name']} ===")
    print(f"许可: {source['license']}")
    
    DATA_DIR.mkdir(exist_ok=True)
    dest = DATA_DIR / source['filename']
    
    if dest.exists():
        print(f"✓ 文件已存在: {dest}")
        return True
    
    if not download_file(source['url'], dest):
        return False
    
    if source['extract']:
        if not extract_archive(dest, source['extract']):
            return False
    
    return True

def download_all():
    """下载所有词典"""
    success = True
    for key in DICT_SOURCES:
        if not download_dict(key):
            success = False
    return success

def main():
    if len(sys.argv) > 1:
        key = sys.argv[1]
        if key == "all":
            success = download_all()
        else:
            success = download_dict(key)
    else:
        print("用法: python download_dicts.py [ecdict|cc_cedict|all]")
        print(f"可用词典: {', '.join(DICT_SOURCES.keys())}")
        sys.exit(1)
    
    sys.exit(0 if success else 1)

if __name__ == "__main__":
    main()