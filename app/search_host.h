#pragma once

#include <memory>

#include "app/pages/file_search_page.h"
#include "app/services/file_icon_service.h"
#include "settings/app_settings.h"

namespace app {

// 独立文件搜索产品外壳：单窗口，关闭即结束进程并释放搜索服务。
class SearchHost {
public:
    SearchHost();
    ~SearchHost();

    SearchHost(const SearchHost&) = delete;
    SearchHost& operator=(const SearchHost&) = delete;

    bool start();
    void shutdown();

private:
    core::AppSettings settings_;
    FileIconService fileIcons_;
    std::unique_ptr<ui::ext::GlassWindowHost> window_;
    std::unique_ptr<FileSearchPage> page_;
};

} // namespace app