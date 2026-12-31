// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// `cerastes verify <file> [options]` (decision 0011): runs EDG in process with the cerastes configuration, lets
// the back end encode the IL to Viper (src/backend/encode.cpp, called from back_end()), then runs Silicon on
// the result and reports its errors at C/C++ lines.
//
// Exit status: 0 verified; 1 verification errors; 2 the program is not accepted (a front-end error, a cerastes
// rejection, a refused option); 3 a tool failure.
//
// Streams (0011 item 9): the verdict, the verification errors and their notes go to standard output;
// front-end diagnostics go to standard error (EDG prints them itself, and the back end's rejections come
// with it), always with their error numbers; a refused option is one `cerastes: error:` line on standard
// error.  Nothing else is printed.
//
// The command line is an allow-list: no EDG option passes through, so `--diag_suppress`, `--no_code_gen` and the
// like cannot reach the front end.
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "compiler_query.h"
#include "cxx_library.h"
#include "edg_args.h"
#include "pipeline.h"
#include "pp_events.h"
#include "pragma_gate.h"
#include "register_attributes.h"
#include "report.h"
#include "run_state.h"
#include "selftest.h"
#include "silicon.h"
#include "silicon_output.h"
#include "tool_paths.h"
#include "two_readings.h"
#include "verify_config.h"

// EDG's entry point, renamed from main by EDG_MAIN (host_envir.h).
extern int edg_main(int argc, char** argv);

