#include "storage/HistoryStore.h"

namespace dlx::storage {

HistoryStore::HistoryStore(const std::string &db_path) : db_path_(db_path) {}

bool HistoryStore::initialize() {
  return true;
}

bool HistoryStore::addEntry(const HistoryEntry &entry) {
  (void)entry;
  return true;
}

std::vector<HistoryEntry> HistoryStore::recentEntries(size_t limit) {
  (void)limit;
  return {};
}

}  // namespace dlx::storage

