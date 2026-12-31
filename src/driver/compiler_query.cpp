// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "compiler_query.h"

#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <string_view>

extern char** environ;

namespace cerastes::cxx {
namespace {

// The most that is kept of either output; `g++ -dM` prints about 50 KB.
constexpr std::size_t kOutputLimit {4U * 1024U * 1024U};

// The group compiler_signal_cleanup() kills; set while the program runs.
volatile sig_atomic_t g_pgid {0};

struct Pipe
{
    int in {-1};  // the end that is read
    int out {-1}; // the end that is written
    Pipe() = default;
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;
    ~Pipe()
    {
        close_in();
        close_out();
    }
    bool open()
    {
        int fds[2];
        if (::pipe(fds) != 0)
        {
            return false;
        }
        in = fds[0];
        out = fds[1];
        ::fcntl(in, F_SETFD, FD_CLOEXEC);
        ::fcntl(out, F_SETFD, FD_CLOEXEC);
        return true;
    }
    void close_in()
    {
        if (in >= 0)
        {
            ::close(in);
            in = -1;
        }
    }
    void close_out()
    {
        if (out >= 0)
        {
            ::close(out);
            out = -1;
        }
    }
};

// cerastes's environment with the messages in English: gcc translates the two lines that frame its search list.
// LC_ALL would override LC_MESSAGES, so its value is kept for the character type instead.
std::vector<std::string> environment_in_english()
{
    const char* all {std::getenv("LC_ALL")};
    const bool keep_type {all != nullptr && *all != '\0'};
    std::vector<std::string> env;
    for (char** e {environ}; *e != nullptr; ++e)
    {
        const std::string_view v {*e};
        if (v.starts_with("LC_ALL=") || v.starts_with("LC_MESSAGES=") || v.starts_with("LANGUAGE=") ||
            (keep_type && v.starts_with("LC_CTYPE=")))
        {
            continue;
        }
        env.emplace_back(v);
    }
    env.emplace_back("LC_MESSAGES=C");
    if (keep_type)
    {
        env.push_back(std::string("LC_CTYPE=") + all);
    }
    return env;
}

std::vector<char*> pointers_to(std::vector<std::string>& words)
{
    std::vector<char*> out;
    for (std::string& s : words)
    {
        out.push_back(s.data());
    }
    out.push_back(nullptr);
    return out;
}

// Reads what is there now.  The pipe is closed at its end, so that it is not polled again; false when more has come
// than is kept.
bool drain(Pipe& pipe, std::string& into)
{
    char chunk[8192];
    while (pipe.in >= 0)
    {
        const ssize_t got {::read(pipe.in, chunk, sizeof chunk)};
        if (got > 0)
        {
            into.append(chunk, static_cast<std::size_t>(got));
            if (into.size() > kOutputLimit)
            {
                return false;
            }
        }
        else if (got == 0)
        {
            pipe.close_in();
        }
        else if (errno != EINTR)
        {
            break; // nothing more to read now
        }
    }
    return true;
}

} // namespace

CompilerAnswer run_compiler(const std::string& program, const std::vector<std::string>& arguments, int timeout_seconds)
{
    CompilerAnswer answer;
    Pipe in;
    Pipe out;
    Pipe err;
    if (!in.open() || !out.open() || !err.open())
    {
        answer.error = std::string("pipe failed: ") + std::strerror(errno);
        return answer;
    }
    // The one line is in the pipe before the program starts: it fits, and a program that reads nothing stops nothing.
    constexpr std::string_view line {"#include <version>\n"};
    if (::write(in.out, line.data(), line.size()) != static_cast<ssize_t>(line.size()))
    {
        answer.error = std::string("cannot write to a pipe: ") + std::strerror(errno);
        return answer;
    }
    in.close_out();

    posix_spawn_file_actions_t fa;
    posix_spawn_file_actions_init(&fa);
    posix_spawn_file_actions_adddup2(&fa, in.in, 0);
    posix_spawn_file_actions_adddup2(&fa, out.out, 1);
    posix_spawn_file_actions_adddup2(&fa, err.out, 2);
    posix_spawnattr_t attr;
    posix_spawnattr_init(&attr);
    sigset_t none;
    sigset_t all;
    sigemptyset(&none);
    sigfillset(&all);
    posix_spawnattr_setsigmask(&attr, &none);
    posix_spawnattr_setsigdefault(&attr, &all);
    posix_spawnattr_setpgroup(&attr, 0);
    posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF | POSIX_SPAWN_SETPGROUP);

    std::vector<std::string> argv_s {program};
    argv_s.insert(argv_s.end(), arguments.begin(), arguments.end());
    std::vector<std::string> env_s {environment_in_english()};
    std::vector<char*> argv {pointers_to(argv_s)};
    std::vector<char*> envp {pointers_to(env_s)};

    pid_t pid {0};
    const int rc {::posix_spawnp(&pid, program.c_str(), &fa, &attr, argv.data(), envp.data())};
    posix_spawn_file_actions_destroy(&fa);
    posix_spawnattr_destroy(&attr);
    in.close_in();
    out.close_out();
    err.close_out();
    if (rc != 0)
    {
        answer.error = std::strerror(rc);
        return answer;
    }
    answer.started = true;
    g_pgid = pid;
    ::fcntl(out.in, F_SETFL, ::fcntl(out.in, F_GETFL) | O_NONBLOCK);
    ::fcntl(err.in, F_SETFL, ::fcntl(err.in, F_GETFL) | O_NONBLOCK);

    const auto deadline {std::chrono::steady_clock::now() + std::chrono::seconds(timeout_seconds)};
    const auto read_both = [&]
    {
        const bool kept_out {drain(out, answer.out)};
        const bool kept_err {drain(err, answer.err)};
        answer.too_long = answer.too_long || !kept_out || !kept_err;
    };
    bool ended {false};
    while (!ended && !answer.too_long)
    {
        // WNOWAIT: the group is killed before the program is reaped, while its process group id is still ours.
        siginfo_t info;
        info.si_pid = 0;
        const int w {::waitid(P_PID, static_cast<id_t>(pid), &info, WEXITED | WNOHANG | WNOWAIT)};
        if (w < 0 && errno != EINTR)
        {
            answer.started = false;
            answer.error = std::string("cannot wait for it: ") + std::strerror(errno);
            break;
        }
        ended = w == 0 && info.si_pid == pid;
        if (!ended)
        {
            if (std::chrono::steady_clock::now() >= deadline)
            {
                answer.timed_out = true;
                break;
            }
            struct pollfd fds[2] {{out.in, POLLIN, 0}, {err.in, POLLIN, 0}};
            ::poll(fds, 2U, 20);
        }
        read_both();
    }
    ::killpg(pid, SIGKILL);
    int status {0};
    while (::waitpid(pid, &status, 0) < 0 && errno == EINTR)
    {
    }
    g_pgid = 0;
    if (ended)
    {
        if (WIFEXITED(status))
        {
            answer.exit_code = WEXITSTATUS(status);
        }
        else if (WIFSIGNALED(status))
        {
            answer.signal = WTERMSIG(status);
        }
    }
    return answer;
}

void compiler_signal_cleanup()
{
    const pid_t g {static_cast<pid_t>(g_pgid)};
    if (g > 0)
    {
        ::killpg(g, SIGKILL);
    }
}

} // namespace cerastes::cxx
