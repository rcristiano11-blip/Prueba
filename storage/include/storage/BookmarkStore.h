#pragma once

#include <string>
#include <vector>

namespace dlx::storage {

struct BookmarkEntry {
  std::string url;
  std::string title;
  std::string created_at;
};

class BookmarkStore {
 public:
  explicit BookmarkStore(const std::string &db_path);

  bool initialize();
  bool addEntry(const BookmarkEntry &entry);
  std::vector<BookmarkEntry> listEntries();

 private:
  std::string db_path_;
};

}  // namespace dlx::storage