namespace {

constexpr const char kVersion[] {"cerastes (M3 development build)"};

// `--version`: the build, and the vlibc commit it was configured with (decision 0046 item 1; "unknown" when vlibc is not a git tree).
void print_version()
{
    std::printf("%s; vlibc %s\n", kVersion, CERASTES_TOOL_VLIBC_COMMIT);
    std::printf("%s\n", cerastes::cxx::versions_line(cerastes::cxx::libraries()).c_str());
}

constexpr const char kUsage[] {
    "usage: cerastes verify <file> [options]\n"
    "       cerastes --help | --version\n"
    "\n"
    "Verifies every function of <file> and of the user headers it includes against its contract.\n"
    "\n"
    "options:\n"
    "  -I<dir>, -I <dir>        add an include directory\n"
    "  -D<name>[=<value>]       define a macro (-D__CERASTES__ is refused)\n"
    "  -U<name>                 undefine a macro\n"
    "  --std=c++20|c23          the language (default: c23 for .c files, c++20 otherwise)\n"
    "  --stdlib=<library>       C++ only: the C++ library to read, libstdc++, libstdc++-<N> or libc++\n"
    "                           (default: libstdc++ on Linux, libc++ on macOS; `cerastes --version`\n"
    "                           lists the installed ones)\n"
    "  --compiler=<program>     C++ only: ask the compiler that builds your code which C++ library it reads,\n"
    "                           and read that one (--stdlib=libstdc++ or libc++ beside it is passed on as\n"
    "                           -stdlib=)\n"
    "  --keep-vpr[=<path>]      keep the Viper program: <path> and <path>.map (default <stem>.vpr)\n"
    "  --timeout=<seconds>      wall-clock limit for Silicon (default 300)\n"
    "  --strict-init            P4222's strict profile: every local without an initializer is marked\n"
    "                           [[cerastes::uninit]], and an argument of a ref_to_uninit/must_init parameter\n"
    "                           is &x of such a local or the caller's own marked parameter passed on\n"
    "  --strict-owner           P4417's owner rules p4 and p6: a call whose result owns a block goes to an owner,\n"
    "                           and only an owner (or an owner parameter) is released\n"
    "  --help, --version\n"
    "\n"
    "exit status: 0 verified, 1 verification errors, 2 the program is not accepted, 3 tool failure\n"};

struct Args
{
    std::string file;
    std::string std_mode; // "c++20" or "c23"
    std::vector<std::string> includes;
    std::vector<std::string> macro_options; // "-DNAME=VALUE" / "-UNAME", in order
    std::vector<std::string> stdlib;        // the value of each --stdlib=, in order
    std::vector<std::string> compiler;      // the value of each --compiler=, in order
    // the C++ library of the run (decision 0083 items 2 and 3): the default row, or the one --stdlib= names, or the
    // one the --compiler= program reads
    const cerastes::cxx::Library* library {&cerastes::cxx::libraries().front()};
    bool keep {false};
    std::string keep_path;
    int timeout {300};
    bool strict_init {false};  // --strict-init (decision 0042 item 8)
    bool strict_owner {false}; // --strict-owner (decision 0058 item 3)
    std::string hook;
    // `--cerastes_verify_selftest=vlibc_source_fixture` (decision 0075 item 15): additive, it does not replace the hook.
    bool vlibc_source_fixture {false};
    // `--cerastes_verify_selftest=system_fixture` (decision 0075 item 10 (l)): additive too.
    bool system_fixture {false};
    // `--cerastes_verify_selftest=include_evidence` (record 0083 item 10): additive too.
    bool include_evidence {false};
};

int refuse(const std::string& message)
{
    std::fprintf(stderr, "cerastes: error: %s\n", message.c_str());
    return 2;
}

// drop_assert[=N]: drop the N-th assert (default 0); weaken_invariant: fail the automatic range invariants;
// constant_without_expr: treat a folded constant as having no expression; silicon_timeout: run Silicon with a
// timeout of zero; abort: abort() inside the back end (a front-end crash); internal_error: an EDG internal error raised from the back end
// (both exit status 3); perturb_folded: move every named constant's value and every case value's front-end value to a
// neighbouring value of its type, so the internal guards of decision 0017 fail (exit status 3); perturb_fixed_order: swap the first
// two fixed points of a full expression's call order, so that lowering's fail-closed order check reports its internal error
// (decisions 0021 and 0022 item 12; exit status 3); drop_block_static_assertion: the encoder ignores the static assertions of function
// bodies (neither records nor encodes them), so that the cross-check of decision 0025 item 5 reports them (exit status 2);
// force_base_sets: every full expression takes the base sets (today's, decision 0026 item 2 step 2) instead of the exact ones, so the Viper of a
// program can be compared with the one before exact sets (no change in the verdict, only in how many false alarms remain);
// drop_contract_clause, drop_invariant_clause, drop_check_clause: the encoder loses every contract clause, every loop invariant or every `check` (it comes back without
// a node and without a report), so that the end of the run fails closed (exit status 3, record 0070 item 13's backstop);
// library_fixture: the harness's fixture directory (scripts/testdata/library_fixture/include, compiled in) becomes a second library
// directory (decision 0046 item 10), put first on the front end's system include path so that `#include <name.h>` finds its
// headers; no other directory can be given library trust.  Refused when the directory does not exist.  The one hook that injects no
// fault: a run with it verifies and reports as usual.
// list_events: the back end prints the front end's events and their class as it reads them; unknown_event: it adds an event
// of a kind that it does not know (an internal error, exit status 3).  Both change nothing that is judged.
// drop_pp_scan: the reports of `preprocessor_state_change` and `preprocessor_scan_incomplete` made before the events gate are
// not recorded, so that the gate (pp_events.h) is what refuses; refuse_pp_events: the same, and the gate takes no operator
// event for the platform's and adds one without a position, so that each place where it can report is reached (exit status 2).
// listing_failure: one of the two listing runs of the gate of the unlisted pragmas (pragma_gate.h) cannot open its listing
// (exit status 3).  No run with one of these three ends in `verified`.
// vlibc_source_fixture (decision 0075 item 15; handled before is_hook, see parse_args): cerastes's tests/vlibc/negative (compiled in) becomes a
// second vlibc source directory, so that a must-fail twin of one of vlibc's sources defining a `vlibc_` function is verified as one; a file in any
// other directory is refused.  Additive (it does not replace the hook, so it combines with `silicon_timeout`); the success line names it.  It adds no
// trust to a contract: the definition is still checked against the header's, and no other unit reads a definition's body.
// include_evidence (record 0083 item 10; handled before is_hook, see parse_args): the `#include` lines that the back end takes for
// processed without the front end's listing are compared with it (an internal error where the listing does not show one so).
// Additive; it injects no fault and changes no verdict; the success line names it.
// system_fixture (decision 0075 item 10 (l); handled before is_hook, see parse_args): cerastes's scripts/testdata/system_fixture/include (compiled
// in) becomes a system directory, last on the front end's system include path and among the back end's system directories, so that the tests can
// hold system headers of shapes no header cerastes reads has (a system header's `__has_include` whose operand a macro of the program steers).
// System trust for that one fixed directory of cerastes's own tree, never for a path from the command line or the environment.  Additive (it
// combines with `silicon_timeout`); refused when the directory does not exist; the success line names it.
bool is_hook(const std::string& h)
{
    if (h == "library_fixture" || h == "drop_assert" || h == "weaken_invariant" || h == "constant_without_expr" ||
        h == "perturb_folded" || h == "perturb_fixed_order" || h == "force_base_sets" ||
        h == "drop_block_static_assertion" || h == "drop_contract_clause" || h == "drop_invariant_clause" ||
        h == "drop_check_clause" || h == "silicon_timeout" || h == "abort" || h == "internal_error" ||
        h == "list_events" || h == "unknown_event" || h == "listing_failure" || h == "drop_pp_scan" ||
        h == "refuse_pp_events")
    {
        return true;
    }
    if (h.rfind("drop_assert=", 0U) != 0U || h.size() == 12U)
    {
        return false;
    }
    for (size_t i {12U}; i < h.size(); ++i)
    {
        if (h[i] < '0' || h[i] > '9')
        {
            return false;
        }
    }
    return h.size() < 20U;
}

std::vector<std::string> split_colons(const char* s)
{
    std::vector<std::string> out;
    std::string cur;
    for (const char* p {s}; *p; ++p)
    {
        if (*p == ':')
        {
            if (!cur.empty())
            {
                out.push_back(cur);
            }
            cur.clear();
        }
        else
        {
            cur += *p;
        }
    }
    if (!cur.empty())
    {
        out.push_back(cur);
    }
    return out;
}

bool ends_with(const std::string& s, const char* suffix)
{
    size_t n {std::strlen(suffix)};
    return s.size() >= n && s.compare(s.size() - n, n, suffix) == 0;
}

// Sets the run's C++ library from the --stdlib= options, once the language is known.  Returns 0, else the exit status.
int choose_stdlib(Args& a)
{
    const cerastes::cxx::Choice chosen {
        cerastes::cxx::choose_library(a.stdlib, a.std_mode == "c23", cerastes::cxx::libraries())};
    if (!chosen.refusal.empty())
    {
        return refuse(chosen.refusal);
    }
    a.library = chosen.library;
    return 0;
}

// --compiler= (decision 0083 item 3): the program is run once and asked which C++ library it reads, and that row is the
// run's.  Returns 0, else the exit status.
int choose_by_asking(Args& a)
{
    const std::string named {a.stdlib.empty() ? std::string() : a.stdlib.front()};
    const std::string& program {a.compiler.front()};
#ifdef __APPLE__
    constexpr bool macos {true};
#else
    constexpr bool macos {false};
#endif
    const cerastes::cxx::Choice chosen {cerastes::cxx::choose_by_compiler(
        program, cerastes::cxx::run_compiler(program, cerastes::cxx::compiler_arguments(named), 10), named,
        cerastes::cxx::libraries(), split_colons(CERASTES_TOOL_C_SYS_INCLUDES), macos)};
    if (!chosen.refusal.empty())
    {
        return refuse(chosen.refusal);
    }
    a.library = chosen.library;
    return 0;
}

// Returns 0 to go on, else the exit status (a refusal, or --help).
int parse_args(int argc, char** argv, Args& a)
{
    for (int i {0}; i < argc; ++i)
    {
        const std::string s {argv[i]};
        auto value_of = [&](const char* flag, std::string* out) -> int
        {
            // `-I dir` / `-Idir`: the value is the rest of the word, or the next word.
            if (s.size() > 2U)
            {
                *out = s.substr(2U);
                return 0;
            }
            if (i + 1 >= argc)
            {
                return refuse(std::string("option ") + flag + " needs a value");
            }
            *out = argv[++i];
            return 0;
        };
        if (s == "--help" || s == "-h")
        {
            std::fputs(kUsage, stdout);
            return -1;
        }
        else if (s == "--version")
        {
            print_version();
            return -1;
        }
        else if (s.rfind("--std=", 0U) == 0U)
        {
            std::string v {s.substr(6U)};
            if (v != "c++20" && v != "c23")
            {
                return refuse(
                    "--std=" + v +
                    " is not supported: use --std=c++20 or --std=c23 (GNU emulation and C before C23 are refused)");
            }
            a.std_mode = v;
        }
        else if (s.rfind("--stdlib=", 0U) == 0U)
        {
            a.stdlib.push_back(s.substr(9U));
        }
        else if (s.rfind("--compiler=", 0U) == 0U)
        {
            a.compiler.push_back(s.substr(11U));
        }
        else if (s == "--keep-vpr")
        {
            a.keep = true;
        }
        else if (s.rfind("--keep-vpr=", 0U) == 0U)
        {
            a.keep = true;
            a.keep_path = s.substr(11U);
            if (a.keep_path.empty())
            {
                return refuse("--keep-vpr= needs a path");
            }
        }
        else if (s == "--strict-init")
        {
            a.strict_init = true;
        }
        else if (s == "--strict-owner")
        {
            a.strict_owner = true;
        }
        else if (s.rfind("--timeout=", 0U) == 0U)
        {
            const std::string v {s.substr(10U)};
            char* end {nullptr};
            long t {std::strtol(v.c_str(), &end, 10)};
            if (v.empty() || *end != '\0' || t < 1 || t > 86400)
            {
                return refuse("--timeout needs a whole number of seconds from 1 to 86400");
            }
            a.timeout = static_cast<int>(t);
        }
        else if (s == "--cerastes_verify_selftest=vlibc_source_fixture")
        {
            a.vlibc_source_fixture = true;
        }
        else if (s == "--cerastes_verify_selftest=include_evidence")
        {
            a.include_evidence = true;
        }
        else if (s == "--cerastes_verify_selftest=system_fixture")
        {
            a.system_fixture = true;
        }
        else if (s.rfind("--cerastes_verify_selftest=", 0U) == 0U)
        {
            a.hook = s.substr(27U);
            if (!is_hook(a.hook))
            {
                return refuse("unknown self-test hook \"" + a.hook + "\"");
            }
        }
        else if (s.rfind("-I", 0U) == 0U)
        {
            std::string dir;
            if (int rc = value_of("-I", &dir))
            {
                return rc;
            }
            if (dir.empty())
            {
                return refuse("-I needs a directory");
            }
            // `-I-` makes every directory before it quote-only, which would take the shim and the platform's headers out of reach of
            // `#include <...>`; a value that starts with `-` is no directory (decision 0046 item 2).
            if (dir[0U] == '-')
            {
                return refuse(
                    "-I" + dir +
                    " is not supported (an include directory cannot start with `-`; `-I-` is refused: decision 0046)");
            }
            if (const std::optional<std::string> why {cerastes::include_directory_refusal(dir)})
            {
                return refuse(*why);
            }
            // a C++ library's directory is chosen by --stdlib= alone (decision 0083 item 5), in C and in C++
            if (const std::optional<std::string> why {
                    cerastes::cxx::library_directory_refusal(dir, cerastes::cxx::libraries())})
            {
                return refuse(*why);
            }
            a.includes.push_back(dir);
        }
        else if (s.rfind("-D", 0U) == 0U || s.rfind("-U", 0U) == 0U)
        {
            std::string v;
            if (int rc = value_of(s.rfind("-D", 0U) == 0U ? "-D" : "-U", &v))
            {
                return rc;
            }
            const char* opt {s[1U] == 'D' ? "-D" : "-U"};
            if (v.empty())
            {
                return refuse(std::string(opt) + " needs a name");
            }
            std::string why {cerastes::args::macro_refusal(v, opt, /*verify_mode=*/true)};
            if (!why.empty())
            {
                return refuse(why);
            }
            a.macro_options.push_back(std::string(opt) + v);
        }
        else if (!s.empty() && s[0U] == '-')
        {
            return refuse("option \"" + s +
                          "\" is not supported by \"cerastes verify\" (run `cerastes verify --help`)");
        }
        else
        {
            if (!a.file.empty())
            {
                return refuse("only one source file can be verified at a time (\"" + a.file + "\" and \"" + s + "\")");
            }
            a.file = s;
        }
    }
    if (a.file.empty())
    {
        return refuse("no source file given (usage: cerastes verify <file> [options])");
    }
    if (a.std_mode.empty())
    {
        a.std_mode = ends_with(a.file, ".c") ? "c23" : "c++20";
    }
    if (int rc = choose_stdlib(a))
    {
        return rc;
    }
    if (const std::optional<std::string> why {
            cerastes::cxx::compiler_option_refusal(a.compiler, a.std_mode == "c23", a.stdlib)})
    {
        return refuse(*why);
    }
    return 0;
}

bool readable(const char* path, int mode)
{
    return ::access(path, mode) == 0;
}

// EDG reads some environment variables (host_envir.c); a stray one would change what it finds or how it prints.
// The data directory is the configured one (0011 item 3), colors are off, and the others are removed.
void scrub_environment()
{
    for (const char* name : {"USR_INCLUDE", "EDG_MODULES_PATH", "EDG_DEFAULT_SYSTEM_LOCALE", "LIBPATH", "EDG_COLORS",
                             "GCC_COLORS", "EDG_CPPCLI_PORTABLE_ASSEMBLY_PATH", "EDG_CPPCX_INCLUDE_PATH"})
    {
        ::unsetenv(name);
    }
    ::setenv("EDG_BASE", CERASTES_TOOL_EDG_BASE, 1);
    ::setenv("NOCOLOR", "1", 1);
}

// A front-end abort (EDG's internal-error path ends in abort()) or a crash of ours is a tool failure: exit
// status 3 with one line (decision 0011 item 8).  Only async-signal-safe calls.
// The temporary directory of EDG's diagnostics, for the handlers to remove (plain data, async-signal-safe to use).
char g_diag_file[1024] {""};
char g_diag_dir[1024] {""};
// Copies what EDG wrote to its diagnostics file to standard error (so that what it found before a crash or an
// interruption is not lost), then removes the file and its directory.  Raw system calls on a static buffer only.
void dump_and_remove_diag_files()
{
    if (g_diag_file[0] != '\0')
    {
        int fd {::open(g_diag_file, O_RDONLY)};
        if (fd >= 0)
        {
            static char buf[4096];
            ssize_t n;
            while ((n = ::read(fd, buf, sizeof buf)) > 0)
            {
                ssize_t ignored {::write(2, buf, static_cast<size_t>(n))};
                (void)ignored;
            }
            ::close(fd);
        }
        ::unlink(g_diag_file);
    }
    if (g_diag_dir[0] != '\0')
    {
        ::rmdir(g_diag_dir);
    }
}

extern "C" void crash_handler(int)
{
    cerastes::two_readings_signal_cleanup();
    dump_and_remove_diag_files();
    static const char msg[] {"cerastes: error: internal error in the front end (the program was not checked)\n"};
    ssize_t ignored {::write(2, msg, sizeof msg - 1U)};
    (void)ignored;
    ::_exit(3);
}

void install_crash_handlers()
{
    struct sigaction sa;
    sigemptyset(&sa.sa_mask);
    sa.sa_handler = crash_handler;
    sa.sa_flags = 0;
    for (int sig : {SIGABRT, SIGSEGV, SIGBUS, SIGILL, SIGFPE})
    {
        ::sigaction(sig, &sa, nullptr);
    }
}

// SIGINT, SIGTERM and SIGHUP at any time (decision 0011 item 11).  EDG installs its own handlers for them while it
// starts, which exit with status 4 and lose what it wrote; so the signals are blocked in every thread, and a thread of
// ours waits for them: it kills Silicon's process group, shows EDG's diagnostics, removes the temporary files and
// exits with status 3.
void* signal_thread(void*)
{
    sigset_t set;
    sigemptyset(&set);
    for (int sig : {SIGINT, SIGTERM, SIGHUP})
    {
        sigaddset(&set, sig);
    }
    int sig {0};
    sigwait(&set, &sig);
    cerastes::silicon_signal_cleanup();
    cerastes::two_readings_signal_cleanup();
    cerastes::cxx::compiler_signal_cleanup();
    std::fflush(nullptr);
    dump_and_remove_diag_files();
    static const char msg[] {"cerastes: error: interrupted (the program was not checked)\n"};
    ssize_t ignored {::write(2, msg, sizeof msg - 1U)};
    (void)ignored;
    ::_exit(3);
    return nullptr;
}

// (once: the run with --compiler= installs them before it starts that program)
void install_terminate_handlers()
{
    static bool installed {false};
    if (installed)
    {
        return;
    }
    installed = true;
    sigset_t set;
    sigemptyset(&set);
    for (int sig : {SIGINT, SIGTERM, SIGHUP})
    {
        sigaddset(&set, sig);
    }
    pthread_sigmask(SIG_BLOCK, &set, nullptr);
    pthread_t t;
    if (pthread_create(&t, nullptr, signal_thread, nullptr) == 0)
    {
        pthread_detach(t);
    }
}

std::string slurp(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// EDG's internal errors are reported like diagnostics (`internal error #2656: assertion failed ...`), and exit with
// the same status as a catastrophic error such as a missing source file (EXIT_ON_INTERNAL_ERROR): tell them apart
// by the severity word, at the start of a line or after the position.
bool has_internal_error(const std::string& text)
{
    // `"file", line N: internal error #M: ...` or, without a position, `Internal error #M: ...`, at the start of a
    // line: the format of EDG's own diagnostic, which text in the program (`#warning "x: internal error #1"`) cannot
    // produce at the start of a line.
    static const std::regex re(R"(^(\"[^\n]*\", line [0-9]+: )?[Ii]nternal error #[0-9]+: )", std::regex::multiline);
    return std::regex_search(text, re);
}

// The EDG command line of a verify run (without the source file and the diagnostics file), the library directories and the platform's system
// include directories (decision 0011 item 2).
struct EdgCommand
{
    std::vector<std::string> edg;
    std::vector<std::string> sys_includes;
    std::vector<std::string> library_dirs;
    // the words of the third reading, the user's directories first (0011, 2026-12-28); empty without a user `-I`
    std::vector<std::string> user_first;
    // the words of the build's reading, without vlibc's shim directory (decision 0083 item 10), and that directory
    std::vector<std::string> build;
    std::string shim;
    std::vector<std::string> vlibc_source_dirs; // decision 0075 item 15
    std::string system_fixture_dir;             // decision 0075 item 10 (l): "" unless the self-test option names it
    int rc {0}; // nonzero: a refusal or a tool failure was printed, this is the exit status
};

EdgCommand build_edg_command(const Args& a, bool probe)
{
    EdgCommand out;
    const bool c_mode {a.std_mode == "c23"};
    out.sys_includes =
        cerastes::cxx::system_includes_of(c_mode, *a.library, split_colons(CERASTES_TOOL_C_SYS_INCLUDES));
    const std::vector<std::string>& sys_includes {out.sys_includes};

    // The EDG command line: ours entirely (0011 item 2).
    std::vector<std::string>& edg {out.edg};
    edg = {
        "cerastes",
        "-D__CERASTES__=1", // before the user's options (0008)
#if defined(__APPLE__)
        // Decision 0075 item 14 (macOS): Apple's <_types.h> defines _FORTIFY_SOURCE as 2 when nothing has, and <_string.h> then (C only)
        // includes <secure/_string.h>, which turns a call of memcpy, memset, strcpy and kin into __builtin___memcpy_chk and kin, a
        // builtin with no contract.  Linux, and Windows/WSL, get nothing.
        "-D_FORTIFY_SOURCE=0",
#endif
        std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION,
    };
    // Decision 0046: the library directory is <vlibc>/include/vlibc (the shim); <vlibc>/include is searched too, for <vlibc/...>.  Both come
    // before the platform's directories, so a bare <stdlib.h> (the program's, or a system header's) reaches the shim, whose
    // `#include_next` continues with the platform's header; EDG flags both as system, cerastes decides by path (item 3).  The
    // library_fixture hook (item 10) adds its fixture directory, first.
    const std::string vlibc_include {cerastes::canonical_path(CERASTES_TOOL_VLIBC_INCLUDE_DIR)};
    const std::string vlibc_shim {cerastes::canonical_path(std::string(CERASTES_TOOL_VLIBC_INCLUDE_DIR) + "/vlibc")};
    if (vlibc_include.empty() || vlibc_shim.empty())
    {
        std::fprintf(stderr, "cerastes: error: vlibc is missing (%s): run scripts/bootstrap.sh\n",
                     CERASTES_TOOL_VLIBC_INCLUDE_DIR);
        out.rc = 3;
        return out;
    }
    std::vector<std::string>& library_dirs {out.library_dirs};
    library_dirs.push_back(vlibc_shim);
    if (a.hook == "library_fixture")
    {
        const std::string fixture {cerastes::canonical_path(CERASTES_TOOL_LIBRARY_FIXTURE_DIR)};
        if (fixture.empty())
        {
            out.rc = refuse(std::string("the library_fixture hook needs the directory ") +
                            CERASTES_TOOL_LIBRARY_FIXTURE_DIR);
            return out;
        }
        library_dirs.push_back(fixture);
        edg.push_back("--sys_include=" + fixture);
    }
    // Decision 0075 item 15: vlibc's own sources.  A missing or empty directory gives no vlibc source file.  The self-test option adds the one compiled-in
    // directory of the twins, and only a file directly in it may be run (no path is ever read from the command line or the environment).
    if (const std::string src {cerastes::canonical_path(CERASTES_TOOL_VLIBC_SOURCE_DIR)}; !src.empty())
    {
        out.vlibc_source_dirs.push_back(src);
    }
    if (a.vlibc_source_fixture)
    {
        const std::string fixture {cerastes::canonical_path(CERASTES_TOOL_VLIBC_SOURCE_FIXTURE_DIR)};
        const std::string dir {cerastes::canonical_path(std::filesystem::path(a.file).parent_path().empty()
                                                            ? std::string(".")
                                                            : std::filesystem::path(a.file).parent_path().string())};
        if (fixture.empty() || dir != fixture)
        {
            out.rc = refuse(std::string("the vlibc_source_fixture self-test option reads only ") +
                            CERASTES_TOOL_VLIBC_SOURCE_FIXTURE_DIR + ": \"" + a.file + "\" is not in it");
            return out;
        }
        out.vlibc_source_dirs.push_back(fixture);
    }
    // `probe` (`--cerastes_print_edg_command`, for scripts/check_vlibc_headers.sh): the two vlibc directories are plain include directories in the
    // same places, so that the shim is not a system directory and EDG's own relaxations for system files do not apply to vlibc's text.
    edg.push_back((probe ? "-I" : "--sys_include=") + vlibc_shim);
    edg.push_back((probe ? "-I" : "--sys_include=") + vlibc_include);
    // Decision 0011 item 4 (question 633): /usr/local/include is a user directory to the path rule, so the front end gets it as an ordinary
    // include directory, at its place in the list; a header there that the program's own text includes is then read without the relaxations
    // for system files (one reached through a system file is still marked by the front end and refused, item 4's "No program file read as a
    // system file").  The walk mode (scripts/cerastes-fe.sh) is IL evidence and keeps `--sys_include=` for every directory.
    for (const std::string& o : cerastes::platform_include_options(sys_includes, cerastes::user_system_directory()))
    {
        edg.push_back(o);
    }
    // include/ holds <cerastes.h>; as a system include directory, diagnostics for macros used in the caller's file
    // still point at the caller's file (as scripts/cerastes-fe.sh does).
    edg.push_back(std::string("--sys_include=") + CERASTES_TOOL_INCLUDE_DIR);
    // Decision 0075 item 10 (l): the system fixture, last, so that no other header resolves differently.
    if (a.system_fixture)
    {
        out.system_fixture_dir = cerastes::canonical_path(CERASTES_TOOL_SYSTEM_FIXTURE_DIR);
        if (out.system_fixture_dir.empty())
        {
            out.rc = refuse(std::string("the system_fixture self-test option needs the directory ") +
                            CERASTES_TOOL_SYSTEM_FIXTURE_DIR);
            return out;
        }
        edg.push_back("--sys_include=" + out.system_fixture_dir);
    }
    edg.push_back(c_mode ? "--c23" : "--c++20");
    edg.push_back("--display_error_number");
    // One line per diagnostic whatever the length of the path (EDG would wrap it before the error number), so that a
    // diagnostic can be read by a program (0011 item 9).  No colors.
    edg.push_back("--no_wrap_diagnostics");
    edg.push_back("--no_colors");
    // The warnings the verifier reports itself (0010 item 12): constant-folding warnings, unused variables, etc.
    // #2803 (an unrecognized attribute) is replaced by the error `unrecognized_attribute` (0011 item 7).
    // #546 (a jump bypasses an initialization) is replaced by cerastes's own rejection of every such jump: a switch body
    // declaration with an initializer that a later case label skips, and a goto past a declaration with an initializer, both
    // `unsupported_statement` (0014 items 1 and 7; 0015 item 2; a declaration without one may be jumped past, 0019 item 6,
    // but not that of a `const` local held in a cell: 0078 item 2).  #1305 (a function declared not to return may return)
    // is replaced by the `noreturn` check at every reachable `return` and closing brace (0015 item 4).  #1901 (C: use of a const variable in a constant expression, which EDG
    // accepts as an extension) is NOT suppressed, and in C mode it is an error: strict ISO C refuses every constant-expression
    // context (a case value, `_Static_assert`, a file-scope initializer, an array bound) that names an object (C23 6.6p8;
    // 0017 item 2).  The encoder also rejects a case value and a constant's initializer that name an object itself
    // (defence in depth: the diagnostic pragmas that could downgrade #1901 are rejected below).  #188 (C: an enumerated type
    // mixed with another type, as in `enum color c = 2;` or `case 1:` over an enumeration) is replaced by the `conversion`
    // check of every conversion into an enumeration (decision 0018 item 5; P27).
    // #541: vlibc keeps the platform's noexcept, so a program's own declaration without it warns; gcc and clang do not (2147).
    edg.push_back("--diag_suppress=61,62,63,39,179,68,69,188,541,546,940,1305,2803");
    // #549 (a variable is used before its value is set) goes by the order of the source, not by paths: it misses the one-armed
    // `if (c) x = 1; return x;` and fires on a dead read, so it is no evidence either way.  cerastes checks every read of a local
    // declared without an initializer itself, on each feasible path (`uninitialized`, decision 0019 items 3 and 7).  The option
    // turns the check off for good: a diagnostic pragma cannot turn it back on, unlike `--diag_suppress=549` (P29).
    edg.push_back("--no_use_before_set_warnings");
    // C: #257 (a `const` local without an initializer, a warning in C and an error in C++) is replaced by cerastes's own
    // rejection of every such local (decision 0019 item 1; P28).  At file scope C gives no #257 (0017 handles `const int z;`).
    if (c_mode)
    {
        edg.push_back("--diag_suppress=257");
    }
    if (c_mode)
    {
        edg.push_back("--diag_error=1901");
    }
    // A pragma EDG does not understand (#161 unrecognized #pragma, #1675 unrecognized GCC pragma) refuses the file: clang may
    // act on it (`#pragma clang attribute push (__attribute__((weak)), apply_to = ...)`, `#pragma GCC ...`) while EDG records
    // nothing, so the verified code would not be what runs (0011 item 7, 0017 item 2).  EDG's own diagnostic pragmas
    // (`#pragma diag_suppress 161`) could turn these errors off again; EDG keeps no IL entry for them, so
    // install_diag_pragma_recorder() records them as EDG processes them and the encoder rejects each one in a verified file
    // (diagnostic_pragma_in_verify).
    edg.push_back("--diag_error=161,1675");
    // #1665 (a `##` that does not form one valid token) is a discretionary warning in EDG, which then lexes the joined text again:
    // `CAT(X, 1e+_Pragma)` becomes `X1e` and the identifier `_Pragma`, an operator hidden in a pp-number that no scan of the files can
    // see (Audit G4; decision 0074 item 18).  gcc and clang refuse an invalid paste, so no program that a native build accepts is lost.
    // A diagnostic pragma in a verified file is rejected like the ones above.
    edg.push_back("--diag_error=1665");
    // Character literals EDG truncates or gives an implementation-defined value are refused (decision 0023 item 8; P40):
    // #1422 (a multi-character literal such as 'ab': an implementation-defined value, `-Wmultichar` in both compilers),
    // #1654 ('abcde': the leading characters are dropped), #26 (`L'ab'`, `u'ab'`, `U'ab'` keep only their first character in
    // C; already an error in C++) and #3255 (C: a UTF-16 literal such as `u'\U0001F600'` does not fit and is truncated; C++ has
    // a hard error #1535 of its own).  The diagnostic pragmas that could lower them again are rejected in verified files.
    edg.push_back("--diag_error=1422,1654,26,3255");
    // C: pointers of incompatible object types are warnings in EDG's C mode and errors in C++ (decision 0032 item 3; P56, audit round 4's
    // reopened item): #42 (`pi == pl`), #144 (`long *pl = pi;`, and `int *c = pc;` from a `const int *`), #513 (`pl = pi;`) and #167 (an
    // incompatible argument).  A conversion the front end accepts there would otherwise reach the encoder as a node it must reject.
    // C++ has #144 and #167 as discretionary warnings for exactly one shape, `int **` to `const int **` (an initializer, an argument), which clang++ and
    // g++ reject (it would let `*c = &constant` launder a const; decision 0040 item 2, P62 H1); every other #144/#167 there is already an error.
    // C: #1162 (`int a[3] = {1, 2, 3, 4};`: excess initializers are ignored) is only a warning in EDG's C mode, and the IL then has no trace of the
    // dropped elements (P78 F3), so verifying would silently prove another program.  clang (`-Wexcess-initializers`) and GCC warn by default; C++ has
    // the hard error #146 (decision 0059 item 3).
    // C: #1828 (`char s[2] = "abc";`: string literal too long, excess characters ignored) is only a warning in EDG's C mode, and the constant is already cut to
    // the array's length, so verifying would silently prove another program.  gcc warns with no option (clang with -Wexcess-initializers); C++ has the hard
    // error #144.  The same rule as #1162 above and record 0020 item 5's union rule (record 0075 item 2).
    // #138 (`register` on an array, or `&` of a `register` variable: EDG's C mode only warns) would let a block-scope `register int a[3]` or `&r` reach the encoder,
    // where the object is a block whose address escapes; a C constraint violation (C23 6.5.3.2p1, 6.3.2.1p3), an error in clang and GCC (decision 0059, audit round 2).
    if (c_mode)
    {
        edg.push_back("--diag_error=42,144,167,513,1162,1828,138");
    }
    else
    {
        edg.push_back("--diag_error=144,167");
    }
    // #175 (subscript out of range: `a[3]` or `&a[4]` of an `int a[3]`, a constant index whatever the spelling, also in code that cannot run) is an error in both
    // modes: clang warns by default (-Warray-bounds), and the strictest reading applies (decision 0059 item 4; owner's rule).
    edg.push_back("--diag_error=175");
    // #if and #elif are computed by the front end in its own types (a character constant, and in C++ a comparison and `true`, in `int`), the
    // compilers in 64 bits, so that `#if ('a' << 25) < 0` takes another branch here than in the program that is built (question 1021).
    // Every value of a preprocessing expression that is not the mathematical result is an error (the fork's diagnostic, by its tag; in a
    // system header too).
    edg.push_back("--diag_error=pp_value_wraps");
    // A header named without a suffix is that file only: the front end's default also tries `<name>.stdh`, which no compiler does, so
    // that `-I a -I b` with `a/foo.stdh` and `b/foo` read another file than the build (0011, amendment of 2026-12-28).
    edg.push_back("--incl_suffixes=::");
    // Decision 0011, amendment of 2026-12-28 (question 2129): every include directory above is the driver's own.  Here the user's
    // follow them; in the third reading they stand first.  A compiler's private directory is not the user's to place.
    if (const std::optional<std::string> why {cerastes::private_directory_refusal(edg, a.includes)})
    {
        out.rc = refuse(*why);
        return out;
    }
    if (!a.includes.empty())
    {
        out.user_first = cerastes::user_directories_first(edg, a.includes, sys_includes);
    }
    // Decision 0083 item 10, the build's reading: the driver's words without the shim directory's option (never the user's own
    // words for that directory), the user's directories first.
    out.shim = vlibc_shim;
    for (const std::string& w : edg)
    {
        if (w != (probe ? "-I" : "--sys_include=") + vlibc_shim)
        {
            out.build.push_back(w);
        }
    }
    if (!a.includes.empty())
    {
        out.build = cerastes::user_directories_first(out.build, a.includes, sys_includes);
    }
    for (const std::string& d : a.includes)
    {
        edg.push_back("-I" + d);
    }
    for (const std::string& m : a.macro_options)
    {
        edg.push_back(m);
        if (!a.includes.empty())
        {
            out.user_first.push_back(m);
        }
        out.build.push_back(m);
    }
    return out;
}

int verify_command(int argc, char** argv)
{
    Args a;
    if (int rc = parse_args(argc, argv, a))
    {
        return rc < 0 ? 0 : rc;
    }

    cerastes::SiliconTools tools {CERASTES_TOOL_JAVA, CERASTES_TOOL_SILICON_JAR, CERASTES_TOOL_Z3};
    for (const std::string* t : {&tools.java, &tools.jar, &tools.z3})
    {
        if (!readable(t->c_str(), t == &tools.jar ? R_OK : X_OK))
        {
            std::fprintf(stderr, "cerastes: error: the tool %s is missing: run scripts/bootstrap.sh\n", t->c_str());
            return 3;
        }
    }

    if (!a.compiler.empty())
    {
        install_terminate_handlers(); // an interrupt reaches the program's process group too
        if (int rc = choose_by_asking(a))
        {
            return rc;
        }
    }

    EdgCommand cmd {build_edg_command(a, /*probe=*/false)};
    if (cmd.rc != 0)
    {
        return cmd.rc;
    }
    // A C++ library whose directories are gone since bootstrap is a tool failure, before the front end and the readings
    // read anything: a missing directory is passed by (decision 0083 item 5).
    if (a.std_mode != "c23")
    {
        if (const std::optional<std::string> why {cerastes::cxx::library_missing(*a.library)})
        {
            std::fprintf(stderr, "cerastes: error: %s\n", why->c_str());
            return 3;
        }
    }
    std::vector<std::string> edg {std::move(cmd.edg)};
    const std::vector<std::string>& sys_includes {cmd.sys_includes};
    const std::vector<std::string>& library_dirs {cmd.library_dirs};
    edg.push_back(a.file);
    // the command line of the two readings (decision 0011 item 4): the run's own, without the diagnostics file
    const std::vector<std::string> reading_edg {edg};
    // and that of the third (amendment of 2026-12-28), the user's directories first
    std::vector<std::string> user_first_edg {std::move(cmd.user_first)};
    if (!user_first_edg.empty())
    {
        user_first_edg.push_back(a.file);
    }
    // and that of the program's build (decision 0083 item 10)
    std::vector<std::string> build_edg {std::move(cmd.build)};
    build_edg.push_back(a.file);
    // EDG's diagnostics go to a file of ours first, so that the driver can tell an internal error from a missing
    // source file; they are copied to standard error as they are.
    std::string diag_dir;
    {
        std::error_code ec;
        std::filesystem::path base {std::filesystem::temp_directory_path(ec)};
        if (ec)
        {
            base = "/tmp";
        }
        std::string templ {(base / "cerastes-diag-XXXXXX").string()};
        std::vector<char> buf(templ.begin(), templ.end());
        buf.push_back('\0');
        if (::mkdtemp(buf.data()) == nullptr)
        {
            std::fprintf(stderr, "cerastes: error: cannot create a temporary directory\n");
            return 3;
        }
        diag_dir = buf.data();
    }
    const std::string diag_file {diag_dir + "/diagnostics.txt"};
    std::snprintf(g_diag_dir, sizeof g_diag_dir, "%s", diag_dir.c_str());
    std::snprintf(g_diag_file, sizeof g_diag_file, "%s", diag_file.c_str());
    // (before the source file, which stays last)
    edg.insert(edg.end() - 1, {"--error_output", diag_file});
    std::vector<char*> edg_argv;
    for (std::string& s : edg)
    {
        edg_argv.push_back(s.data());
    }
    edg_argv.push_back(nullptr);

    cerastes::VerifyConfig& cfg {cerastes::verify_config()};
    cfg.on = true;
    cfg.hook = a.hook;
    cfg.include_evidence = a.include_evidence;
    cfg.strict_init = a.strict_init;
    cfg.strict_owner = a.strict_owner;
    cfg.library_dirs = library_dirs;
    cfg.vlibc_source_dirs = cmd.vlibc_source_dirs;
    cfg.cxx_libraries = cerastes::cxx::back_end_rows(*a.library, a.std_mode == "c23", cerastes::cxx::libraries());
    // The vlibc directories are not among the platform's: system_dirs is the platform's only (a file below a library directory is never system).
    cfg.system_dirs = cerastes::system_directories(sys_includes, a.includes, library_dirs);
    if (!cmd.system_fixture_dir.empty())
    {
        cfg.system_dirs.push_back(cmd.system_fixture_dir); // decision 0075 item 10 (l): the test-only system fixture
    }
    cfg.cerastes_header = cerastes::canonical_path(std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h");

    // A system file is never the subject of a run (item 4): verifying one would check, and trust, nothing of ours.
    if (cerastes::is_system_file(cfg.system_dirs, cfg.cerastes_header, a.file, cfg.library_dirs))
    {
        std::error_code ec;
        std::filesystem::remove_all(diag_dir, ec);
        return refuse("\"" + a.file +
                      "\" is a system file: it is only ever used through its contracts, never verified");
    }
    // The kept Viper files must not overwrite the program (a mistyped --keep-vpr path, or a source named <stem>.vpr
    // when the default path is used).
    if (a.keep)
    {
        std::string keep {a.keep_path};
        if (keep.empty())
        {
            std::string stem {a.file};
            size_t slash {stem.find_last_of('/')};
            if (slash != std::string::npos)
            {
                stem = stem.substr(slash + 1U);
            }
            size_t dot {stem.find_last_of('.')};
            if (dot != std::string::npos && dot > 0U)
            {
                stem = stem.substr(0U, dot);
            }
            keep = stem + ".vpr";
        }
        const std::string src {cerastes::canonical_path(a.file)};
        for (const std::string& k : {keep, keep + ".map"})
        {
            if (k == a.file || (!src.empty() && cerastes::canonical_path(k) == src))
            {
                std::error_code ec;
                std::filesystem::remove_all(diag_dir, ec);
                return refuse("--keep-vpr path " + keep + " would overwrite the source file");
            }
        }
    }

    scrub_environment();
    // Decision 0011 item 4, "No annotation that changes the program beside it": the program is preprocessed twice more, beside the
    // front end (and, with a user `-I`, a third time); the readings are compared only once nothing else has refused the program.
    cerastes::TwoReadings readings;
    std::string readings_problem;
    readings.set_build_reading(build_edg, cmd.shim,
                               [](const std::string& name)
                               {
                                   return cerastes::is_system_file(name);
                               });
    const bool readings_started {readings.start(reading_edg, user_first_edg, a.file, a.std_mode != "c23",
                                                std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h",
                                                readings_problem)};
    install_crash_handlers();
    install_terminate_handlers();
    cerastes::register_cerastes_annotations();
    cerastes::install_diag_pragma_recorder();
    cerastes::install_refused_pragma_recorders();
    cerastes::request_front_end_events();
    const int edg_status {edg_main(static_cast<int>(edg_argv.size()) - 1, edg_argv.data())};
    std::fflush(stderr);
    const std::string diagnostics {slurp(diag_file)};
    {
        std::error_code ec;
        std::filesystem::remove_all(diag_dir, ec);
        g_diag_file[0] = g_diag_dir[0] = '\0';
    }
    std::fputs(diagnostics.c_str(), stderr);
    std::fflush(stderr);
    if (has_internal_error(diagnostics))
    {
        std::fprintf(stderr, "cerastes: error: internal error in the front end (the program was not checked)\n");
        return 3;
    }
    if (cerastes::front_end_exit_status(cfg.out, edg_status) == 3)
    {
        // Decision 0022 item 12: lowering's internal errors, the emitter's problems and the encoder's "encoded twice" guard; their
        // diagnostics were printed above.
        std::fprintf(stderr, "cerastes: error: internal inconsistency in the encoder (the program was not checked)\n");
        return 3;
    }
    if (edg_status != 0)
    {
        return 2; // EDG's and cerastes's diagnostics are on standard error
    }
    if (!cerastes::back_end_ran())
    {
        std::fprintf(
            stderr,
            "cerastes: error: the front end finished without running the cerastes back end: nothing was checked\n");
        return 3;
    }
    if (!cfg.out.encoded)
    {
        std::fprintf(stderr, "cerastes: error: the encoder produced no program: nothing was checked\n");
        return 3;
    }

    if (cfg.out.functions == 0)
    {
        std::fprintf(
            stderr,
            "cerastes: error: %s: nothing to verify (no function with a body, and none called through a contract, in this file or its user headers)\n",
            a.file.c_str());
        return 2;
    }

    // Before the kept Viper files are written and before Silicon.
    if (!readings_started)
    {
        std::fprintf(stderr, "cerastes: error: %s (the program was not checked)\n", readings_problem.c_str());
        return 3;
    }
    // The program's own text, for the report of the third reading
    auto own_file = [&cfg](const std::string& name)
    {
        return cerastes::is_program_file(cfg.system_dirs, cfg.cerastes_header, cfg.library_dirs, cfg.vlibc_source_dirs,
                                         name);
    };
    if (const cerastes::ReadingsResult r {readings.finish(own_file)}; r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }
    // Record 0074 item 18: an operator and its operand stand in one system file, as the annotated reading shows them.
    if (const cerastes::ReadingsResult r {readings.check_pragma_operators(
            [](const std::string& name)
            {
                return cerastes::is_system_file(name);
            })};
        r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }
    // Record 0020, the amendment of 2026-12-26, item 4: a query of the evaluation mode, and in C++ a statement expression,
    // in the text of a verified file.
    if (const cerastes::ReadingsResult r {readings.check_evaluation_modes(
            [](const std::string& name)
            {
                return cerastes::is_system_file(name);
            })};
        r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }
    // Record 0084 C7 (v): in C++, what stands in front of every pair of empty braces of a verified file, behind the macro
    // expansion.  Before the constants below, whose report does not name the braces.
    if (a.std_mode != "c23")
    {
        if (const cerastes::ReadingsResult r {readings.check_empty_braces(
                [](const std::string& name)
                {
                    return cerastes::is_system_file(name);
                },
                cfg.out.braced_names_known ? &cfg.out.braced_names : nullptr)};
            r.exit_code != 0)
        {
            std::fputs(r.err.c_str(), stderr);
            std::fflush(stderr);
            return r.exit_code;
        }
    }
    // Record 0020, question 1610: a constant of a verified file that the front end computed and kept nothing of.
    if (!cfg.out.constants_not_kept.empty())
    {
        std::fputs(cfg.out.constants_not_kept.c_str(), stderr);
        std::fprintf(stderr, "%d error%s detected in the compilation of \"%s\".\n", cfg.out.constants_not_kept_count,
                     cfg.out.constants_not_kept_count == 1 ? "" : "s", a.file.c_str());
        std::fflush(stderr);
        return 2;
    }
    // Record 0076 item 8: a pragma that no verified file may hold.  Last, so that a program refused for another reason keeps
    // that error alone.
    if (!cfg.out.refused_pragmas.empty())
    {
        std::fputs(cfg.out.refused_pragmas.c_str(), stderr);
        // the front end's summary line, which these errors come too late for
        std::fprintf(stderr, "%d error%s detected in the compilation of \"%s\".\n", cfg.out.refused_pragma_count,
                     cfg.out.refused_pragma_count == 1 ? "" : "s", a.file.c_str());
        std::fflush(stderr);
        return 2;
    }
    // (the annotated reading, kept for the check of the includes below: the listing runs remove the readings' files)
    const std::optional<std::string> annotated {readings.output(false)};
    // (and the erased one, the text that a compiler reads, for the check of `noreturn` below)
    const std::optional<std::string> erased {readings.output(true)};
    // Record 0084 C9: in C++, every template argument list of a verified file.  Judged here, where the reading is still there,
    // and reported behind the gates below, so that a program refused by one of them keeps that error.
    cerastes::ReadingsResult lists;
    if (a.std_mode != "c23")
    {
        lists = readings.check_written_lists(
            [](const std::string& name)
            {
                return cerastes::is_system_file(name);
            },
            [&cfg](const std::string& name)
            {
                return !cfg.cxx_libraries.empty() && cerastes::is_library_file(cfg.cxx_libraries.front().dirs, name);
            },
            cfg.out.written_names_known ? &cfg.out.written_names : nullptr);
    }
    // Record 0017's closed list of pragmas, after everything else (a last gate): a pragma line that is not on it, unless the
    // front end skipped it in both readings.
    if (!cfg.out.unlisted_pragmas.empty())
    {
        // the readings' files are removed before the next runs: the signal cleanup knows one set
        readings.stop();
        const cerastes::ReadingsResult r {cerastes::check_unlisted_pragmas(
            cfg.out.unlisted_pragmas, reading_edg, a.file, a.std_mode != "c23",
            std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h", a.hook == "listing_failure")};
        if (r.exit_code != 0)
        {
            std::fputs(r.err.c_str(), stderr);
            std::fflush(stderr);
            return r.exit_code;
        }
    }

    // Record 0076 items 25 and 26: what stands above the last include of a user header, and that a header ends what it begins.
    // Behind every other gate, so that every refusal of another kind keeps its text.
    if (const cerastes::ReadingsResult r {
            cerastes::check_includes_first(cfg.out.includes, annotated, a.file, a.macro_options, a.std_mode != "c23")};
        r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }

    // Decision 0011, amendment of 2026-12-28 (question 2129): the program that a compiler reads, with the user's directories
    // first, is this one.  Behind every other gate, so that every refusal of another kind keeps its text.
    if (const cerastes::ReadingsResult r {readings.check_user_directories_first()}; r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }

    // Record 0011, amendment of 2026-12-28 (session 2), and record 0083 item 10: what a compiler reads or types otherwise than
    // the front end.  Behind every other gate, so that every refusal of another kind stands alone.
    // (6) of that amendment (questions 2040 and 2154): a public name that `-O` defines, followed by `(` after macro expansion,
    // where the program has an entity of its own of that name
    if (!cfg.out.optimized_own.empty())
    {
        if (!erased)
        {
            std::fprintf(stderr,
                         "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n");
            return 3;
        }
        auto program = [&own_file](const std::string& name)
        {
            return !own_file(name);
        };
        const bool cplusplus {a.std_mode != "c23"};
        const std::vector<cerastes::ReadingDifference> calls {
            cerastes::optimized_call_findings(*erased, cfg.out.optimized_own, cplusplus, program)};
        const std::vector<std::string> errors {cerastes::optimized_call_errors(calls, cplusplus)};
        for (std::size_t i {0U}; i < errors.size(); ++i)
        {
            cerastes::LateError late;
            late.error = errors[i];
            late.one_a_line = true;
            late.read = {cerastes::canonical_path(calls[i].file), calls[i].line};
            cfg.out.late_errors.push_back(std::move(late));
        }
    }
    // (6) of that amendment: a listed name that a paste can spell is refused where a reading holds it as a token
    if (!cfg.out.formed_names.empty())
    {
        if (!annotated || !erased)
        {
            std::fprintf(stderr,
                         "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n");
            return 3;
        }
        auto program = [&own_file](const std::string& name)
        {
            return !own_file(name);
        };
        const bool cplusplus {a.std_mode != "c23"};
        std::set<std::pair<std::string, unsigned long>> lines;
        for (const std::string* reading : {&*erased, &*annotated})
        {
            const std::vector<cerastes::ReadingDifference> formed {
                cerastes::formed_name_findings(*reading, cfg.out.formed_names, cplusplus, program)};
            const std::vector<std::string> errors {cerastes::optimized_call_errors(formed, cplusplus)};
            for (std::size_t i {0U}; i < errors.size(); ++i)
            {
                if (!lines.insert({formed[i].file, formed[i].line}).second)
                {
                    continue;
                }
                cerastes::LateError late;
                late.error = errors[i];
                late.one_a_line = true;
                late.read = {cerastes::canonical_path(formed[i].file), formed[i].line};
                cfg.out.late_errors.push_back(std::move(late));
            }
        }
    }
    // (7) of that amendment (question 2155): the operand of a `noexcept(E)` specifier, judged here, from the annotated reading,
    // and reported with the others
    if (a.std_mode != "c23")
    {
        if (!annotated || !erased)
        {
            std::fprintf(stderr,
                         "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n");
            return 3;
        }
        // (their lines, so that one line gets one report between (7) and (8))
        auto program = [&own_file](const std::string& name)
        {
            return !own_file(name);
        };
        const std::vector<cerastes::ReadingDifference> operands {
            cerastes::computed_noexcept_findings(*annotated, program)};
        const std::vector<std::string> operand_errors {cerastes::computed_noexcept_errors(*annotated, program)};
        for (std::size_t i {0U}; i < operand_errors.size(); ++i)
        {
            cerastes::LateError late;
            late.error = operand_errors[i];
            late.one_a_line = true;
            late.read = {cerastes::canonical_path(operands[i].file), operands[i].line};
            cfg.out.late_errors.push_back(std::move(late));
        }
        // (8) of that amendment (question 2042): functions with the GNU attribute `noreturn`
        const std::vector<cerastes::ReadingDifference> mentions {
            cerastes::noreturn_findings(*erased, program, cfg.out.noreturn)};
        const std::vector<std::string> mention_errors {cerastes::noreturn_errors(*erased, program, cfg.out.noreturn)};
        for (std::size_t i {0U}; i < mention_errors.size(); ++i)
        {
            cerastes::LateError late;
            late.error = mention_errors[i];
            late.one_a_line = true;
            late.read = {cerastes::canonical_path(mentions[i].file), mentions[i].line};
            cfg.out.late_errors.push_back(std::move(late));
        }
    }
    if (!cfg.out.late_errors.empty() || !cfg.out.evidenced_includes.empty())
    {
        // the readings' files are removed before the next runs: the signal cleanup knows one set
        readings.stop();
        const cerastes::ReadingsResult r {
            cerastes::check_late_errors(cfg.out.late_errors, cfg.out.evidenced_includes, reading_edg, a.file,
                                        a.std_mode != "c23", std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h")};
        if (r.exit_code != 0)
        {
            std::fputs(r.err.c_str(), stderr);
            std::fflush(stderr);
            return r.exit_code;
        }
    }

    // Record 0084 C9, judged above.
    if (lists.exit_code != 0)
    {
        std::fputs(lists.err.c_str(), stderr);
        std::fflush(stderr);
        return lists.exit_code;
    }

    // Decision 0083 item 10, "Another compiler's build, compared": the program that is built, which reads the platform's headers
    // behind <stdlib.h>, <cstdlib> and <string.h>, is the one that was verified.  Made last, so that it stands in no run that has
    // another report.
    if (const cerastes::ReadingsResult r {readings.check_build_reading()}; r.exit_code != 0)
    {
        std::fputs(r.err.c_str(), stderr);
        std::fflush(stderr);
        return r.exit_code;
    }

    cerastes::PipelineOptions po;
    po.tools = tools;
    // Every hook but library_fixture injects a fault: a run with one never ends in `verified` (pipeline.cpp, 0011 item 13).
    // library_fixture only adds a library directory, so its runs end as any other.
    po.hook = a.hook == "library_fixture" ? std::string() : a.hook;
    // the success line names it (decision 0046 item 11)
    po.note = a.hook == "library_fixture" ? "self-test hook library_fixture" : "";
    if (a.vlibc_source_fixture)
    {
        po.note += (po.note.empty() ? "" : ", ");
        po.note += "self-test hook vlibc_source_fixture";
    }
    if (a.include_evidence)
    {
        po.note += (po.note.empty() ? "" : ", ");
        po.note += "self-test hook include_evidence";
    }
    if (a.system_fixture)
    {
        po.note += (po.note.empty() ? "" : ", ");
        po.note += "self-test hook system_fixture";
    }
    po.timeout_seconds = a.hook == "silicon_timeout" ? 0 : a.timeout;
    po.primary_file = a.file;
    po.functions = cfg.out.functions;
    po.built_with = cerastes::cxx::built_with(cfg.cxx_libraries, cfg.out.read_cxx_library);
    if (a.keep)
    {
        if (!a.keep_path.empty())
        {
            po.keep_vpr = a.keep_path;
        }
        else
        {
            std::string stem {a.file};
            size_t slash {stem.find_last_of('/')};
            if (slash != std::string::npos)
            {
                stem = stem.substr(slash + 1U);
            }
            size_t dot {stem.find_last_of('.')};
            if (dot != std::string::npos && dot > 0U)
            {
                stem = stem.substr(0U, dot);
            }
            po.keep_vpr = stem + ".vpr";
        }
    }
    // Record 0011 (6): the reads of the measured groups come behind every other refusal, and the pipeline runs nothing for them
    if (!cfg.out.kept_reads.empty())
    {
        po.refusal = cfg.out.kept_reads + std::to_string(cfg.out.kept_reads_count) + " error" +
                     (cfg.out.kept_reads_count == 1 ? "" : "s") + " detected in the compilation of \"" + a.file +
                     "\".\n";
    }
    cerastes::PipelineResult r {cerastes::run_pipeline(po, cfg.out.vpr, cfg.out.map)};
    std::fputs(r.out.c_str(), stdout);
    std::fputs(r.err.c_str(), stderr);
    std::fflush(stdout);
    std::fflush(stderr);
    return r.exit_code;
}

// One of the two readings of a program (two_readings.h): the front end in preprocess-only mode, with the cerastes attributes
// (`annotated`) or without them (`erased`, as another compiler reads it).  Its output is on standard output.
int preprocess_command(const std::string& reading, int argc, char** argv)
{
    if (reading != cerastes::kAnnotatedReading && reading != cerastes::kErasedReading)
    {
        return refuse("unknown reading \"" + reading + "\"");
    }
    scrub_environment();
    install_crash_handlers();
    if (reading == cerastes::kAnnotatedReading)
    {
        cerastes::register_cerastes_annotations();
    }
    // --separate_pp_tokens (the fork's option): the output shows every token boundary that a macro expansion made; without it
    // two names that an expansion brings together can print as one (two_readings.cpp, tokenize).  Given here, so that every
    // reading has it, whatever the command line; a front end without the option refuses the run.
    char separate[] {"--separate_pp_tokens"};
    std::vector<char*> words(argv, argv + argc);
    words.insert(words.begin() + 1, separate);
    words.push_back(nullptr);
    const int status {edg_main(argc + 1, words.data())};
    // An output that cannot be written is the tool's failure (3), never the program's.  Where the front end notices it first,
    // it ends the process itself with an internal error, which the driver takes the same way.
    return std::ferror(stdout) != 0 || std::fflush(stdout) != 0 ? 3 : status;
}

// Prints what the Silicon-output classifier makes of a recorded output, for the harness self-test to compare with
// scripts/run_tests.py: one `error` line per entry, then one `verdict` line.
int classify_command(const char* path, const char* exit_code)
{
    FILE* f {std::fopen(path, "rb")};
    if (f == nullptr)
    {
        return refuse(std::string("cannot read ") + path);
    }
    std::string text;
    char buf[4096];
    size_t n;
    while ((n = std::fread(buf, 1U, sizeof buf, f)) > 0U)
    {
        text.append(buf, n);
    }
    std::fclose(f);
    cerastes::SiliconVerdict v {cerastes::parse_silicon_output(text, std::atoi(exit_code))};
    for (const cerastes::SiliconError& e : v.errors)
    {
        std::printf("error\t%s\t%s\t%s\t%s\t%d\n", e.viper_id.c_str(), e.category.c_str(), e.reason.c_str(),
                    e.file.c_str(), e.line);
    }
    std::printf("verdict\t%s\t%s\n", v.verified ? "verified" : (v.problem.empty() ? "errors" : "problem"),
                v.problem.c_str());
    return 0;
}

} // namespace

int main(int argc, char** argv)
{
    if (argc < 2)
    {
        std::fputs(kUsage, stderr);
        return 2;
    }
    const std::string cmd {argv[1]};
    if (cmd == "--help" || cmd == "-h" || cmd == "help")
    {
        std::fputs(kUsage, stdout);
        return 0;
    }
    if (cmd == "--version")
    {
        print_version();
        return 0;
    }
    if (cmd == "--selftest")
    {
        cerastes::SiliconTools tools {CERASTES_TOOL_JAVA, CERASTES_TOOL_SILICON_JAR, CERASTES_TOOL_Z3};
        return cerastes::run_selftest(tools);
    }
    if (cmd == cerastes::kPreprocessCommand && argc > 4)
    {
        return preprocess_command(argv[2], argc - 3, argv + 3);
    }
    if (cmd == "--cerastes_dump_configuration" && argc == 2)
    {
        // For scripts/check_edg_config.sh: EDG's own report of the configuration this binary was built with.
        ::setenv("EDG_BASE", CERASTES_TOOL_EDG_BASE, 1);
        static char a0[] {"cerastes"};
        static char a1[] {"--dump_configuration"};
        char* v[] {a0, a1, nullptr};
        return edg_main(2, v);
    }
    if (cmd == "--cerastes_print_edg_command" &&
        (argc == 3 || (argc == 4 && std::string(argv[3]).rfind("--stdlib=", 0U) == 0U)))
    {
        // For scripts/check_vlibc_headers.sh: the EDG arguments `cerastes verify` would pass for <c23|c++20> [--stdlib=<value>] (one per line, the
        // program name and the source file left out), with vlibc's directories as plain include directories (decision 0046 item 3's check).
        Args a;
        a.std_mode = argv[2];
        if (a.std_mode != "c23" && a.std_mode != "c++20")
        {
            return refuse("--cerastes_print_edg_command needs c23 or c++20");
        }
        if (argc == 4)
        {
            a.stdlib.push_back(std::string(argv[3]).substr(9U));
        }
        if (int rc = choose_stdlib(a))
        {
            return rc;
        }
        EdgCommand c {build_edg_command(a, /*probe=*/true)};
        if (c.rc != 0)
        {
            return c.rc;
        }
        for (size_t i {1U}; i < c.edg.size(); ++i)
        {
            std::printf("%s\n", c.edg[i].c_str());
        }
        return 0;
    }
    if (cmd == "--cerastes_classify_silicon" && argc == 4)
    {
        return classify_command(argv[2], argv[3]);
    }
    if (cmd == "verify")
    {
        return verify_command(argc - 2, argv + 2);
    }
    return refuse("unknown command \"" + cmd + "\" (run `cerastes --help`)");
}
