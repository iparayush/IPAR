#pragma once

#include <string>
#include <vector>

namespace ipar {

struct ProcessResult {
    int exitCode{-1};
    std::string output;
    bool launched{false};
};

// Executes a process directly (no shell) and captures combined stdout + stderr.
ProcessResult runProcessCapture(const std::vector<std::string>& args);

// Executes a process directly (no shell) inheriting stdin/stdout/stderr.
int runProcessInherit(const std::vector<std::string>& args);

} // namespace ipar
