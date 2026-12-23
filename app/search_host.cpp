#include "app/search_host.h"

#include <windows.h>

#include <algorithm>
#include <string>
#include <vector>

#include "config/config_store.h"
#include "fs/desktop_files.h"
#include "fs/mft_snapshot.h"
#include "qya/ui/ui.h"

namespace app {

SearchHost::SearchHost() = default;

SearchHost::~SearchHost() { shutdown(); }

bool SearchHost::start()
{
    settings_ = infra::ConfigStore::loadSettings();

    page_ = std::make_unique<FileSearchPage>();
    page_->setIconService(&fileIcons_);
    page_->setDefaultView(settings_.searchDefaultView);
    page_->setMaxResults(settings_.searchMaxResults);
    page_->setExcludeHiddenSystem(settings_.searchExcludeHiddenSystem);
    page_->setDatabasePath(infra::mftDatabasePathInDirectory(settings_.searchIndexDir));
    page_->setHistoryEnabled(settings_.searchHistoryEnabled);
    page_->setSearchHistory(settings_.searchHistory);
    page_->setOnHistoryChanged([this](const std::vector<std::wstring>& history) {
        settings_.searchHistory = history;
        infra::ConfigStore::saveSettings(settings_);
    });
    page_->setOnClose([] {
        if (HWND window = GetActiveWindow()) {
            PostMessageW(window, WM_CLOSE, 0, 0);
        }
    });
    page_->setOnOpenFile([](const std::wstring& path) { infra::openWithShell(path); });
    page_->setOnRevealFile([](const std::wstring& path) { infra::revealInExplorer(path); });
    page_->setOnOpenWith([](const std::wstring& path) { infra::openWithDialog(path); });
    page_->setOnShowProperties([](const std::wstring& path) { infra::showFileProperties(path); });

    const ui::theme::Tokens& t = ui::theme::tokens();
    ui::platform::WindowDesc desc;
    desc.width = FileSearchPage::kDefaultWidth;
    desc.height = FileSearchPage::kDefaultHeight;
    desc.margin = t.windowMargin;
    desc.topMost = false;
    desc.toolWindow = true;
    desc.draggable = true;
    desc.snapToWorkArea = true;
    desc.snapThreshold = 28.0f;
    desc.quitOnDestroy = true;
    desc.title = L"青芽文件搜索";

    window_ = std::make_unique<ui::ext::GlassWindowHost>(desc);
    window_->usePageGlass(true);
    window_->setRoot(page_.get());
    if (!window_->create()) {
        window_.reset();
        page_.reset();
        return false;
    }

    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    const float scale = window_->dpiScale();
    const float physicalW = (desc.width + desc.margin * 2.0f) * scale;
    const float physicalH = (desc.height + desc.margin * 2.0f) * scale;
    const float left = static_cast<float>(workArea.left);
    const float top = static_cast<float>(workArea.top);
    const float workW = static_cast<float>(workArea.right - workArea.left);
    const float workH = static_cast<float>(workArea.bottom - workArea.top);
    window_->moveTo(left + std::max(0.0f, (workW - physicalW) * 0.5f),
                    top + std::max(0.0f, (workH - physicalH) * 0.5f));
    window_->show();
    page_->activate();
    return true;
}

void SearchHost::shutdown()
{
    window_.reset();
    page_.reset();
    fileIcons_.clear();
}

} // namespace app