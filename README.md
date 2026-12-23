# 青芽文件搜索

青芽文件搜索（QYa Search）是一款面向 Windows 10/11 的本地文件极速搜索工具，支持多关键词、通配符和条件筛选，帮助快速定位本机文件。

## 功能特性

- **本地搜索**：基于索引快速检索本机文件，支持独立搜索服务进程。
- **搜索语法**：多关键词、通配符匹配和条件筛选。
- **搜索体验**：历史记录联想、关键字高亮、路径悬停完整显示。
- **结果视图**：列表、小图标、大图标三种展示方式，支持滚动加载更多。
- **索引能力**：索引持久化与 USN 增量更新，支持过滤规则和索引目录设置。

## 系统要求

- Windows 10 / Windows 11（64 位）
- 安装包已包含运行所需组件，无需另行安装运行库

## 安装

下载 `dist/QYaSearch.msi` 双击安装，按向导完成即可。默认安装目录为：

```text
%LOCALAPPDATA%\Programs\qingya\search
```

安装后会创建桌面快捷方式、开始菜单入口和应用卸载项。卸载可在「Windows 设置 → 应用」中完成。

## 从源码构建

### 环境

- CMake 3.24 及以上
- Visual Studio 2022（C++ 桌面开发工具集）

### 依赖项目

以下源码项目需要与本项目放在同一级目录：

- `qya-viewer`
- `qya-core`
- `qya-platform`
- `qya-common`

### 构建命令

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

构建产物位于 `build/bin/Release/`。

## 目录结构

```text
app/
  main.cpp            程序入口
  search_host.cpp     窗口与搜索交互外壳
  pages/              搜索页面
  services/           搜索客户端与文件图标服务
service/              搜索辅助进程
module/               预留业务模块
resources/            图标与版本资源
dist/                 安装包
```

## 许可证

Apache License 2.0，详见 [LICENSE](LICENSE)。