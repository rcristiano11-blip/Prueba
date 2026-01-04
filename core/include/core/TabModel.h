#pragma once

#include <string>
#include <vector>

namespace dlx::core {

struct TabState {
  int id;
  std::string title;
  std::string url;
  bool is_private = false;
};

class TabModel {
 public:
  TabModel();

  const std::vector<TabState> &tabs() const;
  int activeTab() const;

  int createTab(bool is_private = false);
  void closeTab(int id);
  void setActiveTab(int id);
  void updateTab(int id, const std::string &title, const std::string &url);

 private:
  std::vector<TabState> tabs_;
  int active_tab_id_ = -1;
  int next_id_ = 1;
};

}  // namespace dlx::core

