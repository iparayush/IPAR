#include "ipar/diagnostics/Diagnostic.h"
#include <cstdlib>
#include <sstream>

#if defined(_WIN32)
#include <io.h>
#include <stdio.h>
#else
#include <unistd.h>
#endif

namespace ipar {

bool DiagnosticEngine::shouldUseColor(std::ostream& os) const {
    if (m_colorMode == ColorMode::Always) return true;
    if (m_colorMode == ColorMode::Never) return false;

    const char* noColor = std::getenv("NO_COLOR");
    if (noColor && noColor[0] != '\0') {
        return false;
    }

#if defined(_WIN32)
    if (&os == &std::cerr) return _isatty(_fileno(stderr)) != 0;
    if (&os == &std::cout) return _isatty(_fileno(stdout)) != 0;
#else
    if (&os == &std::cerr) return isatty(STDERR_FILENO) != 0;
    if (&os == &std::cout) return isatty(STDOUT_FILENO) != 0;
#endif
    return false;
}

void DiagnosticEngine::registerSourceFile(const std::string& filename, const std::string& sourceText) {
    if (filename.empty()) return;
    std::vector<std::string> lines;
    std::istringstream ss(sourceText);
    std::string line;
    while (std::getline(ss, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(std::move(line));
    }
    m_fileLinesCache[filename] = std::move(lines);
}

std::string DiagnosticEngine::getLine(const std::string& filename, size_t lineNum) const {
    if (lineNum == 0) return "";
    if (!filename.empty() && filename != m_filename) {
        auto it = m_fileLinesCache.find(filename);
        if (it != m_fileLinesCache.end() && lineNum <= it->second.size()) {
            return it->second[lineNum - 1];
        }
    }
    if (m_sourceText.empty()) return "";
    if (!m_linesCached) {
        m_linesCache.clear();
        std::istringstream ss(m_sourceText);
        std::string line;
        while (std::getline(ss, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            m_linesCache.push_back(std::move(line));
        }
        m_linesCached = true;
    }
    if (lineNum > m_linesCache.size()) return "";
    return m_linesCache[lineNum - 1];
}

void DiagnosticEngine::printAll(std::ostream& os) const {
    bool useColor = shouldUseColor(os);

    for (const auto& diag : m_diagnostics) {
        std::string levelStr;
        std::string colorCode;
        const std::string resetCode = useColor ? "\033[0m" : "";
        const std::string boldCode = useColor ? "\033[1m" : "";
        const std::string blueBold = useColor ? "\033[1;34m" : "";

        switch (diag.level) {
            case DiagnosticLevel::Fatal:
            case DiagnosticLevel::Error:
                levelStr = "error";
                colorCode = useColor ? "\033[1;31m" : "";
                break;
            case DiagnosticLevel::Warning:
                levelStr = "warning";
                colorCode = useColor ? "\033[1;33m" : "";
                break;
            case DiagnosticLevel::Note:
                levelStr = "note";
                colorCode = useColor ? "\033[1;36m" : "";
                break;
        }

        os << colorCode << levelStr;
        if (!diag.code.empty()) {
            os << "[" << diag.code << "]";
        }
        os << ": " << resetCode << boldCode << diag.message << resetCode << "\n";

        std::string file = diag.location.file.empty() ? m_filename : diag.location.file;
        if (file.empty()) file = "<input>";

        os << "  " << blueBold << "-->" << resetCode << " " << file << ":"
           << diag.location.line << ":" << diag.location.col << "\n";

        std::string sourceLine = getLine(file, diag.location.line);
        if (!sourceLine.empty()) {
            std::string lineNumStr = std::to_string(diag.location.line);
            std::string pad(lineNumStr.size(), ' ');

            os << " " << pad << " " << blueBold << "|" << resetCode << "\n";
            os << " " << lineNumStr << " " << blueBold << "|" << resetCode << " " << sourceLine << "\n";
            os << " " << pad << " " << blueBold << "|" << resetCode << " ";

            // Column pointer
            size_t col = diag.location.col > 0 ? diag.location.col - 1 : 0;
            for (size_t i = 0; i < col && i < sourceLine.size(); ++i) {
                if (sourceLine[i] == '\t') os << "\t";
                else os << " ";
            }

            os << colorCode;
            size_t underlineLen = diag.length > 0 ? diag.length : 1;
            for (size_t i = 0; i < underlineLen; ++i) {
                os << "^";
            }
            os << resetCode << "\n";
        }

        if (!diag.helpMessage.empty()) {
            os << "   " << blueBold << "=" << resetCode << " " << boldCode << "help:" << resetCode
               << " " << diag.helpMessage << "\n";
        }
        os << "\n";
    }
}

} // namespace ipar
