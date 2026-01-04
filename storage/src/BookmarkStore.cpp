#include "storage/BookmarkStore.h"

namespace dlx::storage {

BookmarkStore::BookmarkStore(const std::string &db_path) : db_path_(db_path) {}

bool BookmarkStore::initialize() {
  return true;
}

bool BookmarkStore::addEntry(const BookmarkEntry &entry) {
  (void)entry;
  return true;
}

std::vector<BookmarkEntry> BookmarkStore::listEntries() {
  return {};
}

}  // namespace dlx::storage

