#include <gtest/gtest.h>

#include <algorithm>
#include <dirent.h>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "solution.hpp"

namespace {

bool EndsWith(const std::string& s, const std::string& suf) {
  if (s.size() < suf.size()) return false;
  return s.compare(s.size() - suf.size(), suf.size(), suf) == 0;
}

std::string ReadFile(const std::string& path) {
  std::ifstream f(path);
  std::ostringstream ss;
  ss << f.rdbuf();
  return ss.str();
}

std::string FindTestsDir() {
  const std::vector<std::string> candidates = {"tests", "../tests", "../../tests",
                                               "../../../tests", "../../../../tests"};
  for (const auto& d : candidates) {
    DIR* dir = opendir(d.c_str());
    if (dir != nullptr) {
      closedir(dir);
      return d;
    }
  }
  return "";
}

std::vector<std::string> ListInFiles(const std::string& dir) {
  std::vector<std::string> files;
  DIR* d = opendir(dir.c_str());
  if (d == nullptr) return files;

  while (dirent* ent = readdir(d)) {
    std::string name = ent->d_name;
    if (EndsWith(name, ".in")) files.push_back(name);
  }
  closedir(d);

  std::sort(files.begin(), files.end());
  return files;
}

std::string RunSolve(const std::string& input) {
  std::istringstream in(input);
  std::ostringstream out;
  SolveTask01(in, out);
  return out.str();
}

}  // namespace

TEST(Task01FileCases, All) {
  const std::string tests_dir = FindTestsDir();
  ASSERT_FALSE(tests_dir.empty());

  const std::vector<std::string> in_files = ListInFiles(tests_dir);
  ASSERT_FALSE(in_files.empty());

  for (const auto& in_name : in_files) {
    const std::string in_path = tests_dir + "/" + in_name;
    std::string out_name = in_name;
    out_name.resize(out_name.size() - 3);
    out_name += "out";
    const std::string out_path = tests_dir + "/" + out_name;

    SCOPED_TRACE(in_name);

    const std::string input = ReadFile(in_path);
    const std::string expected = ReadFile(out_path);
    ASSERT_EQ(RunSolve(input), expected);
  }
}
