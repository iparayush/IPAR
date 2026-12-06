#include "ipar/driver/Process.h"

#include <array>
#include <cerrno>
#include <cstring>

#if defined(_WIN32)
#include <process.h>
#else
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace ipar {

ProcessResult runProcessCapture(const std::vector<std::string>& args) {
    ProcessResult res;
    if (args.empty()) {
        return res;
    }

#if defined(_WIN32)
    std::vector<const char*> cArgs;
    cArgs.reserve(args.size() + 1);
    for (const auto& a : args) cArgs.push_back(a.c_str());
    cArgs.push_back(nullptr);
    int rc = _spawnvp(_P_WAIT, args[0].c_str(), cArgs.data());
    res.launched = (rc != -1);
    res.exitCode = rc;
    return res;
#else
    int pipefd[2];
    if (pipe(pipefd) != 0) {
        res.output = std::strerror(errno);
        return res;
    }

    pid_t pid = fork();
    if (pid < 0) {
        res.output = std::strerror(errno);
        close(pipefd[0]);
        close(pipefd[1]);
        return res;
    }

    if (pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        dup2(pipefd[1], STDERR_FILENO);
        close(pipefd[1]);

        std::vector<char*> cArgs;
        cArgs.reserve(args.size() + 1);
        for (const auto& a : args) {
            cArgs.push_back(const_cast<char*>(a.c_str()));
        }
        cArgs.push_back(nullptr);

        execvp(cArgs[0], cArgs.data());
        _exit(127);
    }

    close(pipefd[1]);
    std::array<char, 512> buf;
    ssize_t n = 0;
    while ((n = read(pipefd[0], buf.data(), buf.size())) > 0) {
        res.output.append(buf.data(), static_cast<size_t>(n));
    }
    close(pipefd[0]);

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}

    res.launched = true;
    if (WIFEXITED(status)) {
        res.exitCode = WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        res.exitCode = 128 + WTERMSIG(status);
    } else {
        res.exitCode = 1;
    }
    return res;
#endif
}

int runProcessInherit(const std::vector<std::string>& args) {
    if (args.empty()) {
        return 1;
    }

#if defined(_WIN32)
    std::vector<const char*> cArgs;
    cArgs.reserve(args.size() + 1);
    for (const auto& a : args) cArgs.push_back(a.c_str());
    cArgs.push_back(nullptr);
    int rc = _spawnvp(_P_WAIT, args[0].c_str(), cArgs.data());
    return rc < 0 ? 1 : rc;
#else
    pid_t pid = fork();
    if (pid < 0) {
        return 1;
    }

    if (pid == 0) {
        std::vector<char*> cArgs;
        cArgs.reserve(args.size() + 1);
        for (const auto& a : args) {
            cArgs.push_back(const_cast<char*>(a.c_str()));
        }
        cArgs.push_back(nullptr);

        execvp(cArgs[0], cArgs.data());
        _exit(127);
    }

    int status = 0;
    while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {}

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    return 1;
#endif
}

} // namespace ipar
