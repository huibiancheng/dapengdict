# GitHub 仓库创建指南

## 方法 1：手动创建（推荐）

1. 访问 https://github.com/new
2. 填写仓库信息：
   - **Repository name**: `dapengdict`
   - **Description**: 多语言离线词典引擎 - 基于大鹏输入法核心
   - **Visibility**: Public
   - **Initialize this repository with**: 不勾选任何选项（README、.gitignore、license）
3. 点击 "Create repository"
4. 推送代码：
   ```bash
   cd ~/dev/dict
   git push -u origin main
   ```

## 方法 2：更新 GitHub Token 权限

当前 token 缺少 `repo` 权限，无法通过 API 创建仓库。

1. 访问 https://github.com/settings/tokens
2. 找到当前 token，点击 "Edit"
3. 勾选 `repo` 权限（所有子选项）
4. 点击 "Update token"
5. 更新 `~/github_token.txt` 文件
6. 重新运行创建脚本

## 方法 3：使用 GitHub CLI

如果安装了 `gh` CLI：

```bash
gh auth login
gh repo create dapengdict --public --description "多语言离线词典引擎 - 基于大鹏输入法核心"
cd ~/dev/dict
git push -u origin main
```

## 创建 Release Assets

仓库创建后，需要创建 Release 并上传词典数据：

1. 访问 https://github.com/huibiancheng/dapengdict/releases/new
2. 填写 Release 信息：
   - **Tag version**: `v0.1.0`
   - **Release title**: 大鹏词典 v0.1.0
   - **Describe this release**: 初始版本，包含中英词典数据
3. 上传词典数据文件：
   - `ecdict.trie`（英→汉词典）
   - `cc_cedict.trie`（汉→英词典）
4. 点击 "Publish release"

或使用 GitHub CLI：

```bash
cd ~/dev/dict
gh release create v0.1.0 data/*.trie --title "大鹏词典 v0.1.0" --notes "初始版本"
```