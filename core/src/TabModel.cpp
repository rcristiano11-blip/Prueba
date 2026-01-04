#include "core/TabModel.h"

#include <algorithm>

namespace dlx::core {

TabModel::TabModel() {
  createTab(false);
}

const std::vector<TabState> &TabModel::tabs() const {
  return tabs_;
}

int TabModel::activeTab() const {
  return active_tab_id_;
}

int TabModel::createTab(bool is_private) {
  TabState tab{next_id_++, "New Tab", "about:blank", is_private};
  tabs_.push_back(tab);
  active_tab_id_ = tab.id;
  return tab.id;
}

void TabModel::closeTab(int id) {
  tabs_.erase(
      std::remove_if(tabs_.begin(), tabs_.end(), [id](const TabState &tab) { return tab.id == id; }),
      tabs_.end());
  if (active_tab_id_ == id) {
    active_tab_id_ = tabs_.empty() ? -1 : tabs_.front().id;
  }
}

void TabModel::setActiveTab(int id) {
  active_tab_id_ = id;
}

void TabModel::updateTab(int id, const std::string &title, const std::string &url) {
  for (auto &tab : tabs_) {
    if (tab.id == id) {
      tab.title = title;
      tab.url = url;
      return;
    }
  }
}

}  // namespace dlx::core
