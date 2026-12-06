#pragma once

#include <string>
#include <string_view>

namespace ipar {

struct SourceLocation {
    std::string file;
    size_t line{1};
    size_t col{1};
    size_t offset{0};

    bool isValid() const { return line > 0 && col > 0; }
};

struct SourceSpan {
    SourceLocation start;
    SourceLocation end;

    SourceSpan() = default;
    SourceSpan(SourceLocation s, SourceLocation e) : start(std::move(s)), end(std::move(e)) {}
};

} // namespace ipar
