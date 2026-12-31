// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "selftest.h"

#include <unistd.h>

#include <algorithm>
#include <functional>
#include <tuple>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <optional>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "check.h"
#include "config_macros.h"
#include "cxx_library.h"
#include "emit.h"
#include "lower.h"
#include "macro_channel.h"
#include "pipeline.h"
#include "pp_scan.h"
#include "pragma_gate.h"
#include "report.h"
#include "silicon.h"
#include "silicon_output.h"
#include "tool_paths.h"
#include "two_readings.h"
#include "vir.h"
#include "verify_config.h"

namespace cerastes {
namespace {

namespace fs = std::filesystem;

struct Checks
{
    int total {0};
    int failed {0};
    void expect(bool ok, const std::string& what)
    {
        ++total;
        if (!ok)
        {
            ++failed;
            std::fprintf(stderr, "selftest: FAIL: %s\n", what.c_str());
        }
    }
    template <class A, class B>
    void eq(const A& got, const B& want, const std::string& what)
    {
        ++total;
        if (!(got == want))
        {
            ++failed;
            std::fprintf(stderr, "selftest: FAIL: %s\n", what.c_str());
        }
    }
};

void touch(const fs::path& p)
{
    fs::create_directories(p.parent_path());
    std::ofstream(p) << "// x\n";
}

// ---- 0011 item 4: system files by canonical path ---------------------------------------------------------

void test_paths(Checks& c)
{
    std::error_code ec;
    fs::path tmp {fs::temp_directory_path(ec)};
    std::string templ {(tmp / "cerastes-selftest-XXXXXX").string()};
    std::vector<char> buf(templ.begin(), templ.end());
    buf.push_back('\0');
    if (::mkdtemp(buf.data()) == nullptr)
    {
        c.expect(false, "cannot create a temporary directory");
        return;
    }
    const fs::path base {canonical_path(buf.data())};
    struct Cleanup
    {
        fs::path p;
        ~Cleanup()
        {
            std::error_code e;
            fs::remove_all(p, e);
        }
    } cleanup {base};

    touch(base / "sys/inc/a.h");
    touch(base / "sys/inc/sub/b.h");
    touch(base / "sys/inc-evil/d.h");
    touch(base / "sys/inc2/e.h");
    touch(base / "user/c.h");
    touch(base / "cer/include/cerastes.h");
    touch(base / "cer/include/other.h");
    fs::create_symlink("../sys/inc/a.h", base / "user/link.h");
    fs::create_directory_symlink("../sys/inc", base / "user/linkdir");
    fs::create_symlink("../cer/include/cerastes.h", base / "user/ch.h");
    fs::create_symlink("../cer/include/other.h", base / "user/oh.h");

    const std::string sys {(base / "sys/inc").string()};
    const std::string header {(base / "cer/include/cerastes.h").string()};
    const std::vector<std::string> dirs {
        system_directories({sys, "/usr/local/include", (base / "nowhere").string()}, {})};
    c.eq(dirs, std::vector<std::string> {sys}, "system_directories drops /usr/local/include and a missing directory");
    auto sysfile = [&](const fs::path& p)
    {
        return is_system_file(dirs, header, p.string());
    };

    c.expect(sysfile(base / "sys/inc/a.h"), "a header under a system directory is a system file");
    c.expect(sysfile(base / "sys/inc/sub/b.h"), "a header below a subdirectory of a system directory is a system file");
    c.expect(!sysfile(base / "sys/inc-evil/d.h"), "a sibling directory with the same prefix is not a system directory");
    c.expect(!sysfile(base / "sys/inc2/e.h"), "inc2 is not under inc");
    c.expect(!sysfile(base / "user/c.h"), "a user header is not a system file");
    c.expect(sysfile(base / "user/../sys/inc/a.h"), "`..` is resolved: user/../sys/inc/a.h is a system file");
    c.expect(!sysfile(base / "sys/inc/../../user/c.h"),
             "a path that starts in a system directory and leaves it by `..` is a user file");
    c.expect(!sysfile(base / "sys/inc/../inc-evil/d.h"), "sys/inc/../inc-evil/d.h is not under sys/inc");
    c.expect(sysfile(base / "user/link.h"),
             "a symbolic link to a system file is a system file (the physical path decides)");
    c.expect(sysfile(base / "user/linkdir/a.h"),
             "a file reached through a symbolic link to a system directory is a system file");
    c.expect(!sysfile(base / "does/not/exist.h"), "a file that does not exist is not a system file");
    c.expect(sysfile(base / "cer/include/cerastes.h"), "exactly include/cerastes.h is a system file");
    c.expect(sysfile(base / "cer/include/../include/cerastes.h"), "include/cerastes.h through `..` is a system file");
    c.expect(sysfile(base / "user/ch.h"), "a symbolic link to include/cerastes.h is that file");
    c.expect(!sysfile(base / "cer/include/other.h"), "the other files of cerastes's include directory are user files");
    c.expect(!sysfile(base / "user/oh.h"), "a symbolic link to another file of include/ is a user file");

    // A user -I directory that is also a system directory makes it a user directory.
    c.eq(system_directories({sys}, {sys}).size(), static_cast<size_t>(0U),
         "a -I directory named as a system directory is a user directory");
    c.eq(system_directories({sys}, {(base / "user/linkdir").string()}).size(), static_cast<size_t>(0U),
         "...also through a symbolic link");
    // Decision 0011 item 4 (question 633): the one user directory among the platform's, /usr/local/include, goes to the front end as an
    // ordinary include directory at its place in the list, every other as a system directory.
    touch(base / "pi/a/x.h");
    touch(base / "pi/u/x.h");
    touch(base / "pi/b/x.h");
    fs::create_directory_symlink("u", base / "pi/ulink");
    const std::string pa {(base / "pi/a").string()};
    const std::string pu {(base / "pi/u").string()};
    const std::string pb {(base / "pi/b").string()};
    const std::string pnone {(base / "pi/nowhere").string()};
    const std::string pul {(base / "pi/ulink").string()};
    const std::string puc {canonical_path(pu)};
    c.eq(platform_include_options({pa, pu, pb}, puc),
         std::vector<std::string> {"--sys_include=" + pa, "-I" + pu, "--sys_include=" + pb},
         "the user directory is an ordinary include directory at its place between two system directories");
    c.eq(platform_include_options({pu, pa}, puc), std::vector<std::string> {"-I" + pu, "--sys_include=" + pa},
         "...also when it is first");
    c.eq(platform_include_options({pa, pul, pb}, puc),
         std::vector<std::string> {"--sys_include=" + pa, "-I" + pul, "--sys_include=" + pb},
         "a spelling of the user directory through a symbolic link is the same directory (the canonical path decides)");
    c.eq(platform_include_options({pa, pnone, pb}, puc),
         std::vector<std::string> {"--sys_include=" + pa, "--sys_include=" + pnone, "--sys_include=" + pb},
         "a directory that does not exist stays a system directory option");
    c.eq(platform_include_options({pa, pu}, std::string()),
         std::vector<std::string> {"--sys_include=" + pa, "--sys_include=" + pu},
         "with no user directory (it does not exist on the machine) every directory is a system directory");
    c.eq(platform_include_options({}, puc), std::vector<std::string> {}, "no directories, no options");
    c.eq(user_system_directory(), canonical_path("/usr/local/include"),
         "the user directory is the canonical /usr/local/include");
    c.eq(system_directories({user_system_directory()}, {}).size(), static_cast<size_t>(0U),
         "the directory the driver gives as ordinary is never a system directory to the path rule");
    // Decision 0046 item 3: library files (vlibc's include/ and, for the harness, a fixture directory) are verified files, never system
    // files, even when the front end's system include directories contain them or a system directory contains them.
    touch(base / "lib/include/vlibc/stdlib.h");
    touch(base / "lib/include/vlibc/sub/x.h");
    touch(base / "lib/include/other.h");
    touch(base / "lib/include-evil/y.h");
    touch(base / "sys/inc/lib/z.h");
    fs::create_symlink("../lib/include/vlibc/stdlib.h", base / "user/libl.h");
    fs::create_directory_symlink("../lib/include", base / "user/libdir");
    const std::string lib {(base / "lib/include").string()};
    const std::vector<std::string> libs {lib};
    const std::vector<std::string> sys_with_lib {
        system_directories({(base / "lib/include/vlibc").string(), lib, sys, "/usr/local/include"}, {}, libs)};
    c.eq(
        sys_with_lib, std::vector<std::string> {sys},
        "system_directories drops a library directory and every directory below it, whatever the front end's include order");
    auto libfile = [&](const fs::path& p)
    {
        return is_library_file(libs, p.string());
    };
    auto sysfile_lib = [&](const fs::path& p)
    {
        return is_system_file(sys_with_lib, header, p.string(), libs);
    };
    c.expect(libfile(base / "lib/include/vlibc/stdlib.h"), "a header below a library directory is a library file");
    c.expect(libfile(base / "lib/include/vlibc/sub/x.h"),
             "a header deeper below a library directory is a library file");
    c.expect(libfile(base / "lib/include/other.h"), "every file of a library directory is a library file");
    c.expect(libfile(base / "lib/include/vlibc/../other.h"), "`..` is resolved for a library file");
    c.expect(libfile(base / "user/libl.h"),
             "a symbolic link to a library file is a library file (the physical path decides)");
    c.expect(libfile(base / "user/libdir/other.h"),
             "a file reached through a symbolic link to a library directory is a library file");
    c.expect(!libfile(base / "lib/include-evil/y.h"),
             "a sibling directory with the same prefix is not a library directory");
    c.expect(!libfile(base / "user/c.h"), "a user header is not a library file");
    c.expect(!libfile(base / "sys/inc/a.h"), "a system header is not a library file");
    c.expect(!libfile(base / "lib/include/vlibc/missing.h"), "a file that does not exist is not a library file");
    c.expect(!is_library_file({}, (base / "lib/include/other.h").string()),
             "without library directories nothing is a library file");
    c.expect(!sysfile_lib(base / "lib/include/vlibc/stdlib.h"), "a library file is not a system file");
    c.expect(!sysfile_lib(base / "lib/include/other.h"),
             "a library file below a library directory is not a system file");
    c.expect(sysfile_lib(base / "sys/inc/a.h"), "a system header stays a system file beside a library directory");
    c.expect(sysfile_lib(base / "sys/inc/lib/z.h"),
             "a system directory's subdirectory named lib is no library directory");
    // Even a library directory that a system directory contains: a library file is never a system file (the library wins).
    c.expect(!is_system_file({lib}, header, (base / "lib/include/vlibc/stdlib.h").string(), libs),
             "a library file stays a verified file when a system directory names its directory");
    c.expect(is_system_file({lib}, header, (base / "lib/include/vlibc/stdlib.h").string()),
             "...which is the library's doing: without library directories the same directory is a system directory");
    c.expect(sysfile_lib(base / "cer/include/cerastes.h"),
             "the cerastes header rule is unaffected by library directories");
    c.expect(!sysfile_lib(base / "cer/include/other.h"),
             "the other files of cerastes's include directory stay user files");
    c.expect(!sysfile_lib(base / "user/c.h"), "a user header stays a user file beside library directories");

    // Decision 0075 item 15: a vlibc source file is one whose canonical physical path is strictly below `<vlibc>/src`.
    touch(base / "vl/src/string.c");
    touch(base / "vl/src/sub/deep.c");
    touch(base / "vl/src2/other.c");
    touch(base / "vl/include/string.h");
    touch(base / "user/src/string.c");
    fs::create_symlink("../vl/src/string.c", base / "user/vlstring.c");
    fs::create_directory_symlink("../vl/src", base / "user/vlsrc");
    fs::create_symlink("../../user/c.h", base / "vl/src/outside.c");
    const std::vector<std::string> vsrc {(base / "vl/src").string()};
    auto vlsrc = [&](const fs::path& p)
    {
        return is_vlibc_source_file(vsrc, p.string());
    };
    c.expect(vlsrc(base / "vl/src/string.c"), "a file below <vlibc>/src is a vlibc source file");
    c.expect(vlsrc(base / "vl/src/sub/deep.c"), "a file deeper below <vlibc>/src is a vlibc source file");
    c.expect(vlsrc(base / "vl/include/../src/string.c"),
             "`..` is resolved: <vlibc>/include/../src/string.c is a source");
    c.expect(vlsrc(base / "user/vlstring.c"),
             "a symbolic link to a vlibc source is that file (the physical path decides)");
    c.expect(vlsrc(base / "user/vlsrc/string.c"), "a file reached through a symbolic link to <vlibc>/src is a source");
    c.expect(!vlsrc(base / "vl/src2/other.c"), "a sibling directory with the same prefix is not <vlibc>/src");
    c.expect(!vlsrc(base / "vl/include/string.h"), "another directory of the vlibc tree is no source directory");
    c.expect(!vlsrc(base / "user/src/string.c"), "a user file named src/string.c is not a vlibc source file");
    c.expect(!vlsrc(base / "vl/src/outside.c"), "a symbolic link inside <vlibc>/src to a user file is not a source");
    c.expect(!vlsrc(base / "vl/src/missing.c"), "a file that does not exist is not a vlibc source file");
    c.expect(!is_vlibc_source_file({}, (base / "vl/src/string.c").string()),
             "without a source directory nothing is a vlibc source file");
    c.expect(!libfile(base / "vl/src/string.c"), "a vlibc source file is not a library file");
    c.expect(!sysfile_lib(base / "vl/src/string.c"), "a vlibc source file is not a system file");

    // Decision 0011 item 4, "No program file read as a system file" (question 628): `is_program_file` is the path half of the refusal of a file the front end
    // marked as a system file; it is true for every file that is not a system file, a library file or a vlibc source file.
    touch(base / "sys/inc/vl/x.h");
    fs::create_symlink("../../cer/include/other.h", base / "sys/inc/out.h");
    auto program = [&](const fs::path& p)
    {
        return is_program_file(sys_with_lib, header, libs, vsrc, p.string());
    };
    c.expect(program(base / "user/c.h"), "a user header is the program's");
    c.expect(program(base / "sys/inc/../../user/c.h"),
             "a header reached from a system directory by `..` is the program's (the route of question 628)");
    c.expect(program(base / "cer/include/other.h"),
             "the other files of cerastes's include directory are the program's (the front end marks that directory)");
    c.expect(program(base / "sys/inc/out.h"),
             "a symbolic link in a system directory that leads out of it is the program's (the physical path decides)");
    c.expect(program(base / "lib/include/../include-evil/y.h"), "a sibling of a library directory is the program's");
    c.expect(program(base / "vl/src2/other.c"), "a sibling of <vlibc>/src is the program's");
    c.expect(program(base / "vl/src/outside.c"), "a symbolic link inside <vlibc>/src to a user file is the program's");
    c.expect(program(base / "does/not/exist.h"), "a path that cannot be resolved is the program's (fail closed)");
    c.expect(!program(base / "sys/inc/a.h"), "a system header is not the program's");
    c.expect(
        is_program_file(system_directories({sys}, {sys}), header, {}, {}, (base / "sys/inc/a.h").string()),
        "...but it is when a -I directory made its directory a user directory: the route of -I of a system directory");
    c.expect(!program(base / "sys/inc/sub/b.h"), "a header below a system directory is not the program's");
    c.expect(!program(base / "cer/include/cerastes.h"), "include/cerastes.h is not the program's");
    c.expect(!program(base / "lib/include/vlibc/stdlib.h"), "a library file is not the program's");
    c.expect(!program(base / "lib/include/vlibc/sub/x.h"), "a file below a library directory is not the program's");
    c.expect(!program(base / "vl/src/string.c"), "a vlibc source file is not the program's");
    c.expect(!program(base / "vl/include/../src/string.c"),
             "a vlibc source file reached by `..` through the include directory is not the program's");
    c.expect(!program(base / "user/vlstring.c"), "a symbolic link to a vlibc source file is not the program's");

    c.expect(!path_is_under("/a/bc", "/a/b"), "path_is_under compares whole components");
    c.expect(path_is_under("/a/b/c", "/a/b"), "path_is_under: below");
    c.expect(!path_is_under("/a/b", "/a/b"), "path_is_under: the directory itself is not below it");
    c.expect(path_is_under("/a", "/"), "path_is_under: below the root");
}

// ---- 0011 item 11: Silicon's output ----------------------------------------------------------------------

void test_silicon_output(Checks& c)
{
    {
        SiliconVerdict v {parse_silicon_output(
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\nSilicon finished verification successfully in 1.2s.\n", 0)};
        c.expect(v.verified && v.errors.empty() && v.problem.empty(), "a success line with exit status 0 is verified");
    }
    {
        SiliconVerdict v {parse_silicon_output("Silicon finished verification successfully in 1.2s.\n", 1)};
        c.expect(!v.verified && !v.problem.empty(), "a success line with exit status 1 is a problem");
    }
    {
        const char* out {
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\n"
            "Silicon found 1 error in 4.92s:\n"
            "  [0] Assert might fail. Assertion !(a + b < -1 || 1 < a + b) might not hold. (program.vpr@15.10--15.142)\n"};
        SiliconVerdict v {parse_silicon_output(out, 1)};
        c.expect(!v.verified && v.problem.empty() && v.errors.size() == 1U, "one error is a verdict");
        if (v.errors.size() == 1U)
        {
            const SiliconError& e {v.errors[0U]};
            c.eq(e.viper_id, std::string("assert.failed"), "kind of an assert");
            c.eq(e.reason, std::string("assertion.false"), "reason of an assert");
            c.eq(e.file, std::string("program.vpr"), "file of the position");
            c.eq(e.line, 15, "line of the position");
        }
    }
    {
        const char* out {
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\n"
            "Silicon found 4 errors in 4.92s:\n"
            "  [0] The precondition of method f_g__1 might not hold. Assertion a > 0 might not hold.\n"
            "      (program.vpr@3.4--3.20)\n"
            "  [1] Loop invariant x >= 0 might not hold on entry. Assertion x >= 0 might not hold. (program.vpr@9.1)\n"
            "  [2] Postcondition of f_f__0 might not hold. Assertion res > 0 might not hold. (program.vpr@4.3--4.9)\n"
            "  [3] Assert might fail. Divisor b might be zero. (program.vpr@7.5--7.12)\n"};
        SiliconVerdict v {parse_silicon_output(out, 1)};
        c.expect(v.problem.empty() && v.errors.size() == 4U, "four errors, the first continued on a second line");
        if (v.errors.size() == 4U)
        {
            c.eq(v.errors[0U].viper_id, std::string("call.precondition"), "precondition kind");
            c.eq(v.errors[0U].reason, std::string("assertion.false"), "a continued message keeps its reason");
            c.eq(v.errors[0U].line, 3, "a continued message keeps its position");
            c.eq(v.errors[1U].viper_id, std::string("invariant.not.established"), "invariant entry kind");
            c.eq(v.errors[1U].line, 9, "a position without an end");
            c.eq(v.errors[2U].viper_id, std::string("postcondition.violated"), "postcondition kind");
            c.eq(v.errors[3U].reason, std::string("division.by.zero"), "division by zero reason");
        }
    }
    {
        SiliconVerdict v {parse_silicon_output(
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\nSilicon found 1 error in 1s:\n  [0] Assert might fail. An SMT query timed out after 5000ms. (program.vpr@2.1--2.9)\n",
            1)};
        c.expect(v.errors.size() == 1U && v.errors[0U].reason == "timeout", "a solver timeout has reason timeout");
    }
    {
        SiliconVerdict v {parse_silicon_output(
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\nSilicon found 1 error in 1s:\n  [0] Parse error: something (program.vpr@2.1)\n",
            1)};
        c.expect(v.errors.size() == 1U && v.errors[0U].viper_id == "unknown" && v.errors[0U].reason == "unknown",
                 "a message that is not a verification error is unknown");
    }
    {
        SiliconVerdict v {parse_silicon_output(
            "Silicon 1.1-SNAPSHOT (x)\nSilicon found 2 errors in 1s:\n  [0] Assert might fail. Assertion x might not hold. (program.vpr@2.1)\n",
            1)};
        c.expect(!v.problem.empty(), "a count that does not match the entries is a problem");
    }
    {
        SiliconVerdict v {parse_silicon_output("Exception in thread \"main\" java.lang.OutOfMemoryError\n", 1)};
        c.expect(!v.verified && !v.problem.empty(), "a crash is not a verdict");
    }
    {
        // Anything besides the banner, the verdict and its error list is not a verdict (decision 0011 item 11).
        const char* clean {
            "Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\nSilicon finished verification successfully in 1.2s.\n"};
        c.expect(parse_silicon_output(clean, 0).verified, "the banner and a success line are a verdict");
        c.expect(!parse_silicon_output(std::string("WARNING: something\n") + clean, 0).verified,
                 "a stray line before the banner is not a verdict");
        c.expect(!parse_silicon_output(std::string(clean) + "Exception in thread main\n", 0).verified,
                 "a stray line after the verdict is not a verdict");
        c.expect(!parse_silicon_output(std::string(clean) + "Silicon finished verification successfully in 1.2s.\n", 0)
                      .verified,
                 "two verdicts are not a verdict");
        c.expect(!parse_silicon_output("Silicon finished verification successfully in 1.2s.\n", 0).verified,
                 "a verdict without the banner is not a verdict");
        c.expect(!parse_silicon_output("Silicon 1.1-SNAPSHOT (x)\n", 0).verified,
                 "a banner without a verdict is not a verdict");
    }
    {
        SiliconVerdict v {parse_silicon_output("", 0)};
        c.expect(!v.verified && !v.problem.empty(), "no output is not a verdict");
    }
    c.eq(silicon_prover_count(0U), 1, "an unknown hardware thread count runs one prover");
    c.eq(silicon_prover_count(1U), 1, "one thread runs one prover");
    c.eq(silicon_prover_count(8U), 8, "a machine of 8 threads runs 8 provers");
    c.eq(silicon_prover_count(16U), 16, "a machine of 16 threads runs 16 provers");
    c.eq(silicon_prover_count(172U), 16, "a machine of 172 threads runs 16 provers");
    {
        // Decision 0071 item 13: `--exhaleMode=2` exactly when the Viper declares a predicate, after the prover count.
        const SiliconTools tools {"/j/java", "/s/silicon.jar", "/z/z3"};
        const std::vector<std::string> plain {"/j/java",
                                              "-Xss256m",
                                              "-jar",
                                              "/s/silicon.jar",
                                              "--z3Exe",
                                              "/z/z3",
                                              "--numberOfErrorsToReport",
                                              "0",
                                              "--numberOfParallelVerifiers",
                                              "4",
                                              "program.vpr"};
        std::vector<std::string> mode2 {plain};
        mode2.insert(mode2.end() - 1, "--exhaleMode=2");
        const std::string with_predicate {"field f: Int\npredicate P(x: Ref) {\n  acc(x.f)\n}\nmethod m() {}\n"};
        const std::string without_predicate {
            "field f: Int\nmethod m()\n{\n  // a predicate P(x) is not declared here\n}\n"
            "  predicate indented\nfunction predicate_free(): Int\n"};
        c.expect(vpr_declares_predicate(with_predicate), "a line that starts with `predicate ` declares a predicate");
        c.expect(
            !vpr_declares_predicate(without_predicate),
            "no such line, no predicate (a comment, an indented line and a name that merely starts with predicate_ are not one)");
        c.expect(!vpr_declares_predicate(""), "the empty file declares no predicate");
        c.expect(vpr_declares_predicate("predicate P()"), "a predicate on the last line, without a newline");
        c.eq(silicon_arguments(tools, without_predicate, "program.vpr", 4), plain,
             "a program without a predicate gets today's arguments");
        c.eq(silicon_arguments(tools, with_predicate, "program.vpr", 4), mode2,
             "a program with a predicate gets --exhaleMode=2 between the prover count and the file");
    }
    {
        // Record 0062 item 11 (question 275): Silicon's axiomatisation warning about a `pf_` function, exactly, and nothing else of the kind.
        const auto warning = [](const std::string& function, const std::string& tail = "")
        {
            return "Could not resolve expression loc(block_of(a), offset_of(a)).v_int (program.vpr@57.86--57.122) during the axiomatisation of function " +
                   function +
                   ". This typically happens if the expression is on an infeasible path, i.e. is dead code. The unresolved expression will be replaced by a fresh symbol, i.e. an arbitrary value." +
                   tail + "\n";
        };
        const std::string banner {"Silicon 1.1-SNAPSHOT (6b540aa4@(detached))\n"};
        const std::string success {"Silicon finished verification successfully in 2.14s.\n"};
        const std::string errors {
            "Silicon found 1 error in 4.92s:\n"
            "  [0] Assert might fail. Assertion x >= 0 might not hold. (program.vpr@15.10--15.142)\n"};
        c.expect(parse_silicon_output(banner + warning("pf_dead_read__12") + success, 0).verified,
                 "the axiomatisation warning of a `pf_` function is accepted beside verified");
        c.expect(parse_silicon_output(
                     banner + warning("pf_a__1") + warning("pf_a__1") + warning("pf_sum_to__20") + success, 0)
                     .verified,
                 "several such warnings are accepted");
        {
            SiliconVerdict v {parse_silicon_output(banner + warning("pf_sum_to__3") + errors, 1)};
            c.expect(!v.verified && v.problem.empty() && v.errors.size() == 1U && v.errors[0U].line == 15,
                     "the warning is accepted beside errors, which are read as before");
        }
        {
            // an expression with parentheses, dots and the fixed words in it
            const std::string odd {
                "Could not resolve expression f(a, (b.c)) (during the axiomatisation of function g). (program.vpr@5.1--5.9) during the axiomatisation of function pf_f__4. This typically happens if the expression is on an infeasible path, i.e. is dead code. The unresolved expression will be replaced by a fresh symbol, i.e. an arbitrary value.\n"};
            c.expect(parse_silicon_output(banner + odd + success, 0).verified,
                     "the expression of the warning may hold any characters");
        }
        c.expect(!parse_silicon_output(banner + success + warning("pf_dead_read__12"), 0).verified,
                 "the warning after the verdict line is a stray line, not accepted");
        c.expect(!parse_silicon_output(banner + warning("m__wf") + success, 0).verified,
                 "the warning for a method is not accepted");
        c.expect(!parse_silicon_output(banner + warning("f_f__0") + success, 0).verified,
                 "the warning for a method of the program is not accepted");
        c.expect(!parse_silicon_output(banner + warning("c_div") + success, 0).verified,
                 "the warning for a prelude function is not accepted");
        // Record 0069 item 8: a getter is a `pg_` function, deliberately outside this reader (0062 item 11's argument excludes `unfolding`; audit round B traces it first)
        c.expect(
            !parse_silicon_output(banner + warning("pg_cell_value__10") + success, 0).verified,
            "the warning for a getter (`pg_`) is not accepted: it is a false alarm of exit status 3 until record 0069 is amended");
        c.expect(!parse_silicon_output(banner + warning("pg_unf__11") + success, 0).verified,
                 "the warning for a direct form's getter (`pg_unf_`) is not accepted");
        c.expect(!parse_silicon_output(banner + warning("pf_sum_to") + success, 0).verified,
                 "the warning for a `pf_` name without an id is not accepted");
        c.expect(!parse_silicon_output(banner + warning("pf_sum_to__") + success, 0).verified,
                 "the warning for a `pf_` name with an empty id is not accepted");
        c.expect(!parse_silicon_output(banner + warning("pf_sum_to__1x") + success, 0).verified,
                 "the warning for a `pf_` name whose id is not digits is not accepted");
        c.expect(!parse_silicon_output(banner + warning("pf_sum_to__1", " Extra.") + success, 0).verified,
                 "a warning with more words after it is not accepted");
        {
            std::string altered {warning("pf_sum_to__1")};
            altered.replace(altered.find("infeasible"), 10U, "feasible");
            c.expect(!parse_silicon_output(banner + altered + success, 0).verified,
                     "a warning whose text differs is not accepted");
            c.expect(!parse_silicon_output(banner + altered + errors, 1).problem.empty(),
                     "a warning whose text differs is not accepted beside errors either");
        }
        c.expect(
            !parse_silicon_output(
                 banner +
                     "WARNING: Could not resolve expression x (p.vpr@1.1) during the axiomatisation of function pf_a__1.\n" +
                     success,
                 0)
                 .verified,
            "a different warning is not accepted");
    }
}

// ---- the position map and the mapping of errors ---------------------------------------------------------

void test_report(Checks& c)
{
    const std::string map {
        "7\tnot.wellformed\tinternal\tt.c\t1\t3\tinternal check: well-formedness of the contract of `f`\n"
        "9\tpostcondition.violated\tinternal\tt.c\t1\t3\tinternal check: Silicon's own check of the postcondition of `f`\n"
        "15\tassert.failed\toverflow\tt.c\t6\t3\tsigned `int` addition may overflow\n"
        "20\tassert.failed\tpostcondition\tt.c\t12\t3\tthe postcondition may not hold\tt.c:10:this clause may not hold\n"
        "30\tcall.precondition\tprecondition\th.h\t4\t1\tthe precondition of `g` may not hold\th.h:2:the clause\n"
        "30\tassert.failed\tcheck\tt.c\t3\t1\tcheck may not hold\n"
        "41\tassert.failed\tuninitialized\tt.c\t8\t3\t`x` may be read here before it is given a value\n"
        "42\tinvariant.not.established\tuninitialized\tt.c\t9\t3\t`x` may be read here before it is given a value\n"};
    std::string problem;
    std::vector<MapRow> rows {parse_position_map(map, &problem)};
    c.expect(problem.empty() && rows.size() == 8U, "a well-formed position map parses");
    if (rows.size() == 8U)
    {
        c.expect(rows[3U].has_note && rows[3U].note_file == "t.c" && rows[3U].note_line == 10 &&
                     rows[3U].note_text == "this clause may not hold",
                 "a note is read");
        c.eq(rows[4U].file, std::string("h.h"), "a header's file");
    }
    parse_position_map("7\tnot.wellformed\n", &problem);
    c.expect(!problem.empty(), "a short map line is a problem");

    auto err = [](const char* id, int line, const char* reason = "assertion.false")
    {
        SiliconError e;
        e.viper_id = id;
        e.reason = reason;
        e.file = "program.vpr";
        e.line = line;
        e.message = std::string(id) + " at " + std::to_string(line);
        return e;
    };
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 20), err("call.precondition", 30), err("assert.failed", 15)};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 3U, "three errors map");
        if (m.errors.size() == 3U)
        {
            // Sorted by file, line, category: h.h, t.c:6, t.c:12.
            c.eq(render_error(m.errors[0U]),
                 std::string(
                     "h.h:4: error: precondition: the precondition of `g` may not hold\nh.h:2: note: the clause\n"),
                 "a precondition error and its note, sorted first by file");
            c.eq(render_error(m.errors[1U]),
                 std::string("t.c:6: error: overflow: signed `int` addition may overflow\n"), "an overflow error");
            c.eq(
                render_error(m.errors[2U]),
                std::string(
                    "t.c:12: error: postcondition: the postcondition may not hold\nt.c:10: note: this clause may not hold\n"),
                "a postcondition error and its note");
        }
    }
    {
        // Decision 0019 item 8: a failed read of a local without a value is an assertion at the read, or a loop-invariant check.
        SiliconVerdict v;
        v.errors = {err("assert.failed", 41), err("invariant.not.established", 42)};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 2U, "the two shapes of an uninitialized read map");
        if (m.errors.size() == 2U)
        {
            c.eq(render_error(m.errors[0U]),
                 std::string("t.c:8: error: uninitialized: `x` may be read here before it is given a value\n"),
                 "an uninitialized read at its line");
            c.eq(render_error(m.errors[1U]),
                 std::string("t.c:9: error: uninitialized: `x` may be read here before it is given a value\n"),
                 "an uninitialized read in a loop invariant");
        }
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15), err("assert.failed", 15)};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 1U, "an error reported twice is printed once");
    }
    {
        SiliconVerdict v;
        v.errors = {err("postcondition.violated", 9)};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "an internal check that fails is a tool failure, not an error");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 99)};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "an error the map does not explain is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15)}; // line 15 has an assert.failed entry; ask for another kind
        v.errors[0U].viper_id = "call.precondition";
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "an error of another kind at a mapped line is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15, "timeout")};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "a solver timeout is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15)};
        v.errors[0U].file = "other.vpr";
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "a position in another file is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15, "division.by.zero")};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "an assertion error whose reason is not assertion.false is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err("assert.failed", 15, "insufficient.permission")};
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "an insufficient-permission error is a tool failure");
    }
    {
        SiliconVerdict v;
        v.problem = "Silicon did not produce a verdict (exit status 7)";
        MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "a verdict problem is a tool failure");
    }
}

// ---- an internal check that fails beside the user's own error (decision 0088 item 2) --------------------------

void test_internal_note(Checks& c, const SiliconTools& tools)
{
    // The program's lines, numbered from 1: only the heads and the rows' lines matter to the driver.
    const std::string vpr {"// cerastes: Viper emitted from VIR\n"      // 1
                           "method program_start()\n"                   // 2
                           "{\n"                                        // 3
                           "  assert false\n"                           // 4
                           "}\n"                                        // 5
                           "method f_f__0(p: Int) returns (res: Int)\n" // 6
                           "  ensures true\n"                           // 7
                           "{\n"                                        // 8
                           "  assert false\n"                           // 9
                           "  assert false\n"                           // 10
                           "}\n"                                        // 11
                           "method f_f__0__wf(p: Int, res: Int)\n"      // 12
                           "  requires true\n"                          // 13
                           "{\n"                                        // 14
                           "  assert false\n"                           // 15
                           "}\n"                                        // 16
                           "method f_g__1()\n"                          // 17
                           "{\n"                                        // 18
                           "  assert false\n"                           // 19
                           "  assert false\n"                           // 20
                           "}\n"                                        // 21
                           "method fnptr_call_3(p: Int)\n"              // 22
                           "{\n"                                        // 23
                           "  assert false\n"                           // 24
                           "  assert false\n"                           // 25
                           "}\n"                                        // 26
                           "function pf_h__2(x: Int): Int\n"            // 27
                           "  requires true\n"                          // 28
                           "method f_x__wf__3()\n"                      // 29
                           "{\n"                                        // 30
                           "  assert false\n"                           // 31
                           "}\n"                                        // 32
                           "method f_x__wf__3__wf()\n"                  // 33
                           "  requires true\n"                          // 34
                           "predicate P(r: Ref) {\n"                    // 35
                           "  true\n"                                   // 36
                           "}\n"                                        // 37
                           "method pf_h__2__wf(x: Int)\n"               // 38
                           "{\n"                                        // 39
                           "  assert false\n"                           // 40
                           "  assert false\n"                           // 41
                           "}\n"                                        // 42
                           "method f_f__9()\n"                          // 43
                           "{\n"                                        // 44
                           "  assert false\n"                           // 45
                           "}\n"                                        // 46
                           "function pf_k__10(x: Int): Int\n"           // 47
                           "  requires true\n"};                        // 48
    // one `assert.failed` row per line that can fail; `u` is a user row (the check category), `i` an internal row with the same text wherever it stands
    auto user = [](int line, const char* message)
    {
        return std::to_string(line) + "\tassert.failed\tcheck\tt.c\t" + std::to_string(line) + "\t1\t" + message + "\n";
    };
    auto internal = [](int line, int c_line, const char* message)
    {
        return std::to_string(line) + "\tassert.failed\tinternal\tt.c\t" + std::to_string(c_line) + "\t1\t" + message +
               "\n";
    };
    auto error = [](int line, const char* reason = "assertion.false")
    {
        SiliconError e;
        e.viper_id = "assert.failed";
        e.reason = reason;
        e.file = "program.vpr";
        e.line = line;
        e.message = "Assert might fail";
        return e;
    };
    auto run = [](const std::string& map, std::vector<SiliconError> errors, const std::string& text)
    {
        std::string problem;
        const std::vector<MapRow> rows {parse_position_map(map, &problem)};
        SiliconVerdict v;
        v.errors = std::move(errors);
        return map_errors(v, rows, "program.vpr", text);
    };
    auto notes = [](const MappedVerdict& m)
    {
        std::string s;
        for (const InternalNote& n : m.notes)
        {
            s += render_note(n);
        }
        return s;
    };
    const std::string tail {
        " (mend the errors of this function first; a note that stays without them is a bug in cerastes)\n"};
    auto note = [&tail](int line, const char* message)
    {
        return "t.c:" + std::to_string(line) + ": note: an internal check of cerastes failed as well: " + message +
               tail;
    };
    // explained: the status of the run is that of its errors, and the failures are notes
    auto covered =
        [&](const std::string& map, std::vector<SiliconError> errors, const std::string& expected, const char* what)
    {
        const MappedVerdict m {run(map, std::move(errors), vpr)};
        c.expect(m.failures.empty() && !m.errors.empty(), std::string(what) + ": no tool failure, an error");
        c.eq(notes(m), expected, what);
    };
    // not explained: every failure stays, and there is no note
    auto refused = [&](const std::string& map, std::vector<SiliconError> errors, size_t failures, const char* what)
    {
        const MappedVerdict m {run(map, std::move(errors), vpr)};
        c.expect(m.notes.empty() && m.failures.size() == failures,
                 std::string(what) + ": no note, " + std::to_string(failures) + " tool failures, got " +
                     std::to_string(m.failures.size()));
    };
    covered(user(9, "u") + internal(7, 3, "the check"), {error(9), error(7)}, note(3, "the check"),
            "a row beside an error of its method");
    covered(user(15, "u") + internal(7, 3, "the check"), {error(15), error(7)}, note(3, "the check"),
            "the error in `__wf`, the row in the body");
    covered(user(9, "u") + internal(13, 3, "the check"), {error(9), error(13)}, note(3, "the check"),
            "the error in the body, the row in `__wf`");
    covered(user(34, "u") + internal(31, 3, "the check"), {error(34), error(31)}, note(3, "the check"),
            "a C function whose name ends in `__wf`");
    // sorted by file, line and message, each once
    covered(user(9, "u") + internal(10, 8, "b") + internal(7, 8, "a") + internal(13, 2, "c") + internal(15, 8, "a"),
            {error(10), error(9), error(7), error(13), error(15)}, note(2, "c") + note(8, "a") + note(8, "b"),
            "notes in order and once");
    refused(user(9, "u") + internal(19, 3, "the check"), {error(9), error(19)}, 1U,
            "the error in one function, the row in another");
    refused(internal(7, 3, "the check"), {error(7)}, 1U, "an internal row alone");
    refused(user(24, "u") + internal(25, 3, "the check"), {error(24), error(25)}, 1U,
            "a dispatcher of function pointers");
    refused(user(9, "u") + internal(24, 3, "the check"), {error(9), error(24)}, 1U,
            "a row in a dispatcher behind a method with an error");
    refused(user(9, "u") + internal(28, 3, "the check"), {error(9), error(28)}, 1U, "a row in a Viper function");
    // the function stands behind a method of a C function, and two methods of one name are two functions (overloads)
    refused(user(45, "u") + internal(48, 3, "the check"), {error(45), error(48)}, 1U,
            "a row in a Viper function behind a C function");
    refused(user(9, "u") + internal(45, 3, "the check"), {error(9), error(45)}, 1U, "one name, two ids");
    refused(user(34, "u") + internal(36, 3, "the check"), {error(34), error(36)}, 1U, "a row in a predicate");
    refused(user(40, "u") + internal(41, 3, "the check"), {error(40), error(41)}, 1U,
            "the method of a `pure` function");
    refused(user(4, "u") + internal(4, 3, "the check"), {error(4)}, 1U, "two rows on one line");
    refused(user(4, "u") + internal(3, 3, "the check"), {error(4), error(3)}, 1U, "`program_start`");
    // the same text in two functions, one of them unexplained: the test is made before equal texts are merged
    refused(user(9, "u") + internal(10, 3, "the check") + internal(19, 3, "the check"),
            {error(9), error(10), error(19)}, 1U, "one text in two functions, one of them without an error");
    refused(user(9, "u") + internal(10, 3, "one") + internal(19, 3, "two"), {error(9), error(10), error(19)}, 2U,
            "two internal rows, one explained and one not: both stay");
    refused(user(9, "u") + internal(7, 3, "the check"), {error(9), error(7), error(10, "timeout")}, 2U,
            "beside a time-out");
    refused(user(9, "u") + internal(7, 3, "the check"), {error(9), error(7), error(20)}, 2U, "beside an unmapped line");
    refused(user(9, "u") + user(10, "w") + internal(7, 3, "the check"),
            {error(9), error(7), error(10, "insufficient.permission")}, 2U,
            "beside a user row that fails for another reason");
    refused(user(9, "u") + internal(7, 3, "the check"), {error(9, "insufficient.permission"), error(7)}, 2U,
            "beside an error that fails for another reason, the only one of the function");
    {
        SiliconVerdict v;
        v.problem = "Silicon did not produce a verdict (exit status 7)";
        v.errors = {error(9), error(7)};
        std::string problem;
        const std::vector<MapRow> rows {parse_position_map(user(9, "u") + internal(7, 3, "the check"), &problem)};
        const MappedVerdict m {map_errors(v, rows, "program.vpr", vpr)};
        c.expect(m.notes.empty() && m.failures.size() == 2U, "output that is not a verdict covers nothing");
    }
    {
        // without the program's text nothing is explained: what a run with a self-test hook passes
        const MappedVerdict m {run(user(9, "u") + internal(7, 3, "the check"), {error(9), error(7)}, std::string())};
        c.expect(m.notes.empty() && m.failures.size() == 1U && m.errors.size() == 1U,
                 "without the program's text no row is a note");
    }
    {
        // a marked pair that picks an internal row: two rows on one line
        const std::string map {user(9, "u") + "10\tfold.failed[assertion.false]\tinternal\tt.c\t3\t1\ta\n" +
                               "10\tfold.failed[insufficient.permission]\tleak\tt.c\t3\t1\tb\n"};
        SiliconError fold {error(10)};
        fold.viper_id = "fold.failed";
        refused(map, {error(9), fold}, 1U, "a row picked from a pair");
    }
    {
        // One note as the driver prints it, for the harness's self-test (record 0088 item 2c): rendered by `render_note`, the function that prints it for users.
        const MappedVerdict m {
            run(user(9, "u") + internal(7, 3, "internal check: Silicon's own check of the postcondition of `f`"),
                {error(9), error(7)}, vpr)};
        c.expect(m.notes.size() == 1U, "the note that is printed for the harness");
        if (m.notes.size() == 1U)
        {
            std::printf("%s", render_note(m.notes[0U]).c_str());
        }
    }
    {
        // through the pipeline, on a program Silicon reads: status 1 with the note; with a hook, status 3 and the failure on standard error
        const std::string program {"method f_f__0(x: Int, y: Int)\n{\n  assert x > 0\n  assert y > 0\n}\n"};
        const std::string map {"3\tassert.failed\tcheck\tt.c\t2\t1\tcheck may not hold\n"
                               "4\tassert.failed\tinternal\tt.c\t3\t1\tinternal check: the second\n"};
        PipelineOptions po;
        po.tools = tools;
        po.timeout_seconds = 300;
        po.primary_file = "t.c";
        po.functions = 1;
        const PipelineResult r {run_pipeline(po, program, map)};
        c.eq(r.exit_code, 1, "a note does not make the run a tool failure (exit status)");
        c.eq(r.out, std::string("t.c:2: error: check: check may not hold\n") + note(3, "internal check: the second"),
             "the error, then the note");
        c.eq(r.err, std::string(), "nothing on standard error");
        po.hook = "a_hook";
        const PipelineResult h {run_pipeline(po, program, map)};
        c.eq(h.exit_code, 3, "with a hook the internal row is a tool failure");
        c.eq(h.out, std::string("t.c:2: error: check: check may not hold\n"), "with a hook: the error only");
        c.expect(h.err.find("cerastes: error: t.c:3: internal check: the second (cerastes bug: ") == 0U,
                 "with a hook: the failure: " + h.err);
    }
}

// ---- marked range rows (decision 0059 item 7) ---------------------------------------------------------

void test_marked_rows(Checks& c)
{
    const std::string map {
        "10\tassert.failed[insufficient.permission]\tpermission\tt.c\t5\t3\tthe array may lack permission here\n"
        "11\tassert.failed\tcheck\tt.c\t6\t3\tcheck may not hold\n"
        "12\tassert.failed[insufficient.permission]\tlifetime\tt.c\t7\t1\tan element may still be in use\tt.c:2:declared here\n"};
    std::string problem;
    const std::vector<MapRow> rows {parse_position_map(map, &problem)};
    c.expect(problem.empty() && rows.size() == 3U, "a map with marked range rows parses");
    if (rows.size() != 3U)
    {
        return;
    }
    c.eq(rows[0U].viper_id, std::string("assert.failed"), "a marked row's id is the part before the bracket");
    c.eq(rows[0U].expected_reason, std::string("insufficient.permission"), "a marked row's expected reason is read");
    c.expect(rows[1U].expected_reason.empty(), "an unmarked row has no expected reason");
    c.expect(rows[2U].has_note && rows[2U].note_line == 2 && rows[2U].expected_reason == "insufficient.permission",
             "a marked row keeps its note");

    auto err = [](int line, const char* reason)
    {
        SiliconError e;
        e.viper_id = "assert.failed";
        e.reason = reason;
        e.file = "program.vpr";
        e.line = line;
        e.message = std::string("assert.failed at ") + std::to_string(line);
        return e;
    };
    {
        SiliconVerdict v;
        v.errors = {err(10, "insufficient.permission")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 1U, "a marked row that fails with its reason maps");
        if (m.errors.size() == 1U)
        {
            c.eq(render_error(m.errors[0U]),
                 std::string("t.c:5: error: permission: the array may lack permission here\n"),
                 "a marked row maps to its category and message");
        }
    }
    {
        SiliconVerdict v;
        v.errors = {err(12, "insufficient.permission")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 1U && m.errors[0U].category == "lifetime" &&
                     m.errors[0U].has_note,
                 "a marked row maps with its note");
    }
    {
        SiliconVerdict v;
        v.errors = {err(10, "assertion.false")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "a marked row that fails with assertion.false is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err(10, "qp.not.injective")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "a marked row that fails with qp.not.injective is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err(10, "division.by.zero")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "a marked row that fails with another reason is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err(11, "insufficient.permission")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "an unmarked row that fails with insufficient.permission is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err(11, "qp.not.injective")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "an unmarked row that fails with qp.not.injective is a tool failure");
    }
    {
        SiliconVerdict v;
        v.errors = {err(11, "assertion.false")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 1U, "an unmarked row still maps its assertion.false");
    }
    // a malformed bracket is refused: another reason, another id, an empty bracket, no closing bracket, text after it
    for (const char* bad :
         {"assert.failed[assertion.false]", "assert.failed[qp.not.injective]",
          "call.precondition[insufficient.permission]", "assert.failed[]", "assert.failed[insufficient.permission",
          "assert.failed[insufficient.permission]x", "assert.failed[insufficient.permission][insufficient.permission]",
          "[insufficient.permission]"})
    {
        std::string why;
        parse_position_map(std::string("10\t") + bad + "\tpermission\tt.c\t5\t3\tm\n", &why);
        c.expect(!why.empty(), std::string("a malformed id `") + bad + "` is a problem");
    }
}

// ---- the two marked rows of a K2 walk's `fold` line (record 0077 item 12) --------------------------------

void test_marked_pair(Checks& c)
{
    const std::string map {"20\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "20\tfold.failed[insufficient.permission]\tleak\tt.c\t9\t5\tthe node cannot be closed\n"
                           // the same pair on another line, with one row written twice
                           "21\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "21\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "21\tfold.failed[insufficient.permission]\tleak\tt.c\t9\t5\tthe node cannot be closed\n"
                           // two marked rows of one reason
                           "22\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "22\tfold.failed[assertion.false]\tfold\tt.c\t5\t1\tmay not hold either\n"
                           // a marked row beside an unmarked one
                           "23\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "23\tfold.failed\tinternal\tt.c\t9\t5\tViper's own fold\n"
                           // two marked rows and a third one
                           "24\tfold.failed[assertion.false]\tfold\tt.c\t4\t1\tmay not hold\n"
                           "24\tfold.failed[insufficient.permission]\tleak\tt.c\t9\t5\tthe node cannot be closed\n"
                           "24\tfold.failed\tinternal\tt.c\t9\t5\tViper's own fold\n"
                           // one marked row alone
                           "25\tfold.failed[insufficient.permission]\tleak\tt.c\t9\t5\tthe node cannot be closed\n"
                           // two unmarked rows that say different things
                           "26\tfold.failed\tfold\tt.c\t4\t1\tmay not hold\n"
                           "26\tfold.failed\tleak\tt.c\t9\t5\tthe node cannot be closed\n"
                           // the rows of a `package`: an unmarked row
                           "27\tpackage.failed\tinvariant-preserved\tt.c\t4\t1\tthe fact may not hold\n"};
    std::string problem;
    const std::vector<MapRow> rows {parse_position_map(map, &problem)};
    c.expect(problem.empty() && rows.size() == 16U, "a map with the marked rows of a `fold` parses");
    if (rows.size() != 16U)
    {
        return;
    }
    c.eq(rows[0U].viper_id, std::string("fold.failed"), "a marked fold row's id is the part before the bracket");
    c.eq(rows[0U].expected_reason, std::string("assertion.false"), "a marked fold row's assertion reason is read");
    c.eq(rows[1U].expected_reason, std::string("insufficient.permission"),
         "a marked fold row's permission reason is read");

    auto err = [](int line, const char* reason)
    {
        SiliconError e;
        e.viper_id = "fold.failed";
        e.reason = reason;
        e.file = "program.vpr";
        e.line = line;
        e.message = std::string("fold.failed at ") + std::to_string(line);
        return e;
    };
    auto map_one = [&rows](const SiliconError& e)
    {
        SiliconVerdict v;
        v.errors = {e};
        return map_errors(v, rows, "program.vpr");
    };
    for (int line : {20, 21})
    {
        const MappedVerdict a {map_one(err(line, "assertion.false"))};
        c.expect(a.failures.empty() && a.errors.size() == 1U && a.errors[0U].category == "fold" &&
                     a.errors[0U].line == 4,
                 "the assertion row of the pair is picked by the reason");
        const MappedVerdict m {map_one(err(line, "insufficient.permission"))};
        c.expect(m.failures.empty() && m.errors.size() == 1U && m.errors[0U].category == "leak" &&
                     m.errors[0U].line == 9,
                 "the permission row of the pair is picked by the reason");
    }
    {
        SiliconVerdict v;
        v.errors = {err(20, "assertion.false"), err(20, "insufficient.permission")};
        const MappedVerdict m {map_errors(v, rows, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 2U, "both reasons on one line are both reported");
    }
    for (const char* reason : {"qp.not.injective", "wand.not.found", "division.by.zero", "receiver.null"})
    {
        const MappedVerdict m {map_one(err(20, reason))};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 std::string("a third reason on a pair, ") + reason + ", is a tool failure");
    }
    for (int line : {22, 23, 24, 26})
    {
        for (const char* reason : {"assertion.false", "insufficient.permission"})
        {
            const MappedVerdict m {map_one(err(line, reason))};
            c.expect(m.errors.empty() && m.failures.size() == 1U,
                     "another pair of rows on one line is a tool failure, line " + std::to_string(line));
        }
    }
    {
        const MappedVerdict a {map_one(err(25, "insufficient.permission"))};
        c.expect(a.failures.empty() && a.errors.size() == 1U, "one marked fold row alone maps with its reason");
        const MappedVerdict b {map_one(err(25, "assertion.false"))};
        c.expect(b.errors.empty() && b.failures.size() == 1U, "one marked fold row alone refuses the other reason");
    }
    // a malformed bracket on the other ids and reasons is refused
    for (const char* bad :
         {"fold.failed[qp.not.injective]", "fold.failed[]", "fold.failed[assertion.false",
          "fold.failed[assertion.false]x", "fold.failed[assertion.false][insufficient.permission]",
          "fold.failed[wand.not.found]", "unfold.failed[assertion.false]", "package.failed[assertion.false]",
          "package.failed[insufficient.permission]", "apply.failed[assertion.false]", "assert.failed[assertion.false]"})
    {
        std::string why;
        parse_position_map(std::string("10\t") + bad + "\tfold\tt.c\t5\t3\tm\n", &why);
        c.expect(!why.empty(), std::string("a malformed id `") + bad + "` is a problem");
    }

    // The pinned Silicon's own texts for the lines of record 0077 item 12 (measured on the planning's K2 programs, S14)
    struct Real
    {
        const char* text;
        const char* id;
        const char* reason;
    };
    for (
        const Real& r :
        {Real {
             "Folding P_nodes__1(w_p) might fail. Assertion pg_nodes_count__0(loc(member(p, 0), 0).v_ptr_struct_0_node) < "
             "2147483647 might not hold. (program.vpr@144.9--144.41)",
             "fold.failed", "assertion.false"},
         Real {"Folding PW_nodes__1(w_p) might fail. There might be insufficient permission to access P_nodes__1(x) "
               "(program.vpr@149.9--149.42)",
               "fold.failed", "insufficient.permission"},
         Real {
             "Packaging wand might fail. Assertion pgw_nodes_count__0(w_h) == w_g1 + old[lhs](pgw_nodes_count__0(v_n__2)) "
             "might not hold. (program.vpr@111.3--111.197)",
             "package.failed", "assertion.false"},
         Real {"Packaging wand might fail. There might be insufficient permission to access PW_nodes__1(w_h) "
               "(program.vpr@147.7--151.8)",
               "package.failed", "insufficient.permission"},
         Real {"Applying wand might fail. Assertion pgw_nodes_count__0(w_p) <= w_g0 might not hold. "
               "(program.vpr@151.9--151.192)",
               "apply.failed", "assertion.false"}})
    {
        const SiliconError e {classify_silicon_message(r.text)};
        c.eq(e.viper_id, std::string(r.id), std::string("a real text's id: ") + r.id);
        c.eq(e.reason, std::string(r.reason), std::string("a real text's reason: ") + r.id + " " + r.reason);
        c.expect(e.file == "program.vpr" && e.line > 0, std::string("a real text's position: ") + r.id);
    }
    {
        // a `package` that fails for a permission has no row for it: the tool fails (record 0077 item 12: internal)
        const SiliconError e {classify_silicon_message(
            "Packaging wand might fail. There might be insufficient permission to access PW_nodes__1(w_h) "
            "(program.vpr@27.7--31.8)")};
        const MappedVerdict m {map_one(e)};
        c.expect(m.errors.empty() && m.failures.size() == 1U, "a permission failure of a `package` is a tool failure");
    }
}

// ---- the permission failure on a measured instance (decision 0074 item 20) -----------------------------

void test_instance_measure_row(Checks& c)
{
    // P91 (c): silver's predicateinstance plugin, at the `decreases` line of a method with an instance measure
    const std::string text {"Accessing predicate instance might fail. There might be insufficient permission to "
                            "access PL_tree__0(p_t__0) (program.vpr@162.13--162.31)"};
    const SiliconError e {classify_silicon_message(text)};
    c.eq(e.viper_id, std::string("predicateinstance.no.access"), "the instance error has its id");
    c.eq(e.reason, std::string("insufficient.permission"), "the instance error has its reason");
    c.eq(e.category, std::string("termination"), "the instance error has the harness category termination");
    c.expect(e.file == "program.vpr" && e.line == 162, "the instance error has its position");
    c.eq(classify_silicon_message("Accessing predicate instance might fail. Assertion x > 0 might not hold. "
                                  "(program.vpr@162.13--162.31)")
             .reason,
         std::string("assertion.false"), "another reason on the instance id is classified as it is");
    c.eq(classify_silicon_message("Accessing predicate instance might fail. (program.vpr@162.13--162.31)").reason,
         std::string("unknown"), "the instance id with no reason has the reason unknown");

    std::string problem;
    const std::vector<MapRow> with_row {parse_position_map(
        "162\ttermination.failed\ttermination\tt.c\t29\t5\tthe measure may not get smaller\n"
        "162\tpredicateinstance.no.access\ttermination\tt.c\t29\t5\tthe tree is open at a recursive call\n",
        &problem)};
    c.expect(problem.empty() && with_row.size() == 2U, "a decreases line with the second row parses");
    {
        SiliconVerdict v;
        v.errors = {e};
        const MappedVerdict m {map_errors(v, with_row, "program.vpr")};
        c.expect(m.failures.empty() && m.errors.size() == 1U, "the instance error maps through the second row");
        if (m.errors.size() == 1U)
        {
            c.eq(render_error(m.errors[0U]),
                 std::string("t.c:29: error: termination: the tree is open at a recursive call\n"),
                 "the instance error is a termination error at the measure's C position");
        }
    }
    const std::vector<MapRow> only_termination {parse_position_map(
        "162\ttermination.failed\ttermination\tt.c\t29\t5\tthe measure may not get smaller\n", &problem)};
    {
        SiliconVerdict v;
        v.errors = {e};
        const MappedVerdict m {map_errors(v, only_termination, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "the instance error at a line with only a termination.failed row is a tool failure");
    }
    for (const char* reason : {"assertion.false", "tuple.false", "qp.not.injective", "division.by.zero"})
    {
        SiliconError other {e};
        other.reason = reason;
        SiliconVerdict v;
        v.errors = {other};
        const MappedVerdict m {map_errors(v, with_row, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 std::string("the instance id with the reason ") + reason + " is a tool failure");
    }
    {
        // the plugin's id is not accepted at a line that has no row for it, and its reason is not accepted for
        // the termination.failed id of that line
        SiliconError other {e};
        other.viper_id = "termination.failed";
        SiliconVerdict v;
        v.errors = {other};
        const MappedVerdict m {map_errors(v, with_row, "program.vpr")};
        c.expect(m.errors.empty() && m.failures.size() == 1U,
                 "insufficient.permission on a termination.failed row is a tool failure");
    }
}

// ---- the array type and the element address (decision 0059 items 2 and 4) --------------------------------

void test_array_types(Checks& c)
{
    using namespace vir;
    Program p;
    const Type i {Type::integer(p.int_type("int", 32, true))};
    const Type l {Type::integer(p.int_type("long", 64, true))};
    const Type a3 {p.array_of(i, 3U)};
    c.expect(a3.is_array() && !a3.is_ptr() && a3.count == 3U && a3.element != nullptr && *a3.element == i,
             "array_of builds an array type");
    c.expect(a3 == p.array_of(i, 3U), "two array types of one element type and count are equal");
    c.expect(a3 != p.array_of(i, 4U), "array types of different counts differ");
    c.expect(a3 != p.array_of(l, 3U), "array types of different element types differ");
    c.expect(a3 != p.pointer_to(i), "an array type is not a pointer type");
    c.eq(p.array_of(a3, 2U).str(), std::string("int[3][2]"), "an array of arrays is spelled element first");
    c.eq(a3.str(), std::string("int[3]"), "an array type is spelled with its count");
    c.expect(p.pointer_to(a3).pointee != nullptr && *p.pointer_to(a3).pointee == a3,
             "a pointer to an array type keeps it as its pointee");
    c.expect(Type::void_type().count == 0U && Type::bool_type().element == nullptr,
             "no other type has an element or a count");

    Builder b(p);
    Function* f {p.add_function("f", Type::void_type(), SrcLoc {"t.c", 1, 1}, SrcLoc {})};
    f->add_param("p", p.pointer_to(i), SrcLoc {"t.c", 1, 1});
    Var* a {f->new_local("a", a3, SrcLoc {"t.c", 2, 1})};
    f->mark_address_taken(a);
    const SrcLoc at {"t.c", 3, 1};
    const Expr* idx {b.int_const(i, "2", at)};
    const Expr* on_array {b.elem_addr(b.addr_of(a, at), idx, at)};
    c.expect(on_array->kind == Expr::Kind::ElemAddr && on_array->type == p.pointer_to(i),
             "ElemAddr over the address of an array is a pointer to the element type");
    c.eq(place_text(*on_array), std::string("a[2]"), "the place of an element of a named array");
    c.eq(on_array->c_text, std::string("&a[2]"), "the address of an element of a named array");
    c.eq(b.deref(on_array, at)->c_text, std::string("a[2]"), "the read of an element of a named array");
    const Var* pv {f->param_var(0)};
    const Expr* pexpr {b.text(b.local(pv, at), "p")};
    const Expr* i_expr {b.text(b.local(pv, at), "i")};
    c.eq(place_text(*b.elem_addr(pexpr, i_expr, at)), std::string("p[i]"), "the place of an element through a pointer");
    c.expect(b.elem_addr(pexpr, i_expr, at)->type == p.pointer_to(i), "ElemAddr over a pointer has the pointer's type");
    // the shapes check_program accepts (decision 0059 items 2 and 4): an array local declared alone, `a[2] = 7;` and a read of `a[i]`
    {
        Program q;
        const Type qi {Type::integer(q.int_type("int", 32, true))};
        Builder qb(q);
        Function* g {q.add_function("g", qi, SrcLoc {"t.c", 1, 1}, SrcLoc {"t.c", 9, 1})};
        Var* arr {g->new_local("a", q.array_of(qi, 3U), SrcLoc {"t.c", 2, 1})};
        g->mark_address_taken(arr);
        Var* i {g->new_local("i", qi, SrcLoc {"t.c", 3, 1})};
        const SrcLoc l {"t.c", 4, 1};
        const Expr* two {qb.elem_addr(qb.addr_of(arr, l), qb.int_const(qi, "2", l), l)};
        const Expr* at_i {qb.elem_addr(qb.addr_of(arr, l), qb.local(i, l), l)};
        g->body = qb.block({qb.decl(arr, nullptr, l), qb.decl(i, qb.int_const(qi, "1", l), l),
                            qb.store(two, qb.int_const(qi, "7", l), l), qb.return_stmt(qb.deref(at_i, l), l)},
                           l, SrcLoc {"t.c", 8, 1});
        g->end_loc = SrcLoc {"t.c", 9, 1};
        const std::vector<Diag> d {check_program(q)};
        c.expect(d.empty(), d.empty()
                                ? "an array local with element stores and reads passes check_program"
                                : "an array local with element stores and reads passes check_program: " + d[0U].reason);
    }
    // an index without a spelling: the place has none (messages go without the name)
    const Expr* unspelled {b.elem_addr(pexpr, b.local(pv, at), at)};
    c.expect(place_text(*unspelled).empty() && unspelled->c_text.empty(),
             "an element whose index has no spelling has no place text");
}

// ---- what the emitter writes for decision 0059's plumbing (nothing builds these yet) ---------------------

void test_emit_plumbing(Checks& c)
{
    using namespace low;
    LMethod m;
    m.name = "m";
    m.has_body = true;
    m.formals = {LVar {"x", LType::Int}, LVar {"n", LType::Int}};
    LClause post;
    post.expr = bin(BinOp::Eq, var("x"), old_(var("x")));
    m.ensures_.push_back(post);
    // `old(x)` is as before; `old[lh](x)` names a label
    LClause post2;
    post2.expr = bin(BinOp::Eq, var("x"), old_(var("x"), "lh_1"));
    m.ensures_.push_back(post2);
    const E in_range {bin(BinOp::And, bin(BinOp::Le, int_lit("0"), var("k")), bin(BinOp::Lt, var("k"), var("n")))};
    LStmt marked;
    marked.kind = LStmt::Kind::Assert;
    marked.expr = forall_("k", {var("k")}, implies(in_range, bin(BinOp::Ge, var("k"), int_lit("0"))));
    marked.check.viper_id = "assert.failed";
    marked.check.expected_reason = "insufficient.permission";
    marked.check.meta.category = "permission";
    marked.check.meta.loc = vir::SrcLoc {"t.c", 5, 3};
    marked.check.meta.message = "marked";
    LStmt plain;
    plain.kind = LStmt::Kind::Assert;
    plain.expr = bin(BinOp::Ge, var("x"), int_lit("0"));
    plain.check.viper_id = "assert.failed";
    plain.check.meta.category = "check";
    plain.check.meta.loc = vir::SrcLoc {"t.c", 6, 3};
    plain.check.meta.message = "plain";
    LStmt nested;
    nested.kind = LStmt::Kind::Assert;
    nested.expr = bin(BinOp::And, forall_("k", {var("k"), bin(BinOp::Add, var("k"), int_lit("1"))}, bool_lit(true)),
                      bool_lit(true));
    nested.check.viper_id = "assert.failed";
    nested.check.meta.category = "check";
    nested.check.meta.loc = vir::SrcLoc {"t.c", 7, 3};
    nested.check.meta.message = "nested";
    m.body = {marked, plain, nested};
    LProgram prog;
    prog.methods.push_back(m);
    const viper::Emitted e {viper::emit(prog)};
    const auto has = [&](const std::string& what)
    {
        return e.vpr.find(what) != std::string::npos;
    };
    c.expect(e.problems.empty(), "the plumbing program has no internal inconsistency");
    c.expect(has("ensures x == old(x)\n"), "old without a label is as before");
    c.expect(has("ensures x == old[lh_1](x)\n"), "old with a label is old[label]");
    c.expect(has("assert forall k: Int :: { k } ((0 <= k) && (k < n)) ==> (k >= 0)\n"),
             "a quantifier is written with its trigger and its body");
    c.expect(has("assert (forall k: Int :: { k } { k + 1 } true) && true\n"),
             "a quantifier that is not the whole condition is parenthesized, one { } per trigger");
    // the map: the marked row's id is `assert.failed[insufficient.permission]`, every other row is written as before
    c.expect(e.map.find("\tassert.failed[insufficient.permission]\tpermission\tt.c\t5\t3\tmarked\n") !=
                 std::string::npos,
             "a marked row's map line carries the expected reason");
    c.expect(e.map.find("\tassert.failed\tcheck\tt.c\t6\t3\tplain\n") != std::string::npos,
             "an unmarked row's map line is as before");
    std::string problem;
    const std::vector<MapRow> rows {parse_position_map(e.map, &problem)};
    c.expect(problem.empty() && rows.size() == 3U && rows[0U].expected_reason == "insufficient.permission" &&
                 rows[0U].viper_id == "assert.failed" && rows[1U].expected_reason.empty(),
             "the emitted map is read by the driver");
    bool refused {false};
    try
    {
        forall_("1k", {var("k")}, bool_lit(true));
    }
    catch (const std::logic_error&)
    {
        refused = true;
    }
    c.expect(refused, "a binder that is no identifier is refused");
    refused = false;
    try
    {
        forall_("k", {}, bool_lit(true));
    }
    catch (const std::logic_error&)
    {
        refused = true;
    }
    c.expect(refused, "a quantifier without a trigger is refused");
}

// ---- what the emitter writes for a Viper function and a typed ghost function (record 0062 items 6 and 8; nothing builds these yet) ----

void test_emit_function(Checks& c)
{
    using namespace low;
    const auto row = [](const char* id, const char* category, int line, const char* message)
    {
        Check k;
        k.viper_id = id;
        k.meta.category = category;
        k.meta.loc = vir::SrcLoc {"t.c", line, 3};
        k.meta.message = message;
        return k;
    };
    // `int sum(int *a, int n)`: a recursive function, its `requires` and `ensures` and its measure, each with a row; the self-application begins a line
    LFunction f;
    f.name = "pf_sum__1";
    f.comment = "C/C++ function `sum`";
    f.formals = {LVar {"a", LType::Ref}, LVar {"n", LType::Int}};
    f.result = LType::Int;
    LClause pre;
    pre.expr = bin(BinOp::Le, int_lit("0"), var("n"));
    pre.checks.push_back(row("not.wellformed", "internal", 4, "pre"));
    f.requires_.push_back(pre);
    LClause post;
    post.expr = bin(BinOp::Ge, var("result"), int_lit("0"));
    post.checks.push_back(row("postcondition.violated", "postcondition", 5, "post"));
    post.checks.push_back(row("not.wellformed", "internal", 5, "post wf"));
    f.ensures_.push_back(post);
    f.decreases_ = {var("n")};
    f.decreases_check = row("termination.failed", "termination", 6, "measure");
    f.body = ite(bin(BinOp::Eq, var("n"), int_lit("0")), int_lit("0"),
                 bin(BinOp::Add, fn("pf_sum__1", {var("a"), bin(BinOp::Sub, var("n"), int_lit("1"))}), int_lit("1")));
    f.body_calls.push_back(row("termination.failed", "termination", 8, "call"));
    // a function whose body begins with the self-application, and one that does not call itself (an empty `decreases`)
    LFunction g;
    g.name = "pf_g__2";
    g.formals = {LVar {"n", LType::Int}};
    g.result = LType::Bool;
    g.decreases_ = {var("n")};
    g.decreases_check = row("termination.failed", "termination", 11, "measure g");
    g.body = fn("pf_g__2", {bin(BinOp::Sub, var("n"), int_lit("1"))});
    g.body_calls.push_back(row("termination.failed", "termination", 12, "call g"));
    LFunction h;
    h.name = "pf_h__3";
    h.formals = {LVar {"b", LType::Bool}};
    h.result = LType::Int;
    h.body = ite(var("b"), int_lit("1"), int_lit("2"));
    // a ghost function of two typed parameters, beside one of the default slot
    LMethod m;
    m.name = "m__wf";
    m.has_body = true;
    m.ghost_domain = "Hva_m";
    m.ghost_fns.push_back(LGhostFn {"hva_m__sum_pre", LType::Int, {LVar {"s0", LType::Ref}, LVar {"s1", LType::Int}}});
    m.ghost_fns.push_back(LGhostFn {"hva_m__ok_post", LType::Bool, {LVar {"s0", LType::Bool}}});
    m.ghost_fns.push_back(LGhostFn {"hvq_m__x_pre", LType::Int});
    LProgram prog;
    prog.functions = {f, g, h};
    prog.methods.push_back(m);
    const viper::Emitted e {viper::emit(prog)};
    const auto has = [&](const std::string& what)
    {
        return e.vpr.find(what) != std::string::npos;
    };
    const auto line_of = [&](const std::string& what)
    {
        const size_t at {e.vpr.find(what)};
        return at == std::string::npos ? -1
                                       : 1 + static_cast<int>(std::count(
                                                 e.vpr.begin(), e.vpr.begin() + static_cast<std::ptrdiff_t>(at), '\n'));
    };
    c.expect(e.problems.empty(), "the function program has no internal inconsistency");
    c.expect(
        has("function pf_sum__1(a: Ref, n: Int): Int\n  requires 0 <= n\n  ensures result >= 0\n  decreases n\n{\n"),
        "a function has its parameters, its clauses, its measure and its body in braces");
    c.expect(has("  (n == 0) ? 0 : (\n  pf_sum__1(a, n - 1) + 1)\n}\n"),
             "the self-application in a body begins a line of its own");
    c.expect(has("function pf_g__2(n: Int): Bool\n  decreases n\n{\n  pf_g__2(n - 1)\n}\n"),
             "a body that begins with the self-application has no line before it");
    c.expect(has("function pf_h__3(b: Bool): Int\n  decreases\n{\n  b ? 1 : 2\n}\n"),
             "a function that does not call itself has an empty `decreases` line");
    c.expect(has("function hva_m__sum_pre(s0: Ref, s1: Int): Int\n") &&
                 has("function hva_m__ok_post(s0: Bool): Bool\n") && has("function hvq_m__x_pre(s: Int): Int\n"),
             "a ghost function has typed parameters, and one `Int` slot by default");
    c.expect(line_of("function pf_sum__1") < line_of("method m__wf"), "the functions come before the methods");
    std::string problem;
    const std::vector<MapRow> rows {parse_position_map(e.map, &problem)};
    c.expect(problem.empty(), "the map of the function program is read by the driver");
    const auto row_at = [&](int vpr_line, const char* id)
    {
        for (const MapRow& r : rows)
        {
            if (r.vpr_line == vpr_line && r.viper_id == id)
            {
                return true;
            }
        }
        return false;
    };
    c.expect(row_at(line_of("  requires 0 <= n"), "not.wellformed") &&
                 row_at(line_of("  ensures result >= 0"), "postcondition.violated") &&
                 row_at(line_of("  ensures result >= 0"), "not.wellformed") &&
                 row_at(line_of("  decreases n\n{\n  (n == 0)"), "termination.failed"),
             "the lines of a function's clauses and measure carry their rows");
    c.expect(row_at(line_of("  pf_sum__1(a, n - 1) + 1)"), "termination.failed") &&
                 row_at(line_of("  pf_g__2(n - 1)"), "termination.failed"),
             "the line a self-application begins carries its row");
    // a count of rows that is not the count of self-applications is reported
    LProgram bad;
    LFunction wrong {f};
    wrong.body_calls.clear();
    bad.functions.push_back(wrong);
    c.expect(!viper::emit(bad).problems.empty(),
             "self-applications and rows that do not match are an internal inconsistency");
}

// ---- a whole pipeline: VIR to Viper to Silicon to the verdict ------------------------------------------------

struct Built
{
    std::string vpr;
    std::string map;
    bool ok {false};
};

// `int f(int a) requires 0 <= a < 100 ensures result == a + 1 { return a + 1; }` and, when `with_g`,
// `int g(int a) { return a + 1; }`, which may overflow.
Built build_program(bool with_g)
{
    using namespace vir;
    Program p;
    Builder b(p);
    const IntType* it {p.int_type("int", 32, true)};
    const Type T {Type::integer(it)};
    auto loc = [](int line, int col = 3)
    {
        return SrcLoc {"t.c", line, col};
    };

    Function* f {p.add_function("f", T, loc(1), loc(5))};
    f->add_param("a", T, loc(1));
    const Expr* a0 {b.formal(*f, 0, loc(2))};
    f->requires_.push_back(
        {b.binary(BinaryOp::LAnd, b.binary(BinaryOp::Ge, a0, b.int_const(T, "0", loc(2)), loc(2)),
                  b.binary(BinaryOp::Lt, b.formal(*f, 0, loc(2)), b.int_const(T, "100", loc(2)), loc(2)), loc(2)),
         loc(2)});
    f->ensures_.push_back(
        {b.binary(BinaryOp::Eq, b.result(*f, loc(3)),
                  b.binary(BinaryOp::Add, b.formal(*f, 0, loc(3)), b.int_const(T, "1", loc(3)), loc(3)), loc(3)),
         loc(3)});
    f->body = b.block(
        {b.return_stmt(b.binary(BinaryOp::Add, b.local(f->param_var(0), loc(4)), b.int_const(T, "1", loc(4)), loc(4)),
                       loc(4))},
        loc(1));
    if (with_g)
    {
        Function* g {p.add_function("g", T, loc(7), loc(10))};
        g->add_param("a", T, loc(7));
        g->body = b.block({b.return_stmt(b.binary(BinaryOp::Add, b.local(g->param_var(0), loc(9)),
                                                  b.int_const(T, "1", loc(9)), loc(9)),
                                         loc(9))},
                          loc(7));
    }
    Built out;
    if (!check_program(p).empty())
    {
        return out;
    }
    LowerResult lr {lower_program(p)};
    if (!lr.errors.empty() || !lr.rejections.empty())
    {
        return out;
    }
    viper::Emitted e {viper::emit(lr.program)};
    out.vpr = e.vpr;
    out.map = e.map;
    out.ok = true;
    return out;
}

// `void f(int n) requires n >= 1 { int i = 0; while (i < n) decreases n - i {} }`: the measure never decreases.  Silicon's
// termination check must find it, so that a termination plugin that is switched off cannot make results vacuous
// (decision 0013 item 8).
Built build_nonterminating()
{
    using namespace vir;
    Program p;
    Builder b(p);
    const IntType* it {p.int_type("int", 32, true)};
    const IntType* lt {p.int_type("long", 64, true)};
    const Type T {Type::integer(it)};
    const Type L {Type::integer(lt)};
    auto loc = [](int line, int col = 3)
    {
        return SrcLoc {"t.c", line, col};
    };
    Function* f {p.add_function("f", Type::void_type(), loc(1), loc(8))};
    f->add_param("n", T, loc(1));
    f->requires_.push_back(
        {b.binary(BinaryOp::Ge, b.formal(*f, 0, loc(2)), b.int_const(T, "1", loc(2)), loc(2)), loc(2)});
    Var* i {f->new_local("i", T, loc(3))};
    const Expr* gap {b.binary(BinaryOp::Sub, b.convert(L, b.local(f->param_var(0), loc(5)), false, loc(5)),
                              b.convert(L, b.local(i, loc(5)), false, loc(5)), loc(5))};
    f->body =
        b.block({b.decl(i, b.int_const(T, "0", loc(3)), loc(3)),
                 b.while_stmt(b.binary(BinaryOp::Lt, b.local(i, loc(4)), b.local(f->param_var(0), loc(4)), loc(4)), {},
                              {Clause {gap, loc(5)}}, b.block({}, loc(6)), loc(4))},
                loc(1));
    Built out;
    if (!check_program(p).empty())
    {
        return out;
    }
    LowerResult lr {lower_program(p)};
    if (!lr.errors.empty() || !lr.rejections.empty())
    {
        return out;
    }
    viper::Emitted e {viper::emit(lr.program)};
    out.vpr = e.vpr;
    out.map = e.map;
    out.ok = true;
    return out;
}

void test_pipeline(Checks& c, const SiliconTools& tools)
{
    PipelineOptions po;
    po.tools = tools;
    po.timeout_seconds = 300;
    po.primary_file = "t.c";
    po.functions = 1;
    {
        Built b {build_program(false)};
        c.expect(b.ok, "the verified program builds");
        if (b.ok)
        {
            // Record 0011 (6): an error that was kept back refuses a program that would verify
            PipelineOptions refused {po};
            refused.refusal = "t.c: error\n";
            const PipelineResult k {run_pipeline(refused, b.vpr, b.map)};
            c.expect(k.exit_code == 2 && k.out.empty() && k.err == "t.c: error\n",
                     "a kept error: exit status 2, the error, and no verdict");
            PipelineResult r {run_pipeline(po, b.vpr, b.map)};
            c.eq(r.exit_code, 0, "a correct program verifies (exit status)");
            c.eq(
                r.out,
                std::string(
                    "t.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here)\n"),
                "the verdict line");
            c.eq(r.err, std::string(""), "nothing on standard error");
            // decision 0083 item 5: the library that was read stands last, behind a note
            const std::string head {
                "t.c: verified (1 function; one translation unit: assumes that functions defined elsewhere satisfy the contracts declared here"};
            PipelineOptions built {po};
            built.built_with = "libstdc++ 16";
            c.eq(run_pipeline(built, b.vpr, b.map).out, head + "; built with libstdc++ 16)\n",
                 "the verdict line names the library");
            built.note = "self-test hook library_fixture";
            c.eq(run_pipeline(built, b.vpr, b.map).out,
                 head + "; self-test hook library_fixture; built with libstdc++ 16)\n",
                 "the library stands behind the note");
            PipelineOptions timeout {po};
            timeout.timeout_seconds = 0;
            PipelineResult t {run_pipeline(timeout, b.vpr, b.map)};
            c.eq(t.exit_code, 3, "a timeout of zero is a tool failure");
            c.expect(t.out.empty() && t.err.find("did not finish") != std::string::npos,
                     "the timeout is named, and nothing is claimed");
            PipelineOptions broken {po};
            broken.tools.java = "/nonexistent/java";
            PipelineResult m {run_pipeline(broken, b.vpr, b.map)};
            c.eq(m.exit_code, 3, "a java that cannot be run is a tool failure");
        }
    }
    {
        Built b {build_program(true)};
        c.expect(b.ok, "the failing program builds");
        if (b.ok)
        {
            po.functions = 2;
            PipelineResult r {run_pipeline(po, b.vpr, b.map)};
            c.eq(r.exit_code, 1, "g's overflow is a verification error (exit status)");
            c.eq(r.out, std::string("t.c:9: error: overflow: signed `int` addition may overflow\n"),
                 "the error is at g's line");
            c.eq(r.err, std::string(""), "nothing on standard error");
        }
    }
    {
        Built b {build_nonterminating()};
        c.expect(b.ok, "the non-terminating program builds");
        if (b.ok)
        {
            po.functions = 1;
            PipelineResult r {run_pipeline(po, b.vpr, b.map)};
            c.eq(r.exit_code, 1, "a loop whose measure does not decrease is a verification error (exit status)");
            c.expect(r.out.rfind("t.c:5: error: termination: ", 0U) == 0U,
                     "the termination error is at the measure's line: " + r.out);
            c.eq(r.err, std::string(""), "nothing on standard error");
        }
    }
}

// ---- 0022 item 12: lowering's internal errors are tool failures ---------------------------------------------

// `int g(int x)` and `int f1(int x) requires x > 0` (both trusted), and `int c(int x) { return f1(g(x)); }`: the nested call whose
// precondition depends on `g`'s call.  With `perturb_fixed_order` lowering's own order check reports an internal error.
// `valid` is cleared when the program does not pass check_program (a failed expectation of the caller).
vir::LowerResult lower_nested_calls(bool perturb, bool* valid)
{
    using namespace vir;
    Program p;
    Builder b(p);
    const IntType* it {p.int_type("int", 32, true)};
    const Type T {Type::integer(it)};
    auto loc = [](int line, int col = 3)
    {
        return SrcLoc {"t.c", line, col};
    };
    Function* g {p.add_function("g", T, loc(1), loc(1))};
    g->add_param("x", T, loc(1));
    g->trusted_reason = "declared here, defined in another unit";
    Function* f1 {p.add_function("f1", T, loc(2), loc(2))};
    f1->add_param("x", T, loc(2));
    f1->trusted_reason = "declared here, defined in another unit";
    f1->requires_.push_back(
        {b.binary(BinaryOp::Gt, b.formal(*f1, 0, loc(2)), b.int_const(T, "0", loc(2)), loc(2)), loc(2)});
    Function* c {p.add_function("c", T, loc(3), loc(5))};
    c->add_param("x", T, loc(3));
    const Expr* inner {b.call(g, {b.local(c->param_var(0), loc(4))}, loc(4))};
    c->body = b.block({b.return_stmt(b.call(f1, {inner}, loc(4)), loc(4))}, loc(3));
    LowerOptions lo;
    lo.perturb_fixed_order = perturb;
    *valid = check_program(p).empty();
    if (!*valid)
    {
        return LowerResult {};
    }
    return lower_program(p, lo);
}

void test_internal_inconsistency(Checks& c)
{
    VerifyOutput out;
    c.eq(front_end_exit_status(out, 0), 0, "no diagnostic and no flag: status 0");
    c.eq(front_end_exit_status(out, 1), 2, "a front-end or encoder rejection is exit status 2");
    out.internal_inconsistency = true;
    c.eq(front_end_exit_status(out, 1), 3, "an internal inconsistency is exit status 3, never 2");
    c.eq(front_end_exit_status(out, 0), 3,
         "an internal inconsistency is a tool failure even if the front end reported nothing");
    bool valid {false};
    vir::LowerResult ok {lower_nested_calls(false, &valid)};
    c.expect(valid, "the nested calls pass check_program");
    c.expect(ok.errors.empty() && ok.rejections.empty(), "the nested calls lower without the hook");
    vir::LowerResult bad {lower_nested_calls(true, &valid)};
    c.expect(!bad.errors.empty(), "perturb_fixed_order makes lowering report an internal error");
    c.expect(!bad.errors.empty() &&
                 bad.errors[0U].reason.find("are not exactly the set it depends on") != std::string::npos,
             "the internal error is the order check's");
    c.expect(bad.rejections.empty(), "the internal error is not a rejection");
    // What the encoder does with LowerResult::errors: it sets the flag, and the status is then 3.
    VerifyOutput flagged;
    flagged.internal_inconsistency = !bad.errors.empty();
    c.eq(front_end_exit_status(flagged, 1), 3, "lowering's internal errors give exit status 3");
}

} // namespace

// Decision 0011 item 4, "No program macro inside a trusted file": the exemption of a program macro that a protected file expands only in
// an `#if` or `#elif` directive (feature-test macros) is read from the file's own line, with continuations joined; every other shape is
// not exempt (fail closed).
void test_directive_classifier(Checks& c)
{
    auto is_if = [](const std::string& text, unsigned long line)
    {
        return line_is_if_or_elif_directive(text, line);
    };
    const std::string plain {"int a;\n#if _GNU_SOURCE\nint b;\n#endif\n"};
    c.expect(!is_if(plain, 1U), "a line of code is not an #if line");
    c.expect(is_if(plain, 2U), "`#if X` is an #if line");
    c.expect(!is_if(plain, 3U) && !is_if(plain, 4U), "the lines after it are not");
    c.expect(!is_if(plain, 0U) && !is_if(plain, 99U), "a line outside the file is not exempt (fail closed)");
    c.expect(is_if("  #  if (X > 1)\n", 1U), "blanks before the `#` and after it are skipped");
    c.expect(is_if("\t#\tif(X)\n", 1U), "tabs are blanks, and `if(` ends the keyword");
    c.expect(is_if("#elif X\n", 1U), "`#elif` is an #if line");
    c.expect(is_if("#if\n", 1U) && is_if("#if", 1U), "`#if` alone, with or without the newline");
    c.expect(is_if("#if X\r\n", 1U), "a CR before the newline is ignored");
    c.expect(!is_if("#ifdef X\n", 1U), "`#ifdef` is no #if line: it expands nothing");
    c.expect(!is_if("#ifndef X\n", 1U), "`#ifndef` is none");
    c.expect(!is_if("#elifdef X\n", 1U) && !is_if("#elifndef X\n", 1U), "`#elifdef` and `#elifndef` are none");
    c.expect(!is_if("#define X (Y)\n", 1U), "a `#define` line is not exempt");
    c.expect(!is_if("#include X\n", 1U) && !is_if("#line X\n", 1U) && !is_if("#pragma X\n", 1U),
             "nor an include, line or pragma");
    c.expect(!is_if("# \n", 1U) && !is_if("#\n", 1U), "a `#` alone is none");
    c.expect(!is_if("/* c */ #if X\n", 1U), "a comment before the `#` is not exempt (fail closed)");
    c.expect(!is_if("x #if X\n", 1U), "text before the `#` is not exempt");
    c.expect(is_if("#if A || \\\n    B\n", 2U), "the continuation line of an #if is the #if");
    c.expect(is_if("#if A || \\\r\n    B || \\\r\n    C\n", 3U), "two continuations, CRLF");
    c.expect(!is_if("#define X \\\n#if Y\n", 2U),
             "a line that begins `#if` inside a #define's continuation is not an #if");
    c.expect(!is_if("int a; \\\n#if Y\n", 2U), "a continuation of code is not an #if either");
    c.expect(!is_if("#if A\n    B\n", 2U), "a line after an #if without a continuation is not");
    c.expect(!is_if("", 1U), "an empty file");
    // Audit M B1: a line that begins inside a comment or a literal is code or text, not a directive.
    c.expect(!is_if("/* a comment that shows a directive:\n#if X */ int y = PROG;\n", 2U),
             "the tail of a block comment, then code, is not an #if");
    c.expect(!is_if("/* a comment that shows a directive:\n#elif X */ int y = PROG;\n", 2U), "nor is an #elif there");
    c.expect(!is_if("const char* s = R\"x(a\n#if X)x\"; int y = PROG;\n", 2U),
             "the tail of a C++ raw string literal, then code, is not an #if");
    c.expect(!is_if("const char* s = R\"x(a\n#elif X)x\"; int y = PROG;\n", 2U), "nor is an #elif there");
    c.expect(!is_if("/* a\nb\n#if X\n*/\n", 3U), "a line in the middle of a comment is not an #if");
    c.expect(is_if("/* closed */\n#if X\n", 2U), "a real #if after a closed comment is an #if");
    c.expect(is_if("/* a\nb */\n#if X\n", 3U), "and after a comment of several lines");
    c.expect(is_if("// c\n#if X\n", 2U), "and after a line comment");
    c.expect(!is_if("// c \\\n#if X\n", 2U), "a line comment continued by a backslash takes the next line");
    c.expect(is_if("/* \" */\n#if X\n", 2U), "a quote inside a comment is nothing");
    c.expect(is_if("char* s = \"/*\";\n#if X\n", 2U), "a comment opener inside a string is nothing");
    c.expect(is_if("char c = '\"';\n#if X\n", 2U), "a double quote in a character literal is nothing");
    c.expect(is_if("const char* s = R\"x(a)x\";\n#if X\n", 2U), "a raw string closed on its line leaves code");
    c.expect(!is_if("#if A /* c\n*/ B\n", 2U),
             "the line after a comment's start in a directive is not exempt (fail closed)");
    c.expect(!is_if("int a; \\ \n#if Y\n", 2U),
             "a backslash and blanks before the newline may splice: the next line is not exempt (fail closed)");
    c.expect(!is_if("#error don't /*\n#if X */ int y = PROG;\n", 2U),
             "a lone quote may leave the rest of its line to the lexer: a comment may open (fail closed)");
    c.expect(!is_if("int a = 1'0; /* c\n#if X */ int y = PROG;\n", 2U),
             "a quote after a number may be a digit separator (fail closed)");
    // Audit M2 B1': the front end reads `'` after a number as a digit separator in live text and as the start of a character literal in a
    // skipped group, so no whole-file reading is its reading; readings that disagree on where a line starts leave no exempt line.
    const std::string mixed {"#if 0\n0'1 /* '\n#endif\nint z = 0'1 /*/ '\n#if 1 */ ; int PROG;\n"};
    c.expect(!is_if(mixed, 5U), "a line the digit-separator readings place in a comment and in code is not exempt");
    c.expect(!is_if(mixed, 1U) && !is_if(mixed, 3U), "and no other line of that file is exempt either");
    c.expect(is_if("#if 0\n0'1 /* c */\n#endif\n#if X\n", 4U),
             "the control: the same quote with its comment closed stays exempt");
    c.expect(is_if("int a = 0'1;\n#if X\n", 2U), "a digit separator that changes no line start leaves the #if exempt");
    c.expect(!is_if("#if X\r int y = PROG;\n", 1U), "a lone carriage return makes the file unclassifiable");
    c.expect(!is_if("#if X ?\?/\nB\n", 1U), "a trigraph backslash makes the file unclassifiable");
}

// Decision 0011 (6): the tokens that the checks of a called name and of a macro that only conditions see read
void test_text_tokens(Checks& c)
{
    // the identifiers and `(`, `|` between directive lines and code; "" where the text cannot be split
    auto spelled = [](const std::string& text, bool cplusplus)
    {
        const std::optional<PpTextTokens> read {pp_text_tokens(text, cplusplus)};
        std::string out;
        size_t directive {0U};
        for (const PpTextToken& t : read ? read->tokens : std::vector<PpTextToken> {})
        {
            out += t.directive != directive ? "| " : "";
            directive = t.directive;
            out += t.text.empty() ? "" : t.text + " ";
        }
        return out;
    };
    c.eq(spelled("a(b, \"(\") /* ) */ c // (\n", false), std::string {"a ( b c "},
         "a parenthesis in a literal or a comment is no token");
    c.eq(spelled("x\n#define F(a) (a /* \n */ )\ny", false), std::string {"x | define F ( a ( a | y "},
         "a comment over lines ends no directive line");
    c.eq(spelled("int u = 1'000; auto s = R\"x()x\" ; f(u8'(')", true), std::string {"int u auto s f ( "},
         "digit separators, raw strings and prefixed literals");
    c.eq(spelled("#error don't (\nz(1)", false), std::string {"| error don | z ( "},
         "an unterminated literal runs to the end of its line");
    c.eq(spelled("to\\\nupper (1)", false), std::string {"toupper ( "}, "a line splice is removed");
    c.expect(!pp_text_tokens("a /* b", false), "a comment that nothing closes cannot be split");
    const std::optional<PpTextTokens> read {pp_text_tokens("#define A(x) x\n#if B\n#endif\n", false)};
    c.expect(read && read->directives.size() == 3U && read->directives[0U].name == "define" &&
                 read->directives[0U].defines == "A" && read->directives[1U].name == "if" &&
                 read->directives[1U].defines.empty(),
             "the directives by number, with the macro that a `#define` defines");
}

// Decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10): the closed list, and the macro names that a
// `#define` or `#undef` writes, which the reader gives apart from the reads.
void test_config_macros(Checks& c)
{
    const std::vector<ConfigMacro>& list {config_macros()};
    c.eq(list.size(), static_cast<size_t>(3686U),
         "the list holds 1246 names, and 2440 that are refused in conditions alone");
    for (const auto& [group, want] : {std::pair<ConfigGroup, size_t> {ConfigGroup::front_end, 22U},
                                      {ConfigGroup::build_flags, 48U},
                                      {ConfigGroup::library, 4U},
                                      {ConfigGroup::compiler, 37U},
                                      {ConfigGroup::probes, 11U},
                                      {ConfigGroup::build_headers, 107U},
                                      {ConfigGroup::compiler_headers, 3374U},
                                      {ConfigGroup::feature_tests, 19U},
                                      {ConfigGroup::optimization, 64U}})
    {
        c.eq(static_cast<size_t>(std::count_if(list.begin(), list.end(),
                                               [&](const ConfigMacro& m)
                                               {
                                                   return m.group == group;
                                               })),
             want, "the number of names of a group");
    }
    bool sorted {true};
    bool identifiers {true};
    bool found {true};
    bool read_back {true};
    for (size_t k {0U}; k < list.size(); ++k)
    {
        const std::string name {list[k].name};
        sorted = sorted && (k == 0U || std::string {list[k - 1U].name} < name);
        bool ok {!name.empty() && (std::isalpha(static_cast<unsigned char>(name[0])) != 0 || name[0] == '_')};
        for (const char ch : name)
        {
            ok = ok && (std::isalnum(static_cast<unsigned char>(ch)) != 0 || ch == '_');
        }
        identifiers = identifiers && ok;
        const ConfigMacro* m {find_config_macro(name)};
        found = found && m != nullptr && std::string {m->name} == name && m->group == list[k].group;
        std::vector<PpIdentifier> ids;
        std::string why;
        pp_identifiers("int x = " + name + ";\n", false, ids, why);
        read_back = read_back && ids.size() == 3U && ids[2].name == name && ids[2].line == 1U && ids[2].col == 9U;
        c.expect(std::string {config_group_clause(list[k].group)}.size() > 10U, "a group clause for " + name);
    }
    c.expect(find_config_macro("__STDC_UTF_16__")->group == ConfigGroup::build_flags &&
                 find_config_macro("__STDC_UTF_32__")->group == ConfigGroup::build_flags,
             "`__STDC_UTF_16__` and `__STDC_UTF_32__` are in group B");
    c.expect(sorted, "the list is sorted by name, so it has no duplicate");
    c.expect(identifiers, "every member is spelled as an identifier");
    c.expect(found, "every member is found by name, with its group");
    c.expect(read_back, "every member, written as an identifier, is read back by the preprocessor reader");
    // Record 0011 (6): the language a name was measured in, and where it is refused
    for (const auto& [name, in_c, in_cpp, where] :
         {std::tuple {"_Bool", false, true, ConfigWhere::everywhere},
          std::tuple {"_STDATOMIC_H", true, false, ConfigWhere::everywhere},
          std::tuple {"_SIZE_T_DEFINED", true, true, ConfigWhere::everywhere},
          std::tuple {"ATOMIC_CHAR8_T_LOCK_FREE", true, true, ConfigWhere::everywhere},
          std::tuple {"__cpp_concepts", false, true, ConfigWhere::in_code},
          std::tuple {"__cpp_constexpr", false, true, ConfigWhere::beyond_presence},
          std::tuple {"__cpp_coroutines", false, true, ConfigWhere::everywhere},
          std::tuple {"__cpp_template_auto", false, true, ConfigWhere::everywhere},
          std::tuple {"toupper", true, false, ConfigWhere::in_conditions},
          std::tuple {"htons", true, true, ConfigWhere::in_conditions},
          std::tuple {"fread_unlocked", true, false, ConfigWhere::in_conditions},
          std::tuple {"_BITS_STDIO_H", true, true, ConfigWhere::in_conditions},
          std::tuple {"__isctype_f", false, true, ConfigWhere::in_conditions},
          std::tuple {"static_assert", true, false, ConfigWhere::in_conditions},
          std::tuple {"thread_local", true, false, ConfigWhere::in_conditions},
          std::tuple {"noreturn", false, true, ConfigWhere::in_conditions},
          std::tuple {"FLT_ROUNDS", true, true, ConfigWhere::in_conditions},
          std::tuple {"kill_dependency", false, true, ConfigWhere::in_conditions},
          std::tuple {"atomic_load", false, true, ConfigWhere::in_conditions},
          std::tuple {"_mm_prefetch", true, true, ConfigWhere::in_conditions},
          std::tuple {"_andn_u32", true, true, ConfigWhere::in_conditions},
          std::tuple {"__pacify_uint8", true, false, ConfigWhere::everywhere},
          std::tuple {"__LEAF_ATTR", true, true, ConfigWhere::everywhere},
          std::tuple {"__f32", true, true, ConfigWhere::everywhere},
          std::tuple {"__CFLOAT32", true, true, ConfigWhere::everywhere}})
    {
        const ConfigMacro* m {find_config_macro(name)};
        c.expect(m != nullptr && m->in_c == in_c && m->in_cpp == in_cpp && m->where == where,
                 std::string {name} + " is refused in its languages and places");
    }
    c.expect(std::all_of(list.begin(), list.end(),
                         [](const ConfigMacro& m)
                         {
                             return (m.in_c || m.in_cpp) &&
                                    (m.where != ConfigWhere::in_conditions || m.group == ConfigGroup::optimization ||
                                     m.group == ConfigGroup::compiler_headers) &&
                                    (m.group != ConfigGroup::optimization || m.where == ConfigWhere::in_conditions);
                         }),
             "every name has a language, and only the groups I and O hold names refused in conditions alone");
    // (6), the names that every reading defines, whose presence may be tested
    for (const char* n : {"__cpp_constexpr", "__cpp_deduction_guides", "__cpp_nontype_template_args",
                          "__cpp_static_assert", "__cpp_structured_bindings", "__cpp_unicode_characters"})
    {
        const ConfigMacro* m {find_config_macro(n)};
        c.expect(m != nullptr && m->where == ConfigWhere::beyond_presence, std::string {n} + " may be tested");
    }
    c.eq(static_cast<size_t>(std::count_if(list.begin(), list.end(),
                                           [](const ConfigMacro& m)
                                           {
                                               return m.where == ConfigWhere::beyond_presence;
                                           })),
         static_cast<size_t>(6U), "six names may be tested for presence");
    // (6), the positions of the presence tests
    auto tests = [](const std::string& text)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        std::string out;
        if (pp_identifiers(text, true, ids, why, nullptr, nullptr, std::string(), &hazards))
        {
            for (const PpIdentifier& o : hazards.presence_operands)
            {
                out += o.name + ":" + std::to_string(o.line) + " ";
            }
        }
        return out;
    };
    c.eq(tests("#ifdef A\n#ifndef B /* C */\n#elifdef D\n#elifndef E\nF\n"), std::string {"A:1 B:2 D:3 E:4 "},
         "the names that `#ifdef` and its kin test");
    c.eq(tests("#if defined A && defined(B) && C >= 1\n#elif !defined /* D */ (E)\n"), std::string {"A:1 B:1 E:2 "},
         "the operands of `defined` in `#if` and `#elif`, and no other name of the line");
    c.eq(tests("#define H defined(A)\nint x = defined(B);\n#pragma ifdef C\n"), std::string {},
         "no operand outside a condition's line");
    // (6), a program's own `#define` of a name with another text is refused only where a header's macros are written with it
    for (const char* n : {"INT_MAX", "SCHAR_MAX", "SHRT_MAX", "LONG_MAX", "__INT_MAX__"})
    {
        c.expect(headers_use_spelling(n) && has_other_spelling(n), std::string {n} + " is written by header macros");
    }
    for (const char* n : {"assert", "UINT_MAX", "kill_dependency", "offsetof", "NULL"})
    {
        c.expect(!headers_use_spelling(n), std::string {n} + " is written by no header macro");
    }
    // (6), an own entity of an `-O` name is refused behind the header that makes the name a macro
    for (const bool cplusplus : {false, true})
    {
        const std::set<std::string> names {optimized_public_names(cplusplus)};
        c.expect(!names.empty() && std::all_of(names.begin(), names.end(),
                                               [](const std::string& n)
                                               {
                                                   return !optimized_macro_header(n).empty();
                                               }),
                 std::string {"every public name of -O's has its header, "} + (cplusplus ? "C++" : "C"));
    }
    c.expect(optimized_macro_header("htons") == "netinet/in.h" && optimized_macro_header("toupper") == "ctype.h" &&
                 optimized_macro_header("htons2").empty(),
             "the headers of `htons` and `toupper`, and of no other name");
    // (6), the operands that a condition does not follow into their lists
    auto unexpanded = [](const std::string& text)
    {
        std::vector<std::vector<PpDirective>> readings;
        std::string why;
        std::string out;
        if (pp_directives(text, false, readings, why) && !readings.empty())
        {
            for (const PpDirective& d : readings.front())
            {
                for (const std::string& n : pp_unexpanded_names(d))
                {
                    out += n + " ";
                }
                out += "|";
            }
        }
        return out;
    };
    c.eq(unexpanded("#ifndef _\n#if defined(A) && defined B || C\n#elifdef D\n"), std::string {"_ |A B |D |"},
         "the operands of `#ifndef`, `defined` and `#elifdef`");
    c.eq(unexpanded("#if defined(A) && A\n#define H defined(toupper)\n#define D defined\n#if D(E)\n"),
         std::string {"|toupper |||"},
         "a name that stands elsewhere too is expanded, and one behind a macro that yields `defined`");
    const std::vector<std::string_view>& spellings {other_spellings()};
    c.eq(spellings.size(), static_cast<size_t>(419U), "419 names have another text in gcc");
    c.expect(std::adjacent_find(spellings.begin(), spellings.end(), std::greater_equal<std::string_view> {}) ==
                 spellings.end(),
             "the names with another text are sorted, with no duplicate");
    for (const char* n : {"INT_MAX", "SHRT_MAX", "__SCHAR_MAX__", "assert", "kill_dependency", "static_assert",
                          "thread_local", "noreturn", "__WCHAR_MAX", "_MM_FROUND_CEIL"})
    {
        c.expect(has_other_spelling(n), std::string {n} + " has another text");
    }
    for (const char* n : {"NULL", "INT64_MAX", "EOF", "CERASTES_CHECK", "__THROW"})
    {
        c.expect(!has_other_spelling(n), std::string {n} + " has one text");
    }
    for (const char* n :
         {"BOOL_WIDTH", "LLONG_WIDTH", "ULLONG_WIDTH", "ATOMIC_INT_LOCK_FREE", "ATOMIC_POINTER_LOCK_FREE", "bit_AES",
          "bit_CMPXCHG8B", "bit_FXSAVE", "bit_PCLMUL", "bit_SSE4_1", "bit_SSE4_2"})
    {
        c.expect(is_platform_alias_macro(n) && find_config_macro(n) == nullptr,
                 std::string {n} + " is a platform alias");
    }
    for (const char* n : {"__BOOL_WIDTH__", "ATOMIC_CHAR8_T_LOCK_FREE", "INT_MAX", "bit_LZCNT"})
    {
        c.expect(!is_platform_alias_macro(n), std::string {n} + " is no platform alias");
    }
    // what <cpuid.h>'s aliases expand to stays listed, and so does `bit_PKU`, whose value gcc and clang give differently
    for (const char* n : {"bit_AESNI", "bit_CX8", "bit_FXSR", "bit_PCLMULQDQ", "bit_SSE41", "bit_SSE42", "bit_PKU"})
    {
        c.expect(!is_platform_alias_macro(n) && find_config_macro(n) != nullptr, std::string {n} + " is listed");
    }
    // The record's "Not on the list, on purpose": the standard's and the platform's macros, the user's feature macros, `__CERASTES__`, the
    // operators with their own refusal and the groups left to M8
    for (const char* n : {"__STDC_VERSION__",
                          "__cplusplus",
                          "__STDC__",
                          "__linux__",
                          "__x86_64__",
                          "__LP64__",
                          "__GLIBC__",
                          "__BYTE_ORDER__",
                          "__SIZEOF_INT__",
                          "__INT_MAX__",
                          "_GNU_SOURCE",
                          "_POSIX_C_SOURCE",
                          "_DEFAULT_SOURCE",
                          "_LIBCPP_HARDENING_MODE",
                          "NDEBUG",
                          "__CERASTES__",
                          "__STRICT_ANSI__",
                          "__has_include",
                          "__has_include_next",
                          "__has_embed",
                          "__COUNTER__",
                          "__DATE__",
                          "__TIME__",
                          "__TIMESTAMP__",
                          "_Pragma",
                          "__cpp_lib_concepts",
                          "__SSE4_2__",
                          "__AVX2__"})
    {
        c.expect(find_config_macro(n) == nullptr, std::string {n} + " is not on the list");
    }
    for (const char* n : {"__EDG__",
                          "_FORTIFY_SOURCE",
                          "__OPTIMIZE__",
                          "__GNUC__",
                          "__clang__",
                          "__has_builtin",
                          "_LIBCPP_VERSION",
                          "__GLIBCXX__",
                          "linux",
                          "unix",
                          "__USE_FORTIFY_LEVEL",
                          "__STDC_HOSTED__",
                          "__FLT_EVAL_METHOD__",
                          "__LITTLE_ENDIAN__",
                          "__STDC_UTF_16__",
                          "__BITINT_MAXWIDTH__",
                          "__cpp_constexpr",
                          "_MM_ROUND_MASK",
                          "__noreturn_is_defined",
                          "bit_PKU",
                          "_STDC_PREDEF_H"})
    {
        c.expect(find_config_macro(n) != nullptr, std::string {n} + " is on the list");
    }
    // The macro names that `#define` and `#undef` write
    auto operands = [](const std::string& text)
    {
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> numbers;
        PpHazards hazards;
        std::string why;
        pp_identifiers(text, false, ids, why, &numbers, nullptr, std::string(), &hazards);
        std::string out;
        for (const PpIdentifier& o : hazards.macro_operands)
        {
            out += o.name + "@" + std::to_string(o.line) + ":" + std::to_string(o.col) + " ";
        }
        return out;
    };
    c.eq(operands("#define __EDG__ 1\n"), std::string {"__EDG__@1:9 "}, "`#define N` writes N");
    c.eq(operands("#undef __EDG__\n"), std::string {"__EDG__@1:8 "}, "`#undef N` writes N");
    c.eq(operands("  #  undef  /* c */ __EDG__\n"), std::string {"__EDG__@1:21 "},
         "blanks and a comment before the name are skipped");
    c.eq(operands("#define __EDG__(x) x\n"), std::string {"__EDG__@1:9 "},
         "a function-like macro's name is the operand");
    c.eq(operands("#define M __EDG__\n"), std::string {"M@1:9 "}, "the body of a definition is read, not written");
    c.eq(operands("#undef X __EDG__\n"), std::string {"X@1:8 "}, "an identifier after the operand is a read");
    c.eq(operands("#undef 1 __EDG__\n"), std::string {},
         "a token that is no identifier after `#undef` leaves no operand");
    c.eq(operands("#define F(__EDG__) __EDG__\n"), std::string {"F@1:9 "},
         "a parameter named like a listed macro is a read");
    c.eq(operands("#if __EDG__\n#ifdef __EDG__\nint x = __EDG__;\n#elif defined(__EDG__)\n#endif\n"), std::string {},
         "an #if, #ifdef, defined, code or #elif holds no operand");
    c.eq(operands("#if 0\n#define __EDG__ 1\n#endif\n"), std::string {"__EDG__@2:9 "},
         "a definition in a skipped group writes its name all the same");
    c.eq(operands("int a; #define __EDG__ 1\n"), std::string {}, "`#define` after code on its line is no directive");
    // a name split by a line splice is the name, where it starts
    {
        std::vector<PpIdentifier> ids;
        std::string why;
        pp_identifiers("#if __ED\\\nG__ > 0\nint x = __EDG\\  \n__;\n#define __ED\\\nG__ 1\n", false, ids, why);
        std::string got;
        for (const PpIdentifier& i : ids)
        {
            got += i.name + "@" + std::to_string(i.line) + ":" + std::to_string(i.col) + " ";
        }
        c.eq(got, std::string {"__EDG__@1:5 int@3:1 x@3:5 __EDG__@3:9 __EDG__@5:9 "},
             "a spliced name is one identifier, at its first line");
        c.eq(operands("#define __ED\\\nG__ 1\n#undef \\\n__OPTIMIZE__\n"),
             std::string {"__EDG__@1:9 __OPTIMIZE__@4:1 "}, "a spliced operand is one operand, at its first line");
    }
    c.eq(operands("#define \\u005f_EDG__ 1\n"), std::string {"__EDG__@1:9 "},
         "a universal character name spells the name");
    // the two readings of an unterminated literal agree on an operand that precedes it
    c.eq(operands("#define __EDG__ \"abc\n#undef __OPTIMIZE__ '\n"), std::string {"__EDG__@1:9 __OPTIMIZE__@2:8 "},
         "an operand before an unterminated literal is one in both readings");
    // The raw scan (decision 0011 item 4 (b), Audit A2's B1): `##` and `%:%:` anywhere in the spliced bytes, and every run of identifier characters
    auto paste_raw = [](const std::string& text)
    {
        return pp_raw_scan(text).paste;
    };
    c.expect(paste_raw("#define CAT(a, b) a ## b\n"), "a paste in a function-like macro");
    c.expect(paste_raw("#define CAT(a, b) a##b\n"), "a paste with no blanks");
    c.expect(paste_raw("%:define CAT(a, b) a %:%: b\n"), "a digraph paste");
    c.expect(!paste_raw("#define N 1\nint x = 2;\n"), "no paste");
    c.expect(!paste_raw("# #\n% : % :\n%:\\\n#\n"), "`# #`, a spaced digraph and a single `%:` and `#` are no paste");
    c.expect(paste_raw("int a; a ## b;\n"), "a `##` outside a `#define` counts (the bytes, not the reader's tokens)");
    c.expect(paste_raw("// a ## b\n"), "a `##` in a line comment counts");
    c.expect(paste_raw("/* %:%: */\n"), "a `%:%:` in a block comment counts");
    c.expect(paste_raw("const char* s = \"##\";\n"), "a `##` in a string literal counts");
    c.expect(paste_raw("#if 0\n#define A a ## b\n#endif\n"), "a paste in a skipped group counts");
    c.expect(paste_raw("#define A a #\\\n# b\n"), "a paste split by a line splice counts");
    c.expect(paste_raw("#define A a %:\\\n%: b\n"), "a digraph paste split by a line splice counts");
    c.expect(paste_raw("#define D(a, b) (DROP(0'$') a ## b DROP('9'9))\n"),
             "a paste after a quote that the reader pairs one off counts (Audit A2's d03)");
    {
        const PpRawScan r {pp_raw_scan("int ab_1 = 0x1F$;\n// \xC3\xA9t\xC3\xA9 u\n  q")};
        std::string got;
        for (const PpIdentifier& i : r.runs)
        {
            got += i.name + "@" + std::to_string(i.line) + ":" + std::to_string(i.col) + " ";
        }
        c.eq(got, std::string {"int@1:1 ab_1@1:5 0x1F$@1:12 \xC3\xA9t\xC3\xA9@2:4 t@2:6 u@2:10 q@3:3 "},
             "every raw run of identifier characters, `$` and high bytes included, with its place");
    }
    {
        // Audit A3's B2: a byte from 0x80 splits a run for the gate too (the front end, gcc and clang split U+00D7 from the name after it)
        const PpRawScan r {pp_raw_scan("\xC3\x97__CONCAT(a) b\xC3\x97 \xC3\x97\xC3\x97")};
        std::string got;
        for (const PpIdentifier& i : r.runs)
        {
            got += i.name + "@" + std::to_string(i.line) + ":" + std::to_string(i.col) + " ";
        }
        c.eq(got, std::string {"\xC3\x97__CONCAT@1:1 __CONCAT@1:3 a@1:12 b\xC3\x97@1:15 b@1:15 \xC3\x97\xC3\x97@1:19 "},
             "a raw run is also looked up split at the bytes from 0x80, the unsplit run kept");
    }
    // Audit A3's B1: a macro's replacement-list text (macro_params given) that the reader cannot read exactly returns false, so the callers refuse the
    // macro instead of reading it up to the failure
    {
        std::vector<PpIdentifier> ids;
        std::string why;
        const std::set<std::string> params {"x"};
        const bool ok {pp_identifiers("( DROP(0$'\"') __OPTIMIZE__", false, ids, why, nullptr, nullptr, std::string(),
                                      nullptr, &params)};
        c.expect(!ok && !why.empty(), "a macro text that holds `0$'` is unreadable, with the reason");
        const bool ok2 {pp_identifiers("( DROP(0 $ '\"') __OPTIMIZE__", false, ids, why, nullptr, nullptr,
                                       std::string(), nullptr, &params)};
        c.expect(ok2, "the same text with blanks is read");
    }
    // The digit separator (decision 0074 item 18, Audit A2's B2; the front end's lexer: lexical.c `skip_digit_separator`): a `'` continues a pp-number
    // only before an ASCII letter, a digit or `_`; before `$`, a byte from 0x80 or a UCN the old reading continued, and both are read
    auto idents = [](const std::string& text, bool& ok)
    {
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> numbers;
        std::string why;
        ok = pp_identifiers(text, false, ids, why, &numbers);
        std::string out;
        for (const PpIdentifier& i : ids)
        {
            out += i.name + "@" + std::to_string(i.line) + ":" + std::to_string(i.col) + " ";
        }
        return out;
    };
    bool read_ok {false};
    c.eq(idents("int x = 1'000 + 0x1'F; q\n", read_ok), std::string {"int@1:1 x@1:5 F@1:21 q@1:24 "},
         "a digit separator before an ASCII digit or letter continues the number");
    c.expect(read_ok, "the separators read exactly");
    // `0'$' '"' __OPTIMIZE__ '"' '9'9`: the front end reads `0`, the literal `'$'`, the literal `'"'`, the identifier, the literal `'"'`
    // and `'9'`, `9`; the old reading paired the quotes one off and hid the identifier
    c.eq(idents("DROP(0'$' '\"') __OPTIMIZE__ DROP('\"' '9'9)\n", read_ok).find("__OPTIMIZE__") != std::string::npos,
         true, "an identifier after `0'$'` and a `'\"'` literal is read (Audit A2's e01)");
    c.eq(idents("DROP(0'\xC3\xA9') x __OPTIMIZE__ y DROP('9'9)\n", read_ok).find("__OPTIMIZE__") != std::string::npos,
         true, "an identifier after `0'<UTF-8 letter>'` is read (Audit A2's d02)");
    c.eq(idents("DROP(0'\\u00e9') x __OPTIMIZE__ y DROP('9'9)\n", read_ok).find("__OPTIMIZE__") != std::string::npos,
         true, "an identifier after `0'<UCN>'` is read");
    c.expect(!(idents("DROP(0$'x' '\"') __OPTIMIZE__ DROP('\"' '9'9)\n", read_ok), read_ok),
             "a quote after a number that holds `$` is refused: gcc and clang disagree (Audit A2's e03)");
    c.expect(!(idents("x = 0\xC3\xA9'x' + 1;\n", read_ok), read_ok),
             "a quote after a number that holds a high byte is refused");
    c.expect(!(idents("x = 0\\u00e9'x' + 1;\n", read_ok), read_ok),
             "a quote after a number that holds a UCN is refused");
    c.expect((idents("x = 0$ + 1; y = '$';\n", read_ok), read_ok), "`$` in a number with no quote after it is read");
}

// Decision 0074 item 18, "The rule for them" (M4.6 session 11, question 679): the places of a text that the front end, GCC and Clang
// do not all read alike.  Each case: a text and `line:key ` for each place found, the key from the cause's words.
std::string ambiguity_keys(const std::vector<PpAmbiguity>& found)
{
    const std::vector<std::pair<const char*, const char*>> keys {
        {"in a number on this line", "separator"},
        {"header names and quotes", "header"},
        {"`#warning`, `#error` or `#pragma mark` line (which", "diagnostic-line"},
        {"does not close on its line", "floor"},
        {"a backslash on an", "backslash"},
        {"carriage return", "return"},
        {"null character", "null"},
        {"in a macro of the command line", "command-line"},
        {"universal character name", "ucn"},
        {"no UTF-8 character", "utf8"},
        {"the character U+", "character"},
        {"a name right after the closing quote", "name"},
        {"goes over a line's end in a directive", "raw-directive"},
        {"a backslash, blanks and a line's end", "raw-blank"},
        {"right after the closing quote", "suffix"},
        {"right after a number", "number"},
        {"whose quote no delimiter", "delimiter"},
        {"a line splice divides", "raw-close"},
        {"not the first token after the directive's name", "late-angle"},
        {"comes right after a digit separator", "sign"},
        {"began on an earlier line", "hash"},
        {"reads as an assertion (`#cpu", "assertion"},
        {"a paste that forms a `#`", "paste"},
        {"no operand follows", "percent"},
        {"`#elifdef` or `#elifndef`", "elifdef"}};
    std::string out;
    for (const PpAmbiguity& a : found)
    {
        std::string key {"?"};
        for (const auto& [words, name] : keys)
        {
            if (a.cause.find(words) != std::string::npos)
            {
                key = name;
                break;
            }
        }
        out += std::to_string(a.line) + ":" + key + " ";
    }
    return out;
}

void test_ambiguous_source_text(Checks& c)
{
    const auto in_c = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        c.eq(ambiguity_keys(pp_ambiguities(text, false)), want, "C: " + what);
    };
    const auto in_cpp = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        c.eq(ambiguity_keys(pp_ambiguities(text, true)), want, "C++: " + what);
    };
    const auto both = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        in_c(text, want, what);
        in_cpp(text, want, what);
    };
    // (1) a line's end: the digit separator (the front end's skipped groups)
    both("#if 0\n1'0 /* '\n#endif\n#define SEEN 1\n#if 0\n*/\n#endif\n", "2:separator ",
         "a `'` in a number before a comment opener, in a skipped group");
    both("int x = 1'000 /* long\ncomment */;\n", "1:separator ", "the same in live text");
    both("int x = 1'000; /* a comment on its line */\nint y = 0x1'F; // and /* one\n", "",
         "a separator before a comment that ends on its line");
    both("int x = 1000; /* long\ncomment */\n", "", "a comment over several lines after a number without a separator");
    both("int a;\n/* x */ int b = 1'0; /*\n\n*/\n", "2:separator ", "the first line that differs is reported");
    both("int x = 1'0 \\\n/* a\n*/;\n", "2:separator ", "a spliced line: the newline's line as written");
    both("int x = 1'0; /* never closed", "1:separator ", "the states are compared at the end of the text too");
    both("int x = 10; /* closed by the end */", "", "a text that ends without a newline, read alike");
    both("#define M <a//b> /*\n*/\n", "", "a `<...>` outside an include line, the line comment read alike");
    in_cpp("#warning R\"(\n)\"\n", "1:diagnostic-line ", "a raw string opened on a `#warning` line");
    in_c("#warning R\"(\n)\"\n", "", "C has no raw string literal");
    in_cpp("const char* s = R\"x(/* \" '\n)x\"; int y = 1;\n", "", "a raw string literal is read alike");
    both("#if 0\n' /*\n\" /*\n#endif\n", "", "a literal that is not closed takes the rest of its line");
    // (2) the floor: an unclosed `/*` on an include, `#warning`, `#error` or `#pragma mark` line
    both("#include <a//b> /*\nint x;\n*/\n", "1:floor ", "after a header name");
    both("#if 0\n#include <a/*b>\n#endif\n#if 0\n*/\n#endif\n", "2:floor ", "a `/*` in a header name, skipped");
    both("#include <stddef.h> /* over\nseveral lines */\n", "1:floor ", "after an ordinary header name");
    both("#include \"a//b.h\" /* and\nthis */\n", "1:floor ", "after a quoted one");
    both("%:include_next <a> /*\n*/\n", "1:floor ", "`include_next`, with a digraph");
    both("#import <a> /*\n*/\n#embed \"f\" /*\n*/\n", "1:floor 3:floor ", "`import` and `embed`");
    both("# /* c */ include MACRO /*\n*/\n", "1:floor ", "a comment between `#` and the name");
    both("/* x\n*/ #include <a> /* y\n*/\n", "2:floor ", "after a comment that began a line");
    both("#include <x.h> // see /* docs\n", "1:floor ", "a `/*` in a line comment");
    both("#warning x /*\n*/\n#error y /*\n*/\n", "1:floor 3:floor ", "`#warning` and `#error`");
    both("#if 0\n#pragma /* c */ mark /*\n#endif\n#if 0\n*/\n#endif\n", "2:floor ", "`#pragma mark`");
    both("#include <stddef.h> /* one line */ /* two */ // three\n#warning don't stop /* c */\n", "",
         "comments that close on the line");
    both("#pragma markx /*\n*/\n#pragma once /*\n*/\n#define M 1 /*\n*/\n#if 1 /*\n*/\n#endif\n", "",
         "other lines: a comment over several lines");
    // (2) a backslash on an include line
    both("#include \"a\\\"b\"\n", "1:backslash ", "in a quoted header name");
    both("#include <a\\>b>\n", "1:backslash ", "in an angled one");
    both("#if 0\n#embed \"a\\b\"\n#endif\n", "2:backslash ", "on `#embed`, in a skipped group");
    both("#include <stddef.h> '\\'' /* c */\n", "1:backslash ",
         "a character literal on the line, which GCC reads alone");
    both("#include <a/b.h>\nconst char* s = \"a\\\"b\";\n#line 7 \"a\\\\b\"\n#warning \"a\\n\"\n", "",
         "a backslash on another line, a `/` in a header name");
    // (3) a carriage return and a null character
    both("int x;\r\nint y;\r\n#define A \\\r\nB\r\n", "", "CR LF line ends");
    both("int x;\nint y;\rint z;\n", "2:return ", "a lone carriage return");
    both("int x;\r", "1:return ", "a carriage return at the end of the file");
    both(std::string("\n\n") + std::string(1U, '\0') + "#embed \"f\"\n", "3:null ", "a null character");
    // (4) (a) characters and universal character names
    both("\xEF\xBB\xBFint gr\xC3\xB6\xC3\x9F"
         "e = 1; int \xCE\xB1 = gr\xC3\xB6\xC3\x9F"
         "e; int \xE4\xB8\xAD;\n",
         "", "a byte order mark and names of letters");
    both("// \xC3\x97 \\u00e9 \xff\n/* \xC3\x97 */ const char* s = \"\xC3\x97 \\u00e9 \\N{X}\"; int c = '\xC3\x97';\n",
         "", "any text in a comment and a literal");
    both("#include <a\xC3\x97"
         "b.h>\n",
         "", "any character in a header name");
    both("#if 0\n\xC3\x97"
         "1'0 /* '\n#endif\n",
         "2:character ", "a multiplication sign before a number");
    both("#include\xC3\x97<a//b> /*\n", "1:character ", "glued to a directive name");
    both("#pragma mark\xC2\xA0x\n", "1:character ", "a no-break space after a pragma's name");
    both("int a\xCC\x81;\n", "1:character ", "a combining mark");
    both("int x = \\u00e9;\n", "1:ucn ", "a universal character name");
    both("#include XSTR(\\u00d7qqqq.h)\n", "1:backslash ", "one on an include line");
    both("int x = XSTR(\\u00d7qqqq);\n", "1:ucn ", "one that Clang splits from the name after it");
    both("\\u{e9}R\"(\"\n", "1:ucn ", "a delimited one");
    both("#define A \\N{LOW LINE}\n", "1:ucn ", "a named one");
    both("#if 0\n\\U000000e9\n#endif\n", "2:ucn ", "in a skipped group");
    both("int \xff;\n", "1:utf8 ", "a byte that is no UTF-8 character");
    both("int \xC3;\n", "1:utf8 ", "a truncated character");
    both("int \xED\xA0\x80;\n", "1:utf8 ", "a surrogate, one place for the line");
    // (4) (b), (c) and (d)
    in_cpp("#if 0\n'a'R\"(\n#endif\n", "2:suffix ", "a raw string's prefix after a character literal");
    in_cpp("const char* s = \"a\"u8R\"(x)\";\n", "1:suffix ", "after a string literal");
    in_cpp("const char* s = R\"(a)\"LR\"(x)\";\n", "1:suffix ", "after a raw string literal");
    in_cpp("const char* s = \"a\" R\"(x)\";\n", "", "with a blank between");
    in_c("#define A 'a'R\"(\n", "", "C has no raw string literal");
    in_cpp("int x = 1p+R\"(\" /* )\";\n", "1:number ", "after `p+` in a number");
    in_cpp("int x = 1$e+u8R\"(\" /* )\";\n", "1:number ", "after a number that holds `$`");
    in_cpp("const char* s = 1 + R\"(a)\"; int y = 2e+5;\n", "", "after a number and an operator");
    in_cpp("#warning R\"\"(\n", "1:delimiter ", "a quote no delimiter and `(` follow");
    in_cpp("const char* s = R\"0123456789abcdefg(x)0123456789abcdefg\";\n", "1:delimiter ",
           "a delimiter of 17 characters");
    in_cpp("const char* s = R\"0123456789abcdef(x)0123456789abcdef\";\n", "", "a delimiter of 16 characters");
    in_c("#define R \"\"\nconst char* s = R\"abc\";\n", "", "C: `R\"` is a name and a string");
    // (4') question 2029: any other name right after the closing quote, in C++
    in_cpp("const char* s = \"%\"PRId64;\n", "1:name ", "a name right after a string literal");
    in_cpp("int c = 'c'EMPTY;\n", "1:name ", "after a character literal");
    in_cpp("auto s = R\"()\"X;\nauto t = L\"\"X;\nauto u = u8\"a\"sv;\n", "1:name 2:name 3:name ",
           "after a raw, a prefixed and a `u8` literal, a suffix of the library too");
    in_cpp("const char* s = \"a\" \"b\"__sep;\n", "1:name ", "after the second of two literals");
    in_cpp("const char* s = \"a\"\\\nPRId64;\n", "2:name ", "behind a line splice");
    in_cpp("auto s = \"a\"_\\\n_x;\n", "1:name ", "a splice between two underscores");
    in_cpp("auto s = \"a\"$x;\nauto t = \"a\"\xC3\xA9;\n", "1:name 2:name ", "`$` and a letter outside ASCII");
    in_cpp("#define Q \"a\"s\n", "1:name ", "in a replacement list");
    in_cpp("#if 0\nint x = XS(\"a\"b);\n#endif\n", "2:name ", "in a skipped group");
    in_cpp("auto s = \"a\"_x; auto t = \"a\"_E; auto u = \"a\"_1__; auto v = \"a\"_;\n", "",
           "a name that begins with one `_`");
    in_cpp("const char* s = \"%\" PRId64; const char* t = \"a\"/**/b; int c = 'a'+x;\n", "",
           "with a blank, a comment or a punctuator between");
    in_cpp("#if 0\nx = 0x1'ff'ff;\n#endif\nint y = 0x1'FF'FF + 1'000'000;\n", "",
           "digit separators, which open a character literal in the front end's skipped groups");
    in_cpp("#if 0\n#error isn't it 'quoted'x\n#endif\n#pragma x \"f\"g\n", "",
           "the text of an `#error` and of a `#pragma` line");
    in_c("const char* s = \"%\"PRId64;\nint c = 'c'EMPTY;\n", "", "C has no literal suffix");
    // (4''') a backslash, blanks and a line's end in a raw string literal
    in_cpp("const char* s = R\"(a\\ \nb)\";\n", "1:raw-blank ", "a space behind a backslash in a raw string");
    in_cpp("const char* s = u8R\"x(a\\ \t\f\v\r\nb)x\";\n", "1:raw-blank ", "every blank, and CR LF");
    in_cpp("#if 0\nconst char* t = ID(R\"(\\\t\n)\");\n#endif\n", "2:raw-blank ",
           "a macro's argument in a skipped group");
    in_cpp("const char* s = R\"(a\\\nb\\ c \nd\\ )\";\n", "",
           "a splice without a blank, a blank inside a line, one behind no backslash, one before the end");
    in_c("#define R \"\"\nconst char* s = R\"(a)\\ \n\";\n", "", "C has no raw string literal");
    // (4a'') a byte that is no UTF-8 character in a literal
    both("const char* s = \"\xc0\xaf\";\n", "1:utf8 ", "an overlong form in a string");
    both("int c = '\x80'; const char* t = u8\"\xed\xa0\x80\";\n", "1:utf8 ", "a lone byte, a surrogate");
    both("#define M L\"a\xf4\x90\x80\x80\"\n", "1:utf8 ", "past U+10FFFF, in a macro");
    both("#if 0\nconst char* s = \"\xc2\";\n#endif\n", "2:utf8 ", "a cut sequence in a skipped group");
    in_cpp("const char* s = R\"(\n\xff)\";\n", "1:utf8 ", "in a raw string literal");
    both("const char* s = \"\xc3\xa9\"; /* \xff */ // \x80\n#error \"\xff\"\n", "",
         "a UTF-8 character, a byte in a comment and in the text of an `#error`");
    // (4'') a raw string literal of a directive that goes over a line's end
    in_cpp("#define M R\"(a\nb)\"\n", "1:raw-directive ", "a raw string over two lines in a `#define`");
    in_cpp("#define M R\"(a\\\nb)\"\n", "1:raw-directive ", "a backslash and a newline in it");
    in_cpp("#define M(x) u8R\"d(\r\nx)d\" x\n", "1:raw-directive ", "a prefix, a delimiter and CR LF");
    in_cpp("#if 0\n  /* c */ %:define M LR\"(\n)\"\n#endif\n", "2:raw-directive ", "a digraph, in a skipped group");
    in_cpp("#pragma message(R\"(\n)\")\n", "1:raw-directive ", "on a `#pragma` line");
    in_cpp("# R\"(\n)\"\n", "1:raw-directive ", "on a `#` line with no name");
    in_cpp("#define M R\"(a\\nb)\"\nint x = M[0];\n", "", "a raw string on one line of a `#define`");
    in_cpp("#define M 1 \\\n + sizeof(R\"(a)\")\n", "", "a splice outside the literal");
    in_cpp("const char* s = R\"(a\nb)\"; const char* t = ID(R\"(a\\\nb)\");\n", "",
           "in code and in a macro's argument");
    in_cpp("#define M 1\nconst char* s = R\"(\n)\";\n", "", "behind a directive's line");
    in_c("#define R \"\"\n#define M R\"(a)\\\nb\"\n", "", "C has no raw string literal");
    // (4) (c) a delimiter of other characters, or divided by a splice; (7) a closing sequence divided by a splice
    in_cpp("#if 0\nR\"\\\n(\" /* )\"\n#endif\n", "2:delimiter ", "a splice between the quote and the `(`");
    in_cpp("#if 0\nR\"\xC3\xA9(x)\xC3\xA9\"\n#endif\n", "2:delimiter ", "a delimiter with a letter outside ASCII");
    in_cpp("#if 0\nR\"$(x)$\"\n#endif\n", "2:delimiter ", "a delimiter with `$`");
    in_cpp("#if 0\nR\"\x01(x)\x01\"\n#endif\n", "2:delimiter ", "a delimiter with a control character");
    in_cpp("const char* s = R\"{}[]#<>%:;.?*+(x){}[]#<>%:;.?*+\";\nconst char* t = R\"-/^&|~!=,'_9(y)-/^&|~!=,'_9\";\n",
           "", "delimiters of the basic characters");
    in_cpp("#if 0\nR\"x(a)x\\\n\" /* )x\"\n#endif\n#if 0\n*/\n#endif\n", "2:raw-close ",
           "a splice before the closing quote, in a skipped group");
    in_cpp("#define DROP(x)\nDROP(u8R\"(a)\\\n\")\nDROP(\"b)\")\n", "2:raw-close ", "the same without a delimiter");
    in_cpp("const char* s = R\"(echo \\\ndone)\";\nconst char* t = R\"x(a \\\n)x\";\n", "",
           "a raw string that holds a backslash and a newline elsewhere");
    in_c("#define R \"\"\nconst char* s = R\"(a)\\\n\";\n", "", "C has no raw string literal");
    // (8) a `<` that is not the first token of an include line
    both("#define EMPTY\n#include EMPTY <q.h>\n", "2:late-angle ", "after a macro that expands to nothing");
    both("#include ID(<q.h>)\n#if 0\n#include_next EMPTY EMPTY <q.h>\n#endif\n", "1:late-angle 3:late-angle ",
         "in a macro's arguments, and after two macros in a skipped group");
    both("#include <q.h> <r.h>\n", "1:late-angle ", "a second header name");
    both("#include /* < */ <a<b.h> // <\n#include \"a<b.h\"\n#include HDR\n#define M x < y\n", "",
         "the first token, a `<` in a name, a comment or another line");
    both("#if 0\n1'e+'x' /* '\n#endif\n", "2:sign ", "a sign after an exponent letter that follows a separator");
    both("double d = 1'000e+5 + 0x1'0p-3 + 1e+'0';\n", "", "a separator further from the sign");
    // (5) a `#` that only the front end takes for a directive
    both("#if 0\nx /*\n*/ #else\n#define SEEN 1\n#endif\n", "3:hash ", "after a comment that began after a token");
    both("DROP(x /*\n*/ %:define SEEN 1\n)\n", "2:hash ", "in live text, with a digraph");
    both("x /*\n*/ /* c */ #define A\n", "2:hash ", "with a second comment before it");
    in_cpp("const char* s = R\"(\n)\" #define X\n", "2:hash ", "after a raw string literal");
    both("/* a\n*/ #define A 1\nint x; /* b\n*/\n#define B 2\n", "",
         "a comment that begins its line, and a `#` on the next line");
    // (6) a directive that one compiler does not have
    in_cpp("#if 0\n#elifndef X\n#define SEEN 1\n#endif\n", "2:elifdef ", "`#elifndef`");
    in_cpp("#ifdef A\n#elifdef B\n#endif\n", "2:elifdef ", "`#elifdef` in live text");
    in_c("#ifdef A\n#elifdef B\n#elifndef C\n#endif\n", "", "C23 has both");
    in_cpp("#ifdef A\n#elif defined(B)\n#endif\n", "", "`#elif defined`");
    both("#if #cpu(x86_64)\n#endif\n", "1:assertion ", "a GCC assertion in `#if`");
    both("#if 0\n#elif %:machine(x)\n#endif\n", "2:assertion ", "in `#elif`, with a digraph");
    both("#define X #cpu(x86_64)\n", "1:assertion ", "in an object-like macro");
    both("#define F(a) #a\n#define G(a, b) a ## b\n#define H a ## b\n#if 0\n#endif\n# if 1\n# endif\n", "",
         "a stringize, a paste, and a `#` that opens a directive");
    both("#define H % ## :\n", "1:percent ", "a `%` before a paste");
    both("#define H a ## :\n", "1:paste ", "a paste with a `:` on its right");
    both("#define F(a) a ## :\n", "", "the same in a function-like macro");
    both("#if CAT(%, :)cpu(x86_64)\n#endif\n", "1:percent ", "a `%` as a macro's argument, on an `#if` line");
    both("int x = CAT(:, /* c */ % );\n", "1:percent ", "a `%` before `)` in code");
    both("#define P %\n", "1:percent ", "a `%` that ends a macro's list");
    both("#if 1\n#elif 1 % /* c */\n#endif\n", "2:percent ", "a `%` that ends an `#elif` line");
    both("int r = a % b; int s = a %\n b; int t = a % (b); s %= 2; int u[] = <%1, 2%>;\n#define M(x) ((x) % 2)\n", "",
         "a `%` with an operand, `%=` and the brace digraphs");
    // the text of a macro of the front end (a system file's) and of the command line
    const auto macro = [&](const std::string& text, bool object, const std::string& want, const std::string& what)
    {
        c.eq(ambiguity_keys(pp_macro_ambiguities(text, true, false, object)), want, "system macro: " + what);
    };
    const auto of_command_line =
        [&](const std::string& text, bool object, const std::string& want, const std::string& what)
    {
        c.eq(ambiguity_keys(pp_macro_ambiguities(text, true, true, object)), want, "command-line macro: " + what);
    };
    of_command_line("X #cpu(x86_64)", true, "1:assertion ", "an assertion in an object-like macro");
    macro("X #cpu(x86_64)", true, "", "the same in a system header's macro");
    of_command_line("F(a) #a a##a", false, "", "a function-like macro");
    of_command_line("H a ## :", true, "1:paste ", "a paste that forms a `#`");
    macro("H a ## :", true, "", "the same in a system header's macro");
    of_command_line("H CAT(%, :)", true, "1:percent ", "a `%` as a macro's argument");
    macro("P %", true, "1:percent ", "a `%` that ends the list");
    of_command_line("X 1\r+1", true, "1:return ", "a carriage return");
    macro("X 1\r+1", true, "1:return ", "a carriage return");
    macro("X \xC3\x97__OPTIMIZE__", true, "1:character ", "a character no name holds");
    macro("\\u00f6X \\u4e2d gr\\u00f6\\u00dfe", true, "", "the front end's spelling of a letter");
    macro("X \\u00d7q", true, "1:ucn ", "a universal character name of a character no name holds");
    macro("X \\N{LOW LINE}", true, "1:ucn ", "a named one");
    macro("X 'a'R\"(x)\"", true, "1:suffix ", "a raw string's prefix after a literal");
    macro("X \"a\"s", true, "1:name ", "a name right after a literal");
    of_command_line("X \"%\"PRId64", true, "1:name ", "a name right after a literal");
    of_command_line("X u8\"\xc0\xaf\"", true, "1:utf8 ", "a byte that is no UTF-8 in a literal");
    of_command_line("X \"%\" PRId64 \"a\"_x", true, "", "a blank between, and a name that begins with one `_`");
    of_command_line("X \\u00c3\xAA", true, "1:command-line ", "a letter outside ASCII, as the front end stores it");
    of_command_line("X \xC3\x97__CONCAT(a)", true, "1:command-line ", "bytes outside ASCII");
    of_command_line("X \\u0041", true, "1:command-line ", "a universal character name");
    of_command_line("X(a) \"\xC3\x97 \\u00d7 #\" '#' a % 3", false, "", "literals");
}

// Decision 0011 item 4 (question 683): what the reader reports of the texts that the front end evaluates otherwise than the
// compilers, "kind@line" each; a condition line with its constants and, after `:`, its names
std::string evaluation_keys(const std::string& text, bool cplusplus)
{
    std::vector<PpIdentifier> ids;
    PpHazards hazards;
    std::string why;
    pp_identifiers(text, cplusplus, ids, why, nullptr, nullptr, std::string(), &hazards);
    std::string out;
    const auto add = [&](const char* kind, const std::vector<PpIdentifier>& list)
    {
        for (const PpIdentifier& v : list)
        {
            out += kind + ("@" + std::to_string(v.line) + " ");
        }
    };
    add("comma", hazards.comma_pastes);
    add("pragma", hazards.pragma_arguments);
    add("constant", hazards.constants);
    for (const PpCondition& x : hazards.conditions)
    {
        out += "if@" + std::to_string(x.line);
        for (const std::string& k : x.constants)
        {
            out += "[" + k + "]";
        }
        for (const std::string& n : x.names)
        {
            out += ":" + n;
        }
        out += x.string_literal ? "[string]" : "";
        out += " ";
    }
    add("name", hazards.non_ascii_names);
    add("joins", hazards.parameter_pastes);
    for (const PpCondition& x : hazards.computed_includes)
    {
        out += "include@" + std::to_string(x.line);
        for (const std::string& n : x.names)
        {
            out += ":" + n;
        }
        out += " ";
    }
    return out;
}

void test_evaluated_otherwise(Checks& c)
{
    const auto both = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        c.eq(evaluation_keys(text, false), want, "C: " + what);
        c.eq(evaluation_keys(text, true), want, "C++: " + what);
    };
    // (a) the GNU comma form
    both("#define G(...) N(0, ##__VA_ARGS__)\n", "comma@1 ", "`, ## __VA_ARGS__`");
    both("#if 0\n#define G(a, rest...) N(a, ## rest)\n#endif\n", "comma@2 if@1 ", "a named one, in a skipped group");
    both("#define G(a, rest /* c */ ...) N(a, %:%: rest)\n", "comma@1 ", "a comment before the `...`, a digraph");
    both("#define G(a, ...) N(a __VA_OPT__(,) __VA_ARGS__)\n", "", "`__VA_OPT__(,)`");
    both("#define G(a, b) N(a, b, c ## b)\n#define H(a, ...) N(a, __VA_ARGS__)\n", "",
         "a comma and a paste apart, a variadic argument after a comma");
    // (c) and (d): a constant, and a condition line
    both("#if u'a' - 98 > 0\n#endif\n", "constant@1 if@1[u'a'] ", "a `u` character constant on an `#if` line");
    both("#if 0\n#elif U'a'\n#endif\n", "constant@2 if@1 if@2[U'a'] ", "`U` on an `#elif` line");
    both("#define LOW u8'a'\n", "constant@1 ", "`u8` in a macro's list");
    both("#if L'a' == 97 && 'a' == 97\n#endif\n", "if@1 ", "`L` and plain character constants");
    both("#if 18446744073709551616\n#endif\n", "constant@1 if@1[18446744073709551616] ", "2^64");
    both("#define B 0x1'0000'0000'0000'0000ULL\n#define O 02000000000000000000000\n", "constant@1 constant@2 ",
         "hexadecimal and octal above 2^64 - 1");
    both("#if 18446744073709551615u > 0xffffffffffffffff && 01777777777777777777777\n#endif\n", "if@1 ",
         "the largest values of 64 bits");
    both("double d = 100000000000000000000.5 + 1e30 + 100000000000000000000e1;\n", "", "floating constants");
    // (d) from 2^63: what the front end keeps signed
    both("#define A 9223372036854775808\n#define B 18446744073709551615L\n", "constant@1 constant@2 ",
         "decimal from 2^63 without `u`");
    both("#define A 0x8000000000000000wb\n#define B 9223372036854775808uz\n#define C 9223372036854775808uwb\n",
         "constant@1 constant@2 constant@3 ", "another suffix than `u` and `l`");
    both("int a[] = {9223372036854775807, 9223372036854775808u, 18446744073709551615ULL, 0x8000000000000000, "
         "0xffffffffffffffffL, 01000000000000000000000, 9223372036854775807wb};\n",
         "", "up to 2^63 - 1, and unsigned ones up to 2^64 - 1");
    c.eq(pp_above_u64("18446744073709551616u") ? "above" : "within", "above", "2^64");
    c.eq(pp_above_u64("18446744073709551615") ? "above" : "within", "within", "2^64 - 1");
    // (g) a computed include: the names on its line
    both("#include HDR\n#if 0\n#include_next ID(x.h) /* c\n */ Y\n#endif\n", "if@2 include@1:HDR include@3:ID:Y:h:x ",
         "computed includes, a skipped one too");
    both("#include <a.h>\n#include \"b.h\"\n#define M HDR\n", "", "a header name as written; no include line");
    // (g) whether the operand of a computed include is one identifier, and the replacement lists that are accepted for it
    const auto operands = [](const std::string& text)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        pp_identifiers(text, false, ids, why, nullptr, nullptr, std::string(), &hazards);
        std::string out;
        for (const PpCondition& x : hazards.computed_includes)
        {
            out += x.one_name ? "one " : "more ";
        }
        return out;
    };
    c.eq(operands("#include HDR\n#include HDR /* c */ // d\n%:include /* c */ HDR\n#include HD\\\nR\n"),
         "one one one one ", "one identifier, comments and a line splice around it");
    c.eq(operands("#include HDR x\n#include ID(H)\n#include H <a.h>\n#include u8\"a.h\"\n#include a\\u00e9\n"),
         "more more more more more ", "anything else after or instead of the identifier");
    const auto yes = [&](bool value, bool want, const std::string& what)
    {
        c.eq(value ? "yes" : "no", want ? "yes" : "no", what);
    };
    yes(pp_plain_string("\"a.h\""), true, "a plain string");
    yes(pp_plain_string("\"a.h \""), true, "a blank inside it");
    yes(pp_plain_string("\"a\" \".h\""), false, "two strings");
    yes(pp_plain_string("u8\"a.h\""), false, "a prefix");
    yes(pp_plain_string("\"a.h"), false, "no closing quote");
    yes(pp_plain_string("<a.h >"), false, "angle brackets");
    yes(pp_one_identifier("NAME_2"), true, "one identifier");
    yes(pp_one_identifier("2x"), false, "a number");
    yes(pp_one_identifier("F (x)"), false, "a call");
    yes(pp_parenthesized("(__UINT64_C(18446744073709551615))"), true, "a system constant");
    yes(pp_parenthesized("(-__INT64_C(9223372036854775807)-1)"), true, "a negative one");
    yes(pp_parenthesized("(a) + (b)"), false, "two groups");
    yes(pp_parenthesized("(a) b)"), false, "an early close");
    yes(pp_parenthesized("__UINT64_C(1)"), false, "a call as written");
    yes(pp_parenthesized("(\")\")"), false, "a literal");
    // (f) a system constant that is one use of a known constant macro: the list `M(n)`, and `M`'s definition
    const auto call = [](const std::string& list)
    {
        std::string name;
        std::string number;
        return pp_number_call(list, name, number) ? name + " " + number : std::string("no");
    };
    c.eq(call("UINTMAX_C(18446744073709551615)"), "UINTMAX_C 18446744073709551615", "one use with one number");
    c.eq(call("M ( 0x1F )"), "M 0x1F", "blanks between the tokens, a hexadecimal number");
    c.eq(call("M(010)"), "M 010", "an octal number");
    c.eq(call("M(0b11)"), "M 0b11", "a binary number");
    c.eq(call("M(0)"), "M 0", "zero");
    for (const char* list : {"",       "M",      "M 1",      "M()",         "M(x)",   "M(-1)",  "M(5u)",  "M(1L)",
                             "M(1e5)", "M(1.0)", "M(0x1p3)", "M(09)",       "M(0x)",  "M(1'0)", "M(1_0)", "M(1, 2)",
                             "M((1))", "M(1) x", "M(1)(2)",  "M(1) + M(2)", "(M(1))", "-M(1)",  "2M(1)",  "M$(1)"})
    {
        c.eq(call(list), "no", std::string("not one use with one number: ") + list);
    }
    const auto suffix = [](const std::string& definition, const std::string& list)
    {
        std::string s;
        return pp_suffix_paste(definition, list, s) ? s : std::string("no");
    };
    c.eq(suffix("M(v) v ## L", "v ## L"), "L", "a paste of a suffix onto the parameter");
    c.eq(suffix("M(v) (v ## ULL)", "(v ## ULL)"), "ULL", "in parentheses");
    c.eq(suffix("INT64_C(c) c ## LL", "c ## LL"), "LL", "two letters l");
    c.eq(suffix("M(a,b) a ## L", "a ## L"), "no", "two parameters");
    c.eq(suffix("M(v...) v ## L", "v ## L"), "no", "a named variadic parameter");
    c.eq(suffix("M(...) __VA_ARGS__ ## L", "__VA_ARGS__ ## L"), "no", "a variadic macro");
    c.eq(suffix("M() v ## L", "v ## L"), "no", "no parameter");
    c.eq(suffix("M v ## L", "v ## L"), "no", "an object-like macro");
    c.eq(suffix("M(L) L ## L", "L ## L"), "no", "the parameter pasted onto itself");
    for (const char* list :
         {"v",        "v ## L + TAKES", "v ## L TAKES", "(v ## L) + 1", "(v ## L", "v ## L)", "((v ## L))",
          "(v) ## L", "L ## v",         "w ## L",       "v ## L ## L",  "v ## lL", "v ## uu", "v ## lll",
          "v ## x",   "v ## wb",        "v ## z",       "v ## 1",       "v ##",    "## L",    "v # L"})
    {
        c.eq(suffix("M(v) " + std::string(list), list), "no", std::string("not a constant macro's list: ") + list);
    }
    yes(pp_constant_passes("18446744073709551615", "UL"), true, "the largest unsigned long");
    yes(pp_constant_passes("9223372036854775807", "L"), true, "the largest long");
    yes(pp_constant_passes("18446744073709551615", "L"), false, "a decimal from 2^63 without a u");
    yes(pp_constant_passes("9223372036854775808", "LL"), false, "2^63 without a u");
    yes(pp_constant_passes("18446744073709551616", "UL"), false, "above 2^64 - 1");
    yes(pp_constant_passes("1e5", "UL"), false, "a floating number");
    yes(pp_constant_passes("5u", "L"), false, "a number with a suffix");
    yes(pp_constant_passes("09", "L"), false, "no octal number");
    yes(pp_constant_passes("5", "lL"), false, "no suffix");
    // (d) the uses `M(n)` of a replacement list that the scan records, each at its number
    const auto number_calls = [](const std::string& list)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        const std::set<std::string> params {"p", "UL_P", "__VA_ARGS__"};
        pp_identifiers("( " + list, false, ids, why, nullptr, nullptr, std::string(), &hazards, &params);
        std::string out;
        for (const PpNumberUse& x : hazards.number_calls)
        {
            const bool at_constant {std::any_of(hazards.constants.begin(), hazards.constants.end(),
                                                [&](const PpIdentifier& k)
                                                {
                                                    return k.line == x.line && k.col == x.col;
                                                })};
            out += x.name + "=" + x.number + (at_constant ? "* " : " ");
        }
        return out;
    };
    c.eq(number_calls("(__UINT64_C(18446744073709551615))"), "__UINT64_C=18446744073709551615* ",
         "a number that (d) flags, as glibc writes it");
    c.eq(number_calls("M ( 9223372036854775808 ) + N(0x1F)"), "M=9223372036854775808* N=0x1F ",
         "blanks, and a second use");
    c.eq(number_calls("UINTMAX_C(18446744073709551615)"), "UINTMAX_C=18446744073709551615* ",
         "bare, as Apple writes it");
    c.eq(number_calls("((UL_C(9223372036854775808)))"), "UL_C=9223372036854775808* ", "in two parentheses that group");
    c.eq(number_calls("-UL_C(9223372036854775808)"), "UL_C=9223372036854775808* ",
         "after a sign: the use is read as the use");
    c.eq(number_calls("(-1 < (UL_C(9223372036854775808)) + (1))"), "UL_C=9223372036854775808* ",
         "after operators and closed parentheses");
    c.eq(number_calls("F(1)(UL_C(9223372036854775808))"), "F=1 ", "after a `)`, a parenthesis can be a call's");
    for (const char* list :
         {"M(1 + 9223372036854775808)", "M(a, 9223372036854775808)", "M(9223372036854775808, a)",
          "(9223372036854775808)", "9223372036854775808", "M((9223372036854775808))", "x ## M(9223372036854775808)",
          "p(9223372036854775808)", "__VA_ARGS__(9223372036854775808)",
          // the list's own parameter, an operand of a paste, and inside a parenthesis that can be a call's
          "UL_P(9223372036854775808)", "Q_ ## UL_C(9223372036854775808)", "UL_C(9223372036854775808) ## x",
          "(-1 < LEFT(UL_C(9223372036854775808)))", "W(UL_C(9223372036854775808))", "W((UL_C(9223372036854775808)))",
          "1 (UL_C(9223372036854775808))"})
    {
        c.eq(number_calls(list), "", std::string("no use `M(n)`: ") + list);
    }
    // the byte test that decides whether a system file is read for (c) and (d)
    const std::set<std::string, std::less<>> big {"BIG"};
    for (const char* text :
         {"#if -1 < 9223372036854775808\n", "#if -1 < 0x8000000000000000\n", "#if 01000000000000000000000\n",
          "#if 9'223'372'036'854'775'808\n", "#if 92233720368\\\n54775808\n", "#if u'a' > 0\n", "#if (U'a')\n",
          "#if u8'a'\n", "#if BIG\n", "#if B\\\nIG\n", "#define X BIG\n", "#if \\u0042IG\n",
          "\xC3\x97"
          "BIG\n",
          "#define \\N{LATIN SMALL LETTER E WITH ACUTE} 1\n"})
    {
        yes(pp_may_hold_constant(text, big), true, std::string("may hold a constant: ") + text);
    }
    for (const char* text :
         {"#if __GNUC__ > 4 && defined(SMALL)\n", "#if 92233720368547758 > 0\n", "#if 0x7fffffffffffff > 0\n",
          "// you'll see u and 'a' and U, L'a'\n", "#if BIGGER\n", "#define abcdefabcdefabcdefabcdef 1\n"})
    {
        yes(pp_may_hold_constant(text, big), false, std::string("holds no constant: ") + text);
    }
    // the raw reading of a system file (Audit F2's B1): every `if` and `elif` as `line(constants)[names]`, every macro that (i)
    // refuses as `def:name@line`
    const auto raw = [](const std::string& source)
    {
        const PpRawLines lines {pp_raw_lines(source)};
        std::string out;
        for (const PpCondition& x : lines.conditions)
        {
            out += std::to_string(x.line) + "(";
            for (const std::string& k : x.constants)
            {
                out += k + ";";
            }
            out += ")[";
            for (const std::string& n : x.names)
            {
                out += n + ";";
            }
            out += "] ";
        }
        for (const PpIdentifier& v : lines.non_ascii_names)
        {
            out += "def:" + v.name + "@" + std::to_string(v.line) + " ";
        }
        for (const unsigned long line : lines.raw_strings)
        {
            out += "raw:" + std::to_string(line) + " ";
        }
        return out;
    };
    const std::string nul(1U, '\0');
    const std::string big_value {"9223372036854775808"};
    const std::string at_big {"(" + big_value + ";)[] "};
    c.eq(raw(nul + "#if -1 < " + big_value + "\n"), "1" + at_big, "N1: a null character before the `#`");
    c.eq(raw("#" + nul + "if -1 < " + big_value + "\n"), "1" + at_big, "a null character after the `#`");
    c.eq(raw(nul + "#define SFD_\xC3\xA9(v) v ## 8\n"), "def:SFD_\xC3\xA9@1 ",
         "N2: a `#define` behind a null character");
    c.eq(raw("#if __has_include/**/(<sys//types.h>) && -1 < BIG\n"), "1()[__has_include;sys;types;h;BIG;] ",
         "H1: a header name that holds `//`");
    c.eq(raw("#if __has_include(/**/<sys/*types.h>)\n#endif\n#if -1 < " + big_value + "\n"),
         "1()[__has_include;sys;types;h;] 3" + at_big, "H2: a header name that opens a comment for the reader");
    c.eq(raw("#if !__has_include(<x\">) && -1 < " + big_value + " //\"\n"), "1(" + big_value + ";)[__has_include;x;] ",
         "a quote in a header name");
    c.eq(raw("#define HI __has_include\n#if !HI(<x'>) && -1 < " + big_value + " //'\n"),
         "2(" + big_value + ";)[HI;x;] ", "a `__has_include` behind a macro's name");
    c.eq(raw("%:elif -1 < " + big_value + "\n"), "1" + at_big, "the digraph, and `elif`");
    c.eq(raw("#/* a\n b */\fif -1 < " + big_value + "\n"), "2" + at_big, "a comment over lines before the word");
    c.eq(raw("#if A /* b\n c */ && /* d\n */ " + big_value + "\n"), "1(" + big_value + ";)[A;b;c;d;] ",
         "the line goes on through each comment that opens on it");
    // the line goes on through the `*/` of every `/*` on it (Audit F3)
    const std::string over_two {"1(" + big_value + ";)[__has_include;sys;types;h;c;] "};
    c.eq(raw("#if __has_include/**/(<sys/*types.h>) */* c\n */ 1 || -1 < " + big_value + "\n"), over_two,
         "a comment that opens at the end of a false one, `*/*`");
    c.eq(raw("#if __has_include/**/(<sys/*types.h>) /*/ c\n */ 1 || -1 < " + big_value + "\n"), over_two, "a `/*/`");
    c.eq(raw("#if '/*' */* c\n */ 1 || -1 < " + big_value + "\n"), "1(" + big_value + ";)[c;] ",
         "a false comment in a character constant");
    c.eq(raw("#if D(R\"(\n)\") || E\n#elif D(u8R\"x\") || D(LR\"y\")\n"), "1()[D;R;] 3()[D;u8R;x;D;LR;y;] raw:1 raw:3 ",
         "a raw string's prefix before a quote");
    c.eq(raw("#if D(MFR\"x\") || R || \"x\" || R \"y\"\n"), "1()[D;MFR;x;R;x;R;y;] ", "no raw string's prefix");
    yes(pp_may_hold_constant("#if D(uR\"(\n)\")\n", big), true, "a raw string's prefix: the file is read");
    c.eq(raw("int a; // #if u8'a' || U'b' || u'c'\n"), "1(u8'a';U'b';u'c';)[u8;a;U;b;u;c;] ",
         "anywhere in the file, comments included");
    c.eq(raw("const char* s = \"#if 0x8000000000000000wb\";\n"), "1(0x8000000000000000wb;)[] ", "in a string literal");
    c.eq(raw("#if \xC3\x97u'a' + 1'" + big_value + " + \xC3\x97" + big_value + "\n"),
         "1(u'a';1'" + big_value + ";" + big_value + ";" + big_value + ";)[\xC3\x97u;u;a;\xC3\x97" + big_value + ";] ",
         "a byte from 0x80 and a `'` end a prefix or start a number");
    c.eq(raw("#if -1 < 92233720\\" + nul + "\n36854775808\n"), "1" + at_big, "a splice over a null character");
    c.eq(raw("#if \\u0042IG\n"), "1()[BIG;] ", "a universal character name in a name");
    c.eq(raw("#/**/define /**/ \\N{LATIN SMALL LETTER E WITH ACUTE} 1\n"),
         "def:\\N{LATIN SMALL LETTER E WITH ACUTE}@1 ", "(i) through comments");
    c.eq(raw("#define F(a /*)*/, b\\u00e9) 1\n"), "def:F@1 ", "(i) a parameter, after a `)` in a comment");
    c.eq(raw("#define F(a) \"\xC3\xA9\" // \xC3\xA9\n#define G (\xC3\xA9)\n"), "", "(i) reads no replacement list");
    c.eq(raw("#ifdef X 9223372036854775808\n#ifndef u'a'\n# pragma 9223372036854775808\n"), "",
         "no `if`, `elif` or `define`");
    // in a plain file it finds, line for line, what the reader finds, or more
    for (
        const char* source :
        {"#define A 1\n  # if defined(B) && C(5) > 0x8000000000000000 || u'a' // D\n#elif E \\\n  + 18446744073709551616\n"
         "#endif\n",
         "#ifdef F\n#if G(H) && 1'000 && u8'x' && \\u0042IG\n#endif\n#endif\n"})
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        pp_identifiers(source, false, ids, why, nullptr, nullptr, std::string(), &hazards);
        const PpRawLines lines {pp_raw_lines(source)};
        const auto holds = [](const std::vector<std::string>& all, const std::vector<std::string>& some)
        {
            return std::all_of(some.begin(), some.end(),
                               [&](const std::string& x)
                               {
                                   return std::find(all.begin(), all.end(), x) != all.end();
                               });
        };
        bool covered {!hazards.conditions.empty() && lines.conditions.size() == hazards.conditions.size()};
        for (size_t k {0U}; covered && k < lines.conditions.size(); ++k)
        {
            const PpCondition& exact {hazards.conditions[k]};
            const PpCondition& wide {lines.conditions[k]};
            covered =
                exact.line == wide.line && holds(wide.names, exact.names) && holds(wide.constants, exact.constants) &&
                holds(wide.bare, exact.bare) &&
                std::all_of(exact.numbered.begin(), exact.numbered.end(),
                            [&](const PpNumbered& use)
                            {
                                return std::any_of(wide.numbered.begin(), wide.numbered.end(),
                                                   [&](const PpNumbered& other)
                                                   {
                                                       return other.name == use.name && other.number == use.number;
                                                   });
                            });
        }
        yes(covered, true, std::string("the raw reading covers the reader's: ") + source);
    }
    yes(pp_may_hold_constant("#if 1 <" + nul + "2\n", big), true, "a null character: the file is read");
    yes(pp_valid_utf8("a \xC3\xA9 \xE2\x82\xAC \xF0\x9F\x98\x80"), true, "UTF-8 characters of each length");
    yes(pp_valid_utf8("\x80"), false, "a continuation byte alone");
    yes(pp_valid_utf8("a\xC3"), false, "a cut character");
    yes(pp_valid_utf8("\xC0\xAF"), false, "an overlong form");
    yes(pp_valid_utf8("\xED\xA0\x80"), false, "a surrogate");
    // (f) the names that the paste rule follows: `bare` ones and those called with one plain number
    const auto uses = [](const std::string& text)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        pp_identifiers(text, false, ids, why, nullptr, nullptr, std::string(), &hazards);
        std::string out;
        for (const PpCondition& x : hazards.conditions)
        {
            out += "bare";
            for (const std::string& n : x.bare)
            {
                out += ":" + n;
            }
            out += " numbered";
            for (const PpNumbered& n : x.numbered)
            {
                out += ":" + n.name + "=" + n.number;
            }
            out += " ";
        }
        return out;
    };
    c.eq(uses("#if U(5) == V( /* c */ 0x1F ) && W\n#endif\n"), "bare:W numbered:U=5:V=0x1F ",
         "one number as the argument");
    c.eq(uses("#if U(7) > U(6) && U(7)\n#endif\n"), "bare numbered:U=6:U=7 ", "a name with two numbers");
    c.eq(uses("#if A(B) || C(1, 2) || D(1'000) || E(5 + 1) || F((5)) || G(5.0) || H (x) || I L 5)\n#endif\n"),
         "bare:A:B:C:D:E:F:G:H:I:L:x numbered ", "other arguments, and a `(` that is not written");
    c.eq(uses("#if defined(A) && !defined B && defined /* c */ (C)\n#endif\n"), "bare numbered ", "`defined` operands");
    c.eq(uses("#if M && defined(A)\n#elif F(defined B)\n#endif\n"), "bare:A:M numbered bare:B:F numbered ",
         "a `defined` after another name is read");
    c.eq(uses("#if defined(A) + B(1)\n#endif\n"), "bare numbered:B=1 ", "a name after `defined` operands");
    // (h) the `defined`s of a list: refused in what can be a call's parentheses, or without a name for an operand
    const auto defined = [](const std::string& text, bool cplusplus)
    {
        const PpDefined d {pp_defined_uses(text, 0U, cplusplus)};
        std::string out {d.defined ? "defined" : "none"};
        out += d.refused ? " refused" : "";
        out += d.balanced ? "" : " unbalanced";
        for (const std::string& name : d.in_argument)
        {
            out += ":" + name;
        }
        return out;
    };
    const auto is = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        c.eq(defined(text, false), want, "C: " + what);
        c.eq(defined(text, true), want, "C++: " + what);
    };
    is("(defined(A) || defined B) && X > 3 && !(1 ? (defined /* c */ (C)) : -defined(D))", "defined",
       "grouping parentheses");
    is("defined", "defined", "a `defined` that ends a list");
    is("defined(x) // ) (", "defined", "a comment to the end of the line");
    is("E(defined FOO)", "defined refused:FOO", "in a call's parentheses");
    is("E((1 + (defined(FOO))))", "defined refused:FOO", "deeper in them");
    is("(G)(defined FOO)", "defined refused:FOO", "after a `)`");
    is("5 (defined FOO)", "defined refused:FOO", "after a number");
    is("E(HAS_X) && F(1, (Y)) && Z", "none:HAS_X:Y", "the names that stand in such parentheses");
    is("(A) + B", "none", "none of them");
    is("defined 1", "defined refused", "no name after it");
    is("defined(A B)", "defined refused", "two names in its parentheses");
    is("defined FOO)", "defined unbalanced", "a `)` that closes nothing");
    is("E(", "none unbalanced", "a `(` that is not closed");
    is("\")(\" == ')'", "none", "literals");
    c.eq(defined("not (defined A) and (defined B)", true), "defined", "C++: the operators spelled as words group");
    c.eq(defined("not (defined A)", false), "defined refused:A", "C: `not` is a name");
    c.eq(defined("E(not defined FOO)", true), "defined refused:FOO", "C++: a word operator inside a call");
    // (f) a paste whose left operand is written text
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        const std::set<std::string> parameter {"c"};
        pp_identifiers("( c ## UL , u ## c , a ## b , x , ## __VA_ARGS__", false, ids, why, nullptr, nullptr,
                       std::string(), &hazards, &parameter);
        c.eq(std::to_string(hazards.text_pastes.size()), "2", "pastes whose left operand is no parameter");
    }
    // (f) a paste of two parameters
    both("#define C(x, y) x##y\n#define D(x, ...) x %:%: __VA_ARGS__\n#define E(a, b, c) a ## _ ## b ## c\n",
         "joins@1 joins@2 joins@3 ", "two parameters, a digraph with `__VA_ARGS__`, a chain's last pair");
    both("#define F(x, ...) x ## __VA_OPT__(y)\n#define G(x, ...) __VA_OPT__(x) ## __VA_ARGS__\n"
         "#define H(x, y) x /* c */ ## ## y\n",
         "joins@1 joins@2 joins@3 ", "`__VA_OPT__` on either side, two pastes in a row");
    both("#define U(c) c ## UL\n#define V(c) u ## c\n#define W(a, b) a ## _ ## b\n#define S(x, y) x ## #y\n"
         "#define O x ## y\n#define P(x) x ## y\n#define Q(x, y) x, ## y\n",
         "", "written text on one side, an object-like macro, a stringized operand, a comma");
    // (a) the written uses of the GNU comma form
    const auto use = [&](const std::string& text, unsigned named, bool want, const std::string& what)
    {
        c.eq(pp_comma_use_alike(text, "F", named, false) ? "alike" : "differs", want ? "alike" : "differs", what);
    };
    use("F()", 0U, false, "only variadic, empty");
    use("F( /* c */ )", 0U, false, "only variadic, a comment");
    use("F(E)", 0U, true, "only variadic, a token");
    use("F(,)", 0U, true, "only variadic, a comma");
    use("F()", 1U, true, "the variadic argument omitted, the named one given empty");
    use("F(0)", 1U, true, "the variadic argument omitted");
    use("F(0,)", 1U, false, "a present but empty argument");
    use("F(,)", 1U, false, "the same with an empty named argument");
    use("F(0, /* c */\n)", 1U, false, "a comment only");
    use("F(0,,)", 1U, true, "a comma as the variadic argument");
    use("F(0, E)", 1U, true, "a token that expands to nothing");
    use("F((1,2))", 1U, true, "a comma in parentheses");
    use("F(',')", 1U, true, "a comma in a character literal");
    use("F(\",\", 1'000, 2)", 1U, true, "literals and a digit separator");
    use("F(0, 1,)", 2U, false, "two named ones, a present but empty argument");
    use("F(0)", 2U, false, "a named argument is missing");
    use("F (0, x) ", 1U, false, "text after the closing parenthesis");
    use("F(0, x", 1U, false, "no closing parenthesis");
    use("F(0,\n#if 0\n#endif\n x)", 1U, false, "a directive among the arguments");
    use("FF(0)", 1U, false, "another name");
    use("F x", 1U, false, "no parenthesis");
    both("#if A /* x\n */ + B(C)\n#endif\nint D;\n", "if@1:A:B:C ", "the names of a condition over a comment");
    both("#ifdef A\n#elif defined B\n#endif\n", "if@2:B:defined ", "`#ifdef` evaluates nothing");
    // (i) a macro's name, or a parameter's, that holds a character outside ASCII
    both("#define HAS\xC3\xA9 5\n", "name@1 ", "a name of a macro");
    both("#if 0\n#define F(a, b\xC3\xA9) a\n#endif\n", "if@1 name@2 ", "a parameter's name, in a skipped group");
    both("#define HA\\u00e9S 1\n", "name@1 ", "a universal character name");
    both("#define T_\\N{LATIN SMALL LETTER E WITH ACUTE} 1\n", "name@1 ", "a named character at the end of a name");
    both("#define \\u{e9}x 1\n", "name@1 ", "a braced escape that starts a name");
    // in a parameter list the reader meets the name, then its backslash: two entries, one cause
    both("#define F(a, b\\N{LATIN SMALL LETTER E WITH ACUTE}) a\n", "name@1 name@1 ",
         "a named character in a parameter");
    both("#define T \\N{LATIN SMALL LETTER E WITH ACUTE}\n#define U(a) a \\u{e9}\n", "", "a braced escape in a list");
    both("#define N gr\xC3\xB6\xC3\x9F"
         "e\n#define F(x) x + gr\xC3\xB6\xC3\x9F"
         "e\nint gr\xC3\xB6\xC3\x9F"
         "e;\n",
         "", "names outside ASCII in a list and in code");
    // (j) a string literal in a condition, and its prefix
    both("#if F(\"x\")\n#endif\n", "if@1:F[string] ", "a string on an `#if` line");
    both("#if 0\n#elif F(u8\")\")\n#endif\n", "if@1 if@2:F[string] ", "a prefixed one on an `#elif` line");
    both("#if '\"' == 34 /* \" */ // \"\n#endif\nchar const* s = \"x\";\n#define S \"y\"\n", "if@1 ",
         "a character literal, comments, and strings outside conditions");
    c.eq(evaluation_keys("#if S(R\"(\")\", 1)\n#endif\n", true), "if@1:S[string] ", "C++: a raw string on a condition");
    const auto strings = [](const std::string& text, bool cplusplus)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        const std::set<std::string> parameters;
        pp_identifiers(text, cplusplus, ids, why, nullptr, nullptr, std::string(), &hazards, &parameters);
        std::string out;
        for (const PpIdentifier& v : hazards.strings)
        {
            out += v.name + " ";
        }
        return out;
    };
    c.eq(strings("( \"a\" L\"b\" '\"' x", false), "\" \" ", "C: the strings of a replacement list");
    c.eq(strings("( u8R\"(\")\" x", true), "R\" ", "C++: a raw one");
    c.eq(strings("( R\"x\"", false), "R\" \" ", "C: a raw string's prefix, noted all the same");
    c.eq(strings("( BAR\"x\"", true), "\" ", "C++: a name that only ends in `R`");
    // which list a condition that reaches it refuses: a system one only for a raw string's prefix, which no fixture header holds
    const auto refused = [](const std::string& text, bool cplusplus, bool system)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        std::string why;
        const std::set<std::string> parameters;
        pp_identifiers(text, cplusplus, ids, why, nullptr, nullptr, std::string(), &hazards, &parameters);
        return std::string(pp_refused_condition_strings(hazards.strings, system) ? "refused" : "accepted");
    };
    c.eq(refused("( F(R\"(\")\", 1)", true, true), "refused", "C++: a raw string in a system list");
    c.eq(refused("( F(u8R\"x()x\")", true, true), "refused", "C++: a prefixed raw one in a system list");
    c.eq(refused("( R\"x\"", false, true), "refused", "C: a raw string's prefix in a system list");
    c.eq(refused("( F(\"R\", L\"x\", '\"')", true, true), "accepted", "C++: other strings in a system list");
    c.eq(refused("( F(\"x\")", false, false), "refused", "a string in a list of the program");
    c.eq(refused("( '\"' == 34", false, false), "accepted", "a character literal in a list of the program");
    // (e) `push_macro` and `pop_macro`
    both("#pragma push_macro(u8\"N\")\n#pragma pop_macro(L\"N\")\n", "pragma@1 pragma@2 ", "a prefixed literal");
    both("#if 0\n#pragma pop_macro(P)\n#endif\n", "pragma@2 if@1 ", "a macro for the argument, skipped");
    both("#pragma push_macro(\"N \")\n#pragma push_macro(\"N\") x\n#pragma push_macro \"N\"\n",
         "pragma@1 pragma@2 pragma@3 ", "another content, a token after it, no parentheses");
    both("#pragma push_macro(\"N\") // c\n%:pragma /* c */ pop_macro ( \"N\" ) /* d */\n#pragma pack(push, 1)\n", "",
         "one plain string literal in parentheses; another pragma");
}

// ---- 0011 item 4: the two readings of a program are the same tokens (question 1020) --------------------

// ---- record 0017: the closed list of pragmas ----------------------------------------------------------------

// The `#pragma` lines that the scan finds in `text`.
std::vector<PpPragma> pragmas_of(const std::string& text, bool cplusplus)
{
    std::vector<PpIdentifier> ids;
    std::string why;
    PpHazards hazards;
    pp_identifiers(text, cplusplus, ids, why, nullptr, nullptr, std::string(), &hazards);
    return hazards.pragmas;
}

void test_pragma_list(Checks& c)
{
    // every accepted form, in the spellings of a directive
    const char* const accepted[] {
        "#pragma once\n",
        "#pragma push_macro(\"NAME\")\n",
        "#pragma pop_macro(\"NAME\")\n",
        "#pragma GCC diagnostic push\n",
        "#pragma GCC diagnostic pop\n",
        "#pragma GCC diagnostic ignored \"-Wconversion\"\n",
        "#pragma GCC diagnostic warning \"-Wconversion\"\n",
        "#pragma GCC diagnostic error \"-Wconversion\"\n",
        "#pragma GCC diagnostic ignored \"\"\n",
        "%:pragma once\n",
        "# pragma once\n",
        "#pr\\\nagma on\\\nce\n",
        "#/* a */pragma/* b\n c */once // d\n",
        "\t#\tpragma\tonce\t\n",
        "#pragma push_macro ( \"A_1\" )\n",
        // not on the list: it has refusals of its own, so the list does not judge it
        "#pragma GCC system_header\n",
    };
    for (const char* text : accepted)
    {
        const std::vector<PpPragma> found {pragmas_of(text, false)};
        c.expect(found.size() == 1U && pp_accepted_pragma(found[0].words), std::string("pragma accepted: ") + text);
    }
    // one word more, one less, one changed
    const char* const refused[] {
        "#pragma\n",
        "#pragma once x\n",
        "#pragma onc\n",
        "#pragma Once\n",
        "#pragma mark hi\n",
        "#pragma push_macro(\"NAME\") x\n",
        "#pragma push_macro(\"NAME\"\n",
        "#pragma push_macro(NAME)\n",
        "#pragma push_macro(\"\")\n",
        "#pragma push_macro(\"A B\")\n",
        "#pragma push_macro(\"A\" \"B\")\n",
        "#pragma push_macro(L\"A\")\n",
        "#pragma push_macro(\"A\";\n",
        "#pragma pushmacro(\"A\")\n",
        "#pragma GCC diagnostic\n",
        "#pragma GCC diagnostic push x\n",
        "#pragma GCC diagnostic poop\n",
        "#pragma GCC diagnostic ignored\n",
        "#pragma GCC diagnostic ignored \"-Wa\" \"-Wb\"\n",
        "#pragma GCC diagnostic ignored \"-Wa\" x\n",
        "#pragma GCC diagnostic ignored L\"-Wa\"\n",
        "#pragma GCC diagnostic ignored u8\"-Wa\"\n",
        "#pragma GCC diagnostic ignored (\"-Wa\")\n",
        "#pragma GCC diagnostic ignored \"-Wa\\\"\n",
        "#pragma GCC diagnostic fatal \"-Wa\"\n",
        "#pragma GCC diagnostics push\n",
        "#pragma gcc diagnostic push\n",
        "#pragma clang diagnostic push\n",
        "#pragma GCC system_header x\n",
        "#pragma clang system_header\n",
        "#pragma GCC ivdep\n",
        "#pragma GCC unroll 4\n",
        "#pragma GCC novector\n",
        "#pragma GCC target(\"sse2\")\n",
        "#pragma GCC optimize(\"O3\")\n",
        "#pragma GCC visibility push(hidden)\n",
        "#pragma STDC FP_CONTRACT ON\n",
        "#pragma omp parallel\n",
    };
    for (const char* text : refused)
    {
        const std::vector<PpPragma> found {pragmas_of(text, false)};
        c.expect(found.size() == 1U && !pp_accepted_pragma(found[0].words), std::string("pragma refused: ") + text);
    }
    c.expect(pragmas_of("#pragma GCC diagnostic ignored R\"(-W)\"\n", true).size() == 1U &&
                 !pp_accepted_pragma(pragmas_of("#pragma GCC diagnostic ignored R\"(-W)\"\n", true)[0].words),
             "a raw string literal is no ordinary one");

    // the lines and the words of a directive that goes over lines, and a directive that no compiler has
    {
        const std::vector<PpPragma> found {pragmas_of("int x;\n#pragma /*\n*/ GCC \\\n ivdep\nint y;\n", false)};
        c.expect(found.size() == 1U && found[0].line == 2U && found[0].last_line == 4U && found[0].col == 1U &&
                     found[0].text == "GCC ivdep",
                 "a pragma over a comment and a splice: its lines and words");
    }
    {
        const std::vector<PpPragma> found {pragmas_of(
            "#define ID(x) x\nint y = ID(\n#if 0\n#pragma GCC ivdep\n#endif\n#pragma a  b(1,2)\n0);\n", false)};
        c.expect(found.size() == 2U && found[0].line == 4U && found[0].text == "GCC ivdep" && found[1].line == 6U &&
                     found[1].text == "a b(1,2)",
                 "a pragma inside a macro's arguments and in a skipped group is found");
    }
    c.expect(pragmas_of("// #pragma a\n/* #pragma b\n#pragma c */\nconst char* s = \"#pragma d\";\n", false).empty(),
             "no pragma in a comment or a string");
    c.expect(pragmas_of("#define P _Pragma(\"e\")\nint z; # pragma f\n", false).empty(),
             "no pragma after a token on its line");
    c.expect(pragmas_of("#pragma once\n#pragma once\n", false).size() == 2U, "every line of the same words");
}

void test_pragma_listing(Checks& c)
{
    std::error_code ec;
    std::string templ {(fs::temp_directory_path(ec) / "cerastes-selftest-XXXXXX").string()};
    std::vector<char> buf(templ.begin(), templ.end());
    buf.push_back('\0');
    if (::mkdtemp(buf.data()) == nullptr)
    {
        c.expect(false, "cannot create a temporary directory");
        return;
    }
    const fs::path tmp {buf.data()};
    const fs::path file {tmp / "a.h"};
    const std::string text {"#ifdef X\r\n#pragma p\r\n#endif  \r\n"};
    std::ofstream(file, std::ios::binary) << text;
    const std::vector<std::string> lines {written_lines(text)};
    c.expect(lines == std::vector<std::string> {"#ifdef X", "#pragma p", "#endif"}, "the written lines");
    c.expect(written_lines("\xEF\xBB\xBF"
                           "a\nb")
                     .size() == 2U,
             "the byte order mark is no line");
    const std::string name {file.string()};
    const std::string entry {"L 1 \"" + name + "\"\n"};
    const std::string skipped_body {"N#ifdef X\nS#pragma p\nN#endif\n"};
    const std::string live_body {"N#ifdef X\nN#pragma p\nN#endif\n"};
    const auto skipped = [&](const std::string& listing, unsigned long first, unsigned long last)
    {
        return skipped_everywhere(parse_listing(listing), name, lines, first, last);
    };
    c.expect(skipped(entry + skipped_body, 2U, 2U), "a skipped line");
    c.expect(!skipped(entry + live_body, 2U, 2U), "a live line");
    c.expect(!skipped(entry + skipped_body, 1U, 2U), "a directive with a live line is not skipped");
    c.expect(!skipped(entry + "N#ifdef X\nS#pragma p\n", 2U, 2U), "a line missing from the listing");
    c.expect(!skipped(entry + skipped_body + "N\n", 2U, 2U), "a line more in the listing");
    c.expect(!skipped(entry + "N#ifdef Y\nS#pragma p\nN#endif\n", 2U, 2U), "a line that differs");
    c.expect(skipped(entry + "N#ifdef X\nS#pragma p\nX#pragma p\nW \"w\" 1 1 message\nN#endif\n", 2U, 2U),
             "expansion and diagnostic lines do not count");
    c.expect(
        !skipped(entry + skipped_body + "L 1 \"" + name + "\" 1\n" + live_body + "L 3 \"" + name + "\" 2\n", 2U, 2U),
        "live at the second reading of the file");
    {
        const fs::path link {tmp / "b.h"};
        fs::create_symlink(file, link, ec);
        c.expect(!skipped(entry + skipped_body + "L 1 \"" + link.string() + "\" 1\n" + live_body + "L 3 \"" + name +
                              "\" 2\n",
                          2U, 2U),
                 "live under a second name of the file");
    }
    c.expect(skipped(entry + "N#ifdef X\nL 9 \"renamed.h\"\nS#pragma p\nN#endif\n", 2U, 2U),
             "a `#line` renames what is read, and changes no file");
    c.expect(!skipped(skipped_body, 2U, 2U), "a listing without its first line");
    c.expect(!skipped("L 1 \"" + name + "x\"\n" + skipped_body, 2U, 2U), "a listing that never read the file");
    c.expect(!parse_listing(entry + skipped_body + "L 1 \"a\"b\" 1\n").usable, "a name with a quote");
    c.expect(
        !skipped(entry + skipped_body + "L 1 \"" + name + ".missing\" 1\n" + "N\nL 2 \"" + name + "\" 2\n", 2U, 2U),
        "a name that does not resolve");
    c.expect(!parse_listing(entry + skipped_body + "garbage\n").usable, "a line of no known kind");
    c.expect(!parse_listing("").usable, "an empty listing");
    c.expect(!parse_listing(entry + "L 2 \"" + name + "\" 2\n").usable, "a return with no file to return from");
    {
        const Listing both[2] {parse_listing(entry + skipped_body), parse_listing(entry + live_body)};
        const auto scanned {std::make_shared<const std::string>(text)};
        const std::vector<UnlistedPragma> pragmas {{name, 2U, 2U, 1U, "e1", scanned},
                                                   {name, 2U, 2U, 1U, "e2", scanned}};
        c.expect(live_unlisted_pragmas(pragmas, both) == std::vector<std::string> {"e1"},
                 "live in one of the two readings, one report for a line");
        const Listing none[2] {parse_listing(entry + skipped_body), parse_listing(entry + skipped_body)};
        c.expect(live_unlisted_pragmas(pragmas, none).empty(), "skipped in both readings");
        // judged against what the scan read, not against the file: here the file (and so the listing) has changed since
        const auto before {std::make_shared<const std::string>("#ifndef X\n#pragma p\n#endif\n")};
        c.expect(live_unlisted_pragmas({{name, 2U, 2U, 1U, "e1", before}}, none) == std::vector<std::string> {"e1"},
                 "a file that changed after it was scanned");
        c.expect(live_unlisted_pragmas({{name, 2U, 2U, 1U, "e1", nullptr}}, none) == std::vector<std::string> {"e1"},
                 "no scanned text");
        // two names of the file: the line is reported when one of them is not skipped, and once
        c.expect(live_unlisted_pragmas({{name, 2U, 2U, 1U, "e1", scanned}, {name, 2U, 2U, 1U, "e2", before}}, none) ==
                     std::vector<std::string> {"e2"},
                 "one entry of a line not skipped");
    }
    fs::remove_all(tmp, ec);
}

void test_two_readings(Checks& c)
{
    // the line markers of one primary file
    const std::string head {"# 1 \"p.c\"\n"};
    auto same = [&](const std::string& a, const std::string& e, const std::string& what, bool cplusplus = true)
    {
        const std::optional<ReadingDifference> d {compare_readings(head + a, head + e, cplusplus, "h/cerastes.h")};
        c.expect(!d, "two readings, the same: " + what + (d ? " (" + d->what + ")" : std::string()));
    };
    auto differ = [&](const std::string& a, const std::string& e, const std::string& piece, const std::string& what,
                      bool cplusplus = true)
    {
        const std::optional<ReadingDifference> d {compare_readings(head + a, head + e, cplusplus, "h/cerastes.h")};
        c.expect(d && d->what.find(piece) != std::string::npos,
                 "two readings, refused: " + what + (d ? " (" + d->what + ")" : std::string(" (the same)")));
    };

    // the groups of the macros, whatever their arguments hold
    same("[[cerastes::requires(x > 0)]] [[cerastes::ensures(r, r == x)]] int f(int x);\n", "int f(int x);\n",
         "two contract groups");
    same("[[cerastes::predicate]] inline bool P(int* p) { return true; }\n", "inline bool P(int* p) { return true; }\n",
         "a group with no argument");
    same("int a[3]; [[cerastes::requires(a[b[1]] == c[d[e[0]]])]] int f() { return a[b[1]]; }\n",
         "int a[3]; int f() { return a[b[1]]; }\n", "`a[b[1]]` in a contract and in code");
    same("[[cerastes::requires([](int i) { return v[i] > 0; }(0))]] void f();\n", "void f();\n",
         "a lambda in a contract");
    same("[[cerastes::check(g(R\"(]] ) )\"))]] ; const char* s = R\"x(\n#not a directive ]]\n)x\";\n",
         "; const char* s = R\"x(\n#not a directive ]]\n)x\";\n", "raw strings with `]]`, `)` and a `#` line");
    same("[ [ cerastes :: check ( 1 ) ] ] ;\n", ";\n", "a group written with blanks");

    // a group written by hand stands in both readings and is taken away from both
    same("[[cerastes::check(1)]] int x;\n", "[[cerastes::check(1)]] int x;\n", "a group written by hand");
    same("[[cerastes::check(1), gnu::unused]] int x;\n", "[[cerastes::check(1), gnu::unused]] int x;\n",
         "a list written by hand, kept in both");
    differ("[[cerastes::check(1), maybe_unused]] int x;\n", "[[cerastes::check(1), gnu::constructor]] int x;\n",
           "maybe_unused", "another attribute beside the annotation in one list");

    // the `;` of CERASTES_LEMMA, behind its anchor only
    same("static_assert(1, \"cerastes lemma\"); [[cerastes::ghost(int l(void);)]]; int a;\n",
         "static_assert(1, \"cerastes lemma\"); int a;\n", "a lemma in C");
    same("static_assert(true, \"cerastes lemma\"); [[cerastes::ghost(void l() {})]]; ; int a;\n",
         "static_assert(true, \"cerastes lemma\"); ; int a;\n", "a lemma in C++ with a `;` of its own");
    same("void f() { [[cerastes::ghost(int g = 1;)]]; }\n", "void f() { ; }\n", "a ghost statement keeps its `;`");
    differ("int a; [[cerastes::ghost(int g;)]]; int b;\n", "int a; int b;\n", "cerastes reads \"; int b ;\"",
           "a `;` behind no anchor");

    // cerastes_unfolding's first operand and comma, nested ones too
    same("return (cerastes_unfolding_(P(p)), (p->v));\n", "return (p->v);\n", "an unfolding");
    same("return (cerastes_unfolding_(P(p)), ((cerastes_unfolding_(Q(p->n, a[1])), (p->n->v)) + 1));\n",
         "return ((p->n->v) + 1);\n", "an unfolding in an unfolding");
    differ("return (p->v);\n", "return (cerastes_unfolding_(evil()), (p->v));\n", "another compiler reads",
           "a call of cerastes_unfolding_ that only the other compiler reads");

    // the header's guard: its own spelling for the language, where the header's text stands, in the erased reading only
    {
        const std::string message {
            "\"cerastes.h: the cerastes front end is running (__CERASTES__ is defined) but the cerastes attributes are not "
            "available (check that __cplusplus, __STDC_VERSION__ and __has_cpp_attribute / __has_c_attribute were not "
            "changed); contracts would be dropped\""};
        auto in_header = [](const std::string& declaration)
        {
            return "# 1 \"h/cerastes.h\"\n" + declaration + "\n# 2 \"p.c\"\nint a;\n";
        };
        const std::string annotated {in_header("")};
        const std::string c_guard {"_Static_assert(0, " + message + ");"};
        const std::string cpp_guard {"static_assert(false, " + message + ");"};
        same(annotated, in_header(c_guard), "the header's guard in C", false);
        same(annotated, in_header(cpp_guard), "the header's guard in C++");
        differ(annotated, in_header(cpp_guard), "static_assert", "C++'s spelling of the guard in C", false);
        differ(annotated, in_header(c_guard), "_Static_assert", "C's spelling of the guard in C++");
        differ(annotated, in_header("_Static_assert(false, " + message + ");"), "_Static_assert",
               "a spelling the header does not write", false);
        differ(annotated, in_header("_Static_assert(0, \"another\");"), "_Static_assert", "another static assertion",
               false);
        differ("int a;\n", c_guard + " int a;\n", "_Static_assert", "the guard's text outside the header", false);
    }

    // a `#` line inside what would be taken away
    differ("[[cerastes::check(\n#pragma pack(1)\n1)]] ;\n", ";\n", "inside an annotation", "a pragma inside a group");
    differ("[[cerastes::check(1)]] ;\n", "[[cerastes::check(\n#pragma pack(1)\n1)]] ;\n", "inside an annotation",
           "a pragma inside a group of the other compiler's");
    differ("return (cerastes_unfolding_(\n#pragma pack(1)\nP(p)), (p->v));\n", "return (p->v);\n",
           "inside an annotation", "a pragma inside an unfolding's predicate");
    differ("[[cerastes::check(_Pragma(\"pack(1)\") 1)]] ;\n", ";\n", "inside an annotation",
           "a `_Pragma` in an annotation's argument");
    differ("return (cerastes_unfolding_(_Pragma(\"pack(1)\") P(p)), (p->v));\n", "return (p->v);\n",
           "inside an annotation", "a `_Pragma` in an unfolding's predicate");
    same("_Pragma(\"pack(1)\") int a;\n", "_Pragma(\"pack(1)\") int a;\n", "a `_Pragma` outside, in both");
    differ("\n#pragma pack(1)\nint a;\n", "int a;\n", "#pragma pack(1)", "a pragma that only cerastes reads");
    same("\n#pragma once\nint a;\n", "#pragma once\n\n\nint a;\n", "one pragma, at two places of the output");

    // groups that do not close, literals that do not end
    differ("[[cerastes::check(f(1)]] ;\n", ";\n", "does not close", "an unbalanced group");
    differ("[[cerastes::check(1]] ;\n", ";\n", "does not close", "a group closed by the wrong bracket");
    differ("int a = '1;\n", "int a = '1;\n", "cannot be split into tokens", "an unterminated literal");

    // tokens, not text
    differ("x = - -1;\n", "x = --1;\n", "cerastes reads", "`- -` and `--`");
    differ("return sizeof\xc3\xa9;\n", "return sizeof \xc3\xa9;\n", "cerastes reads",
           "one name and two, a byte above ASCII at the joint");
    differ("auto s = \"a\"\\u00e9;\n", "auto s = \"a\" \\u00e9;\n", "cerastes reads",
           "a suffix that is a universal character name");
    differ("int c\\u{e9};\n", "int c \\u{e9};\n", "cerastes reads", "a delimited universal character name in a name");
    differ("int a \\ b;\n", "int a \\ b;\n", "cannot be split into tokens", "a stray backslash");
    same("x = 1'000'000 + 0x1p+2 + 1.e-3 + u8\"a\" L'b';\n", "x  =  1'000'000+0x1p+2+1.e-3 + u8\"a\"  L'b' ;\n",
         "digit separators, hexadecimal floats and prefixed literals");
    differ("auto s = \"a\"sv;\n", "auto s = \"a\" sv;\n", "cerastes reads", "a user-defined literal's suffix");
    same("x = \"a\"PRIx;\n", "x = \"a\" PRIx;\n", "a name after a literal in C", false);
    differ("return 1 + 1;\n", "return 1;\n", "cerastes reads \"+ 1 ;\" here and another compiler reads \";\"",
           "the report's text");
    differ("int a; int b;\n", "int a;\n", "the end of the program", "one reading ends first");

    // the line of the annotated reading
    {
        const std::optional<ReadingDifference> d {
            compare_readings("# 1 \"p.c\"\n\n# 7 \"h.h\"\nint a;\n# 3 \"p.c\"\nint b = 2;\n",
                             "# 1 \"p.c\"\n\n# 7 \"h.h\"\nint a;\n# 3 \"p.c\"\nint b = 3;\n", false, "")};
        c.expect(d && d->file == "p.c" && d->line == 3U && d->token == "2" && !d->literals,
                 "two readings: the difference is at the annotated reading's file and line");
        const std::optional<ReadingDifference> t {
            compare_readings("# 1 \"p.c\"\nf(\"10:00:00\");\n", "# 1 \"p.c\"\nf(\"10:00:01\");\n", false, "")};
        c.expect(t && t->literals, "two readings: two literals that differ are marked (__TIME__)");
    }

    // a file that only the other compiler reads is one that no check of cerastes has read
    {
        const std::string with {"# 1 \"p.c\"\n# 1 \"x.h\"\n# 2 \"p.c\"\nint a;\n"};
        const std::string without {"# 1 \"p.c\"\n\nint a;\n"};
        const std::optional<ReadingDifference> d {compare_readings(without, with, false, "")};
        c.expect(d && d->file == "p.c" && d->what.find("x.h") != std::string::npos,
                 "two readings: a file that only the other compiler reads is refused");
        c.expect(!compare_readings(with, without, false, ""),
                 "two readings: a file that only cerastes reads is accepted");
        // the include on line 12, after directive lines that the output does not hold: the includer is named again at line 13
        const std::optional<ReadingDifference> at {compare_readings(
            without, "# 1 \"p.c\"\nint a;\n# 1 \"x.h\"\n# 1 \"y.h\"\n# 4 \"x.h\"\n# 13 \"p.c\"\n", false, "")};
        c.expect(at && at->file == "p.c" && at->line == 12U,
                 "two readings: an unread file is reported at its `#include`");
    }
}

// Decision 0011, amendment of 2026-12-28 (question 2129): the third reading, the user's directories first.  The comparison, the
// words of the run, the refused `-I` forms, and runs of the front end (one whose third reading fails among them).
void test_user_first(Checks& c)
{
    // the system files of the outputs below are those under `s/`
    auto own_file = [](const std::string& name)
    {
        return name.rfind("s/", 0U) != 0U;
    };
    auto marker = [](unsigned long line, const std::string& file)
    {
        return "# " + std::to_string(line) + " \"" + file + "\"\n";
    };
    const std::string head {marker(1UL, "p.c")};
    // the result as `file:line what`, or "same"
    auto compared = [&](const std::string& a, const std::string& b)
    {
        const std::optional<ReadingDifference> d {compare_user_first(head + a, head + a, head + b, true, own_file)};
        return d ? d->file + ":" + std::to_string(d->line) + " " + d->what : std::string("same");
    };
    auto reads = [](const std::string& a, const std::string& b)
    {
        return "cerastes reads " + a + " here and a compiler reads " + b;
    };
    c.eq(compared("int a;\n", "int a;\n"), std::string("same"), "user first: the same tokens");
    c.eq(compared("int a;\n", "int\na ;\n"), std::string("same"), "user first: the same tokens on other lines");
    c.eq(compared("int a;\n", marker(9UL, "p.c") + "int a;\n"), std::string("same"), "user first: other line markers");
    c.eq(compared("int a;\n", "int a; ;\n"), "p.c:1 " + reads("the end of the program", "\";\""),
         "user first: one token more");
    c.eq(compared("int a; ;\n", "int a;\n"), "p.c:1 " + reads("\";\"", "the end of the program"),
         "user first: one token less");
    c.eq(compared("int a;\n", "int b;\n"), "p.c:1 " + reads("\"a ;\"", "\"b ;\""), "user first: another token");
    c.eq(compared("int a;\n", "#pragma pack(1)\nint a;\n"), "p.c:1 " + reads("\"int a ;\"", "\"#pragma pack(1)\""),
         "user first: only a pragma");
    c.eq(compared("f(\"x\");\n", "f(\"y\");\n"), "p.c:1 " + reads("\"\"x\" ) ;\"", "\"\"y\" ) ;\""),
         "user first: only a string");
    const std::optional<ReadingDifference> clock {compare_user_first(
        head + "f(\"10:00:00\");\n", head + "f(\"10:00:00\");\n", head + "f(\"10:00:01\");\n", true, own_file)};
    c.expect(clock && clock->literals, "user first: two string literals are marked, for the clock");
    const std::optional<ReadingDifference> unsplit {
        compare_user_first(head + "int a;\n", head + "int a;\n", head + "\"abc\n", true, own_file)};
    c.expect(unsplit && unsplit->what ==
                            "the reading with the -I directories first of the program cannot be split into "
                            "tokens here",
             "user first: an output that cannot be split");
    // the tokens compared are those of the two erased readings; the annotated one is asked for its files only (F1)
    c.expect(
        !compare_user_first(head + "int a; [[cerastes::x]] ;\n", head + "int a;\n", head + "int a;\n", true, own_file),
        "user first: what cerastes reads beyond the erased reading is not compared here");
    c.expect(
        compare_user_first(head + "int a;\n", head + "int b;\n", head + "int a;\n", true, own_file).has_value(),
        "user first: the reading in the compilers' order is compared with the erased one, not with the annotated one");

    // the name of a line marker, as the front end writes it: a newline as `\n`, a quote and a backslash behind a backslash
    auto name_of = [&](const std::string& written)
    {
        const std::string at {"# 1 \"" + written + "\"\n"};
        const std::optional<ReadingDifference> d {
            compare_user_first(at + "int a;\n", at + "int a;\n", at + "int b;\n", true, own_file)};
        return d ? d->file : std::string("same");
    };
    c.eq(name_of("a\\nb.c"), std::string("a\nb.c"), "user first: a newline in a marker's name");
    c.eq(name_of("q\\\"d.c"), std::string("q\"d.c"), "user first: a quote in a marker's name");
    c.eq(name_of("b\\\\d.c"), std::string("b\\d.c"), "user first: a backslash in a marker's name");
    c.eq(name_of("b\\\\nd.c"), std::string("b\\nd.c"), "user first: a backslash before `n` in a marker's name");
    c.eq(name_of("\\303\\251.c"), std::string("\xc3\xa9.c"), "user first: octal escapes in a marker's name");

    // headers: `a` at the first place, `b` with the user's directories first, then the program's own `tail`
    auto included = [&](unsigned long line, const std::string& header, const std::string& text)
    {
        std::string out;
        for (unsigned long i {1UL}; i < line; ++i)
        {
            out += "\n";
        }
        return out + marker(1UL, header) + text + marker(line + 1UL, "p.c");
    };
    const std::string tail {"int t;\n"};
    c.eq(compared(included(3UL, "s/h.h", "int a;\n") + tail, included(3UL, "u/h.h", "int b;\n") + tail),
         std::string("p.c:3 cerastes reads \"s/h.h\" where a compiler reads \"u/h.h\""), "user first: another header");
    c.eq(compared(included(3UL, "s/h.h", "int a;\n") + tail, included(3UL, "u/h.h", "int a;\n") + tail),
         std::string("p.c:3 a compiler reads \"u/h.h\", whose text cerastes has not checked"),
         "user first: another file of the same tokens, whose text no check has read");
    c.eq(compared(tail, included(2UL, "u/h.h", "") + tail),
         std::string("p.c:2 a compiler reads \"u/h.h\", whose text cerastes has not checked"),
         "user first: a file of no token that only a compiler reads");
    c.eq(compared(included(2UL, "s/h.h", "") + tail, tail), std::string("same"),
         "user first: a file of no token that only cerastes reads");
    c.eq(compared(included(2UL, "s/h.h", "") + tail, included(2UL, "u/h.h", "") + "int u;\n"),
         std::string("p.c:3 cerastes reads \"s/h.h\" where a compiler reads \"u/h.h\""),
         "user first: the tokens part in the program's own text: at the token, the headers named");
    c.eq(compared(tail, included(2UL, "u/h.h", "int b;\n") + tail),
         std::string("p.c:2 a compiler reads \"u/h.h\", which cerastes does not read"),
         "user first: a header that only a compiler reads");
    c.eq(compared(included(2UL, "s/h.h", "int a;\n") + tail, tail),
         std::string("p.c:2 cerastes reads \"s/h.h\", which a compiler does not read"),
         "user first: a header that only cerastes reads");
    // through a user header, `u.h`, whose line 4 includes the header
    auto through = [&](const std::string& header, const std::string& text)
    {
        return marker(1UL, "u.h") + "\n\n\n" + marker(1UL, header) + text + marker(5UL, "u.h") + marker(2UL, "p.c") +
               tail;
    };
    c.eq(compared(through("s/h.h", "int a;\n"), through("u/h.h", "int b;\n")),
         std::string("u.h:4 cerastes reads \"s/h.h\" where a compiler reads \"u/h.h\""),
         "user first: reported in the user header that includes it");
    // through two system headers
    auto below = [&](const std::string& header, const std::string& text)
    {
        return std::string("\n") + marker(1UL, "s/o.h") + "\n\n" + marker(1UL, header) + text + marker(4UL, "s/o.h") +
               marker(3UL, "p.c") + tail;
    };
    c.eq(compared(below("s/h.h", "int a;\n"), below("u/h.h", "int b;\n")),
         std::string("p.c:2 cerastes reads \"s/h.h\" where a compiler reads \"u/h.h\""),
         "user first: reported at the program's include of the system header that reached it");
    c.eq(compared(below("s/h.h", "int a;\n"), below("u/h.h", "int a;\n")),
         std::string("p.c:2 a compiler reads \"u/h.h\", whose text cerastes has not checked"),
         "user first: a file not checked, reported at the program's include that reached it");

    // the words of the third reading
    char dir[] {"/tmp/cerastes-selftest-XXXXXX"};
    if (::mkdtemp(dir) == nullptr)
    {
        c.expect(false, "user first: no temporary directory");
        return;
    }
    const std::string root {canonical_path(dir)};
    for (const char* name : {"sys", "mine", "other", "shim", "far/target", "private"})
    {
        std::filesystem::create_directories(root + "/" + name);
    }
    std::ofstream(root + "/file") << "x\n";
    std::filesystem::create_symlink("sys", root + "/sys_link");
    std::filesystem::create_symlink("far/target", root + "/link");
    std::filesystem::create_symlink("file", root + "/file_link");
    std::filesystem::create_symlink("mine", root + "/mine_link");
    const std::vector<std::string> platform {root + "/sys", root + "/none"};
    const std::vector<std::string> driver {
        "cerastes", "-DX", "--sys_include=" + root + "/shim", "-I" + root + "/local", "--sys_include=" + root + "/sys",
        "--c23"};
    auto words = [&](const std::vector<std::string>& users)
    {
        const std::vector<std::string> got {user_directories_first(driver, users, platform)};
        std::string out;
        for (const std::string& w : got)
        {
            std::string shown {w};
            for (std::size_t at {shown.find(root)}; at != std::string::npos; at = shown.find(root))
            {
                shown.erase(at, root.size() + 1U);
            }
            out += (out.empty() ? "" : " ") + shown;
        }
        return out;
    };
    const std::string behind {"--sys_include=shim -Ilocal --sys_include=sys --c23"};
    c.eq(words({root + "/mine", root + "/other"}), "cerastes -DX -Imine -Iother " + behind,
         "user first: the order of several -I, before the driver's first directory");
    c.eq(words({root + "/other", root + "/mine"}), "cerastes -DX -Iother -Imine " + behind,
         "user first: the order of several -I, the other one");
    c.eq(words({root + "/sys", root + "/mine"}), "cerastes -DX -Imine " + behind,
         "user first: a platform directory is left out");
    c.eq(words({root + "/sys_link"}), "cerastes -DX " + behind,
         "user first: a link to a platform directory is left out");
    // one directory is told by its device and inode, however it is reached
    c.eq(words({root + "//sys/./", root + "/sys_link/.", root + "/mine/../sys", root + "/mine"}),
         "cerastes -DX -Imine " + behind, "user first: a platform directory reached four ways is left out");
    c.eq(words({root + "/shim"}), std::string("cerastes -DX -Ishim -Ilocal --sys_include=sys --c23"),
         "user first: a directory of the driver's own that the user names stands where the user puts it");
    c.eq(words({root + "/mine", root + "/shim/"}),
         std::string("cerastes -DX -Imine -Ishim/ -Ilocal --sys_include=sys --c23"),
         "user first: the driver's own directory behind another of the user's");
    c.eq(words({root + "/none", root + "/nowhere"}), "cerastes -DX -Inone -Inowhere " + behind,
         "user first: a directory that does not exist");
    c.eq(words({root + "/mine_link"}), "cerastes -DX -Imine_link " + behind,
         "user first: a link keeps the name that the user gave");
    c.eq(words({root + "/link/.."}), "cerastes -DX -Ifar " + behind,
         "user first: `..` behind a link is written as the place that it is");
    c.eq(words({root + "/mine/../other"}), "cerastes -DX -Imine/../other " + behind,
         "user first: `..` behind a directory keeps the name");

    auto refused = [&](const std::string& d, const std::string& piece)
    {
        const std::optional<std::string> why {include_directory_refusal(d)};
        c.expect(why && why->find(piece) != std::string::npos, "user first: -I refused: " + d);
    };
    auto taken = [&](const std::string& d)
    {
        c.expect(!include_directory_refusal(d), "user first: -I taken: " + d);
    };
    refused(root + "/file", "is not a directory");
    refused(root + "/file_link", "is not a directory");
    refused("=" + root + "/mine", "sysroot");
    refused("=", "sysroot");
    // a byte that is not printable ASCII, in a name that a command line hands to the front end
    std::filesystem::create_directories(root + "/\xc3\xa9/inc");
    std::filesystem::create_directories(root + "/\xc3\xa9/far/target");
    std::filesystem::create_symlink("\xc3\xa9", root + "/ascii_link");
    std::filesystem::create_symlink("far/target", root + "/\xc3\xa9/link");
    refused(root + "/\xc3\xa9", "not printable ASCII");
    refused(root + "/\xc3\xa9/inc", "not printable ASCII");
    // the canonical name is not handed over
    taken(root + "/ascii_link");
    taken(root + "/ascii_link/inc");
    refused(root + "/no\xc3\xa9where", "not printable ASCII");
    refused(root + "/a\nb", "not printable ASCII");
    refused(root + "/a\tb", "not printable ASCII");
    refused(root + "/a\x7f", "not printable ASCII");
    taken(root + "/a b \"c\" \\d ~");
    // relative names, in a directory whose own name is not ASCII: the user's spelling is what the front end gets, but for
    // `link/..`, where it has to be the canonical one
    {
        std::error_code cwd_ec;
        const std::filesystem::path cwd {std::filesystem::current_path(cwd_ec)};
        std::filesystem::current_path(root + "/\xc3\xa9", cwd_ec);
        c.expect(!cwd_ec, "user first: the directory with a name that is not ASCII is entered");
        taken("inc");
        taken("inc/../inc");
        taken(".");
        refused("link/..", "`..` behind a symbolic link");
        std::filesystem::current_path(cwd, cwd_ec);
        c.expect(!cwd_ec, "user first: the working directory is back");
    }
    // `link/..` whose canonical name is ASCII
    taken(root + "/link/..");
    taken(root + "/mine");
    taken(root + "/mine_link");
    taken(root + "/nowhere");
    taken(root + "/file/below");

    // a compiler's private directory (F3): it holds a stdarg.h and is not the driver's; and a stdc-predef.h, which gcc
    // reads before the program
    std::ofstream(root + "/private/stdarg.h") << "\n";
    std::ofstream(root + "/sys/stdarg.h") << "\n";
    std::ofstream(root + "/sys/stdc-predef.h") << "\n";
    std::filesystem::create_directories(root + "/predef");
    std::ofstream(root + "/predef/stdc-predef.h") << "\n";
    std::filesystem::create_symlink("private", root + "/private_link");
    auto private_refused = [&](const std::vector<std::string>& users, const std::string& name = "stdarg.h")
    {
        const std::optional<std::string> why {private_directory_refusal(driver, users)};
        return why && why->find("holds a " + name) != std::string::npos;
    };
    c.expect(private_refused({root + "/private"}), "user first: -I of a private directory is refused");
    c.expect(private_refused({root + "/mine", root + "/private_link"}),
             "user first: -I of a private directory through a link, behind another one, is refused");
    c.expect(private_refused({root + "/mine", root + "/predef"}, "stdc-predef.h"),
             "user first: -I of a directory with a stdc-predef.h is refused, with its own reason");
    c.expect(!private_directory_refusal(driver, {root + "/sys"}),
             "user first: a directory of the driver's own with both names is taken");
    c.expect(!private_directory_refusal(driver, {root + "/sys_link"}),
             "user first: a link to the driver's own with both names is taken");
    c.expect(!private_directory_refusal(driver, {root + "//sys/./", root + "/mine/../sys"}),
             "user first: the driver's own directory reached another way is taken");
    c.expect(!private_directory_refusal({"cerastes", "--sys_include=/usr/include"}, {"/usr/include"}),
             "user first: -I/usr/include is taken");
    c.expect(!private_directory_refusal(driver, {root + "/mine", root + "/nowhere", root + "/file"}),
             "user first: directories without these names are taken");

    // the files that only the third reading opens (F2): by another name, by the same bytes, or not at all
    std::filesystem::create_directories(root + "/x");
    std::filesystem::create_directories(root + "/y");
    std::ofstream(root + "/x/h.h") << "int q;\n";
    std::ofstream(root + "/y/copy.h") << "int q;\n";
    std::ofstream(root + "/y/more.h") << "int q;\n#define MORE 1\n";
    std::filesystem::create_symlink("../x/h.h", root + "/y/link.h");
    auto files = [&](const std::string& third)
    {
        const std::string one {head + marker(1UL, root + "/x/h.h") + "int q;\n" + marker(2UL, "p.c")};
        const std::string two {head + marker(1UL, third) + "int q;\n" + marker(2UL, "p.c")};
        return !compare_user_first(one, one, two, true, own_file);
    };
    c.expect(files(root + "/x/h.h"), "user first: the run's own file");
    c.expect(files(root + "/x/./h.h"), "user first: the run's file under another name");
    c.expect(files(root + "/y/link.h"), "user first: a link to the run's file");
    c.expect(files(root + "/y/copy.h"), "user first: a file of the same bytes");
    c.expect(!files(root + "/y/more.h"), "user first: a file of other bytes and the same tokens");
    c.expect(!files(root + "/y/none.h"), "user first: a file that cannot be read");

    // runs of the front end: `a` is the directory of the run, `b` that of the third reading
    const std::string primary {root + "/p.c"};
    std::ofstream(primary) << "#include \"h.h\"\nint f(void);\n";
    std::filesystem::create_directories(root + "/a");
    std::filesystem::create_directories(root + "/b");
    std::ofstream(root + "/a/h.h") << "int x;\n";
    auto run = [&](const std::string& third, int exit_code, const std::string& piece, const std::string& what)
    {
        std::ofstream(root + "/b/h.h", std::ios::trunc) << third;
        const std::vector<std::string> common {"cerastes",
                                               std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION, "--c23"};
        std::vector<std::string> edg {common};
        edg.insert(edg.end(), {"-I" + root + "/a", primary});
        std::vector<std::string> first {common};
        first.insert(first.end(), {"-I" + root + "/b", primary});
        TwoReadings readings;
        std::string why;
        if (!readings.start(edg, first, primary, false, "", why))
        {
            c.expect(false, "user first, " + what + ": " + why);
            return;
        }
        c.eq(readings.check_user_directories_first().exit_code, 3, "user first, " + what + ": not yet compared");
        const ReadingsResult two {readings.finish(own_file)};
        c.eq(two.exit_code, 0, "user first, " + what + ": the two readings are the same " + two.err);
        const ReadingsResult r {readings.check_user_directories_first()};
        c.expect(r.exit_code == exit_code && r.err.find(piece) != std::string::npos,
                 "user first, " + what + ": " + std::to_string(r.exit_code) + " " + r.err);
    };
    run("int x;\n", 0, "", "the same tokens");
    // the third reading is an erased one (F1): as annotated, it would read `int x;`
    run("#if __has_c_attribute(cerastes::requires)\nint x;\n#else\nint y;\n#endif\n", 2, "cerastes reads \"",
        "a header that asks for cerastes's attributes");
    // the same tokens from a text that no check has read (F2)
    run("int x;\n#define UNUSED 1\n", 2, "whose text cerastes has not checked", "a macro that nobody uses");
    run("int y;\n", 2,
        "error #cerastes-user_header_passed_by: cerastes reads \"" + root + "/a/h.h\" where a compiler reads \"",
        "other tokens");
    run("#error no\n", 2, "the reading of the program fails", "a third reading that fails");
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
}

// Decision 0083 item 10, "Another compiler's build, compared" (question 2156): compare_build over written outputs, one refusal
// and one accepted twin for each of its conditions, then the names that the headers of this build declare.
void test_build_reading(Checks& c)
{
    char dir[] {"/tmp/cerastes-selftest-XXXXXX"};
    if (::mkdtemp(dir) == nullptr)
    {
        c.expect(false, "build reading: no temporary directory");
        return;
    }
    const std::string root {dir};
    std::filesystem::create_directories(root + "/shim");
    std::filesystem::create_directories(root + "/copy");
    std::filesystem::create_directories(root + "/s");
    const std::string header {root + "/cerastes.h"};
    const std::string shim {root + "/shim"};
    const std::string f {shim + "/stdlib.h"};
    const std::string copy {root + "/copy/stdlib.h"};
    const std::string platform {root + "/s/stdlib.h"};
    std::ofstream(header) << "// <cerastes.h>\n";
    std::ofstream(f) << "// vlibc's stdlib.h\n";
    std::ofstream(copy) << "// vlibc's stdlib.h\n";
    std::ofstream(platform) << "// the platform's stdlib.h\n";
    std::ofstream(root + "/own.h") << "// a header of the program\n";

    auto marker = [](unsigned long line, const std::string& file)
    {
        return "# " + std::to_string(line) + " \"" + file + "\"\n";
    };
    // `lines` of the file `name`, included at line `at` of the primary file
    auto included = [&](const std::string& name, const std::string& lines, unsigned long at = 1UL)
    {
        return marker(1UL, name) + lines + marker(at + 1UL, root + "/p.c");
    };
    const std::string head {marker(1UL, root + "/p.c")};
    const std::string plat {included(platform, "void abort(void);\nint abs(int);\n")};
    // F's text: a platform name declared again, a name of its own, two prefixed ones
    const std::string fs {"void abort(void);\nint vlibc_abs(int);\ntypedef int own_t;\nvoid (hidden)(void);\n"};
    const std::string whole {plat + included(f, fs)};

    const std::function<bool(const std::string&)> own_file {[&](const std::string& name)
                                                            {
                                                                return name.rfind(root + "/s/", 0U) != 0U &&
                                                                       name != header && name != f && name != copy;
                                                            }};
    const std::function<bool(const std::string&)> system_file {[&](const std::string& name)
                                                               {
                                                                   return name.rfind(root + "/s/", 0U) == 0U;
                                                               }};
    // "" where the build compiles the same program, else the clause of the difference
    auto compared = [&](const std::string& e, const std::string& b) -> std::string
    {
        bool inconsistent {false};
        const std::optional<ReadingDifference> d {
            compare_build(head + e, head + e, head + b, true, header, shim, own_file, system_file, inconsistent)};
        if (inconsistent)
        {
            return "inconsistent";
        }
        return d ? std::to_string(d->line) + " " + d->what : "";
    };
    auto same = [&](const std::string& e, const std::string& b, const std::string& what)
    {
        const std::string got {compared(e, b)};
        c.expect(got.empty(), "build reading, the same: " + what + (got.empty() ? "" : " (" + got + ")"));
    };
    auto differs = [&](const std::string& e, const std::string& b, const std::string& piece, const std::string& what)
    {
        const std::string got {compared(e, b)};
        c.expect(got.find(piece) != std::string::npos,
                 "build reading, refused: " + what + (got.empty() ? " (the same)" : " (" + got + ")"));
    };

    same(whole + "int f(void);\n", plat + "int f(void);\n", "a program that uses no name of the headers");
    same(whole + "int g(void) { abort(); return abs(1); }\n", plat + "int g(void) { abort(); return abs(1); }\n",
         "the platform's names, which it declares before the headers");

    // (1) the program
    differs(whole + "int a = 1;\n", plat + "int a = 2;\n", "2 another compiler's build", "(1) another arm");
    differs(whole + "int a;\n", plat + "int a;\nint b;\n", "compiles another program", "(1) a token more");
    bool clock {false};
    bool inconsistent {false};
    if (const std::optional<ReadingDifference> d {compare_build(head + "\"a\"\n", head + whole + "\"a\"\n",
                                                                head + plat + "\"b\"\n", true, header, shim, own_file,
                                                                system_file, inconsistent)})
    {
        clock = d->literals;
    }
    c.expect(clock, "build reading: two string literals are marked, for another run");

    // (2) the files: a file of the same tokens that only the build opens
    differs(whole, plat + included(root + "/own.h", ""), "whose text cerastes has not checked",
            "(2) a file only the build opens");

    // (3) the headers' text where the build reads one
    same(whole, plat + included(f, fs), "(3) the build reads the header too");
    same(whole, plat + included(copy, fs), "(3) a byte copy of the header");
    differs(whole, plat + included(f, "void abort(void);\nint other(int);\n"), "as another text", "(3) another text");
    differs(whole, plat + included(f, ""), "as another text", "(3) the header read and nothing of it");

    // (4) the place
    const std::string body {included(f, fs)};
    differs(plat + "namespace M {\n" + body + "}\n", plat + "namespace M {\n}\n", "inside the `{`",
            "(4) the header inside a namespace of the program");
    differs(plat + "void g(void) {\n" + body + "}\n", plat + "void g(void) {\n}\n", "inside the `{`",
            "(4) the header inside a block");
    differs(plat + "extern int\n" + body, plat + "extern int\n", "which ends no declaration",
            "(4) the header behind an unfinished declaration");
    differs(plat + body + "namespace M {\n}\n", plat + "namespace M {\n" + body + "}\n",
            "another compiler's build reads the declarations", "(4) the place in the build alone");
    same("extern \"C\" {\n" + plat + body + "}\n", "extern \"C\" {\n" + plat + "}\n",
         "(4) a linkage specification's brackets");
    same(plat + "#pragma GCC visibility push(default)\n" + body, plat + "#pragma GCC visibility push(default)\n",
         "(4) behind a `#` line that stands behind a `;`");
    differs(plat + "__extension__\n#pragma GCC visibility push(default)\n" + body,
            plat + "__extension__\n#pragma GCC visibility push(default)\n", "behind the `__extension__`",
            "(4) a `#` line ends no declaration");
    same(plat + "struct S {}\n;\n" + body, plat + "struct S {}\n;\n", "(4) behind a `;`");
    // libc++'s headers end with the operator, which is a pragma line
    same(plat + "_Pragma(\"clang diagnostic pop\")\n" + body, plat + "_Pragma(\"clang diagnostic pop\")\n",
         "(4) behind a `_Pragma` that stands behind a `;`");
    differs(plat + "extern int _Pragma(\"GCC poison x\")\n" + body, plat + "extern int _Pragma(\"GCC poison x\")\n",
            "behind the `int`", "(4) a `_Pragma` ends no declaration");

    // (5) the names
    differs(whole + "int g(void) { return vlibc_abs(1); }\n", plat + "int g(void) { return vlibc_abs(1); }\n",
            "has no declaration of it", "(5) a name that the build does not have");
    same(whole + "int g(void) { return vlibc_abs(1); }\n",
         plat + included(f, fs) + "int g(void) { return vlibc_abs(1); }\n", "(5) the build reads the header first");
    differs(whole + "int g(void) { return vlibc_abs(1); }\n",
            plat + "int g(void) { return vlibc_abs(1); }\n" + included(f, fs), "has no declaration of it",
            "(5) the build reads the header only later");
    differs(whole + "own_t x;\n", plat + "own_t x;\n", "has no declaration of it",
            "(5) a name that the headers alone declare");
    differs(whole + "void g(void) { hidden(); }\n", plat + "void g(void) { hidden(); }\n", "has no declaration of it",
            "(5) a name declared as `(name)`");
    const std::string later {included(platform, "typedef int own_t;\n")};
    differs(whole + "own_t x;\n" + later, plat + "own_t x;\n" + later, "has no declaration of it",
            "(5) a system file declares it only behind the use");
    same(whole + later + "own_t x;\n", plat + later + "own_t x;\n", "(5) a system file declares it before the use");
    same(plat + included(platform, "typedef int own_t;\n") + included(f, fs) + "own_t x;\n",
         plat + included(platform, "typedef int own_t;\n") + "own_t x;\n",
         "(5) a system file declares it before the headers do");
    differs(whole + included(header, "int cerastes_owns(int);\n") + "int cerastes_owns(int);\n",
            plat + "int cerastes_owns(int);\n", "\"cerastes_owns\"",
            "(5) the program's own function of cerastes's prefix");
    differs(plat + included(header, "namespace cerastes { }\n") + "using namespace cerastes;\n",
            plat + "using namespace cerastes;\n", "has no declaration of it", "(5) the namespace");
    same(plat + included(header, "namespace cerastes { }\n") + "[[cerastes::a(1), cerastes::b]] int x;\n",
         plat + "[[cerastes::a(1), cerastes::b]] int x;\n", "(5) a list of cerastes's attributes alone");
    differs(plat + included(header, "namespace cerastes { }\n") + "[[cerastes::a(1), gnu::cleanup(g)]] int x;\n",
            plat + "[[cerastes::a(1), gnu::cleanup(g)]] int x;\n", "has no declaration of it",
            "(5) a list with another attribute is no list of cerastes's");

    // a declaration that the rule cannot judge is the tool's failure
    bool unjudged {false};
    static_cast<void>(compare_build(head + plat + included(f, "enum E { a };\n"),
                                    head + plat + included(f, "enum E { a };\n"), head + plat, true, header, shim,
                                    own_file, system_file, unjudged));
    c.expect(unjudged, "build reading: an enumeration at the outermost level of a header is an inconsistency");

    // asked for and not compared
    {
        TwoReadings readings;
        c.eq(readings.check_build_reading().exit_code, 0, "build reading: none asked for");
        readings.set_build_reading({"cerastes", "p.c"}, shim, system_file);
        c.eq(readings.check_build_reading().exit_code, 3, "build reading: asked for and not compared");
    }

    // the names that the headers of this build declare at their outermost level, as the front end reads them
    std::vector<std::string> c_list;
    std::istringstream in(CERASTES_TOOL_C_SYS_INCLUDES);
    for (std::string d; std::getline(in, d, ':');)
    {
        if (!d.empty())
        {
            c_list.push_back(d);
        }
    }
    const std::string include {canonical_path(CERASTES_TOOL_VLIBC_INCLUDE_DIR)};
    const std::string headers_shim {canonical_path(std::string(CERASTES_TOOL_VLIBC_INCLUDE_DIR) + "/vlibc")};
    const std::string cerastes_h {std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h"};
    for (const bool cplusplus : {false, true})
    {
        const std::string file {root + (cplusplus ? "/all.cpp" : "/all.c")};
        std::ofstream(file) << "#include <stdlib.h>\n#include <string.h>\n#include <cerastes.h>\n";
        std::vector<std::string> edg {"cerastes", std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION,
                                      "--sys_include=" + headers_shim, "--sys_include=" + include};
        for (const std::string& o : platform_include_options(c_list, "/usr/local/include"))
        {
            edg.push_back(o);
        }
        edg.insert(edg.end(),
                   {std::string("--sys_include=") + CERASTES_TOOL_INCLUDE_DIR, cplusplus ? "--c++20" : "--c23", file});
        TwoReadings readings;
        std::string why;
        std::string got;
        if (readings.start(edg, {}, file, cplusplus, cerastes_h, why) && readings.finish(
                                                                                     [](const std::string&)
                                                                                     {
                                                                                         return true;
                                                                                     })
                                                                                 .exit_code == 0)
        {
            const std::optional<std::string> erased {readings.output(/*erased=*/true)};
            const std::optional<std::set<std::string>> names {
                erased ? header_outermost_names(*erased, cplusplus, cerastes_h, headers_shim) : std::nullopt};
            for (const std::string& name : names ? *names : std::set<std::string> {"(none read)"})
            {
                got += (got.empty() ? "" : " ") + name;
            }
        }
        // the platform declares each of these before vlibc does; a name that joins them needs a look at item 10 (5)
        c.eq(got,
             "_Exit abort abs calloc exit free labs llabs malloc memcmp memcpy memset size_t strcmp strcpy strlen "
             "strncmp strncpy",
             std::string("build reading: the outermost names of the headers in ") + (cplusplus ? "C++" : "C"));
    }

    // `#line` directives and linemarkers that another reading than the verified one processes, from the run's raw listing
    {
        const std::function<bool(const std::string&)> platform_file {[](const std::string& name)
                                                                     {
                                                                         return name.rfind("s/", 0U) == 0U;
                                                                     }};
        // the finding as `file:line`, `-` for none, `?` where the listing is not read
        auto listed = [&](const std::string& listing, const std::string& output = "")
        {
            const auto found {line_directives(listing, output, false, platform_file)};
            if (!found)
            {
                return std::string {"?"};
            }
            std::string got;
            for (const auto& [file, line] : *found)
            {
                got += file + ":" + std::to_string(line);
            }
            return got.empty() ? std::string {"-"} : got;
        };
        const std::string primary_line {"L 1 \"p.c\"\n"};
        c.eq(listed(primary_line + "Nint a;\nS#line 3\n"), std::string {"-"}, "line directives: none processed");
        c.eq(listed(primary_line + "Nint a;\nS\nL 9 \"x.h\"\nN#line 9 \"x.h\"\n"), std::string {"p.c:3"},
             "line directives: one of the primary file");
        c.eq(listed(primary_line +
                    "N#include \"h.h\"\nL 1 \"h.h\" 1\nNint h;\nL 9 \"p.c\"\nN# 9 \"p.c\" 1\nL 2 \"p.c\" 2\n"),
             std::string {"h.h:2"}, "line directives: one of a header, whatever name and flags it writes");
        c.eq(listed(primary_line + "L 1 \"s/x.h\" 1\nL 9 \"q.c\"\nN#line 9 \"q.c\"\nL 2 \"p.c\" 2\n"),
             std::string {"-"}, "line directives: one of a system file");
        c.eq(listed(primary_line, "# 8 \"w\\nL 1\"\n"), std::string {":0"},
             "line directives: a name with a newline, which the listing cannot hold");
        c.eq(listed(primary_line + "L 1 \"h.h\" 1\n"), std::string {"?"}, "line directives: a file that is not left");
        c.eq(listed(primary_line + "L 1 \"h.h\" 7\n"), std::string {"?"}, "line directives: an unknown kind");

        // runs of the front end: `shim` is the directory that the build does not have, `plat` the platform's
        const std::string base {root + "/e2e"};
        for (const char* sub : {"/shim", "/plat", "/a", "/b"})
        {
            std::filesystem::create_directories(base + sub);
        }
        std::ofstream(base + "/shim/stdlib.h") << "#include_next <stdlib.h>\n#define FROM_SHIM 1\n";
        std::ofstream(base + "/plat/stdlib.h") << "void abort(void);\n";
        std::ofstream(base + "/plat/sys.h") << "#line 9\nint in_system;\n";
        std::ofstream(base + "/b/only_b.h") << "int b;\n";
        std::ofstream(base + "/cerastes.h") << "// <cerastes.h>\n";
        const std::string program {base + "/p.c"};
        const std::vector<std::string> common {"cerastes",
                                               std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION, "--c23"};
        auto words = [&](std::vector<std::string> directories)
        {
            std::vector<std::string> out {common};
            for (const std::string& d : directories)
            {
                out.push_back("--sys_include=" + base + d);
            }
            out.push_back(program);
            return out;
        };
        const std::function<bool(const std::string&)> run_system {[&](const std::string& name)
                                                                  {
                                                                      return name.rfind(base + "/plat/", 0U) == 0U;
                                                                  }};
        auto run = [&](const std::string& text, int exit_code, const std::string& piece, const std::string& what)
        {
            std::ofstream(program, std::ios::trunc) << text;
            TwoReadings readings;
            readings.set_build_reading(words({"/plat"}), base + "/shim", run_system);
            std::string why;
            if (!readings.start(words({"/shim", "/plat", "/a"}), words({"/shim", "/plat", "/b"}), program, false,
                                base + "/cerastes.h", why))
            {
                c.expect(false, "line directives, " + what + ": " + why);
                return;
            }
            const ReadingsResult two {readings.finish(
                [](const std::string&)
                {
                    return true;
                })};
            c.eq(two.exit_code, 0, "line directives, " + what + ": the two readings are the same " + two.err);
            const ReadingsResult r {readings.check_build_reading()};
            c.expect(r.exit_code == exit_code && r.err.find(piece) != std::string::npos,
                     "line directives, " + what + ": " + std::to_string(r.exit_code) + " " + r.err);
        };
        const std::string at_three {"p.c\", line 3: error #cerastes-line_directive_in_verify"};
        run("#include <stdlib.h>\n#ifndef FROM_SHIM\n#line 6 \"/usr/include/stdlib.h\"\n#endif\nint x;\n", 2, at_three,
            "a `#line` that the build alone processes");
        run("#include <stdlib.h>\n#ifndef FROM_SHIM\n# 6 \"x.h\" 3\n#endif\nint x;\n", 2, at_three, "a linemarker");
        run("#include <stdlib.h>\n#if !__has_c_attribute(cerastes::requires)\n#line 6\n#endif\nint x;\n", 2, at_three,
            "one that another compiler processes and cerastes does not");
        run("#include <stdlib.h>\n#if __has_include(<only_b.h>)\n#line 6\n#endif\nint x;\n", 2, at_three,
            "one that the reading with the -I directories first alone processes");
        run("#include <stdlib.h>\n#ifndef FROM_SHIM\n#line 6 \"a\\nb\"\n#endif\nint x;\n", 2,
            "error #cerastes-line_directive_in_verify", "a name with a newline");
        run("#if 0\n#line 6\n#endif\n#include <stdlib.h>\n#include <sys.h>\nint x;\n", 0, "",
            "none in a file of the program, one in a system header");
        // the listing changes how a `#` line with a comment is printed: all readings are listed (run() asks finish() for 0)
        run("#pragma GCC /* between the words */ diagnostic push\nint x;\n", 0, "", "a comment inside a `#` line");
    }
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
}

// Record 0074, item 18: a `_Pragma` and the three tokens of its operand stand in one system file (split_pragma_operator).
// `s.h` and `t.h` are the system files here; `p.c` is the program.
void test_pragma_operators(Checks& c)
{
    auto system_file = [](const std::string& name)
    {
        return name == "s.h" || name == "t.h";
    };
    const std::string head {"# 1 \"p.c\"\n"};
    const std::string in_s {"# 1 \"s.h\"\n"};
    const std::string in_p {"# 3 \"p.c\"\n"};
    auto whole = [&](const std::string& text, const std::string& what, bool cplusplus = true)
    {
        const std::optional<ReadingDifference> d {split_pragma_operator(head + text, cplusplus, system_file)};
        c.expect(!d, "pragma operator, accepted: " + what);
    };
    auto split = [&](const std::string& text, const std::string& file, unsigned long line, const std::string& token,
                     const std::string& what)
    {
        const std::optional<ReadingDifference> d {split_pragma_operator(text, true, system_file)};
        c.expect(d && d->file == file && d->line == line && d->token == token,
                 "pragma operator, refused: " + what +
                     (d ? " (\"" + d->file + "\", " + std::to_string(d->line) + ", " + d->token + ")"
                        : std::string(" (accepted)")));
    };

    whole(in_s + "_Pragma(\"pack(1)\")\n" + in_p + "int a;\n", "in a system header");
    whole(in_s + "_Pragma ( \"GCC ivdep\" ) _Pragma(L\"once\")\n", "two, with blanks and a prefix", false);
    whole(in_s + "_Pragma\n\n(\n\"once\"\n)\n", "on four lines of one file");
    whole(in_s + "char const* s = \"_Pragma\"; int _Pragmatic;\n" + in_p + "int a;\n", "a string and a longer name");
    whole("int a;\n", "no operator");

    split(head + "_Pragma(\"once\")\n", "p.c", 1U, "_Pragma", "the whole operator in the program");
    split(head + in_s + "_Pragma\n" + in_p + "(\"GCC ivdep\")\n", "p.c", 3U, "(", "the operand from the program");
    split(head + in_s + "_Pragma(\n" + in_p + "\"GCC ivdep\")\n", "p.c", 3U, "\"GCC ivdep\"",
          "the string from the program");
    split(head + in_s + "_Pragma(\"once\"\n" + in_p + ")\n", "p.c", 3U, ")", "the `)` from the program");
    split(head + in_s + "_Pragma\n# 1 \"t.h\"\n(\"once\")\n", "s.h", 1U, "_Pragma",
          "the operand from another system header");
    split(head + in_s + "_Pragma once\n", "s.h", 1U, "_Pragma", "no `(`");
    split(head + in_s + "_Pragma(once)\n", "s.h", 1U, "_Pragma", "no string literal");
    split(head + in_s + "_Pragma(\"a\" \"b\")\n", "s.h", 1U, "_Pragma", "two string literals");
    split(head + in_s + "int a;\n_Pragma", "s.h", 2U, "_Pragma", "the text ends behind the operator");
    split(head + in_s + "_Pragma(\"once\"", "s.h", 1U, "_Pragma", "the text ends in the operand");
    split(head + in_s + "_Pragma\n#pragma pack()\n(\"once\")\n", "s.h", 1U, "_Pragma", "a `#` line in between");
    split(head + in_s + "_Pragma(\"once\")\n_Pragma\n" + in_p + "x\n", "p.c", 3U, "x", "the second of two operators");
    split("_Pragma(\"once\")\n", "", 1U, "_Pragma", "a file without a name");
    split(head + "# 1 \"other.h\"\n_Pragma(\"once\")\n", "other.h", 1U, "_Pragma", "a header that is not a system one");
    c.expect(split_pragma_operator(head + "int a = '1;\n", true, system_file).has_value(),
             "pragma operator, refused: a text that cannot be split");
}

// Record 0011, amendment of 2026-12-28 (session 2), (8) (noreturn_findings): the functions with the GNU attribute `noreturn` in a
// verified file.  `s.h` is the system file here; `p.c` is the program; `ex` and `err` are such functions.
// Decision 0011 (6): a listed name that a paste formed is refused where a reading holds it as a token
void test_formed_names(Checks& c)
{
    auto system_file = [](const std::string& name)
    {
        return name == "s.h";
    };
    const std::map<std::string, std::string> names {{"__size_t", "formed"}, {"__f128", "other"}};
    auto lines = [&](const std::string& text)
    {
        std::vector<unsigned long> got;
        for (const ReadingDifference& d : formed_name_findings("# 1 \"p.c\"\n" + text, names, false, system_file))
        {
            got.push_back(d.line);
        }
        return got;
    };
    c.expect(lines("int __size_t;\nint __f128 = __size_t;\n") == std::vector<unsigned long> {1UL, 2UL},
             "formed names, one report a line");
    c.expect(lines("int row__size_t, size__t; char* s = \"__size_t\";\n#pragma __f128\n# 1 \"s.h\"\nint __size_t;\n")
                 .empty(),
             "formed names: none inside another name, a literal, a `#` line or a system file");
    const std::vector<ReadingDifference> found {
        formed_name_findings("# 1 \"p.c\"\nint __f128;\n", names, false, system_file)};
    c.expect(found.size() == 1U && found.front().what == "other" && found.front().token == "__f128",
             "formed names: the message is the name's own");
}

void test_noreturn_mentions(Checks& c)
{
    auto system_file = [](const std::string& name)
    {
        return name == "s.h";
    };
    const std::string head {"# 1 \"p.c\"\n"};
    const std::string in_s {"# 1 \"s.h\"\n"};
    NoreturnFacts facts;
    facts.names = {"ex", "err"};
    auto lines = [&](const std::string& text, const NoreturnFacts& f)
    {
        std::vector<unsigned long> got;
        for (const ReadingDifference& d : noreturn_findings(head + text, system_file, f))
        {
            got.push_back(d.line);
        }
        return got;
    };
    auto none = [&](const std::string& text, const std::string& what)
    {
        c.expect(lines(text, facts).empty(), "noreturn, accepted: " + what);
    };
    auto refused = [&](const std::string& text, const std::string& what)
    {
        c.expect(lines(text, facts) == std::vector<unsigned long> {1UL}, "noreturn, refused: " + what);
    };
    // outside an operand that the front end may drop the back end judges: nothing is a finding there
    for (const std::string text : {"auto p = &ex; f(ex); S<int, 1> s; return err > 0 ? err : 0;",
                                   "int err = 0; err = err + 1; void log(const char*, int (*ex)(int), int err);",
                                   "using std::ex; enum class K { a, ex, last = ex }; (ex)(1); void (err)(int);",
                                   "decltype(int) err; sizeof(int) * err; sizeof(x) + ex; noexcept(f()) && ex;",
                                   "sizeof x < 0, ex; f(sizeof y, err); __is_same(int, long) ? ex : err;"})
    {
        none(text + "\n", "`" + text + "`");
    }
    for (const std::string text :
         {"decltype(ex(1)) a; decltype(std::ex(2)) b; sizeof(m::err(3));",
          "bool x = noexcept(ex(1)); __typeof__(err(f(1))) y;", "concept C = requires { ex(1); err(2, 3); };"})
    {
        none(text + "\n", "a direct call: `" + text + "`");
    }
    for (const std::string text : {"decltype(&ex) q;",
                                   "decltype(ex) q;",
                                   "using T = bool_constant<__is_same(decltype(&ex), void (*)(int))>;",
                                   "using T = decltype(std::make_optional(&ex))::value_type;",
                                   "using T = decltype(std::make_pair(::ex, 0));",
                                   "using T = decltype(d * ex);",
                                   "using T = decltype(ex * d);",
                                   "namespace m { int ex = 0; } using T = decltype(&ex);",
                                   "decltype(s.ex(1)) a;",
                                   "decltype(p->ex(1)) a;",
                                   "decltype(&ex(1)) a;",
                                   "decltype(a * ex(1)) b;",
                                   "decltype(x<int>(), ex<int>(1)) b;",
                                   "__decltype(&ex) q;",
                                   "typeof(&ex) q;",
                                   "__typeof__(err) v;",
                                   "__typeof(err) v;",
                                   "typeof_unqual(err) v;",
                                   "x = sizeof(err);",
                                   "x = sizeof err;",
                                   "x = sizeof &ex;",
                                   "x = sizeof (long)err;",
                                   "x = sizeof s.err;",
                                   "x = sizeof f<&ex>(0);",
                                   "x = sizeof(S) + sizeof x[decltype(ex)()];",
                                   "x = alignof(decltype(&ex));",
                                   "x = __alignof__ err;",
                                   "x = noexcept(f(&ex));",
                                   "x = typeid(&ex).name();",
                                   "x = __is_class(S<&ex>);",
                                   "x = __has_trivial_destructor(S<&ex>);",
                                   "x = __reference_binds_to_temporary(S<&ex>, int);",
                                   "using U = __remove_cv(S<&ex>);",
                                   "using U = __underlying_type(E<&ex>);",
                                   "x = __builtin_constant_p(&ex);",
                                   "x = __builtin_is_virtual_base_of(S<&ex>, T);",
                                   "concept C = requires { f(&ex); };",
                                   "concept C = requires(T a) { a + err; };",
                                   "concept C = requires(int (*p)[&ex]) { p; };",
                                   "concept C = requires <% f(&ex); %>;",
                                   "[[gnu::unused]] decltype(&ex) q;",
                                   "using T = A<&ex>;",
                                   "A<1, &ex> a;",
                                   "A<(1 > 2), &ex> a;",
                                   "A<x({&ex}), 1> a;",
                                   "A<B<int>, &ex> a;",
                                   "A<B<std::f({&ex}).index() == 0>, C<long>>::value_type a;",
                                   "A<std::f({&ex}).index() < 1> a;",
                                   "A<&ex, N < 3> a;",
                                   "t.template g<&ex>();",
                                   "template <auto V = &ex> int v;",
                                   "std::operator+<&ex>(a);",
                                   "x = sizeof y<(1 > 2), &ex>;",
                                   "A<&S::operator>, &ex> a;",
                                   "A<&operator>>, &ex> a;",
                                   "A<N < 3, &ex> a;",
                                   "y = a < err && b > c;",
                                   "y = f(i < err, j > 0);"})
    {
        refused(text + "\n", "`" + text + "`");
    }
    for (const std::string text :
         {"for (int i = 0; i < err; ++i) { } int n = 1 > 0;", "if (err < 0) { n = x > 1; }",
          "y = x < err && z; w = v > 0;", "y = (i < err) && (j > err);", "y = i <= err || j >= err || p->a < err;",
          "bool operator<(S, S); int v = err > 0;", "A<int> err = static_cast<long>(err) + std::max<int>(err, 0);",
          "y = 1 < err && err > 0;", "y = x < (ex(1), 2) && z > 0;"})
    {
        none(text + "\n", "`" + text + "`");
    }
    none("[[cerastes::requires(sizeof(err) > 0)]] [[using cerastes: ensures(sizeof(&ex) > 0)]] int x;\n",
         "in a contract");
    none(in_s + "decltype(&ex) p;\n", "in a system header");
    none("char const* s = \"sizeof(&ex)\"; decltype(&exit_) p;\n", "a literal and a longer name");
    c.expect(lines("int x;\ndecltype(&ex) a; sizeof(err);\ndecltype(&ex) b;\n", facts) ==
                 std::vector<unsigned long> {2UL, 3UL},
             "noreturn, one report a line");
    NoreturnFacts said {facts};
    said.reported.insert({canonical_path("p.c"), 1UL});
    c.expect(lines("decltype(&ex) p;\n", said).empty(), "noreturn, a line the back end refused has no second report");
    c.expect(noreturn_findings(head + "int a = '1;\n", system_file, facts).size() == 1U,
             "noreturn, refused: a text that cannot be split");
}

// Record 0011, amendment of 2026-12-28 (session 2), (7) (computed_noexcept_findings): the operand of a `noexcept(E)`
// specifier in a verified file.  `s.h` is the system file here; `p.c` is the program.
void test_computed_noexcept(Checks& c)
{
    auto system_file = [](const std::string& name)
    {
        return name == "s.h";
    };
    const std::string head {"# 1 \"p.c\"\n"};
    const std::string in_s {"# 1 \"s.h\"\n"};
    const std::string in_p {"# 3 \"p.c\"\n"};
    auto none = [&](const std::string& text, const std::string& what)
    {
        const std::vector<ReadingDifference> d {computed_noexcept_findings(head + text, system_file)};
        c.expect(d.empty(), "noexcept operand, accepted: " + what +
                                (d.empty() ? std::string() : " (" + std::to_string(d.front().line) + ")"));
    };
    auto lines = [&](const std::string& text, const std::vector<unsigned long>& expected, const std::string& what)
    {
        std::vector<unsigned long> got;
        for (const ReadingDifference& d : computed_noexcept_findings(head + text, system_file))
        {
            got.push_back(d.line);
        }
        c.expect(got == expected, "noexcept operand, refused: " + what);
    };
    none("void a() noexcept; void b() throw(); void d() noexcept(true); void e() noexcept(false);\n",
         "no operand, a truth");
    none("void a() noexcept(1); void b() noexcept(((0))); void d() noexcept(0x1Fu); void e() noexcept((1'000LL));\n",
         "integers, under parentheses");
    none("void a() noexcept(0b1); void b() noexcept(017); void d() noexcept(1uz); void e() noexcept ( true ) ;\n",
         "other integers");
    for (const std::string before : {"(",  ",",  "=",  "{",  ";", "!", "?", ":", "[", "<", "||", "==",
                                     "!=", "<=", ">=", "<<", "+", "-", "*", "/", "%", "^", "|",  "return"})
    {
        none("x " + before + " noexcept(f(1))\n", "the operator after `" + before + "`");
    }
    for (const std::string before : {")", "]", "&", "&&", "const", "volatile", "mutable", "constexpr", "consteval",
                                     "__restrict", ">", "}", "and", "bitand", "_Nonnull"})
    {
        lines("x " + before + " noexcept(f(1))\n", {1UL}, "a specifier after `" + before + "`");
    }
    lines("noexcept(f(1))\n", {1UL}, "nothing before the word");
    for (const std::string operand : {"k", "noexcept(f(1))", "true && true", "(true) && (true)", "!false", "1.0", "1e3",
                                      "'a'", "\"a\"", "1_s", "1ms", "0x", "-1", "true, true", "(true", ""})
    {
        lines("void a() noexcept(" + operand + ");\n", {1UL}, "the operand `" + operand + "`");
    }
    lines("void a() noexcept\n# pragma x\n(k);\n", {1UL}, "a `#` line between the word and its operand");
    lines("void a()\n# pragma x\nnoexcept(k);\n", {3UL}, "a `#` line before the word");
    lines("void a() noexcept(k); void b() noexcept(k);\nvoid d() noexcept(k);\n", {1UL, 2UL}, "one report a line");
    none("char const* s = \"void f() noexcept(k)\"; auto t = R\"(noexcept(k))\";\n", "in literals");
    none("void my_noexcept(int) ; int x = noexcept_(k);\n", "longer names");
    none(in_s + "void a() noexcept(k);\n", "in a system header");
    lines(in_s + "void a() noexcept(k);\n" + in_p + "void b() noexcept(k);\n", {3UL}, "the program's own beside it");
    c.expect(computed_noexcept_findings(head + "int a = '1;\n", system_file).size() == 1U,
             "noexcept operand, refused: a text that cannot be split");
}

// Record 0020, the amendment of 2026-12-26, item 4 (evaluation_mode_findings): a query of the evaluation mode, and in C++ a
// statement expression that holds a statement, at a token of a verified file.  `s.h` is the system file here; `p.c` is the program.
void test_evaluation_modes(Checks& c)
{
    auto system_file = [](const std::string& name)
    {
        return name == "s.h";
    };
    const std::string head {"# 1 \"p.c\"\n"};
    const std::string in_s {"# 1 \"s.h\"\n"};
    const std::string in_p {"# 3 \"p.c\"\n"};
    const std::string query {"a query of whether the code is evaluated at compile time (`"};
    const std::string answer {"`): compilers may answer it differently (record 0020)"};
    const std::string statement {"a statement expression"};
    auto none = [&](const std::string& text, const std::string& what, bool cplusplus = true)
    {
        const std::vector<ReadingDifference> d {evaluation_mode_findings(head + text, cplusplus, system_file)};
        c.expect(d.empty(), "evaluation mode, accepted: " + what +
                                (d.empty() ? std::string() : " (" + d.front().what + ", " + d.front().token + ")"));
    };
    // every finding as `line token what`, in order
    auto found = [&](const std::string& text, const std::vector<std::string>& expected, const std::string& what,
                     bool cplusplus = true)
    {
        std::vector<std::string> got;
        for (const ReadingDifference& d : evaluation_mode_findings(head + text, cplusplus, system_file))
        {
            got.push_back(std::to_string(d.line) + " " + d.token + " " + d.what);
        }
        std::string shown;
        for (const std::string& g : got)
        {
            shown += " [" + g + "]";
        }
        c.expect(got == expected, "evaluation mode, refused: " + what + " (got" + shown + ")");
    };
    for (const bool cplusplus : {false, true})
    {
        for (const std::string name :
             {"__builtin_is_constant_evaluated", "__libcpp_is_constant_evaluated", "is_constant_evaluated",
              "__builtin_constant_p", "__builtin_object_size", "__builtin_dynamic_object_size", "__is_valid_range",
              "__valid_range", "__valid_range_aux", "__check_singular", "__can_advance", "consteval"})
        {
            found("int a = " + name + ";\n", {"1 " + name + " " + query + name + answer},
                  name + (cplusplus ? " in C++" : " in C"), cplusplus);
        }
    }
    none("char const* s = \"__builtin_constant_p consteval is_constant_evaluated\";\n", "the names in a string");
    none("auto s = u8\"is_constant_evaluated\"; auto t = R\"(consteval)\";\n", "the names in literals with a prefix");
    none("constexpr int my__builtin_constant_p = 1, constevaluated = 2, __builtin_constant_pa = 3;\n", "longer names");
    none(in_s + "int a = __builtin_constant_p(1); consteval int f();\n", "in a system header");
    none("#pragma consteval\nint a;\n", "a `#` line");
    found("if consteval { } else { }\n", {"1 consteval " + query + "consteval" + answer}, "if consteval");
    found(in_s + "int a;\n" + in_p + "consteval int f();\n", {"3 consteval " + query + "consteval" + answer},
          "behind a system header");
    found("int a = __builtin_constant_p(1) + __builtin_object_size(p, 0);\nint b = consteval;\n",
          {"1 __builtin_constant_p " + query + "__builtin_constant_p" + answer,
           "2 consteval " + query + "consteval" + answer},
          "one report a line");
    found("# 1 \"other.h\"\nint a = __is_valid_range;\n", {"1 __is_valid_range " + query + "__is_valid_range" + answer},
          "a header that is not a system one");

    found("int a = ({ int i = 0; i; });\n", {"1 ( " + statement}, "a statement expression");
    found("int a = ( {\n f ( ) ;\n } ) ;\n", {"1 ( " + statement}, "on three lines");
    found("int a = f(({ 1; }), 2);\n", {"1 ( " + statement}, "an argument");
    found("int a = sizeof ({ int i; i; });\n", {"1 ( " + statement}, "under sizeof");
    found("int a = (__extension__ ({ 1; }));\n", {"1 ( " + statement}, "behind __extension__");
    found("int a = ( <% 1; %> );\n", {"1 ( " + statement}, "digraphs");
    found("int a = ({ { ; } });\n", {"1 ( " + statement}, "the `;` in an inner block");
    found("int a = (_Pragma(\"once\") { 1; } _Pragma(\"once\"));\n", {"1 ( " + statement}, "pragma operators between");
    found("int a = (\n#pragma pack()\n{ 1; }\n#pragma pack()\n);\n", {"1 ( " + statement}, "`#` lines between");
    found("int a = ({ __builtin_constant_p(1); });\n", {"1 ( " + statement}, "one report for a line with both");
    found(in_s + "( { a; }\n" + in_p + ");\n", {"3 ) " + statement}, "the `)` from the program");
    for (const std::string body :
         {"if (int i = 1) { }", "while (f()) { }", "for (;f();) { }", "switch (i) case 1: { }", "do { } while (f())",
          "try { } catch (...) { }", "goto l", "return", "asm (\"\")", "__asm (\"\")", "__asm__ (\"\")"})
    {
        found("int a = (({ " + body + " }), 3);\n", {"1 ( " + statement}, "without a `;`: " + body);
    }
    found("int a = (({ if (int i = 1) { while (f(++i)) {} } }), 3);\n", {"1 ( " + statement}, "statements with no `;`");
    none("f({iff, whiles, doit, returns, asmx}); g({\"if\", 'd'}); h({sizeof(int)});\n", "lists with no statement");
    none("int a = ({ 1; });\n", "a statement expression in C", false);
    none("f({1, 2}); g(({}), 3); h({{1}, {2}});\n", "braced initializer lists and an empty group");
    none("f({1}, ({2}));\n", "lists that hold no `;`");
    none("void operator()() { a; } if (x) { y; } for (;;) { z; }\n", "parentheses before blocks");
    none("auto x = (int[]){1, 2}; f([] { return 1; });\n", "a compound literal and a lambda");
    none(in_s + "int a = ({ int i = 0; i; });\n", "in a system header");
    none(in_s + "#define X\nint a = ({ 1; });\n" + in_p + "int b = a;\n", "a system header's own");
    c.expect(evaluation_mode_findings(head + "int a = '1;\n", true, system_file).size() == 1U,
             "evaluation mode, refused: a text that cannot be split");

    // record 0084 C6 (question 2016): the keyword `__generic`, in C and in C++
    const std::string generic {
        "the keyword `__generic`, a selection by type that is the front end's own: no other compiler has it, and it leaves "
        "no trace of what it picked (record 0084)"};
    for (const bool cplusplus : {false, true})
    {
        const std::string in {cplusplus ? " in C++" : " in C"};
        found("int a = __generic(1.0,,, x, y, z,,,);\n", {"1 __generic " + generic}, "__generic" + in, cplusplus);
        // what a macro of the program expands to, on its line behind the `#define`
        found("#define PICK __generic\nint a = __generic (n,,, x,,,);\n", {"2 __generic " + generic},
              "__generic from a macro's expansion" + in, cplusplus);
        none("int my__generic = 1, __generic_two = my__generic;\n", "longer names than __generic" + in, cplusplus);
        none("char const* s = \"__generic\";\n", "__generic in a string" + in, cplusplus);
        none(in_s + "int a = __generic(1,,, x,,,);\n", "__generic in a system header" + in, cplusplus);
    }

    // record 0084 C6 (question 2034): `__real__`, `__imag__` and their short spellings, in C and in C++
    const std::string part_head {"the keyword `"};
    const std::string part_tail {
        "`: over an operand that is not complex the front end drops the word, and for GCC and Clang `__real__ x` is no plain "
        "name (`decltype(__real__ x)` is a reference there): write what is meant without it (record 0084)"};
    for (const bool cplusplus : {false, true})
    {
        const std::string in {cplusplus ? " in C++" : " in C"};
        for (const std::string word : {"__real__", "__real", "__imag__", "__imag"})
        {
            const std::string what {part_head + word + part_tail};
            found("int a = " + word + " x;\n", {"1 " + word + " " + what}, word + in, cplusplus);
            // behind a macro of the program, and pasted: the front end's output holds the word
            found("#define PART " + word + "\nint a = " + word + " x;\n", {"2 " + word + " " + what},
                  word + " from a macro's expansion" + in, cplusplus);
            none(in_s + "int a = " + word + " x;\n", word + " in a system header" + in, cplusplus);
            // the front end's output holds no comment
            none("char const* s = \"" + word + " x\";\n", word + " in a string" + in, cplusplus);
        }
        none("int real = 1, imag = real, __real_x = imag, my__real__ = __real_x, __imag__x = 1;\n",
             "longer and shorter names than the words" + in, cplusplus);
        found("int a = f(__imag__ x), b = __real y;\n", {"1 __imag__ " + part_head + "__imag__" + part_tail},
              "one report a line" + in, cplusplus);
    }

    // record 0084 (question 2038): in C++ an integer above 2^63 - 1 without a `u` that g++ types as signed, behind the macro
    // expansion (a macro's `u` is in the text, an unused macro and a skipped group are not)
    auto wide = [](const std::string& literal)
    {
        return "the integer literal `" + literal +
               "` above 9223372036854775807 without a `u`, which g++ types as signed (`__int128`, or `long` with a `z`) and "
               "the front end and Clang as unsigned: write a `u` behind it, in the definition where a macro writes it";
    };
    for (const std::string literal :
         {"9223372036854775808", "18446744073709551615", "99999999999999999999999999", "18'446744073709551615LL",
          "9223372036854775808l", "9223372036854775808z", "0x8000000000000000z", "01000000000000000000000Z",
          "0b1000000000000000000000000000000000000000000000000000000000000000z", "9223372036854775808i"})
    {
        found("int a = +" + literal + " ;\n", {"1 " + literal + " " + wide(literal)}, literal);
        const std::vector<ReadingDifference> d {
            evaluation_mode_findings(head + "int a = " + literal + " ;\n", true, system_file)};
        c.expect(d.size() == 1U && d.front().ambiguous_text, "evaluation mode, ambiguous text: " + literal);
    }
    found("long long a = - 9'223372036854775808LL - 0 ;\n",
          {"1 9'223372036854775808LL " +
           std::string(
               "the integer literal `9'223372036854775808LL` above 9223372036854775807 without a `u`, which g++ types "
               "as signed (`__int128`, or `long` with a `z`) and the front end and Clang as unsigned: write "
               "`-9223372036854775807 - 1` or `LLONG_MIN`")},
          "the smallest long long");
    found(in_s + "int a;\n" + in_p + "int b = 9223372036854775808 ;\n",
          {"3 9223372036854775808 " + wide("9223372036854775808")}, "a literal behind a system header");
    none("long a = 9223372036854775807, b = 18446744073709551615u, c = 18446744073709551615ULL;\n",
         "literals below 2^63 and with a `u`");
    none(
        "auto a = 0xFFFFFFFFFFFFFFFF, b = 01777777777777777777777, c = 18446744073709551615uz, d = 0x8000000000000000LU;\n",
        "hexadecimal, octal and `u` suffixes without `z`");
    none(
        "double a = 9223372036854775808. , b = 1e30, c = 9223372036854775808.0f, d = 0x1p70, e = 0x8000000000000000p1;\n",
        "floating literals");
    none("auto a = 18446744073709551615_w, b = 9223372036854775808ms, c = 9223372036854775808_z;\n",
         "user-defined literals");
    none("char const* s = \"9223372036854775808\"; int x9223372036854775808;\n", "in a string and in a name");
    none(in_s + "long a = 9223372036854775808 ;\n", "a literal in a system header");
    none("long a = 9223372036854775808 ;\n", "a literal in C", false);
}

// Record 0084 C7 (v) (empty_braces_findings): what stands in front of a pair of empty braces.  `s.h` is the system file.
void test_empty_braces(Checks& c)
{
    using namespace braced_name;
    const BracedNames names {{"Bad", kOtherType},
                             {"Mixed", kPlainType | kOtherType},
                             {"Cls", kClass},
                             {"Tmpl", kClassTemplate | kClass},
                             {"TmplToo", kClassTemplate | kValue},
                             {"Plain", kPlainType},
                             {"member", kValue},
                             {"fn", kFunction},
                             {"other", kValue},
                             {"final", kOtherType},
                             {"Alias", kPlainType},
                             {"Own", kClass | kPlainType},
                             {"Ctor", kClassTemplate | kClass},
                             {"plus", kClassTemplate | kClass | kFunction},
                             {"pair", kClassTemplate | kClass | kFunction},
                             {"integral_constant", kClassTemplate | kClass},
                             {"tuple", kClassTemplate | kClass},
                             {"conditional_t", kOtherType},
                             {"tuple_element_t", kOtherType},
                             {"make", kFunction},
                             {"limit", kValue},
                             {"Shared", kClass | kOtherType}};
    auto system_file = [](const std::string& name)
    {
        return name == "s.h";
    };
    const std::string head {"# 1 \"p.c\"\n"};
    auto accepted = [&](const std::string& text, const std::string& what)
    {
        const std::vector<ReadingDifference> d {empty_braces_findings(head + text, names, system_file)};
        c.expect(d.empty(), "empty braces, accepted: " + what + ": " + text +
                                (d.empty() ? std::string() : " (" + d.front().what + ")"));
    };
    // one finding, at the token `at`
    auto refused = [&](const std::string& text, const std::string& at, const std::string& what)
    {
        const std::vector<ReadingDifference> d {empty_braces_findings(head + text, names, system_file)};
        c.expect(d.size() == 1U && d.front().token == at,
                 "empty braces, refused: " + what + ": " + text +
                     (d.empty() ? std::string(" (nothing)") : " (" + d.front().token + ")"));
    };
    // nothing that names a type
    for (const std::string text : {"x = { } ;",
                                   "f ( { } ) ;",
                                   "f ( a , { } ) ;",
                                   "return { } ;",
                                   "{ } ;",
                                   "; { }",
                                   "else { }",
                                   "do { }",
                                   "try { }",
                                   "int a [ 1 ] = { { } } ;",
                                   "x = ( { } ) ;",
                                   "extern \"C\" { }",
                                   "L : { }",
                                   "a = int { } ;",
                                   "a = unsigned { } ;",
                                   "p = new int { } ;",
                                   "p = new int * { } ;",
                                   "f ( ) const & { }",
                                   "f ( ) && { }",
                                   "f ( ) noexcept { }",
                                   "f ( ) override { }",
                                   "f ( ) const override { }",
                                   "f ( ) mutable { }"})
    {
        accepted(text, "no name");
    }
    // the `)` and `]` of a function, a condition, a lambda or an attribute, and trailing return types that are harmless
    for (const std::string text :
         {"f ( ) { }", "f ( Cls a ) { }", "if ( a ) { }", "while ( a ) { }", "for ( ; ; ) { }", "switch ( a ) { }",
          "catch ( ... ) { }", "if constexpr ( a ) { }", "[ ] { }", "[ ] ( int ) { }", "x __attribute__ ( ( y ) ) { }",
          "operator ( ) ( ) { }", "operator + ( Cls a ) { }", "f ( ) throw ( ) { }", "auto f ( ) -> int { }",
          "auto f ( ) -> Cls { }", "auto f ( ) -> const Plain & { }", "auto f ( ) -> N :: Tmpl < 1 > { }",
          "auto f ( ) -> decltype ( x ) { }"})
    {
        accepted(text, "behind a parenthesis or a return type");
    }
    // class, enumeration and namespace heads, and the harmless last name of a base clause
    for (const std::string text :
         {"struct Bad { }", "class Bad final { }", "enum class Bad { }", "enum class Bad : unsigned char { }",
          "struct S : public Cls { }", "struct S : A < Bad > , virtual Cls { }", "struct S : Tmpl < int > { }",
          "struct Tmpl < Bad > { }", "namespace Bad { }", "namespace A :: Bad { }", "struct alignas ( 8 ) Bad { }",
          "struct [ [ x ] ] Bad { }", "union { } u ;", "enum : int { }"})
    {
        accepted(text, "a head");
    }
    // behind a head's template arguments the name is judged as one with arguments, so a specialization, which has
    // `template <` in front, is refused, and so is `final` behind the arguments
    refused("template < > struct Tmpl < Bad > { } ;", ">", "a specialization's empty body, the price");
    refused("struct Tmpl < Bad > final { } ;", "final", "`final` behind a head's template arguments");
    // declarators, also of a variable that has a bad type's name
    for (const std::string text : {"Cls n { } ;",
                                   "Bad n { } ;",
                                   "int Bad { } ;",
                                   "auto Bad { } ;",
                                   "int const Bad { } ;",
                                   "const Cls Bad { } ;",
                                   "static int Bad { } ;",
                                   "int * Bad { } ;",
                                   "int * * Bad { } ;",
                                   "const char * Bad { } ;",
                                   "int * const Bad { } ;",
                                   "unsigned & Bad { } ;",
                                   "int && Bad { } ;",
                                   "int * other { } ;",
                                   "Cls & other { } ;",
                                   "Tmpl < int > other { } ;",
                                   "Cls a { } , member { } ;",
                                   "S ( ) : member { } { }",
                                   "x = { . member { } } ;",
                                   "int fn { } ;"})
    {
        accepted(text, "a declarator or a variable");
    }
    // what only looks like one: the name is judged first
    for (const std::string text :
         {"int N :: Bad { } ;", "Cls * Bad { } ;", "Cls & Bad { } ;", "Tmpl < int > Bad { } ;", "Cls a { } , Bad { } ;",
          "x = { . Bad { } } ;", "S ( ) : Bad { } { }", "auto f ( ) -> Bad { }", "auto f ( ) -> const Bad & { }",
          "struct S : public Bad { }", "struct S : Cls , Bad { }", "for ( struct E e : Bad { } ) ;",
          "enum E x : Bad { } + 1 ;", "x = c ? new const struct S : Bad { } ;", "x = c ? new struct S : Bad { } ;",
          "x = y * Bad { } ;", "x = ( int * ) Bad { } ;", "x = sizeof ( int ) * Bad { } ;"})
    {
        refused(text, "Bad", "the name first");
    }
    // names that are harmless
    for (const std::string text : {"x = Cls { } ;", "x = Plain { } ;", "x = N :: Plain { } ;", "x = Tmpl < int > { } ;",
                                   "x = N :: Tmpl < Tmpl < int > > { } ;", "x = Tmpl < ( a > b ) > { } ;",
                                   "p = new Plain * { } ;", "x = m > :: Plain { } ;", "x = m > :: Tmpl < int > { } ;"})
    {
        accepted(text, "a harmless name");
    }
    for (const std::string before : {"x = ",
                                     "return ",
                                     "g ( ",
                                     "g ( 1 , ",
                                     "a + ",
                                     "a * ",
                                     "a & ",
                                     "a && ",
                                     "a > ",
                                     "( int ) ",
                                     "sizeof ",
                                     "else ",
                                     "case ",
                                     "throw ",
                                     "new ",
                                     "new const ",
                                     "new ( p ) const ",
                                     "new const volatile ",
                                     "__datasizeof ",
                                     "co_return ",
                                     "__extension__ ",
                                     "if ( a ) ",
                                     "x = ! "})
    {
        refused(before + "Bad { } ;", "Bad", "a name behind " + before);
    }
    for (const std::string text :
         {"x = Bad { } ;", "x = N :: Bad { } ;", "x = :: Bad { } ;", "x = typename T :: Bad { } ;", "x = Bad <% %> ;",
          "x = sizeof ( ( Bad { } ) ) ;", "x = g ( { Bad { } } ) ;", "p = new Bad * { } ;",
          "x = c ? new struct S : Bad { } ;"})
    {
        refused(text, "Bad", "a bad name");
    }
    refused("x = Mixed { } ;", "Mixed", "a name that is also a computed alias");
    // what a plain alias of a class is (the encoder's `kPlainType`), alone and beside a class of its name or a computed one
    accepted("x = Alias { } ;", "a plain alias of a class");
    accepted("x = N :: Alias { } ;", "a qualified plain alias of a class");
    accepted("x = Own { } ;", "a class and the plain alias of its own name");
    refused("x = Shared { } ;", "Shared", "a class whose name is a computed alias too");
    refused("x = Unknown { } ;", "Unknown", "a name that nothing explains");
    refused("x = \\u00e9 { } ;", "\\u00e9", "a universal character name");
    refused("x = final { } ;", "final", "a type named final");
    accepted("x = N :: Ctor < int > { } ;", "a class template that has constructors and instances of its name");
    refused("x = Bad < int > { } ;", "Bad", "an alias template");
    refused("x = Plain < int > { } ;", "Plain", "arguments behind a name that is no class template");
    accepted("x = TmplToo < int > { } ;", "a class template whose name a variable has too");
    refused("x = Bad < a . Tmpl < 1 > { } ;", ">", "a member behind a less-than");
    refused("x = Bad < other [ 0 ] < 1 > { } ;", ">", "a less-than behind a subscript");
    refused("x = Bad < p -> member < 1 > { } ;", ">", "a member behind a less-than and `->`");
    refused("x = Bad < Tmpl < other < 1 > > { } ;", ">", "a less-than inside an inner list");
    refused("x = [ ] < class T > { } ;", ">", "a lambda's template parameters");
    refused("auto f ( ) -> Bad < int > { }", "Bad", "a trailing return type with arguments");
    // re-read Z2, B-1: a less-than behind a subscript in front of `typename`
    for (const std::string text :
         {"x = g ( ( Bad < other [ 0 ] < typename M < int > :: type ( s ) , long , int > { } ) ) ;",
          "x = g ( Bad < other [ 0 ] < typename M < int > :: type ( s ) , long , int > { } ) ;",
          "x = Bad < \"\\x19\" [ 0 ] < typename M < int > :: type ( s ) , long , int > { } ;",
          "x = sizeof ( Bad < other [ 0 ] < typename M < int > :: type ( s ) , long , int > { } ) ;",
          "const auto y = Bad < other [ 0 ] < typename M < int > :: type ( s ) , long , int > <% %> ;"})
    {
        const std::vector<ReadingDifference> d {empty_braces_findings(head + text, names, system_file)};
        c.expect(d.size() == 1U, "empty braces, refused: a less-than in front of `typename`: " + text);
    }
    // re-read Z2, B-2: `> ::` behind an earlier `<`, whatever stands in front of it
    for (const std::string before : {"id ( x ) < 5 && ", "v [ x ] < 5 && ", "( m + x ) < 5 && ",
                                     "( int ) sizeof ( int ) < 5 && ", "sizeof ( x ) < 5 && ", "p -> member < b && ",
                                     "p -> member < b ? 1 : ", "two ( id ( x ) < 5 , ", "f ( p -> member < b , "})
    {
        refused("x = " + before + "m > :: Bad { } ;", "Bad", "a comparison behind " + before);
        refused("x = " + before + "m > :: std :: Bad { } ;", "Bad", "a comparison behind " + before);
        refused("x = " + before + "m > :: std :: Bad <% %> ;", "Bad", "a comparison, digraphs, behind " + before);
        const std::string list {"x = " + before + "m > :: Bad < ( s == 24 ) , int , unsigned > { } ;"};
        c.expect(empty_braces_findings(head + list, names, system_file).size() == 1U,
                 "empty braces, refused: a comparison and arguments behind " + before + list);
    }
    // re-read Z3: a `<` behind a function's name may be a less-than, and then no list's beginning is known
    refused(
        "x = sizeof ( conditional_t < ( s == 24 ) , int , integral_constant < bool , n :: make < n :: make >> { } ) ;",
        ">>", "a function\'s name in front of a less-than");
    refused(
        "x = g ( ( tuple_element_t < ( s == 24 ) , tuple < long , int , integral_constant < bool , n :: make < n :: "
        "make >>> { } ) ) ;",
        ">", "the same behind a list of a class template");
    refused("x = conditional_t < n :: plus < n :: plus || ( s == 24 ) , int , long > { } ;", ">",
            "a function that shares a class template's name");
    refused("x = sizeof ( conditional_t < n :: pair < n :: pair || ( s == 24 ) , int , long > { } ) ;", ">",
            "another function that shares a class template's name");
    refused("x = struct_of < 1 > { } ;", "struct_of", "arguments behind a name that nothing has");
    accepted("x = plus < int > { } ;", "a class template whose name a function has too");
    accepted("x = Tmpl < limit < int > > { } ;", "a variable in front of a `<` inside a list");
    accepted("x = Tmpl < make < int > ( ) > { } ;", "a function template inside a list");
    accepted("x = Tmpl < static_cast < int > ( y ) > { } ;", "a cast inside a list");
    accepted("x = Tmpl < Tmpl < int >> { } ;", "nested lists that end together");
    accepted("x = Tmpl < ( a < b ) > { } ;", "a comparison in parentheses");
    accepted("x = Ctor < int > { } ;", "a class template with constructors alone");
    // re-read Z4: a label or a parameter is in no table, so the `<` is found by the tokens alone, and one more `<` further
    // left in the statement refuses
    refused("x = sizeof ( conditional_t < ( s == 24 ) , int , integral_constant < bool , sizeof && Tmpl < 5 >> { } ) ;",
            ">>", "a label in front of a less-than, inside a nested list");
    refused("x = sizeof ( conditional_t < sizeof && Tmpl < 5 , int , long > { } ) ;", ">",
            "a label in front of a less-than, in the outer list's first argument");
    refused("x = sizeof ( conditional_t < ( s == 24 ) , int , integral_constant < bool , Tmpl < 5 >> { } ) ;", ">>",
            "a parameter's name in front of a less-than");
    refused("x = a < b && Tmpl < int > { } ;", ">", "a comparison in front of a list, the price");
    accepted("x = a > b && Tmpl < int > { } ;", "a `>` comparison in front of a list");
    accepted("x = a < b ; y = Tmpl < int > { } ;", "a less-than in the statement before");
    accepted("x = f ( y , Tmpl < int , Tmpl < int >> { } ) ;", "nested lists as a later argument");
    accepted("x = a < b && f ( Tmpl < int > { } ) ;", "a less-than outside the list's bracket");
    // the `>` of `operator>` closes no list
    refused("x = sizeof && Tmpl < Bad < & S :: operator > > { } ;", ">", "`operator>` between the lists' ends");
    refused("x = sizeof && Tmpl < Bad < & S :: operator >> > { } ;", ">", "`operator>>` between the lists' ends");
    refused("x = g ( & S :: operator == , Tmpl < int > { } ) ;", ">", "`operator` in front of the list, the price");
    refused("[ [ x ] ] ( Bad ) { } ;", "Bad", "a compound literal behind an attribute");
    refused("delete [ ] ( Bad * ) { } ;", "Bad", "a compound literal behind `delete[]`");
    accepted("x = [ ] ( int a ) { } ;", "a lambda with a parameter");
    accepted("x = [ ] ( Cls c , int * p ) { } ;", "a lambda with parameters");
    refused("x = [ ] ( Bad ) { } ;", "Bad", "a lambda's unnamed parameter of a computed type");
    refused("x = typeof Bad { } ;", "Bad", "`typeof` without parentheses");
    refused("x = n * final { } ;", "final", "a type named final behind `*`");
    refused("f ( ) const final { }", "final", "a type named final behind `const`");
    refused("x = decltype ( y ) { } ;", "decltype", "decltype");
    refused("x = __typeof__ ( y ) { } ;", "__typeof__", "typeof");
    refused("x = __underlying_type ( E ) { } ;", "__underlying_type", "a builtin with its operand");
    // compound literals
    refused("x = ( Bad ) { } ;", "Bad", "a compound literal");
    refused("return ( Bad * ) { } ;", "Bad", "a compound literal of a pointer");
    refused("if ( a ) ( Bad ) { } ;", "Bad", "a compound literal behind a condition");
    refused("x = ( int ) ( Bad ) { } ;", "Bad", "a compound literal behind a cast");
    refused("throw ( Bad ) { } ;", "Bad", "a compound literal that is thrown");
    accepted("x = ( int ) { } ;", "a compound literal of a fundamental type");
    accepted("x = ( Plain ) { } ;", "a compound literal of a harmless name");
    // every other word of the expression keywords, and the alternative spellings of the operators, stands in front of an
    // operand: the name behind it is no declared one, with braces or as the type of a compound literal
    for (const std::string word :
         {"delete ",  "co_await ", "co_yield ",  "typeid ",      "typename ", "do ",      "alignof ",  "not ",
          "compl ",   "a or ",     "a xor ",     "a and ",       "a bitand ", "a bitor ", "a not_eq ", "a and_eq ",
          "a or_eq ", "a xor_eq ", "__alignof ", "__alignof__ ", "__real__ ", "__real ",  "__imag__ ", "__imag "})
    {
        refused("x = " + word + "Bad { } ;", "Bad", "a name behind " + word);
    }
    for (const std::string word : {"delete ", "co_await ", "co_yield ", "co_return ", "typeid ", "sizeof ", "alignof ",
                                   "else ", "do ", "case ", "not ", "compl ", "a or ", "a xor ", "a and ", "a bitor "})
    {
        refused("x = " + word + "( Bad ) { } ;", "Bad", "a compound literal behind " + word);
    }
    // the name and its braces in different files, one of them a system file: judged all the same
    refused("x = Bad\n# 1 \"s.h\"\n{ } ;\n", "Bad", "braces of a system header behind the program's name");
    refused("x =\n# 1 \"s.h\"\nBad\n# 3 \"p.c\"\n{ } ;\n", "Bad", "the program's braces behind a system header's name");
    refused("x = Bad {\n# 1 \"s.h\"\n} ;\n", "Bad", "a closing brace of a system header");
    // without the encoder's names nothing is judged: a tool failure; so is a reading that is not there
    {
        const TwoReadings none;
        c.expect(none.check_empty_braces(system_file, nullptr).exit_code == 3,
                 "empty braces, a tool failure: the names are missing");
        c.expect(none.check_empty_braces(system_file, &names).exit_code == 3,
                 "empty braces, a tool failure: the reading is missing");
    }
    // files: a system header's own braces are not judged, and a pair of which one token is the program's is
    accepted("# 1 \"s.h\"\nx = Bad { } ;\n# 3 \"p.c\"\ny ;\n", "in a system header");
    refused("x = Bad\n#pragma GCC diagnostic ignored \"-Wall\"\n{ } ;\n", "Bad", "a directive line between");
    c.expect(empty_braces_findings(head + "int a = '1;\n", names, system_file).size() == 1U,
             "empty braces, refused: a text that cannot be split");
}

// Record 0084 C9 (written_list_findings): a template argument list of a verified file.  `s.h` is a system file, `l.h` one of
// the chosen library.
void test_written_lists(Checks& c)
{
    using namespace written_name;
    constexpr unsigned tmpl {kTypeTemplate | kOtherEntity | kStdTemplate};
    constexpr unsigned cls {kAcceptedType | kOtherEntity};
    const BracedNames names {
        {"std", kNamespace | kLibraryNamespace},
        {"cerastes", kNamespace | kLibraryNamespace},
        {"app", kNamespace | kProgramNamespace},
        {"vec", tmpl},
        {"pair", tmpl},
        {"tuple", tmpl},
        {"cond", tmpl},
        {"seq", tmpl},
        {"same_v", kOtherTemplate | kConstant | kOtherEntity | kStdTemplate | kStdConstant},
        {"fn", kOtherTemplate | kOtherEntity | kStdTemplate},
        {"less", tmpl | kConstant},
        {"mine", tmpl | kProgramValue},
        {"Global", kTypeTemplate | kFindable | kOtherEntity},
        {"Node", cls},
        // (`<cerastes.h>` has a function of the name)
        {"string", cls | kFunctionName | kCerastesFunction},
        {"Alias", cls},
        {"size_type", cls},
        {"Computed", kOtherType | kOtherEntity},
        {"Mixed", kAcceptedType | kOtherType | kOtherEntity},
        {"Both", cls | kProgramValue},
        {"value", kConstant | kOtherEntity},
        {"N", kProgramValue | kOtherEntity},
        {"old", kExplicitHeader | kOtherEntity},
        {"first", kExplicitMember | kOtherEntity},
        // (a function template is no more than an entity)
        {"count", kOtherEntity},
        {"Limits", kAcceptedType | kVerifiedClass},
        {"Both2", kAcceptedType | kVerifiedClass | kOtherEntity},
        {"T", cls},
        {"U", cls},
        // a template that `std` does not have itself
        {"duration", kTypeTemplate | kOtherEntity},
        // a class template that a class also has as a static member
        {"signedness", tmpl | kConstant},
        {"numeric_limits", tmpl},
        // a type that is a constant of a library class, of `std` and of no namespace
        {"data", cls | kConstant},
        {"in_std", cls | kConstant | kStdConstant},
        {"global", cls | kConstant | kGlobalConstant},
        {"stat", cls | kFunctionName | kGlobalFunction},
        // (a function of a namespace inside a library one, `std::filesystem::status`)
        {"status", cls | kFunctionName},
        {"own", kNamespace | kProgramNamespace},
        // `enum class Shape { circle }; struct circle {};`
        {"Shape", cls},
        {"circle", cls | kScopedEnumerator},
        // a scoped enumerator of a header's enumeration with the name of a class
        {"libe", cls | kLibraryMember},
        // a class template and an alias template of one name, `std::pmr::vector`; an alias template of `std`
        {"wide", tmpl | kAliasTemplate},
        {"remove_t", tmpl | kAliasTemplate},
        {"std::remove_t", kAliasTemplate},
        // traits, and the typedef of one
        {"is_same", tmpl | kTraitTemplate},
        {"is_invocable", tmpl},
        {"conjunction", tmpl},
        {"__and_", tmpl},
        {"true_type", cls | kInstanceName},
        {"type", cls},
        {"value_type", cls},
        // a type that is a member function or a static member of a library class, and one that is a value of the program's
        {"eps", cls | kMemberFunction},
        {"lm", cls | kLibraryMember},
        {"epsm", cls | kProgramValue},
        {"loc", cls | kProgramLocal},
    };
    auto system_file = [](const std::string& name)
    {
        return name == "s.h" || name == "l.h";
    };
    auto library_file = [](const std::string& name)
    {
        return name == "l.h";
    };
    const std::string head {"# 1 \"p.cpp\"\n"};
    auto findings = [&](const std::string& text)
    {
        return written_list_findings(head + text, names, system_file, library_file);
    };
    auto accepted = [&](const std::string& text, const std::string& what)
    {
        const std::vector<ReadingDifference> d {findings(text)};
        c.expect(d.empty(), "written list, accepted: " + what + ": " + text +
                                (d.empty() ? std::string() : " (" + d.front().what + ")"));
    };
    auto refused = [&](const std::string& text, const std::string& at, const std::string& what)
    {
        const std::vector<ReadingDifference> d {findings(text)};
        c.expect(d.size() == 1U && d.front().token == at,
                 "written list, refused: " + what + ": " + text +
                     (d.empty() ? std::string(" (nothing)") : " (" + d.front().token + ")"));
    };
    // (ii): types written out
    for (const std::string list : {"int",
                                   "unsigned long long",
                                   "const char * *",
                                   "int &&",
                                   "Node *",
                                   "struct Node *",
                                   "std :: string",
                                   "std :: string , int",
                                   "int ( const char * )",
                                   "void ( ) noexcept",
                                   "int [ 3 ]",
                                   "char [ ]",
                                   "Node , 3",
                                   "true",
                                   "42 , false",
                                   "typename std :: Alias :: size_type",
                                   "app :: Node",
                                   ":: Node",
                                   "std :: vec < int > :: size_type",
                                   "std :: vec < std :: pair < int , Node > >",
                                   "std :: less < Node * >",
                                   "std :: less < >",
                                   "struct Both",
                                   "int ( app :: Node :: * ) ( int ) const",
                                   "wchar_t , char8_t , bool",
                                   "void ( * ) ( int )",
                                   "int ( & ) [ 3 ]",
                                   "void ( ) const &",
                                   "void ( ) && noexcept",
                                   "int Node :: *",
                                   "int app :: Node :: * const *",
                                   "std :: vec < int > Node :: *",
                                   "int ( * [ 3 ] ) ( int )",
                                   "int ( * ( * ) ( int ) ) [ 3 ]",
                                   "int ( const char * , ... )",
                                   "int ( ... )",
                                   "int ( int count , const char * s )",
                                   "int ( Node & node , T && value )",
                                   "T ( )",
                                   "bool ( T ( ) )",
                                   "struct stat ( )",
                                   "stat * , stat",
                                   "int const * volatile & "})
    {
        accepted("std :: vec < " + list + " > x ;\n", "types written out");
    }
    // (ii): everything else
    for (const std::string list :
         {"decltype ( x )", "sizeof ( int )", "noexcept ( f ( ) )", "void ( ) noexcept ( true )",
          "__is_same ( int , int )", "N", "Both", "value", "Computed", "Mixed", "nothing", "2 + 2", "- 1", "'a'",
          "1 == 1", "int [ N ]", "int [ 1 + 2 ]", "std :: same_v < int , int >", "std :: fn < int >", "std :: vec",
          "std :: cond < N , int , char >", "mine < int >", "std :: less < 0 , int >", "std :: less < true >", "app",
          "Node ... ", "x . y", "f ( )", "typename std :: vec < int > :: value",
          "std :: vec < int > :: template x < int >", "auto", "int = 1", "int & &",
          // (a value made of types alone is no type)
          "( T ( ) )", "( T ( ) ) , int", "T ( ) && U ( )", "bool ( T ( ) & U ( ) )", "bool ( T ( ) && U )  x",
          "( bool ) T ( )", "( std :: vec < T > ( ) )", "int , ( T ( ) )", "* T", "& T", "&& T", "T ( ) x", "T ( ) *",
          "void ( * ) ( int ) x", "T * U", "int ( x y )", "int ( int ( ) x )", "int ( ( T ) )", "int ( T ( ) , )",
          "bool ( stat )", "stat ( )", "int [ 3 ] ( T ( ) ) ( )", "T ( ) noexcept ( true )", "T and U"})
    {
        refused("std :: vec < " + list + " > x ;\n", "vec", "computed");
    }
    refused("std :: vec < std :: vec < int >\n", "vec", "no end of the list");
    accepted("std :: vec < int ;\n", "no `>` before the `;`: a comparison");
    // main's rows: a library constant read as a comparison cannot close the lists around it
    for (
        const std::string text :
        {"std :: pair < short , std :: cond < std :: less < 0 , int , char > > x ;\n",
         "std :: tuple < std :: pair < short , std :: cond < std :: less < 0 , int , char > > , std :: vec < int >> x ;\n",
         "std :: pair < short , std :: cond < std :: less < 0 , int , char > > ( 2 > 1 ) ;\n",
         "std :: tuple < std :: pair < short , std :: cond < std :: less < ( 2 > 1 ) , int , char > > x ;\n",
         "std :: same_v < std :: cond < std :: less < 0 , int , char > , int > > 0 ;\n"})
    {
        c.expect(!findings(text).empty(), "written list, refused: a library constant in a comparison: " + text);
    }
    refused("std :: vec < ( 2 > 1 ) > x ;\n", "vec", "a `>` inside a bracket closes no list outside it");
    // (i): which `<` begin a list
    accepted("vec < N > x ;\n", "a name of a namespace, unqualified without a using");
    refused("using namespace std ;\nvec < N > x ;\n", "vec", "a using-directive");
    refused("using std :: vec ;\nvec < N > x ;\n", "vec", "a using-declaration");
    refused("using app :: a , std :: vec ;\nvec < N > x ;\n", "vec", "a list of using-declarations");
    refused("namespace std { vec < N > x ; }\n", "vec", "a library's namespace that the program opens");
    accepted("namespace app { vec < N > x ; }\n", "the program's own namespace");
    accepted("using vec = int ;\nb = vec < N > x ;\n", "an alias declaration");
    refused("Global < N > x ;\n", "Global", "a template outside every namespace");
    refused("x . template vec < N > ( ) ;\n", "vec", "behind `template`");
    accepted("b = p . vec < n && m > 0 ;\n", "a member");
    refused("s . first < N > ( ) ;\n", "first", "a member of the header's that a list is written on");
    accepted("using namespace std ;\nb = first < n && n > 0 ;\n", "an own name like a member of the header's");
    accepted("using namespace std ;\nb = count < n && n > 0 ;\n", "an own name like a function template");
    accepted("using std :: count ;\nb = count < n && n > 0 ;\n", "a function template through a using-declaration");
    accepted("s . first < unsigned char > ( 3 ) ;\n", "a list of types on a member of the header's");
    accepted("b = Limits :: vec < n && m > 0 ;\n", "a member of the program's class");
    refused("b = Both2 :: vec < n && m > 0 ;\n", "vec", "a qualifier that is more than a class");
    accepted("b = x < n && m > 0 ;\n", "a variable");
    accepted("b = operator < ( a , b ) > 0 ;\n", "an operator's own `<`");
    accepted("for ( i = 0 ; i < n ; ++ i ) { }\n", "no list without a `>`");
    accepted("b = ( std :: vec < n ) ;\n", "no `>` before the bracket that ends the group");
    // finding 1 of Audit X: whatever stands between `namespace` and the name
    for (const std::string open :
         {"namespace [ [ ] ] std", "namespace [ [ maybe_unused ] ] std", "inline namespace std",
          "namespace std :: inline __cxx11", "namespace __attribute__ ( ( x ) ) std"})
    {
        refused(open + " { vec < N > x ; }\n", "vec", "a library's namespace behind other words");
    }
    accepted("namespace X = std ;\nvec < N > x ;\n", "an alias alone");
    refused("namespace X = std ;\nusing namespace X ;\nvec < N > x ;\n", "vec", "a using-directive for an alias");
    accepted("using namespace own ;\nvec < N > x ;\n", "a using-directive for the program's namespace");
    refused("using namespace own :: other ;\nvec < N > x ;\n", "vec", "a using-directive for one that is not known");
    refused("using namespace std :: chrono ;\nduration < N > x ;\n", "duration", "a nested namespace of `std`");
    // a function of `cerastes` hides a type only where the name finds it
    accepted("std :: vec < void ( const std :: string & ) > x ;\n", "behind another namespace");
    accepted("std :: vec < void ( string & ) > x ;\n", "not found unqualified");
    refused("using namespace cerastes ;\nstd :: vec < void ( string & ) > x ;\n", "vec", "found unqualified");
    refused("std :: vec < void ( cerastes :: string & ) > x ;\n", "vec", "behind its own namespace");
    accepted("using namespace cerastes ;\nstd :: vec < struct string > x ;\n", "an elaborated name");
    accepted("std :: vec < void ( status ) > x ;\n", "a function of a nested namespace, not found unqualified");
    refused("using namespace std :: filesystem ;\nstd :: vec < void ( status ) > x ;\n", "vec", "found by a directive");
    refused("std :: vec < void ( std :: filesystem :: status ) > x ;\n", "vec", "behind its namespace");
    // finding 3: a constant that a class has is compared with
    refused("std :: vec < numeric_limits < int > :: signedness < T ( ) , int > x ;\n", "vec", "a member compared");
    accepted("std :: vec < std :: signedness < T > > x ;\n", "the class template in a namespace");
    // finding 4: what `using namespace std;` and a library's constants do not take from the program
    accepted("using namespace std ;\nb = duration < 10 && n > 0 ;\n", "no template of `std` itself");
    accepted("std :: vec < data > x ;\n", "a library's constant of a class");
    accepted("using namespace std ;\nstd :: vec < data > x ;\n", "a library's constant of a class, under a directive");
    accepted("std :: vec < own :: data > x ;\n", "a library's constant behind a namespace of the program's");
    refused("std :: vec < std :: data > x ;\n", "vec", "a library's constant behind a namespace of the library's");
    refused("std :: vec < Node :: data > x ;\n", "vec", "a library's constant behind a class");
    // no type is computed from types: alias templates, traits, and a member that hands on nothing
    for (const std::string list :
         {"std :: remove_t < int >", "app :: wide < int >", "Node :: wide < int >", "std :: is_same < int , int >",
          "std :: conjunction < int >", "std :: is_invocable < int >", "std :: __and_ < int >",
          "std :: vec < int > :: type", "std :: vec < int > :: value_type :: type", "std :: true_type :: type",
          "std :: vec < int > :: type Node :: *", "typename std :: vec < int > :: type ( )"})
    {
        refused("std :: vec < " + list + " > x ;\n", "vec", "a type computed from types");
    }
    for (const std::string list :
         {"std :: wide < int >", "wide < int >", "std :: vec < int > :: value_type", "std :: true_type",
          "std :: true_type :: value_type", "std :: eps", "eps", "std :: lm", "lm", "std :: epsm", "struct epsm",
          "own :: eps", "std :: loc", "Node :: loc", "app :: loc", "std :: vec < int > :: size_type"})
    {
        accepted("std :: vec < " + list + " > x ;\n", "types written out");
    }
    accepted("using namespace std ;\nvec < vec < int > > x ;\n", "a class template of `std` under a directive");
    refused("using namespace std ;\nvec < remove_t < int > > x ;\n", "vec", "an alias template of `std`");
    refused("using namespace std :: pmr ;\nstd :: vec < wide < int > > x ;\n", "vec", "an alias found by a directive");
    refused("namespace std = own ;\nstd :: vec < std :: wide < int > > x ;\n", "vec", "behind an alias `std`");
    for (const std::string list :
         {"Node :: eps ( )", "std :: vec < int > :: eps", "Node :: lm", "epsm", "app :: epsm", "void ( epsm & )"})
    {
        refused("std :: vec < " + list + " > x ;\n", "vec", "a type that is a value too");
    }
    // a local or a parameter counts where one can be seen: in a function, and behind the `(` of a declaration
    for (const std::string before :
         {"int g ( ) { ", "int g ( int loc , int k = sizeof ( ", "auto g ( int loc ) -> decltype ( ", "struct s { ",
          "auto l = [ ] ( int loc ) { ", "namespace [ [ x ] ] p { ", "extern { ", "namespace p <% ",
          "int g ( int loc ) <% ", "s :: s ( int loc ) : a { 1 } , b ( ", "s :: s ( int loc ) : a { 1 } , B < ",
          "int g ( int loc ) try { } catch ( ... ) { ", "auto g ( int loc ) -> A < int { 2 } > :: ",
          "auto g ( int loc ) -> A requires requires { 1 ; } and ", "int g ( int loc ) requires C < int { } or ",
          "int g ( int loc , int k = int { 1 } bitand ", "int g ( int loc , int k = A { 1 } [ 0 ] + "})
    {
        refused(before + "std :: vec < loc > x ;\n", "vec", "a local or a parameter can be seen");
    }
    for (const std::string before :
         {"", "int g ( int loc ) ; ", "int g ( int loc ) { return 0 ; } ", "int g ( struct s * loc ) ; ",
          "namespace p { int g ( int loc ) ; ", "inline namespace p :: q { ", "extern \"C\" { ",
          "extern \"C++\" { namespace p { void g ( int loc ) { } ", "s :: s ( int loc ) : a { 1 } { } ",
          "struct s { int m ( int loc ) { return 0 ; } } ; ", "int g ( int loc ) { return 0 ; } [ [ x ] ] ",
          "int g ( int loc ) { return 0 ; } :: s "})
    {
        accepted(before + "std :: vec < loc > x ;\n", "no local or parameter can be seen");
    }
    // a scoped enumerator: found behind `::`, in the enumeration's braces and through a `using`
    for (const std::string before :
         {"", "enum class Shape { circle } ; ", "using circle = int ; ", "using Shape :: square ; "})
    {
        accepted(before + "std :: vec < circle > x ;\n", "a scoped enumerator, not found unqualified");
    }
    for (const std::string before :
         {"enum class Shape { circle , n = sizeof ( ", "int g ( ) { ", "using enum Shape ; ", "using enum Alias ; ",
          "struct s { using app :: Shape :: circle ; } ; ", "using Shape :: square , Shape :: circle ; ",
          "using Shape :: circle __attribute__ ( ( unused ) ) ; ", "using Shape :: circle [ [ x ] ] ; "})
    {
        refused(before + "std :: vec < circle > x ;\n", "vec", "a scoped enumerator that can be found");
    }
    refused("std :: vec < Shape :: circle > x ;\n", "vec", "a scoped enumerator behind its enumeration");
    refused("std :: vec < :: circle > x ;\n", "vec", "a scoped enumerator behind `::`");
    // a `;`, `=` or `,` inside brackets ends and parts nothing in a using-declaration
    for (const std::string before : {"using decltype ( f ( C { . k = 1 } ) ) :: square , app :: vec ; ",
                                     "using decltype ( f ( <% . k = 1 %> ) ) :: square , app :: vec ; ",
                                     "using decltype ( f ( [ ] { g ( ) ; } ) ) :: square , app :: vec ; ",
                                     "using A < x = 1 > :: square , app :: vec ; "})
    {
        refused(before + "vec < Computed > x ;\n", "vec", "a name of a using-declaration");
    }
    refused("using decltype ( f ( C { . k = 1 } ) ) :: circle ;\nstd :: vec < circle > x ;\n", "vec",
            "a scoped enumerator behind a bracketed `=`");
    for (const std::string before :
         {"using x = decltype ( C { . k = 1 } ) ; ", "using x [ [ a :: b ] ] = app :: vec ; "})
    {
        accepted(before + "vec < Computed > x ;\n", "an alias");
    }
    accepted("std :: vec < libe > x ;\n", "a scoped enumerator of a header, not found unqualified");
    refused("using lib :: E :: libe ;\nstd :: vec < libe > x ;\n", "vec", "a header's enumerator through a `using`");
    // a verified file declares something in a library's namespace: its names are found unqualified
    {
        BracedNames scoped {names};
        scoped[""] = kLibraryScope;
        const std::string text {"struct std :: s { vec < Computed > a ; } ;\n"};
        accepted(text, "no entity of the program in a library namespace");
        c.expect(written_list_findings(head + text, scoped, system_file, library_file).size() == 1U,
                 "written list, refused: an entity of the program in a library namespace: " + text);
    }
    refused("using namespace std ;\nstd :: vec < in_std > x ;\n", "vec", "a constant of `std`");
    accepted("std :: vec < in_std > x ;\n", "a constant of `std`, not found unqualified");
    refused("std :: vec < global > x ;\n", "vec", "a constant of no namespace");
    refused("using enum std :: errc ;\nstd :: vec < data > x ;\n", "vec", "a using-enum-declaration");
    // (iii)
    accepted("static_assert ( std :: same_v < decltype ( x ) , int > , \"m\" ) ;\n", "in a static_assert");
    refused("static_assert ( 1 , \"m\" ) ; std :: vec < decltype ( x ) > y ;\n", "vec", "behind a static_assert");
    // (iv)
    refused("r == cerastes :: old < int > ( n )\n", "old", "a list on a function template of the header");
    refused("using cerastes :: old ;\nold < int > ( n ) ;\n", "old", "through a using-declaration");
    accepted("b = cerastes :: old ( n ) ;\n", "no list");
    // (without an instance of the header's member template that a list was written on there is no such list)
    {
        const BracedNames plain {{"first", kOtherTemplate | kOtherEntity}, {"size", kOtherTemplate | kOtherEntity}};
        for (const std::string text : {"b = p . first < n && m > 0 ;\n", "b = q -> size < n && n > 1 ;\n"})
        {
            c.expect(written_list_findings(head + text, plain, system_file, library_file).empty(),
                     "written list, accepted: a member named like one of the header's: " + text);
        }
    }
    // files and errors
    accepted("# 1 \"s.h\"\nstd :: vec < N > x ;\n", "in a system header");
    accepted("# 1 \"l.h\"\nusing namespace std ;\n# 2 \"p.cpp\"\nvec < N > x ;\n", "a using-directive of the library");
    refused("# 1 \"s.h\"\nusing namespace std ;\n# 2 \"p.cpp\"\nvec < N > x ;\n", "vec", "one of another header");
    c.expect(findings("int a = '1;\n").size() == 1U, "written list, refused: a text that cannot be split");
    {
        const TwoReadings none;
        c.expect(none.check_written_lists(system_file, library_file, nullptr).exit_code == 3,
                 "written list, a tool failure: the names are missing");
        c.expect(none.check_written_lists(system_file, library_file, &names).exit_code == 3,
                 "written list, a tool failure: the reading is missing");
    }
}

// The front end's output shows every token boundary that a macro expansion makes (--separate_pp_tokens), and tokenize takes it
// there: each pair of spellings, both from expansions (`ID(T1)ID(T2)`) and one followed by source text (`ID(T1)y`), comes out
// of the front end as the two tokens.
void test_reading_tokens(Checks& c, bool cplusplus)
{
    std::vector<std::string> spellings {
        "a",   "\xc3\xa9", "a\xc3\xa9", "\\u00e9", "a\\u00e9", "$x",     "_",       "sizeof", "R",    "L",
        "u",   "U",        "u8",        "0",       "1",        "1.",     ".5",      "0x1p",   "1e+3", "1'000",
        "'c'", "L'c'",     "u'c'",      "u8'c'",   "\"s\"",    "L\"s\"", "u8\"s\"", "(",      ")",    "[",
        "]",   "{",        "}",         ";",       ",",        ".",      "->",      "++",     "--",   "&",
        "*",   "+",        "-",         "~",       "!",        "/",      "%",       "<<",     ">>",   "<",
        ">",   "<=",       ">=",        "==",      "!=",       "^",      "|",       "&&",     "||",   "?",
        ":",   "::",       "...",       "=",       "*=",       "/=",     "%=",      "+=",     "-=",   "<<=",
        ">>=", "&=",       "^=",        "|=",      "#",        "<:",     ":>",      "<%",     "%>",   "%:"};
    if (cplusplus)
    {
        spellings.insert(spellings.end(), {"->*", ".*", "<=>", "R\"(s)\"", "\"s\"_x", "'c'_x", "\"s\"sv"});
    }
    std::string source {"#define ID(x) x\n"};
    for (size_t i {0U}; i < spellings.size(); ++i)
    {
        source += "#define T" + std::to_string(i) + " " + spellings[i] + "\n";
    }
    std::vector<std::string> expected;
    std::vector<std::string> lines; // for the message: the spellings of each line
    for (size_t i {0U}; i < spellings.size(); ++i)
    {
        for (size_t j {0U}; j < spellings.size(); ++j)
        {
            const std::string first {"T" + std::to_string(i)};
            source += ";ID(" + first + ")ID(T" + std::to_string(j) + ");\n";
            source += ";ID(" + first + ")" + spellings[j] + ";\n";
            for (int form {0}; form < 2; ++form)
            {
                expected.insert(expected.end(), {";", spellings[i], spellings[j], ";"});
                lines.push_back("`" + spellings[i] + "` then `" + spellings[j] + "`" +
                                (form == 0 ? "" : " in the source"));
            }
        }
    }
    const std::string what {std::string("two readings: the tokens of the front end's output in ") +
                            (cplusplus ? "C++" : "C")};
    char dir[] {"/tmp/cerastes-selftest-XXXXXX"};
    if (::mkdtemp(dir) == nullptr)
    {
        c.expect(false, what + " (no temporary directory)");
        return;
    }
    const std::string file {std::string(dir) + (cplusplus ? "/pairs.cpp" : "/pairs.c")};
    std::ofstream(file, std::ios::binary) << source;
    {
        TwoReadings readings;
        std::string why;
        const std::vector<std::string> edg {"cerastes", std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION,
                                            cplusplus ? "--c++20" : "--c23", file};
        const bool started {readings.start(edg, {}, file, cplusplus, "", why)};
        const ReadingsResult r {started ? readings.finish(
                                              [](const std::string&)
                                              {
                                                  return true;
                                              })
                                        : ReadingsResult {3, why}};
        const std::optional<std::string> output {readings.output(/*erased=*/true)};
        std::optional<std::vector<std::string>> tokens {output ? reading_tokens(*output, cplusplus) : std::nullopt};
        // the front end writes a name that stands in a replacement list with universal character names: one spelling for both
        auto by_code_points = [](std::vector<std::string>& v)
        {
            for (std::string& token : v)
            {
                for (size_t at {token.find("\xc3\xa9")}; at != std::string::npos; at = token.find("\xc3\xa9", at))
                {
                    token.replace(at, 2U, "\\u00e9");
                }
            }
        };
        by_code_points(expected);
        if (tokens)
        {
            by_code_points(*tokens);
        }
        std::string problem {r.exit_code == 0 ? std::string() : r.err};
        if (problem.empty() && !tokens)
        {
            problem = "the output cannot be split";
        }
        if (problem.empty() && *tokens != expected)
        {
            size_t k {0U};
            while (k < tokens->size() && k < expected.size() && (*tokens)[k] == expected[k])
            {
                ++k;
            }
            problem = "first difference at " + (k / 4U < lines.size() ? lines[k / 4U] : std::string("the end")) +
                      ": `" + (k < tokens->size() ? (*tokens)[k] : std::string()) + "`";
        }
        c.expect(problem.empty(), what + (problem.empty() ? std::string() : " (" + problem + ")"));
    }
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
}

// The directive lines that the front end's reading of a text has, as `line-last_line name(words)`, joined by `; ` (record 0076
// item 25)
std::string directives_of(const std::string& text, bool cplusplus)
{
    std::vector<std::vector<PpDirective>> readings;
    std::string why;
    if (!pp_directives(text, cplusplus, readings, why))
    {
        return "unreadable: " + why;
    }
    std::string out;
    for (const PpDirective& d : readings.front())
    {
        out +=
            (out.empty() ? "" : "; ") + std::to_string(d.line) + "-" + std::to_string(d.last_line) + " " + d.name + "(";
        for (std::size_t k {0U}; k < d.words.size(); ++k)
        {
            out += (k == 0U ? "" : " ") + d.words[k];
        }
        out += ")";
    }
    return out;
}

void test_pp_directives(Checks& c)
{
    auto reads = [&](const std::string& text, const std::string& want, const std::string& what, bool cplusplus = false)
    {
        const std::string got {directives_of(text, cplusplus)};
        c.expect(got == want, "directive lines, " + what + ": " + got);
    };
    // the spellings of `#define` that the preprocessor reads alike
    reads("#define LIM\\\nIT 3\n", "1-2 define(LIMIT 3)", "a splice inside the name");
    reads("%:define LIMIT 3\n", "1-1 define(LIMIT 3)", "a digraph");
    reads("/* c */ # /* c */ define /* c */ LIMIT 3\n", "1-1 define(LIMIT 3)", "comments around the words");
    reads("#def\\\nine LIMIT 3\n", "1-2 define(LIMIT 3)", "a splice inside `define`");
    reads("/* c\n*/ #define LIMIT 3\n", "2-2 define(LIMIT 3)", "after a comment that began a line earlier");
    reads("#define \\u0041B 3\n", "1-1 define(AB 3)", "a universal character name in the name");
    reads("#define A(x) x /* c\n */ + 1\nint a;\n", "1-1 define(A ( x ) x + 1)", "a comment over two lines");
    reads("#define A 1 // c \\\n d\nint a;\n", "1-2 define(A 1)", "a line comment that goes on");
    // lines that are no directive
    reads("/*\n#define N 3\n*/\nint a;\n", "", "in a comment");
    reads("const char* s = R\"(\n#define N 3\n)\";\n", "", "in a raw string", true);
    reads("int a = 1 # 2;\n## x\n", "", "a `#` inside a line, a paste at its start");
    // every other directive line, wherever it stands
    reads("#if 0\n#define N 3\n#endif\n", "1-1 if(0); 2-2 define(N 3); 3-3 endif()", "in a skipped group");
    reads("F(1,\n#define N 3\n2)\n", "2-2 define(N 3)", "in a macro's arguments");
    reads("# 1 \"x\"\n#\n  %: \n", "1-1 1(\"x\"); 2-2 (); 3-3 ()", "a line marker and the null directive");
    reads("#include <a/*b>\nint x;\n#include <stdio.h> /* c */\n", "1-1 include(<a/*b>); 3-3 include(<stdio.h>)",
          "a header name opens no comment");
    reads("#include HDR\n#include_next \"a.h\"\n#import <b>\n",
          "1-1 include(HDR); 2-2 include_next(\"a.h\"); 3-3 import(<b>)", "the other includes");
    reads("#if __has_include(<a/*b>)\n#endif\nint x;\n", "1-1 if(__has_include ( <a/*b> )); 2-2 endif()",
          "a header name of `__has_include`");
    reads("#pragma once\n#pragma GCC diagnostic ignored \"-Wx\"\n",
          "1-1 pragma(once); 2-2 pragma(GCC diagnostic ignored \"-Wx\")", "the accepted pragmas");

    // S18's Audit H, B1: the lines of a directive are the narrowest reading, whatever a literal looks like.  A `/*` that a
    // misread literal shows never widens them, and the directives after it are listed
    const std::string rest {"DROP(\n#include \"hc.h\"\n) // */\n"};
    reads("#define U 0'$ /* '\n" + rest, "1-1 define(U 0 '$ /* '); 3-3 include(\"hc.h\")", "`0'$ /*` on a `#define`");
    reads("#if 0\n#elif 1 0'$ /* '\n#endif\n" + rest,
          "1-1 if(0); 2-2 elif(1 0 '$ /* '); 3-3 endif(); 5-5 include(\"hc.h\")", "`0'$ /*` on a skipped `#elif`");
    reads("#if 1 0'$ /* '\n#endif\n" + rest, "1-1 if(1 0 '$ /* '); 2-2 endif(); 4-4 include(\"hc.h\")",
          "`0'$ /*` on an `#if`");
    reads("#define U R\"(\" /* )\"\n" + rest, "1-1 define(U R\"(\" /* )\"); 3-3 include(\"hc.h\")",
          "a raw string on a `#define`", true);
    reads("#if 0\n#elif 1 R\"(\" /* )\"\n#endif\n" + rest,
          "1-1 if(0); 2-2 elif(1 R\"(\" /* )\"); 3-3 endif(); 5-5 include(\"hc.h\")",
          "a raw string on a skipped `#elif`", true);
    reads("#if 1 R\"(\" /* )\"\n#endif\n" + rest, "1-1 if(1 R\"(\" /* )\"); 2-2 endif(); 4-4 include(\"hc.h\")",
          "a raw string on an `#if`", true);
    reads("#if A && \\\n B\n", "1-2 if(A & & B)", "a splice");
    reads("#if A && \\\r\n B\r\n", "1-2 if(A & & B)", "a splice before a CR LF");
    reads("#if A && \\ \n B\n", "1-1 if(A & & B)", "a backslash that a blank follows");
    reads("#if A /* c\n */ && B\n", "1-1 if(A & & B)", "a comment over lines in an `#if`");

    // the lines that only the look-up of the `#include` line and of a macro's name use
    auto first = [&](const std::string& text)
    {
        std::vector<std::vector<PpDirective>> readings;
        std::string why;
        pp_directives(text, false, readings, why);
        return readings.empty() || readings.front().empty() ? PpDirective {} : readings.front().front();
    };
    c.eq(first("#include \"a.h\" // c \\\n d\n").include_end_line, 2UL, "include lines: a line comment that goes on");
    c.eq(first("# /* c\n */ include \"a.h\"\nint x;\n").include_end_line, 2UL,
         "include lines: a comment before `include`");
    c.eq(first("#include \\ \n\"a.h\"\n").include_end_line, 2UL, "include lines: a backslash that a blank follows");
    c.eq(first("#include <a/*b>\nint x;\n").include_end_line, 1UL, "include lines: a header name opens no comment");
    c.eq(first("# /* c\n */ include HDR\n").include_end_line, 1UL, "include lines: a computed include is narrow");
    c.eq(first("#include \"a.h\" x /* c\n */\n").include_end_line, 1UL, "include lines: something behind the name");
    c.eq(first("#define /* c\n */ N 3\n").name_line, 2UL, "the line of a macro's name");
    c.expect(first("#pragma once /* c\n */\n").line_words == first("#pragma once /* c\n */\n").words,
             "a pragma's words on its lines: a comment behind them");
    c.expect(first("#pragma /* c\n */ once\n").line_words != first("#pragma /* c\n */ once\n").words,
             "a pragma's words on its lines: a comment before them");
}

// Record 0076 item 25 in the driver's check, end to end: what stands above the last include, and N2 (i), a macro call there, which
// is exempt only on the lines of an `#if`, `#elif` or `#include` by the narrowest reading
void test_includes_first(Checks& c)
{
    char dir[] {"/tmp/cerastes-selftest-XXXXXX"};
    if (::mkdtemp(dir) == nullptr)
    {
        c.expect(false, "includes first: no temporary directory");
        return;
    }
    const std::string primary {std::string(dir) + "/p.cpp"};
    const std::string header {std::string(dir) + "/hc.h"};
    std::ofstream(header) << "int x;\n";
    const std::string output {"# 1 \"" + primary + "\"\n# 1 \"" + header + "\"\nint x;\n"};
    // `text` with its header brought in by the include that ends on line `include`, and its one macro call (none where `call` is 0);
    // the result is the exit code and the lines that are reported
    auto judged = [&](const std::string& text, unsigned long include, unsigned long call, unsigned long end,
                      bool cplusplus, const std::vector<IncludeMacroLine>& macros = {})
    {
        std::ofstream(primary, std::ios::binary) << text;
        IncludeFacts facts;
        facts.collected = true;
        facts.primary = primary;
        facts.files.push_back({header, true, include, std::string()});
        facts.primary_macros = macros;
        if (call != 0U)
        {
            facts.primary_uses.push_back({call, end, true});
        }
        const ReadingsResult r {check_includes_first(
            facts, output + "# " + std::to_string(include + 1UL) + " \"" + primary + "\"\n", primary, {}, cplusplus)};
        std::string out {std::to_string(r.exit_code)};
        for (std::size_t at {r.err.find("\", line ")}; at != std::string::npos; at = r.err.find("\", line ", at + 1U))
        {
            out += " L" + std::to_string(std::stoul(r.err.substr(at + 8U)));
        }
        return out;
    };
    auto is = [&](const std::string& got, const std::string& want, const std::string& what)
    {
        c.expect(got == want, "includes first, " + what + ": " + got);
    };
    const std::string tail {"DROP(\n#include \"hc.h\"\n) // */\n#include \"hc.h\"\n"};
    is(judged("#define DROP(x)\n#define U R\"(\" /* )\"\n" + tail, 6UL, 3UL, 5UL, true), "2 L3",
       "a macro call behind a raw string that looks like a comment (C++)");
    is(judged("#define DROP(x)\n#define U 0'$ /* '\n" + tail, 6UL, 3UL, 5UL, false), "2 L4",
       "a macro call behind `0'$ /*`, whose readings differ");

    // Re-read H-R: a reading that no compiler has makes a false include entry that holds the include's line
    const std::string bogus {"#define U 0'$' /* '\n# /*/\n"};
    const std::string last {"# /* x */ include \"hc.h\"\n"};
    for (const bool cplusplus : {false, true})
    {
        is(judged(bogus + "#define N 4\n" + last, 4UL, 0UL, 0UL, cplusplus), "2 L2",
           "a `#define` behind a false include entry");
        is(judged(bogus + "#undef N\n" + last, 4UL, 0UL, 0UL, cplusplus), "2 L2",
           "an `#undef` behind a false include entry");
        is(judged("#define DROP(x)\n" + bogus + "DROP(\n" + last + ")\n", 5UL, 4UL, 6UL, cplusplus), "2 L3",
           "`DROP(` behind a false include entry");
    }
    is(judged("#include \"hc.h\"\n#define U 0'$ /* '\n#define V 1\n// */\n", 1UL, 0UL, 0UL, false), "0",
       "readings that differ below the include only");

    // literals that every reading has alike
    const std::string literals {"#define BIG 1'000'000\n#if 0\n#error don't\n#endif\n// it's\n/* can't \" */\n"
                                "#define Q '\\''\n#define R '\"'\n#include \"hc.h\"\n"};
    is(judged(literals, 9UL, 0UL, 0UL, true), "0", "digit separators, apostrophes and quotes (C++)");
    is(judged(literals, 9UL, 0UL, 0UL, false), "0", "digit separators, apostrophes and quotes (C)");

    is(judged("#define A(x) x\n#if A(1)\n#endif\n#include \"hc.h\"\n", 4UL, 2UL, 2UL, true), "0",
       "a macro call that an `#if` evaluates");
    is(judged("#define A(x) x\n#if 0\n#elif A(1)\n#endif\n#include \"hc.h\"\n", 5UL, 3UL, 3UL, true), "0",
       "a macro call that an `#elif` evaluates");
    is(judged("#define A(x) x\n#if 1 && \\\n A(1)\n#endif\n#include \"hc.h\"\n", 5UL, 3UL, 3UL, true), "0",
       "a macro call on a spliced line of an `#if`");
    is(judged("#define A(x) x\n#if 1 /* c\n */ && A(1)\n#endif\n#include \"hc.h\"\n", 5UL, 3UL, 3UL, true), "2 L3",
       "a macro call behind a comment over the lines of an `#if`");
    is(judged("#define A(x) x\nA(1)\n#include \"hc.h\"\n", 3UL, 2UL, 2UL, true), "2 L2", "a macro call in the text");
    is(judged("#define A(x) x\n#define B A(1)\n#include \"hc.h\"\n", 3UL, 2UL, 2UL, true), "2 L2",
       "a macro call on a `#define` line");
    is(judged("#pragma pack(1)\n# /* c\n */ include \"hc.h\"\n", 3UL, 0UL, 0UL, true), "2 L1",
       "a directive above an include that goes over lines");
    is(judged("#include \"hc.h\" \\\n \\\n\n", 2UL, 0UL, 0UL, false), "2 L1",
       "an include whose lines the scan and the front end count differently");
    // the cross-check: every `#define` and `#undef` of the front end by line, kind and name
    const std::string defines {"#define ZQ 1\n#include \"hc.h\"\n"};
    is(judged(defines, 2UL, 0UL, 0UL, false, {{1UL, "ZQ", false}}), "0", "the scan reads the `#define` of the records");
    is(judged(defines, 2UL, 0UL, 0UL, false, {{1UL, "ZR", false}}), "3", "another name than the records'");
    is(judged(defines, 2UL, 0UL, 0UL, false, {{1UL, "ZQ", true}}), "3", "another kind than the records'");
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
}

// What the annotated reading shows of the includes (record 0076 items 25 and 26): `p.c` is the primary file, `*.h` a user header and
// `s` a protected file
void test_include_stream(Checks& c)
{
    auto kind = [](const std::string& name) -> std::optional<IncludeKind>
    {
        if (name == "p.c")
        {
            return IncludeKind::primary;
        }
        if (name == "s")
        {
            return IncludeKind::protected_file;
        }
        if (name.size() > 2U && name.compare(name.size() - 2U, 2U, ".h") == 0)
        {
            return IncludeKind::user_header;
        }
        return std::nullopt;
    };
    const std::string p {"# 1 \"p.c\"\n"};
    // `header` entered from line 1 of p.c, `rest` behind it
    auto at_two = [&](const std::string& header, const std::string& rest)
    {
        return p + "# 1 \"a.h\"\n" + header + "# 2 \"p.c\"\n" + rest;
    };
    auto read = [&](const std::string& text)
    {
        const std::optional<IncludeStream> s {include_stream(text, false, kind)};
        if (!s)
        {
            return std::string("none");
        }
        std::string out {"return " + std::to_string(s->return_line) + " own " + std::to_string(s->own_line)};
        out += s->unfinished ? " unfinished" : "";
        out += s->continued ? " continued" : "";
        for (const std::string& f : s->hash_files)
        {
            out += " #" + f;
        }
        return out;
    };
    auto is = [&](const std::string& text, const std::string& want, const std::string& what)
    {
        const std::string got {read(text)};
        c.expect(got == want, "include stream, " + what + ": " + got);
    };
    is(p + "int x;\n", "return 0 own 0", "no include");
    is(p + "# 1 \"s\"\nint y;\n# 2 \"p.c\"\nint x;\n", "return 0 own 0", "a protected file only");
    is(at_two("int y;\n", "int x;\n"), "return 2 own 0", "a header, then own text");
    is(p + "int x;\n# 1 \"a.h\"\nint y;\n# 3 \"p.c\"\n", "return 3 own 1", "own text above");
    is(p + "# 1 \"s\"\n# 1 \"a.h\"\nint y;\n# 2 \"s\"\nint z;\n# 2 \"p.c\"\n", "return 2 own 0",
       "a user header through a protected one");
    is(at_two("", ""), "return 2 own 0", "an empty header");
    is(at_two("#pragma x\nint y;\n#pragma y\n", ""), "return 2 own 0", "pragma lines end nothing");
    // item 26, N3: a header ends what it begins
    is(at_two("int y =\n", "3;\n"), "return 2 own 0 unfinished", "no `;` at the header's end");
    is(at_two("int y[\n", "3];\n"), "return 2 own 0 unfinished", "an open bracket");
    is(at_two("void f(int x);\n)\n;\n", ""), "return 2 own 0 unfinished", "a bracket too many");
    is(at_two("struct s <% int a;\n", "%>;\n"), "return 2 own 0 unfinished", "an open digraph");
    is(at_two("struct s <% int a[ } ;\n", ""), "return 2 own 0 unfinished", "brackets crossed");
    is(at_two("namespace n <% int a; %>\n", ""), "return 2 own 0", "a `%>` at the end of the unit");
    is(at_two("void f() { }\n", "int x;\n"), "return 2 own 0", "`}` then a name");
    is(at_two("void f() { }\n", "[[gnu::unused]] int x;\n"), "return 2 own 0", "`}` then `[[`");
    is(at_two("void f() { }\n", ""), "return 2 own 0", "`}` then nothing");
    for (const char* rest :
         {";\n", "* x;\n", "+ 2;\n", ".a;\n", "::x = 1;\n", "[1];\n", "and 1;\n", "(1);\n", "\"s\";\n"})
    {
        is(at_two("int n = sizeof (char){ 0 }\n", rest), "return 2 own 0 continued", std::string("`}` then ") + rest);
    }
    // N2: a `#` inside a line is where a marker went that a call over the end of a file put there
    is(p + "# 1 \"a.h\"\nint cap ( void ) # 2 \"p.c\"\nint x;\n", "return 0 own 0 #a.h", "a marker inside a line");
    is(p + "# 1 \"a.h\"\nint y;\n# 2 \"p.c\"\nint x # y;\n", "return 0 own 0 #p.c", "a `#` in the primary file");
    // markers that cannot be followed
    is(p + "# 1 \"a.h\"\nint y;\n", "none", "a file never left");
    is(p + "# 5 \"a.h\"\nint y;\n", "none", "a return to a file not entered");
    is(p + "# 1 \"b.x\"\n# 2 \"p.c\"\n", "none", "a file that `kind` knows not");
}

// ---- 0083 items 1 and 2: the table of C++ libraries and --stdlib= ----------------------------------------

void test_cxx_libraries(Checks& c)
{
    using cxx::Choice;
    using cxx::Library;
    // Tables of fixed rows: one with libc++ only (macOS), one with three values.
    const std::vector<Library> one {{"libc++", "libc++", 21, {"/a/v1"}, {"/a/v1", "/usr/include"}}};
    const std::vector<Library> three {one.front(),
                                      {"libstdc++", "libstdc++", 16, {"/a/16"}, {"/a/16", "/usr/include"}},
                                      {"libstdc++-15", "libstdc++", 15, {"/a/15"}, {"/a/15", "/usr/include"}}};
    auto refuses = [&c](const std::vector<std::string>& given, bool c_mode, const std::vector<Library>& table,
                        const std::string& text, const std::string& what)
    {
        const Choice r {cxx::choose_library(given, c_mode, table)};
        c.expect(r.library == nullptr && r.refusal.find(text) != std::string::npos, "--stdlib= refused: " + what);
    };
    // Record 0083 item 5: a library whose headers say another version than the table's row is an internal error; the comparison
    c.expect(says_major_version("#define _GLIBCXX_RELEASE 16", "_GLIBCXX_RELEASE", 16) &&
                 says_major_version("#define _LIBCPP_VERSION 210108\n", "_LIBCPP_VERSION", 21),
             "the version macro says the row's major version");
    c.expect(!says_major_version("#define _GLIBCXX_RELEASE 15", "_GLIBCXX_RELEASE", 16) &&
                 !says_major_version("#define _LIBCPP_VERSION 220000", "_LIBCPP_VERSION", 21) &&
                 !says_major_version("#define _GLIBCXX_RELEASE (16)", "_GLIBCXX_RELEASE", 16) &&
                 !says_major_version("#define _GLIBCXX_RELEASE", "_GLIBCXX_RELEASE", 0),
             "another version, or a list that is no number, is not it");
    refuses({"libc++", "libc++"}, false, three, "given twice", "twice, the same value");
    refuses({"libstdc++", "libc++"}, false, three, "given twice", "twice, two values");
    refuses({"libc++"}, true, three, "for C++ programs only", "a C program");
    refuses({"libstdc++"}, true, one, "for C++ programs only", "a C program, a library without a row");
    const std::string list {"installed: libc++, libstdc++, libstdc++-15 (default libc++"};
    refuses({"msvc"}, false, three, list, "another word");
    refuses({""}, false, three, list, "no value");
    refuses({"libstdc++-99"}, false, three, list, "a version without a row");
    refuses({"libc++-21"}, false, three, list, "a version of libc++");
    refuses({"libstdc++"}, false, one, "installed: libc++ (default libc++", "libstdc++ on macOS");
    refuses({"libstdc++-16"}, false, one, "installed: libc++ (default libc++", "a libstdc++ version on macOS");

    const Choice none {cxx::choose_library({}, false, three)};
    c.expect(none.refusal.empty() && none.library == &three.front(), "without --stdlib= the first row is read");
    c.expect(cxx::choose_library({}, true, three).refusal.empty(), "without --stdlib= a C program is accepted");
    for (const Library& l : three)
    {
        const Choice r {cxx::choose_library({l.value}, false, three)};
        c.expect(r.refusal.empty() && r.library == &l, "--stdlib=" + l.value + " reads its row");
    }
    c.eq(cxx::system_includes_of(false, three[1U], {"/usr/include"}), three[1U].sys_includes,
         "the C++ search list is the chosen row's");
    c.eq(cxx::system_includes_of(true, three[1U], {"/c"}), std::vector<std::string> {"/c"},
         "the C search list does not follow the row");
    c.eq(cxx::versions_line(three, /*mark_missing=*/false),
         std::string("C++ libraries (--stdlib=): libc++ (libc++ 21, default), libstdc++ (libstdc++ 16), "
                     "libstdc++-15 (libstdc++ 15)"),
         "the line of --version");

    // The compiled table of this installation.
    std::vector<std::string> c_list;
    {
        std::istringstream in(CERASTES_TOOL_C_SYS_INCLUDES);
        for (std::string d; std::getline(in, d, ':');)
        {
            if (!d.empty())
            {
                c_list.push_back(d);
            }
        }
    }
    const std::vector<Library>& table {cxx::libraries()};
#if defined(__APPLE__)
    const std::string by_platform {"libc++"};
#else
    const std::string by_platform {"libstdc++"};
#endif
    c.expect(!table.empty() && table.front().value == by_platform,
             "the default row is libstdc++ on Linux and libc++ on macOS (decision 0083 item 2)");
    std::vector<std::string> values;
    for (const Library& l : table)
    {
        const std::string what {"the row " + l.value};
        const Choice r {cxx::choose_library({l.value}, false, table)};
        c.expect(r.refusal.empty() && r.library == &l, what + ": --stdlib= chooses it");
        c.expect(std::find(values.begin(), values.end(), l.value) == values.end(), what + ": the value stands once");
        values.push_back(l.value);
        c.expect(l.major > 0 && (l.name == "libc++" || l.name == "libstdc++") && l.value.rfind(l.name, 0U) == 0U,
                 what + ": name and major");
        std::vector<std::string> whole {l.directories};
        whole.insert(whole.end(), c_list.begin(), c_list.end());
        c.expect(!l.directories.empty() && l.sys_includes == whole, what + ": its directories, then the C list");
        if (l.directories.empty())
        {
            continue;
        }
        const std::string header {l.directories.front() + "/cstddef"};
        const std::vector<std::string> dirs {system_directories(l.sys_includes, {}, {})};
        c.expect(fs::exists(header) && is_system_file(dirs, "", header),
                 what + ": its <cstddef> is a system file of a run that reads it");
    }
    // The system directories follow the row: the libc++ headers are not system files of a run that reads libstdc++.
    for (const Library& a : table)
    {
        for (const Library& b : table)
        {
            if (a.name == "libc++" && b.name == "libstdc++" && !a.directories.empty())
            {
                const std::vector<std::string> dirs {system_directories(b.sys_includes, {}, {})};
                c.expect(!is_system_file(dirs, "", a.directories.front() + "/cstddef"),
                         "the system directories follow the row: libc++'s <cstddef> under " + b.value);
            }
        }
    }
}

// ---- 0083 item 5: the rows the back end reads, the success line's clause, and -I ------------------------------

void test_cxx_library_rows(Checks& c)
{
    using cxx::Library;
    std::error_code ec;
    fs::path tmp {fs::temp_directory_path(ec)};
    std::string templ {(tmp / "cerastes-selftest-XXXXXX").string()};
    std::vector<char> buf(templ.begin(), templ.end());
    buf.push_back('\0');
    if (::mkdtemp(buf.data()) == nullptr)
    {
        c.expect(false, "cannot create a temporary directory");
        return;
    }
    const fs::path base {canonical_path(buf.data())};
    struct Cleanup
    {
        fs::path p;
        ~Cleanup()
        {
            std::error_code e;
            fs::remove_all(p, e);
        }
    } cleanup {base};

    touch(base / "c++/16/cstddef");
    touch(base / "c++/16/bits/a.h");
    touch(base / "c++/15/cstddef");
    touch(base / "c++x/cstddef");
    touch(base / "libcxx/v1/cstddef");
    fs::create_directory_symlink("c++/16", base / "link16");
    fs::create_directory_symlink("c++", base / "linkup");

    const std::string v1 {(base / "libcxx/v1").string()};
    const std::string s16 {(base / "c++/16").string()};
    const std::string s15 {(base / "c++/15").string()};
    // Linux's table and macOS's, the default first: two values of the first name one installation.
    const std::vector<Library> linux_table {{"libstdc++", "libstdc++", 16, {s16}, {s16, "/usr/include"}},
                                            {"libc++", "libc++", 21, {v1}, {v1, "/usr/include"}},
                                            {"libstdc++-15", "libstdc++", 15, {s15}, {s15, "/usr/include"}},
                                            {"libstdc++-16", "libstdc++", 16, {s16}, {s16, "/usr/include"}}};
    const std::vector<Library> mac_table {linux_table[1U]};
    c.expect(cxx::choose_library({}, false, linux_table).library->value == "libstdc++",
             "the default of Linux's table is libstdc++");
    c.expect(cxx::choose_library({}, false, mac_table).library->value == "libc++",
             "the default of macOS's table is libc++");
    c.expect(cxx::choose_library({"msvc"}, false, linux_table).refusal.find("(default libstdc++;") != std::string::npos,
             "the refusal's list names Linux's default");
    c.eq(cxx::versions_line(mac_table), std::string("C++ libraries (--stdlib=): libc++ (libc++ 21, default)"),
         "the line of --version names macOS's default");

    auto shown = [](const std::vector<CxxLibraryRow>& rows)
    {
        std::string out;
        for (const CxxLibraryRow& r : rows)
        {
            out += r.label + " " + r.version_macro + " " + std::to_string(r.major) + " " +
                   (r.dirs.empty() ? std::string("-") : r.dirs.front()) + "|";
        }
        return out;
    };
    const std::string row16 {"libstdc++ 16 _GLIBCXX_RELEASE 16 " + s16 + "|"};
    const std::string row15 {"libstdc++ 15 _GLIBCXX_RELEASE 15 " + s15 + "|"};
    const std::string rowxx {"libc++ 21 _LIBCPP_VERSION 21 " + v1 + "|"};
    c.eq(shown(cxx::back_end_rows(linux_table[0U], false, linux_table)), row16 + rowxx + row15,
         "the rows of the back end: the chosen one first, one installation once");
    c.eq(shown(cxx::back_end_rows(linux_table[3U], false, linux_table)), row16 + rowxx + row15,
         "libstdc++-16 names the installation that libstdc++ names");
    c.eq(shown(cxx::back_end_rows(linux_table[2U], false, linux_table)), row15 + row16 + rowxx,
         "the chosen row is first");
    c.expect(cxx::back_end_rows(linux_table[0U], true, linux_table).empty(), "a C program has no rows");
    {
        const std::vector<Library> spelled {{"libstdc++", "libstdc++", 16, {(base / "linkup/16/../16").string()}, {}}};
        c.eq(shown(cxx::back_end_rows(spelled.front(), false, spelled)), row16, "the directories are canonical");
    }

    const std::vector<CxxLibraryRow> rows {cxx::back_end_rows(linux_table[0U], false, linux_table)};
    c.eq(cxx::built_with(rows, true), std::string("libstdc++ 16"), "a read library is named");
    c.eq(cxx::built_with(rows, false), std::string(), "a library that was not read is not named");
    c.eq(cxx::built_with({}, true), std::string(), "a C program names none");

    auto refused = [&](const std::string& dir, const std::string& label, const std::string& value)
    {
        const std::optional<std::string> why {cxx::library_directory_refusal(dir, linux_table)};
        c.expect(why && why->rfind("-I" + dir + " is not supported: ", 0U) == 0U &&
                     why->find("the C++ library " + label + " (the row " + value + " ") != std::string::npos,
                 "-I refused: " + dir);
    };
    refused(s16, "libstdc++ 16", "libstdc++");
    refused(s16 + "/", "libstdc++ 16", "libstdc++");
    refused(s16 + "/bits", "libstdc++ 16", "libstdc++");
    refused(s16 + "/nowhere/more", "libstdc++ 16", "libstdc++");
    refused(s15, "libstdc++ 15", "libstdc++-15");
    refused(v1, "libc++ 21", "libc++");
    refused((base / "link16").string(), "libstdc++ 16", "libstdc++");
    refused((base / "link16/bits").string(), "libstdc++ 16", "libstdc++");
    refused((base / "linkup/16").string(), "libstdc++ 16", "libstdc++");
    refused((base / "c++x/../c++/16").string(), "libstdc++ 16", "libstdc++");
    auto taken = [&](const std::string& dir)
    {
        c.expect(!cxx::library_directory_refusal(dir, linux_table), "-I taken: " + dir);
    };
    taken((base / "c++x").string());
    taken((base / "c++").string());
    taken((base / "linkup").string());
    taken(base.string());
    taken((base / "c++/17").string());
    taken((base / "nowhere").string());
    taken("/");
    // A row whose directories are gone since bootstrap (item 5): each one a directory, the first with `cstddef`.
    {
        const std::string gone {(base / "gone").string()};
        auto row = [](std::vector<std::string> dirs)
        {
            return Library {"libstdc++", "libstdc++", 16, std::move(dirs), {}};
        };
        auto missing = [&c](const Library& l, const std::string& text, const std::string& what)
        {
            const std::optional<std::string> why {cxx::library_missing(l)};
            c.expect(why && why->rfind("the C++ library libstdc++ 16 (the row libstdc++ ", 0U) == 0U &&
                         why->find(text) != std::string::npos &&
                         why->find("run scripts/bootstrap.sh") != std::string::npos,
                     "not installed any more: " + what);
        };
        c.expect(!cxx::library_missing(row({s16, s15})), "a row whose directories are all there is read");
        missing(row({gone, s15}), gone + " is not a directory", "the first directory");
        missing(row({s16, gone}), gone + " is not a directory", "a later directory");
        missing(row({s16, s16 + "/cstddef"}), s16 + "/cstddef is not a directory", "a file in its place");
        missing(row({s16 + "/bits", s15}), s16 + "/bits holds no <cstddef>", "the first without cstddef");
        missing(row({}), "names no directory", "a row without directories");
        const std::vector<Library> stale {row({gone}), linux_table[1U], row({s16})};
        c.eq(cxx::versions_line(stale),
             std::string("C++ libraries (--stdlib=): libstdc++ (libstdc++ 16, default, not installed any more), "
                         "libc++ (libc++ 21), libstdc++ (libstdc++ 16)"),
             "the line of --version marks a row that is not installed any more");
        for (const Library& l : cxx::libraries())
        {
            c.expect(!cxx::library_missing(l), "installed here: the row " + l.value);
        }
    }
    // The compiled table: every row's directories, and what stands above and beside them.
    for (const Library& l : cxx::libraries())
    {
        for (const std::string& d : l.directories)
        {
            const std::optional<std::string> why {cxx::library_directory_refusal(d, cxx::libraries())};
            c.expect(why && why->find("a directory of the C++ library ") != std::string::npos,
                     "-I refused, the row " + l.value + ": " + d);
        }
    }
    c.expect(!cxx::library_directory_refusal("/usr/include", cxx::libraries()), "-I/usr/include is taken");
    c.expect(!cxx::library_directory_refusal("/usr/include/c++x", cxx::libraries()), "-I/usr/include/c++x is taken");
}

// Record 0083 item 3, `--compiler=`: what needs no run of a compiler.  The tree stands for the file system of the machine
// whose g++-16, g++ (15) and clang++-21 gave the answers below (their paths under a made-up root).
void test_compiler_option(Checks& c)
{
    using cxx::Choice;
    using cxx::CompilerAnswer;
    using cxx::Library;
    std::error_code ec;
    fs::path tmp {fs::temp_directory_path(ec)};
    std::string templ {(tmp / "cerastes-selftest-XXXXXX").string()};
    std::vector<char> buf(templ.begin(), templ.end());
    buf.push_back('\0');
    if (::mkdtemp(buf.data()) == nullptr)
    {
        c.expect(false, "cannot create a temporary directory");
        return;
    }
    const std::string root {canonical_path(buf.data())};
    struct Cleanup
    {
        fs::path p;
        ~Cleanup()
        {
            std::error_code e;
            fs::remove_all(p, e);
        }
    } cleanup {root};

    const std::string inc {root + "/usr/include"};
    const std::string multi {inc + "/x86_64-linux-gnu"};
    const std::string local {root + "/usr/local/include"};
    const std::string resource {root + "/usr/lib/llvm-21/lib/clang/21/include"};
    const std::string v1 {root + "/usr/lib/llvm-21/include/c++/v1"};
    const std::string gcc16 {root + "/usr/lib/gcc/x86_64-linux-gnu/16/include"};
    const std::string gcc15 {root + "/usr/lib/gcc/x86_64-linux-gnu/15/include"};
    auto gnu = [&](const std::string& n)
    {
        return std::vector<std::string> {inc + "/c++/" + n, multi + "/c++/" + n, inc + "/c++/" + n + "/backward"};
    };
    for (const char* n : {"13", "15", "16"})
    {
        for (const std::string& d : gnu(n))
        {
            touch(fs::path(d) / (d.ends_with("backward") ? "backward.h" : "cstddef"));
        }
    }
    touch(fs::path(v1) / "cstddef");
    touch(fs::path(resource) / "stdarg.h");
    touch(fs::path(gcc16) / "stdarg.h");
    touch(fs::path(gcc15) / "stdarg.h");
    fs::create_directories(local);
    fs::create_directories(root + "/usr/lib/llvm-21/bin");
    fs::create_directories(root + "/include-fixed");
    fs::create_directories(root + "/usr/include32");
    fs::create_directories(root + "/sysroot/usr/include");

    const std::vector<std::string> c_tail {local, multi, inc};
    std::vector<std::string> c_list {resource};
    c_list.insert(c_list.end(), c_tail.begin(), c_tail.end());
    auto row = [&](const std::string& value, const std::string& name, int major, const std::vector<std::string>& dirs)
    {
        return Library {value, name, major, dirs, {}};
    };
    const std::vector<Library> table {row("libstdc++", "libstdc++", 16, gnu("16")), row("libc++", "libc++", 21, {v1}),
                                      row("libstdc++-15", "libstdc++", 15, gnu("15")),
                                      row("libstdc++-16", "libstdc++", 16, gnu("16"))};

    // the standard error of `-v`: the list, with what stands around it
    auto list = [](const std::vector<std::string>& entries, const std::vector<std::string>& quoted = {})
    {
        std::string out {"ignoring nonexistent directory \"/usr/local/include/x86_64-linux-gnu\"\n"
                         "#include \"...\" search starts here:\n"};
        for (const std::string& e : quoted)
        {
            out += " " + e + "\n";
        }
        out += "#include <...> search starts here:\n";
        for (const std::string& e : entries)
        {
            out += " " + e + "\n";
        }
        return out + "End of search list.\n";
    };
    auto answer = [](const std::string& out, const std::string& err)
    {
        CompilerAnswer a;
        a.started = true;
        a.out = out;
        a.err = err;
        return a;
    };
    auto with_tail = [&c_tail](std::vector<std::string> head)
    {
        head.insert(head.end(), c_tail.begin(), c_tail.end());
        return head;
    };
    auto standard = [&](const std::string& n, const std::string& own)
    {
        std::vector<std::string> entries {gnu(n)};
        entries.push_back(own);
        return with_tail(std::move(entries));
    };
    // with what every ordinary answer holds of the library's switches, and of the two names that are no switch here
    const std::string abi {"#define _GLIBCXX_USE_CXX11_ABI 1\n"};
    const std::string release16 {"#define _GLIBCXX_ASSERTIONS 1\n" + abi + "#define _GLIBCXX_RELEASE 16\n"};
    const std::string release15 {"#define _GLIBCXX_ASSERTIONS 1\n" + abi + "#define _GLIBCXX_RELEASE 15\n"};
    const std::string libcxx {"#define _LIBCPP_ABI_VERSION 1\n#define _LIBCPP_HARDENING_MODE_DEFAULT 2\n"
                              "#define _LIBCPP_VERSION 210108\n"};
    const std::string up {root + "/usr/lib/gcc/x86_64-linux-gnu/16/../../../../include"};
    const std::vector<std::string> clang_gnu {
        with_tail({up + "/c++/16", up + "/x86_64-linux-gnu/c++/16", up + "/c++/16/backward", resource})};
    const std::vector<std::string> clang_llvm {with_tail({root + "/usr/lib/llvm-21/bin/../include/c++/v1", resource})};

    auto takes = [&](const CompilerAnswer& a, const std::string& named, std::size_t want, const std::string& what,
                     bool macos = false)
    {
        const Choice r {cxx::choose_by_compiler("cc", a, named, table, c_list, macos)};
        c.expect(r.refusal.empty() && r.library == &table[want], "--compiler= takes " + what + ": " + r.refusal);
    };
    takes(answer(release16, list(standard("16", gcc16))), "", 0U, "g++-16");
    takes(answer(release15, list(standard("15", gcc15))), "", 2U, "g++ 15");
    takes(answer(release16, list(clang_gnu)), "", 0U, "clang++ 21, its paths with `..`");
    takes(answer(release16, list(clang_gnu)), "libstdc++", 0U, "clang++ 21 with -stdlib=libstdc++");
    takes(answer(libcxx, list(clang_llvm)), "libc++", 1U, "clang++ 21 with -stdlib=libc++");
    {
        std::vector<std::string> frameworks {clang_llvm};
        frameworks.push_back("/System/Library/Frameworks (framework directory)");
        frameworks.push_back("/Library/Frameworks (framework directory)");
        takes(answer(libcxx, list(frameworks)), "", 1U, "a list that ends with framework directories", true);
        const Choice r {cxx::choose_by_compiler("cc", answer(libcxx, list(frameworks)), "", table, c_list, false)};
        c.expect(r.library == nullptr && r.refusal.find("only on macOS") != std::string::npos,
                 "--compiler= refused: the same list where no compiler lists one by itself: " + r.refusal);
    }
    takes(answer(release16 + "#define _GLIBCXX_DEBUG_BACKTRACE 1\n#define _LIBCPP_ABI_BOUNDED_ITERATORS 1\n",
                 list(standard("16", gcc16))),
          "", 0U, "a longer name than a switch's, and a switch of the other library");

    auto refuses = [&](const CompilerAnswer& a, const std::string& named, const std::string& text,
                       const std::string& what, bool macos = false)
    {
        const Choice r {cxx::choose_by_compiler("cc", a, named, table, c_list, macos)};
        c.expect(r.library == nullptr && r.refusal.starts_with("--compiler=cc ") &&
                     r.refusal.find(text) != std::string::npos && r.refusal.ends_with("(decision 0083 item 3)"),
                 "--compiler= refused: " + what + ": " + r.refusal);
    };
    const CompilerAnswer good {answer(release16, list(standard("16", gcc16)))};
    {
        CompilerAnswer a;
        a.error = "No such file or directory";
        refuses(a, "", "cannot be run (No such file or directory)", "a program that cannot be run");
        a = good;
        a.timed_out = true;
        refuses(a, "", "did not answer within 10 seconds", "10 seconds");
        a = good;
        a.too_long = true;
        refuses(a, "", "printed more than 4 MiB", "too much output");
        a = good;
        a.signal = 11;
        refuses(a, "", "was ended by signal 11", "a signal");
        a = good;
        a.exit_code = 1;
        a.err = "g++: error: unrecognized command-line option '-stdlib=libc++'\nConfigured with: --disable-werror\n";
        refuses(
            a, "libc++",
            "exited with status 1 (g++: error: unrecognized command-line option '-stdlib=libc++') when asked with -stdlib=libc++",
            "g++ with -stdlib=");
        a.err = "Configured with: --disable-werror\nsomething went wrong\n\n";
        refuses(a, "", "exited with status 1 (something went wrong); name the library with --stdlib= instead",
                "an exit status, the last line said");
    }
    refuses(answer("", ""), "", "printed no header search list", "no answer");
    refuses(answer(release16, "#include <...> search starts here:\n " + resource + "\n"), "",
            "printed no header search list", "a list without its end");
    refuses(answer(release16, list(standard("16", gcc16)) + list(standard("16", gcc16))), "",
            "printed more than one header search list", "two lists");
    refuses(answer(release16, "#include \"...\" search starts here:\n#include <...> search starts here:\nwarning\n"
                              "End of search list.\n"),
            "", "printed no header search list", "a line that is no entry");
    refuses(answer(release16, list(standard("16", gcc16), {local})), "", "for #include \"...\" without being asked to",
            "a directory for quoted names");
    refuses(answer(release16, list(with_tail(gnu("16")))), "", "lists no directory that holds <stdarg.h>",
            "no compiler directory");
    refuses(answer(release16, list(with_tail({gcc16}))), "", "lists no C++ library directory before its own headers",
            "no library directory (a C compiler's list)");
    {
        std::vector<std::string> gone {standard("16", gcc16)};
        gone[1U] = multi + "/c++/99";
        refuses(answer(release16, list(gone)), "", "c++/99, which does not exist", "a library entry that is not there");
        std::vector<std::string> added {standard("16", gcc16)};
        added.insert(added.begin(), local);
        refuses(answer(release16, list(added)), "", "first, which holds no <cstddef>",
                "a directory before the library");
    }
    {
        const std::string said {"reads the C headers from "};
        std::vector<std::string> other {gnu("16")};
        other.insert(other.end(), {gcc16, root + "/usr/include32"});
        refuses(answer(release16, list(other)), "", said, "another target");
        std::vector<std::string> fixed {standard("16", gcc16)};
        fixed.insert(fixed.end() - 2, root + "/include-fixed");
        refuses(answer(release16, list(fixed)), "", said, "one directory more");
        std::vector<std::string> less {standard("16", gcc16)};
        less.pop_back();
        refuses(answer(release16, list(less)), "", said, "one directory less");
        std::vector<std::string> swapped {standard("16", gcc16)};
        std::swap(swapped[swapped.size() - 1U], swapped[swapped.size() - 2U]);
        refuses(answer(release16, list(swapped)), "", said, "another order");
        std::vector<std::string> sysroot {standard("16", gcc16)};
        sysroot.back() = root + "/sysroot/usr/include";
        refuses(answer(release16, list(sysroot)), "", said, "a sysroot");
    }
    refuses(answer(release16 + libcxx, list(standard("16", gcc16))), "",
            "defines both _GLIBCXX_RELEASE and _LIBCPP_VERSION", "both version macros");
    refuses(answer("#define __GNUC__ 16\n", list(standard("16", gcc16))), "",
            "defines neither _GLIBCXX_RELEASE nor _LIBCPP_VERSION", "no version macro");
    refuses(answer("#define _GLIBCXX_RELEASE (16)\n", list(standard("16", gcc16))), "", "which is no number",
            "a version that is no number");
    refuses(good, "libc++", "reads libstdc++ 16 and not the libc++ that --stdlib= names", "not the named library");
    refuses(answer("#define _GLIBCXX_RELEASE 13\n", list(standard("13", gcc16))), "",
            "which is no library of `cerastes --version` (installed: libstdc++, libc++, libstdc++-15, libstdc++-16)",
            "a library without a row");
    {
        std::vector<std::string> fewer {standard("16", gcc16)};
        fewer.erase(fewer.begin() + 2);
        refuses(answer(release16, list(fewer)), "", "which is no library of", "a row's directories, one missing");
        std::vector<std::string> more {standard("16", gcc16)};
        more.insert(more.begin() + 3, v1);
        refuses(answer(release16, list(more)), "", "which is no library of", "a row's directories and one more");
        std::vector<std::string> order {standard("16", gcc16)};
        std::swap(order[1U], order[2U]);
        refuses(answer(release16, list(order)), "", "which is no library of", "a row's directories in another order");
    }
    refuses(answer(release15, list(standard("16", gcc16))), "", "says libstdc++ 15 for the directories of libstdc++ 16",
            "a version that is not the row's");
    refuses(answer(libcxx, list(standard("16", gcc16))), "", "says libc++ 21 for the directories of libstdc++ 16",
            "a library that is not the row's");

    // 2163 (a): every switch of the list, set otherwise than the library does by itself
    for (const cxx::LibrarySwitch& s : cxx::library_switches())
    {
        const bool gnu_switch {std::string_view(s.library) == "libstdc++"};
        std::string out {gnu_switch ? release16 : libcxx};
        const std::string name {s.name};
        if (s.value == nullptr)
        {
            out += "#define " + name + " 1\n";
        }
        else
        {
            const std::string line {"#define " + name + " " + s.value + "\n"};
            const std::size_t at {out.find(line)};
            out.replace(at == std::string::npos ? 0U : at, at == std::string::npos ? 0U : line.size(),
                        "#define " + name + " 0\n");
        }
        refuses(answer(out, list(gnu_switch ? standard("16", gcc16) : clang_llvm)), "",
                (s.value == nullptr ? "defines " + name : "gives " + name + " the value `0`") +
                    ": the compiler's own configuration sets this switch of the library",
                "the switch " + name);
    }
    refuses(answer(release16 + "#define _GLIBCXX_DEBUG \n", list(standard("16", gcc16))), "",
            "defines _GLIBCXX_DEBUG:", "a switch with an empty value");
    refuses(answer(release16 + "#define _GLIBCXX_DEBUG(x) x\n", list(standard("16", gcc16))), "",
            "defines _GLIBCXX_DEBUG:", "a switch as a function-like macro");
    refuses(answer("#define _GLIBCXX_RELEASE 16\n", list(standard("16", gcc16))), "",
            "does not define _GLIBCXX_USE_CXX11_ABI", "a name that the library always defines, missing");
    refuses(answer(release16 + abi, list(standard("16", gcc16))), "", "defines _GLIBCXX_USE_CXX11_ABI twice",
            "a switch defined twice");
    // 2163 (d)
    refuses(answer(release16 + "#define _GLIBCXX_RELEASE 15\n", list(standard("16", gcc16))), "",
            "defines _GLIBCXX_RELEASE twice", "a version macro defined twice");
    refuses(answer(libcxx + "#define _LIBCPP_VERSION 210108\n", list(clang_llvm)), "", "defines _LIBCPP_VERSION twice",
            "libc++'s version macro defined twice");
    // 2163 (b): a framework directory that does not stand behind the last C directory
    {
        const std::string framework {root + "/fw (framework directory)"};
        touch(fs::path(framework) / "cstddef");
        std::vector<std::string> first {standard("16", gcc16)};
        first.insert(first.begin(), framework);
        refuses(answer(release16, list(first)), "", "searches the framework directory", "one before the library", true);
        std::vector<std::string> middle {standard("16", gcc16)};
        middle.insert(middle.end() - 1, "/x/y (framework directory)");
        refuses(answer(release16, list(middle)), "", "searches the framework directory", "one among the C directories",
                true);
        // behind the last C directory: a plain directory of that name is read by the compiler, a name of nothing is not
        const std::string none {root + "/none (framework directory)"};
        const std::string plain {"which is a plain directory of that name"};
        std::vector<std::string> real {standard("16", gcc16)};
        real.push_back(framework);
        refuses(answer(release16, list(real)), "", plain, "a directory of that name, last", true);
        std::vector<std::string> absent {standard("16", gcc16)};
        absent.push_back(none);
        takes(answer(release16, list(absent)), "", 0U, "a framework directory that does not exist, last", true);
        // elsewhere than on macOS: what `-internal-iframework` puts last, a directory of frameworks that the line names
        refuses(answer(release16, list(absent)), "", "only on macOS", "the same line where no compiler lists one");
        real.push_back(none);
        refuses(answer(release16, list(real)), "", plain, "a directory of that name, then one that does not exist",
                true);
        absent.push_back(framework);
        refuses(answer(release16, list(absent)), "", plain, "one that does not exist, then a directory of that name",
                true);
        std::vector<std::string> relative {standard("16", gcc16)};
        relative.push_back("rel/none (framework directory)");
        refuses(answer(release16, list(relative)), "", "a relative path", "a relative one that does not exist, last",
                true);
    }
    // 2163 (c): neither side is compared with an entry that does not exist
    {
        std::vector<std::string> gone {standard("16", gcc16)};
        gone.back() = root + "/gone";
        refuses(answer(release16, list(gone)), "", "gone, which does not exist", "a C entry that is not there");
        std::vector<std::string> stale {c_list};
        stale.back() = root + "/gone-too";
        const Choice r {cxx::choose_by_compiler("cc", answer(release16, list(gone)), "", table, stale, false)};
        c.expect(r.library == nullptr &&
                     r.refusal.find("gone-too of this cerastes does not exist") != std::string::npos,
                 "--compiler= refused: a C directory of cerastes that is gone, beside an entry that is: " + r.refusal);
    }
    // the texts
    {
        std::string crlf {list(standard("16", gcc16))};
        crlf.insert(crlf.size() - 1U, "\r");
        refuses(answer(release16, crlf), "", "end in a carriage return", "CR in the list");
        refuses(answer(release16 + "#define X 1\r\n", list(standard("16", gcc16))), "", "end in a carriage return",
                "CR in the macros");
        CompilerAnswer a;
        a.error = "No such file or directory";
        const Choice r {cxx::choose_by_compiler("ccache g++-16", a, "", table, c_list, false)};
        c.expect(r.refusal.find("takes one program's name without arguments") != std::string::npos,
                 "--compiler= with a blank, not found: " + r.refusal);
        const Choice plain {cxx::choose_by_compiler("cc", a, "", table, c_list, false)};
        c.expect(plain.refusal.find("without arguments") == std::string::npos, "no blank, no word about arguments");
        a = good;
        a.exit_code = 1;
        a.err = "gcc: cannot do it\nCOLLECT_GCC_OPTIONS='-E' '-v'\n";
        refuses(a, "", "exited with status 1 (gcc: cannot do it)", "COLLECT_GCC_OPTIONS is not shown");
    }
    // The list of switches is <cerastes.h>'s (item 6): what its two check macros test.  Every line of the two is read: the
    // version assertion, its message, or one call of a helper with its words; another line fails.
    {
        std::ifstream in {std::string(CERASTES_TOOL_INCLUDE_DIR) + "/cerastes.h"};
        std::set<std::string> header;
        std::string library;
        std::string unread;
        std::size_t versions {0U};
        // `CERASTES_BUILD_VALUE_(<library>, <name>, <value>);` or `CERASTES_BUILD_UNSET_(<library>, <name>);`, one call alone
        auto switch_of = [&library](const std::string& text) -> std::optional<std::string>
        {
            const std::string open {"(\"" + library + " \" #cerastes_major_, "};
            const bool value {text.starts_with("CERASTES_BUILD_VALUE_" + open)};
            if (!value && !text.starts_with("CERASTES_BUILD_UNSET_" + open))
            {
                return std::nullopt;
            }
            std::string args {text.substr(text.find(open) + open.size())};
            if (args.ends_with(';'))
            {
                args.pop_back();
            }
            if (!args.ends_with(')'))
            {
                return std::nullopt;
            }
            args.pop_back();
            std::string name {args};
            std::string is;
            if (value)
            {
                const std::size_t comma {args.find(", ")};
                if (comma == std::string::npos)
                {
                    return std::nullopt;
                }
                name = args.substr(0U, comma);
                is = args.substr(comma + 2U);
            }
            auto word = [](const std::string& w)
            {
                return !w.empty() && std::all_of(w.begin(), w.end(),
                                                 [](char ch)
                                                 {
                                                     return std::isalnum(static_cast<unsigned char>(ch)) != 0 ||
                                                            ch == '_';
                                                 });
            };
            if (!word(name) || (value && !word(is)))
            {
                return std::nullopt;
            }
            return library + " " + name + (value ? "=" + is : "");
        };
        for (std::string line; std::getline(in, line);)
        {
            const bool goes_on {line.ends_with('\\')};
            std::string text {goes_on ? line.substr(0U, line.size() - 1U) : line};
            text.erase(0U, text.find_first_not_of(' '));
            text.erase(text.find_last_not_of(' ') + 1U);
            if (library.empty())
            {
                if (goes_on && text.starts_with('#') &&
                    text.ends_with("define CERASTES_BUILT_WITH_LIBSTDCXX(cerastes_major_)"))
                {
                    library = "libstdc++";
                }
                else if (goes_on && text.starts_with('#') &&
                         text.ends_with("define CERASTES_BUILT_WITH_LIBCXX(cerastes_major_)"))
                {
                    library = "libc++";
                }
                continue;
            }
            const std::string version {library == "libc++" ? "_LIBCPP_VERSION / 10000" : "_GLIBCXX_RELEASE"};
            if (text == "static_assert(" + version + " == (cerastes_major_),")
            {
                ++versions;
            }
            else if (const std::optional<std::string> found {switch_of(text)})
            {
                header.insert(*found);
            }
            else if (text != "\"this program was verified with " + library + " \" #cerastes_major_);")
            {
                unread += "\n" + line;
            }
            if (!goes_on)
            {
                library.clear();
            }
        }
        c.expect(
            unread.empty() && versions == 2U,
            "<cerastes.h>: this test reads every line of the two build checks, and not these (version assertions: " +
                std::to_string(versions) + " of 2)" + unread);
        std::set<std::string> table_of_driver;
        for (const cxx::LibrarySwitch& s : cxx::library_switches())
        {
            table_of_driver.insert(std::string(s.library) + " " + s.name +
                                   (s.value == nullptr ? std::string() : std::string("=") + s.value));
        }
        for (const std::string& e : table_of_driver)
        {
            c.expect(header.contains(e), "<cerastes.h> does not test the driver's switch: " + e);
        }
        for (const std::string& e : header)
        {
            c.expect(table_of_driver.contains(e), "the driver does not know the switch of <cerastes.h>: " + e);
        }
    }

    // What needs no run.
    auto option = [&c](const std::vector<std::string>& compilers, bool c_mode, const std::vector<std::string>& stdlib,
                       const std::string& text, const std::string& what)
    {
        const std::optional<std::string> why {cxx::compiler_option_refusal(compilers, c_mode, stdlib)};
        c.expect(text.empty() ? !why
                              : why && why->find(text) != std::string::npos && why->ends_with("(decision 0083 item 3)"),
                 "--compiler=: " + what);
    };
    option({""}, false, {}, "--compiler= names no program", "an empty program");
    option({"g++", "g++"}, false, {}, "--compiler= is given twice", "twice");
    option({"gcc"}, true, {}, "for C++ programs only", "a C program");
    option({"g++"}, false, {"libstdc++-15"}, "names a version beside --compiler=", "a version of libstdc++ beside it");
    option({"g++"}, false, {}, "", "one program");
    option({"g++"}, false, {"libstdc++"}, "", "beside --stdlib=libstdc++");
    option({"clang++"}, false, {"libc++"}, "", "beside --stdlib=libc++");
    option({}, true, {}, "", "a C program without the option");
    c.eq(cxx::compiler_arguments(""), std::vector<std::string> {"-x", "c++", "-std=c++20", "-E", "-dM", "-v", "-"},
         "the words the compiler is asked with");
    c.eq(cxx::compiler_arguments("libc++"),
         std::vector<std::string> {"-x", "c++", "-std=c++20", "-E", "-dM", "-v", "-stdlib=libc++", "-"},
         "the words with a named library");
}

int run_selftest(const SiliconTools& tools)
{
    Checks c;
    test_paths(c);
    test_cxx_libraries(c);
    test_cxx_library_rows(c);
    test_compiler_option(c);
    test_directive_classifier(c);
    test_text_tokens(c);
    test_config_macros(c);
    test_ambiguous_source_text(c);
    test_evaluated_otherwise(c);
    test_pragma_list(c);
    test_pragma_listing(c);
    test_two_readings(c);
    test_user_first(c);
    test_build_reading(c);
    test_pragma_operators(c);
    test_evaluation_modes(c);
    test_computed_noexcept(c);
    test_empty_braces(c);
    test_formed_names(c);
    test_written_lists(c);
    test_noreturn_mentions(c);
    test_pp_directives(c);
    test_include_stream(c);
    test_includes_first(c);
    test_reading_tokens(c, /*cplusplus=*/false);
    test_reading_tokens(c, /*cplusplus=*/true);
    test_silicon_output(c);
    test_report(c);
    test_marked_rows(c);
    test_marked_pair(c);
    test_instance_measure_row(c);
    test_internal_note(c, tools);
    test_emit_plumbing(c);
    test_emit_function(c);
    test_array_types(c);
    test_internal_inconsistency(c);
    test_pipeline(c, tools);
    if (c.failed == 0)
    {
        std::printf("selftest: %d checks passed\n", c.total);
        return 0;
    }
    std::printf("selftest: %d of %d checks FAILED\n", c.failed, c.total);
    return 1;
}

} // namespace cerastes
