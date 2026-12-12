#include "../include/search.hpp"

std::unordered_map<uintmax_t, std::vector<std::filesystem::path>>
scan_directories(const std::vector<std::filesystem::path> &directories) {
  std::unordered_map<uintmax_t, std::vector<std::filesystem::path>> size_groups;

  for (const std::filesystem::path &path : directories) {

    // Check if valid
    std::error_code ec;
    if (!std::filesystem::exists(path, ec)) {
      continue;
    }

    std::filesystem::recursive_directory_iterator it(
        path, std::filesystem::directory_options::skip_permission_denied, ec);
    if (ec) {
      continue;
    }

    for (const std::filesystem::recursive_directory_iterator end; it != end;
         it.increment(ec)) {
      // Stop walking this root on iteration errors instead of throwing
      if (ec) {
        break;
      }

      const std::filesystem::directory_entry &entry = *it;

      // Skip if not regular file
      std::error_code type_ec;
      if (!entry.is_regular_file(type_ec)) {
        continue;
      }

      std::error_code size_ec;
      uintmax_t size_bytes = entry.file_size(size_ec);
      if (size_ec) {
        continue;
      }
      size_groups[size_bytes].push_back(entry.path());
    }
  }

  return size_groups;
}