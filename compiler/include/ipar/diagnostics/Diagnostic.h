#pragma once

#include "ipar/diagnostics/SourceLocation.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <iostream>

namespace ipar {

enum class DiagnosticLevel {
    Note,
    Warning,
    Error,
    Fatal
};

enum class ColorMode {
    Auto,
    Always,
    Never
};

struct Diagnostic {
    DiagnosticLevel level;
    std::string code; // e.g. E0001
    std::string message;
    SourceLocation location;
    size_t length{1};
    std::string helpMessage;
};

class DiagnosticEngine {
public:
    explicit DiagnosticEngine(std::string sourceText = "", std::string filename = "")
        : m_sourceText(std::move(sourceText)), m_filename(std::move(filename)) {}

    void setSource(std::string sourceText, std::string filename) {
        m_sourceText = std::move(sourceText);
        m_filename = std::move(filename);
        m_linesCache.clear();
        m_linesCached = false;
        registerSourceFile(m_filename, m_sourceText);
    }

    void registerSourceFile(const std::string& filename, const std::string& sourceText);

    void setColorMode(ColorMode mode) { m_colorMode = mode; }
    ColorMode getColorMode() const { return m_colorMode; }

    void report(DiagnosticLevel level,
                const std::string& code,
                const std::string& message,
                SourceLocation loc,
                size_t length = 1,
                const std::string& help = "") {
        m_diagnostics.push_back({level, code, message, loc, length, help});
        if (level == DiagnosticLevel::Error || level == DiagnosticLevel::Fatal) {
            m_errorCount++;
        }
    }

    void error(const std::string& code,
               const std::string& message,
               SourceLocation loc,
               size_t length = 1,
               const std::string& help = "") {
        report(DiagnosticLevel::Error, code, message, loc, length, help);
    }

    void warning(const std::string& code,
                 const std::string& message,
                 SourceLocation loc,
                 size_t length = 1,
                 const std::string& help = "") {
        report(DiagnosticLevel::Warning, code, message, loc, length, help);
    }

    void note(const std::string& message,
              SourceLocation loc,
              size_t length = 1) {
        report(DiagnosticLevel::Note, "", message, loc, length, "");
    }

    bool hasErrors() const { return m_errorCount > 0; }
    size_t errorCount() const { return m_errorCount; }
    const std::vector<Diagnostic>& getDiagnostics() const { return m_diagnostics; }

    void printAll(std::ostream& os = std::cerr) const;

private:
    std::string getLine(const std::string& filename, size_t lineNum) const;
    bool shouldUseColor(std::ostream& os) const;

    std::string m_sourceText;
    std::string m_filename;
    std::vector<Diagnostic> m_diagnostics;
    size_t m_errorCount{0};
    ColorMode m_colorMode{ColorMode::Auto};
    mutable std::vector<std::string> m_linesCache;
    mutable bool m_linesCached{false};
    std::unordered_map<std::string, std::vector<std::string>> m_fileLinesCache;
};

} // namespace ipar
