#pragma once

#include <string>
#include <vector>

namespace dlx::storage {

struct HistoryEntry {
  std::string url;
  std::string title;
  std::string visited_at;
};

class HistoryStore {
 public:
  explicit HistoryStore(const std::string &db_path);

  bool initialize();
  bool addEntry(const HistoryEntry &entry);
  std::vector<HistoryEntry> recentEntries(size_t limit = 50);

 private:
  std::string db_path_;
};

}  // namespace dlx::storage

