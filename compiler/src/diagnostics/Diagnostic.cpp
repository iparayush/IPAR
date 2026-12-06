#include "ipar/diagnostics/Diagnostic.h"
#include <sstream>
#include <iomanip>

namespace ipar {

std::string DiagnosticEngine::getLine(size_t lineNum) const {
    if (m_sourceText.empty() || lineNum == 0) return "";
    std::stringstream ss(m_sourceText);
    std::string line;
    size_t current = 1;
    while (std::getline(ss, line)) {
        if (current == lineNum) {
            return line;
        }
        current++;
    }
    return "";
}

void DiagnosticEngine::printAll(std::ostream& os) const {
    for (const auto& diag : m_diagnostics) {
        std::string levelStr;
        std::string colorCode;
        std::string resetCode = "\033[0m";

        switch (diag.level) {
            case DiagnosticLevel::Fatal:
            case DiagnosticLevel::Error:
                levelStr = "error";
                colorCode = "\033[1;31m"; // Bold Red
                break;
            case DiagnosticLevel::Warning:
                levelStr = "warning";
                colorCode = "\033[1;33m"; // Bold Yellow
                break;
            case DiagnosticLevel::Note:
                levelStr = "note";
                colorCode = "\033[1;36m"; // Bold Cyan
                break;
        }

        os << colorCode << levelStr;
        if (!diag.code.empty()) {
            os << "[" << diag.code << "]";
        }
        os << ": " << resetCode << "\033[1m" << diag.message << resetCode << "\n";

        std::string file = diag.location.file.empty() ? m_filename : diag.location.file;
        if (file.empty()) file = "<input>";

        os << "  \033[1;34m-->\033[0m " << file << ":" << diag.location.line << ":" << diag.location.col << "\n";

        std::string sourceLine = getLine(diag.location.line);
        if (!sourceLine.empty()) {
            std::string lineNumStr = std::to_string(diag.location.line);

            os << "   \033[1;34m|\033[0m\n";
            os << " " << lineNumStr << " \033[1;34m|\033[0m " << sourceLine << "\n";
            os << "   \033[1;34m|\033[0m ";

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
            os << "   \033[1;34m=\033[0m \033[1mhelp:\033[0m " << diag.helpMessage << "\n";
        }
        os << "\n";
    }
}

} // namespace ipar
