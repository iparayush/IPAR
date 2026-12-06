#include "ipar/driver/Formatter.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <vector>

namespace ipar {

namespace {

std::string trimLine(const std::string& s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r')) a++;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r')) b--;
    return s.substr(a, b - a);
}

std::string normalizeLineSpacing(const std::string& line, bool& inBlockComment) {
    std::string out;
    out.reserve(line.size() + 8);

    bool inString = false;
    bool inChar = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        char next = (i + 1 < line.size()) ? line[i + 1] : '\0';

        if (inBlockComment) {
            out.push_back(c);
            if (c == '*' && next == '/') {
                out.push_back('/');
                ++i;
                inBlockComment = false;
            }
            continue;
        }

        if (inString) {
            out.push_back(c);
            if (c == '\\' && i + 1 < line.size()) {
                out.push_back(line[++i]);
            } else if (c == '"') {
                inString = false;
            }
            continue;
        }

        if (inChar) {
            out.push_back(c);
            if (c == '\\' && i + 1 < line.size()) {
                out.push_back(line[++i]);
            } else if (c == '\'') {
                inChar = false;
            }
            continue;
        }

        if (c == '/' && next == '/') {
            if (!out.empty() && out.back() != ' ') out.push_back(' ');
            out.append(line.substr(i));
            break;
        }
        if (c == '/' && next == '*') {
            if (!out.empty() && out.back() != ' ') out.push_back(' ');
            out.append("/*");
            ++i;
            inBlockComment = true;
            continue;
        }

        if (c == '"') {
            inString = true;
            out.push_back(c);
            continue;
        }
        if (c == '\'') {
            inChar = true;
            out.push_back(c);
            continue;
        }

        // Collapse multiple horizontal spaces outside strings/comments
        if (c == ' ' || c == '\t') {
            if (!out.empty() && out.back() != ' ') {
                out.push_back(' ');
            }
            continue;
        }

        // Ensure space before '{' when attached to ')' or identifier/digit
        if (c == '{') {
            if (!out.empty() && out.back() != ' ' && out.back() != '(' && out.back() != '{') {
                out.push_back(' ');
            }
            out.push_back('{');
            continue;
        }

        // Ensure space after '}' before 'else'
        if (c == '}' && next == 'e') {
            out.push_back('}');
            out.push_back(' ');
            continue;
        }

        // Ensure space after ',' unless followed by space or ')' / ']'
        if (c == ',') {
            out.push_back(',');
            if (next != '\0' && next != ' ' && next != '\t' && next != ')' && next != ']') {
                out.push_back(' ');
            }
            continue;
        }

        // Normalize "->" spacing
        if (c == '-' && next == '>') {
            if (!out.empty() && out.back() != ' ') out.push_back(' ');
            out.append("->");
            ++i;
            char after = (i + 1 < line.size()) ? line[i + 1] : '\0';
            if (after != '\0' && after != ' ' && after != '\t') {
                out.push_back(' ');
            }
            continue;
        }

        out.push_back(c);
    }

    return trimLine(out);
}

void countBracesOutsideStrings(const std::string& line,
                               bool& inBlockComment,
                               int& leadingClose,
                               int& netBraces) {
    leadingClose = 0;
    netBraces = 0;
    bool seenNonClose = false;
    bool inString = false;
    bool inChar = false;

    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        char next = (i + 1 < line.size()) ? line[i + 1] : '\0';

        if (inBlockComment) {
            if (c == '*' && next == '/') {
                ++i;
                inBlockComment = false;
            }
            continue;
        }
        if (inString) {
            if (c == '\\' && i + 1 < line.size()) ++i;
            else if (c == '"') inString = false;
            seenNonClose = true;
            continue;
        }
        if (inChar) {
            if (c == '\\' && i + 1 < line.size()) ++i;
            else if (c == '\'') inChar = false;
            seenNonClose = true;
            continue;
        }
        if (c == '/' && next == '/') {
            break;
        }
        if (c == '/' && next == '*') {
            ++i;
            inBlockComment = true;
            seenNonClose = true;
            continue;
        }
        if (c == '"') {
            inString = true;
            seenNonClose = true;
            continue;
        }
        if (c == '\'') {
            inChar = true;
            seenNonClose = true;
            continue;
        }
        if (c == '}') {
            if (!seenNonClose) leadingClose++;
            netBraces--;
        } else if (c == '{') {
            seenNonClose = true;
            netBraces++;
        } else if (c != ' ' && c != '\t') {
            seenNonClose = true;
        }
    }
}

} // namespace

std::string formatIparSource(const std::string& source) {
    std::istringstream iss(source);
    std::vector<std::string> rawLines;
    std::string line;
    while (std::getline(iss, line)) {
        rawLines.push_back(trimLine(line));
    }

    std::ostringstream out;
    int indentLevel = 0;
    bool prevBlank = false;
    bool inBlockCommentSpacing = false;
    bool inBlockCommentBraces = false;

    for (const auto& raw : rawLines) {
        if (raw.empty()) {
            if (!prevBlank && out.tellp() > 0) {
                out << "\n";
                prevBlank = true;
            }
            continue;
        }
        prevBlank = false;

        std::string norm = normalizeLineSpacing(raw, inBlockCommentSpacing);

        int leadingClose = 0;
        int netBraces = 0;
        countBracesOutsideStrings(norm, inBlockCommentBraces, leadingClose, netBraces);

        int lineIndent = std::max(0, indentLevel - leadingClose);
        for (int i = 0; i < lineIndent; ++i) {
            out << "    ";
        }
        out << norm << "\n";

        indentLevel = std::max(0, indentLevel + netBraces);
    }

    std::string result = out.str();
    while (result.size() >= 2 && result.back() == '\n' && result[result.size() - 2] == '\n') {
        result.pop_back();
    }
    return result;
}

} // namespace ipar
