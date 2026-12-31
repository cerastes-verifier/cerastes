// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "cxx_library.h"

#include <charconv>
#include <filesystem>
#include <system_error>

#include "tool_paths.h"

namespace cerastes::cxx {
namespace {

// A row as CMake writes it: the directories and the list are colon-separated.
struct Row
{
    const char* value;
    const char* name;
    int major;
    const char* directories;
    const char* sys_includes;
};

constexpr Row kRows[] {CERASTES_TOOL_CXX_LIBRARY_ROWS};

// What ends the line of a framework directory in a search list (macOS).
constexpr std::string_view kFramework {" (framework directory)"};

std::vector<std::string> split_list(std::string_view list)
{
    std::vector<std::string> out;
    while (!list.empty())
    {
        const std::size_t at {list.find(':')};
        const std::string_view head {list.substr(0U, at)};
        if (!head.empty())
        {
            out.emplace_back(head);
        }
        list.remove_prefix(at == std::string_view::npos ? list.size() : at + 1U);
    }
    return out;
}

// "libstdc++ 16", as the success line and a refusal name a row
std::string label_of(const Library& l)
{
    return l.name + " " + std::to_string(l.major);
}

std::vector<std::string> canonical_directories(const Library& l)
{
    std::vector<std::string> out;
    for (const std::string& d : l.directories)
    {
        if (std::string c {canonical_path(d)}; !c.empty())
        {
            out.push_back(std::move(c));
        }
    }
    return out;
}

std::string installed(const std::vector<Library>& table)
{
    std::string out;
    for (const Library& l : table)
    {
        out += (out.empty() ? "" : ", ") + l.value;
    }
    return out;
}

// What a compiler's two outputs say: its search list and the versions of its <version>.
struct SearchList
{
    bool complete {false};
    bool twice {false};
    std::vector<std::string> quoted; // the entries for `#include "..."`
    std::vector<std::string> angled;
};

std::vector<std::string_view> lines_of(std::string_view text)
{
    std::vector<std::string_view> out;
    while (!text.empty())
    {
        const std::size_t at {text.find('\n')};
        out.push_back(text.substr(0U, at));
        text.remove_prefix(at == std::string_view::npos ? text.size() : at + 1U);
    }
    return out;
}

// The list that gcc and clang print with -v.
SearchList search_list(std::string_view err)
{
    SearchList out;
    std::vector<std::string>* into {nullptr};
    bool quote_seen {false};
    for (const std::string_view line : lines_of(err))
    {
        if (line == "#include \"...\" search starts here:")
        {
            out.twice = out.twice || quote_seen;
            quote_seen = true;
            into = out.complete ? nullptr : &out.quoted;
        }
        else if (line == "#include <...> search starts here:")
        {
            into = (out.complete || !quote_seen) ? nullptr : &out.angled;
        }
        else if (line == "End of search list.")
        {
            out.complete = out.complete || into == &out.angled;
            into = nullptr;
        }
        else if (into != nullptr)
        {
            if (!line.starts_with(' '))
            {
                // not an entry: the list is not one that is read here
                return SearchList {};
            }
            into->emplace_back(line.substr(1U));
        }
    }
    return out;
}

// The definitions of `name` in a -dM output: what stands behind the name in each, the parameters of a function-like
// macro included.  No compiler writes a name twice.
std::vector<std::string_view> definitions_of(std::string_view out, std::string_view name)
{
    const std::string head {"#define " + std::string(name)};
    std::vector<std::string_view> found;
    for (const std::string_view line : lines_of(out))
    {
        if (!line.starts_with(head))
        {
            continue;
        }
        std::string_view rest {line.substr(head.size())};
        if (rest.starts_with(' '))
        {
            found.push_back(rest.substr(1U));
        }
        else if (rest.empty() || rest.starts_with('('))
        {
            found.push_back(rest);
        }
    }
    return found;
}

bool has_cr_line_end(std::string_view text)
{
    return text.ends_with('\r') || text.find("\r\n") != std::string_view::npos;
}

// What a compiler said when it failed, shortened to one line: its first line with "error:", else its last line.
std::string first_error(std::string_view err)
{
    std::string_view chosen;
    for (const std::string_view line : lines_of(err))
    {
        // gcc's COLLECT_GCC= and COLLECT_GCC_OPTIONS= lines say nothing about why it failed
        if (line.starts_with("COLLECT_"))
        {
            continue;
        }
        // (not "error": gcc's "Configured with:" line names --disable-werror)
        if (line.find("error:") != std::string_view::npos)
        {
            chosen = line;
            break;
        }
        if (!line.empty())
        {
            chosen = line;
        }
    }
    std::string out {chosen.substr(0U, 200U)};
    for (char& c : out)
    {
        if (static_cast<unsigned char>(c) < 0x20U)
        {
            c = ' ';
        }
    }
    return out;
}

std::string joined(const std::vector<std::string>& items)
{
    std::string out;
    for (const std::string& item : items)
    {
        out += (out.empty() ? "" : ", ") + item;
    }
    return out.empty() ? "none" : out;
}

bool holds(const std::string& dir, const char* header)
{
    std::error_code ec;
    return std::filesystem::is_regular_file(std::filesystem::path(dir) / header, ec);
}

// Where the compiler's own headers stand in a search list: the first directory that holds <stdarg.h>.
std::size_t own_directory(const std::vector<std::string>& list)
{
    std::size_t at {0U};
    while (at < list.size() && !holds(list[at], "stdarg.h"))
    {
        ++at;
    }
    return at;
}

} // namespace

// Not on it: _LIBCPP_ABI_ALTERNATE_STRING_LAYOUT, which libc++ defines itself on Apple's 64-bit Arm, in every ordinary build there
const std::vector<LibrarySwitch>& library_switches()
{
    static const std::vector<LibrarySwitch> list {
        {"libstdc++", "_GLIBCXX_USE_CXX11_ABI", "1"},
        {"libstdc++", "_GLIBCXX_DEBUG", nullptr},
        {"libstdc++", "_GLIBCXX_DEBUG_PEDANTIC", nullptr},
        {"libstdc++", "_GLIBCXX_PARALLEL", nullptr},
        {"libstdc++", "_GLIBCXX_USE_POSIX_SEMAPHORE", nullptr},
        {"libc++", "_LIBCPP_ABI_VERSION", "1"},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY", nullptr},
        {"libc++", "_LIBCPP_ABI_BOUNDED_UNIQUE_PTR", nullptr},
        {"libc++", "_LIBCPP_ABI_OPTIMIZED_FUNCTION", nullptr},
        {"libc++", "_LIBCPP_ABI_BITSET_VECTOR_BOOL_CONST_SUBSCRIPT_RETURN_BOOL", nullptr},
        {"libc++", "_LIBCPP_ABI_ENABLE_SHARED_PTR_TRIVIAL_ABI", nullptr},
        {"libc++", "_LIBCPP_ABI_ENABLE_UNIQUE_PTR_TRIVIAL_ABI", nullptr},
        {"libc++", "_LIBCPP_ABI_FIX_CITYHASH_IMPLEMENTATION", nullptr},
        {"libc++", "_LIBCPP_ABI_FIX_UNORDERED_CONTAINER_SIZE_TYPE", nullptr},
        {"libc++", "_LIBCPP_ABI_FIX_UNORDERED_NODE_POINTER_UB", nullptr},
        {"libc++", "_LIBCPP_ABI_FORWARD_LIST_REMOVE_NODE_POINTER_UB", nullptr},
        {"libc++", "_LIBCPP_ABI_INCOMPLETE_TYPES_IN_DEQUE", nullptr},
        {"libc++", "_LIBCPP_ABI_IOS_ALLOW_ARBITRARY_FILL_VALUE", nullptr},
        {"libc++", "_LIBCPP_ABI_LIST_REMOVE_NODE_POINTER_UB", nullptr},
        {"libc++", "_LIBCPP_ABI_NO_COMPRESSED_PAIR_PADDING", nullptr},
        {"libc++", "_LIBCPP_ABI_NO_FILESYSTEM_INLINE_NAMESPACE", nullptr},
        {"libc++", "_LIBCPP_ABI_NO_ITERATOR_BASES", nullptr},
        {"libc++", "_LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT", nullptr},
        {"libc++", "_LIBCPP_ABI_REGEX_CONSTANTS_NONZERO", nullptr},
        {"libc++", "_LIBCPP_ABI_STRING_OPTIMIZED_EXTERNAL_INSTANTIATION", nullptr},
        {"libc++", "_LIBCPP_ABI_TREE_REMOVE_NODE_POINTER_UB", nullptr},
        {"libc++", "_LIBCPP_ABI_USE_WRAP_ITER_IN_STD_ARRAY", nullptr},
        {"libc++", "_LIBCPP_ABI_USE_WRAP_ITER_IN_STD_STRING_VIEW", nullptr},
        {"libc++", "_LIBCPP_ABI_VARIANT_INDEX_TYPE_OPTIMIZATION", nullptr},
        {"libc++", "_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR", nullptr},
    };
    return list;
}

const std::vector<Library>& libraries()
{
    static const std::vector<Library> table {
        []
        {
            std::vector<Library> rows;
            for (const Row& r : kRows)
            {
                rows.push_back({r.value, r.name, r.major, split_list(r.directories), split_list(r.sys_includes)});
            }
            return rows;
        }()};
    return table;
}

Choice choose_library(const std::vector<std::string>& given, bool c_mode, const std::vector<Library>& table)
{
    Choice out;
    if (given.empty())
    {
        out.library = &table.front();
        return out;
    }
    if (given.size() > 1U)
    {
        out.refusal = "--stdlib= is given twice (decision 0083 item 2)";
        return out;
    }
    if (c_mode)
    {
        out.refusal = "--stdlib= is for C++ programs only: a C program reads no C++ library (decision 0083 item 2)";
        return out;
    }
    for (const Library& l : table)
    {
        if (l.value == given.front())
        {
            out.library = &l;
            return out;
        }
    }
    out.refusal = "--stdlib=" + given.front() +
                  " names no C++ library of this cerastes; installed: " + installed(table) + " (default " +
                  table.front().value + "; decision 0083 item 2)";
    return out;
}

std::vector<std::string> compiler_arguments(const std::string& named)
{
    std::vector<std::string> out {"-x", "c++", "-std=c++20", "-E", "-dM", "-v"};
    if (!named.empty())
    {
        out.push_back("-stdlib=" + named);
    }
    out.emplace_back("-");
    return out;
}

std::optional<std::string> compiler_option_refusal(const std::vector<std::string>& compilers, bool c_mode,
                                                   const std::vector<std::string>& stdlib)
{
    if (compilers.empty())
    {
        return std::nullopt;
    }
    if (compilers.size() > 1U)
    {
        return "--compiler= is given twice (decision 0083 item 3)";
    }
    if (compilers.front().empty())
    {
        return "--compiler= names no program (decision 0083 item 3)";
    }
    if (c_mode)
    {
        return "--compiler= is for C++ programs only: a C program reads no C++ library (decision 0083 item 3)";
    }
    for (const std::string& v : stdlib)
    {
        if (v != "libc++" && v != "libstdc++")
        {
            return "--stdlib=" + v + " names a version beside --compiler=, which asks the compiler for it: give " +
                   "one of the two, or --stdlib=libc++ or --stdlib=libstdc++ (decision 0083 item 3)";
        }
    }
    return std::nullopt;
}

Choice choose_by_compiler(const std::string& program, const CompilerAnswer& answer, const std::string& named,
                          const std::vector<Library>& table, const std::vector<std::string>& c_includes, bool macos)
{
    const auto refused = [&program](const std::string& what, const std::string& todo)
    {
        Choice r;
        r.refusal = "--compiler=" + program + " " + what + "; " + todo + " (decision 0083 item 3)";
        return r;
    };
    const std::string instead {"name the library with --stdlib= instead"};

    if (!answer.started)
    {
        const std::string one {program.find_first_of(" \t") == std::string::npos
                                   ? std::string()
                                   : " (--compiler= takes one program's name without arguments: of `ccache g++-16`, "
                                     "give g++-16)"};
        return refused("cannot be run (" + answer.error + ")",
                       "give the program that builds your code" + one + ", or " + instead);
    }
    if (answer.timed_out)
    {
        return refused("did not answer within 10 seconds", instead);
    }
    if (answer.too_long)
    {
        return refused("printed more than 4 MiB", instead);
    }
    if (answer.signal != 0)
    {
        return refused("was ended by signal " + std::to_string(answer.signal), instead);
    }
    if (answer.exit_code != 0)
    {
        const std::string said {first_error(answer.err)};
        return refused("exited with status " + std::to_string(answer.exit_code) +
                           (said.empty() ? std::string() : " (" + said + ")") +
                           (named.empty() ? std::string() : " when asked with -stdlib=" + named),
                       named.empty() ? instead : "leave --stdlib= out if it takes no -stdlib= option (g++ takes none)");
    }

    if (has_cr_line_end(answer.out) || has_cr_line_end(answer.err))
    {
        return refused("answered in lines that end in a carriage return, as no compiler here does", instead);
    }
    SearchList list {search_list(answer.err)};
    if (!list.complete || list.twice)
    {
        return refused(std::string("printed ") + (list.twice ? "more than one" : "no") + " header search list",
                       instead);
    }
    if (!list.quoted.empty())
    {
        return refused("searches " + joined(list.quoted) + " for #include \"...\" without being asked to",
                       "take that out of its configuration or the environment, or " + instead);
    }
    // A framework directory holds headers that are included by a plain name (`<tbb/tbb.h>` is looked for in
    // tbb.framework/Headers, and libstdc++ asks whether it is there), so a line that reads as one is refused.  Only
    // macOS's compiler lists any by itself, behind the last C directory: there such a line is left out, and only where,
    // those words included, it is an absolute path that names nothing that exists (a plain directory can have such a
    // name, and the compiler reads it; a relative path may be read from another directory than cerastes's).
    std::size_t last {list.angled.size()};
    while (last > 0U && list.angled[last - 1U].ends_with(kFramework))
    {
        --last;
    }
    for (std::size_t i {0U}; i < list.angled.size(); ++i)
    {
        const std::string& d {list.angled[i]};
        if (!d.ends_with(kFramework))
        {
            continue;
        }
        if (!macos)
        {
            return refused("searches the framework directory " + d +
                               " (or a directory of that name), which is left out of the comparison only on macOS",
                           "take that out of its configuration or the environment, or " + instead);
        }
        if (i < last)
        {
            return refused("searches the framework directory " + d + " before its last C directory", instead);
        }
        if (!d.starts_with('/'))
        {
            return refused("searches " + d + ", a relative path: only an absolute framework directory is left out",
                           instead);
        }
        if (!canonical_path(d).empty())
        {
            return refused("searches " + d + ", which is a plain directory of that name, not a framework directory",
                           instead);
        }
    }
    list.angled.resize(last);
    const std::size_t own {own_directory(list.angled)};
    if (own == list.angled.size())
    {
        return refused("lists no directory that holds <stdarg.h> (it lists " + joined(list.angled) + ")", instead);
    }
    if (own == 0U)
    {
        return refused("lists no C++ library directory before its own headers in " + list.angled.front(), instead);
    }
    std::vector<std::string> library;
    for (std::size_t i {0U}; i < own; ++i)
    {
        std::string dir {canonical_path(list.angled[i])};
        if (dir.empty())
        {
            return refused("lists the directory " + list.angled[i] + ", which does not exist", instead);
        }
        library.push_back(std::move(dir));
    }
    if (!holds(library.front(), "cstddef"))
    {
        return refused("searches " + list.angled.front() + " first, which holds no <cstddef>",
                       "take that directory out of its configuration or the environment (CPATH, CPLUS_INCLUDE_PATH), " +
                           std::string("or ") + instead);
    }

    // The C directories: those after the compiler's own, against those after this cerastes's resource directory.
    const std::size_t resource {own_directory(c_includes)};
    std::vector<std::string> want;
    for (std::size_t i {resource + 1U}; i < c_includes.size(); ++i)
    {
        std::string dir {canonical_path(c_includes[i])};
        if (dir.empty())
        {
            return refused("cannot be compared: the C directory " + c_includes[i] + " of this cerastes does not exist",
                           "run scripts/bootstrap.sh again");
        }
        want.push_back(std::move(dir));
    }
    const std::vector<std::string> tail(list.angled.begin() + static_cast<std::ptrdiff_t>(own) + 1, list.angled.end());
    std::vector<std::string> got;
    for (const std::string& d : tail)
    {
        std::string dir {canonical_path(d)};
        if (dir.empty())
        {
            return refused("lists the directory " + d + ", which does not exist", instead);
        }
        got.push_back(std::move(dir));
    }
    if (resource == c_includes.size() || got != want)
    {
        return refused("reads the C headers from " + joined(tail) + ", not from " + joined(want) +
                           " as this cerastes does (a sysroot, another target, or a directory that was added)",
                       "give the compiler that builds for this machine, or " + instead);
    }

    const std::vector<std::string_view> gnu {definitions_of(answer.out, "_GLIBCXX_RELEASE")};
    const std::vector<std::string_view> llvm {definitions_of(answer.out, "_LIBCPP_VERSION")};
    if (gnu.size() > 1U || llvm.size() > 1U)
    {
        return refused(std::string("defines ") + (gnu.size() > 1U ? "_GLIBCXX_RELEASE" : "_LIBCPP_VERSION") + " twice",
                       instead);
    }
    if (gnu.empty() == llvm.empty())
    {
        return refused(std::string("defines ") + (gnu.empty() ? "neither" : "both") + " _GLIBCXX_RELEASE " +
                           (gnu.empty() ? "nor" : "and") + " _LIBCPP_VERSION after #include <version>",
                       instead);
    }
    const std::string name {gnu.empty() ? "libc++" : "libstdc++"};
    const std::string_view value {gnu.empty() ? llvm.front() : gnu.front()};
    int number {0};
    const auto [end, error] {std::from_chars(value.data(), value.data() + value.size(), number)};
    if (error != std::errc {} || end != value.data() + value.size() || number <= 0)
    {
        return refused("gives the version of " + name + " as `" + std::string(value) + "`, which is no number",
                       instead);
    }
    const int major {gnu.empty() ? number / 10000 : number};
    const std::string said {name + " " + std::to_string(major)};
    if (!named.empty() && named != name)
    {
        return refused("reads " + said + " and not the " + named + " that --stdlib= names",
                       "leave --stdlib= out, or " + instead);
    }
    for (const Library& l : table)
    {
        std::vector<std::string> row;
        for (const std::string& d : l.directories)
        {
            row.push_back(canonical_path(d));
        }
        if (row != library)
        {
            continue;
        }
        if (l.name != name || l.major != major)
        {
            return refused("says " + said + " for the directories of " + label_of(l),
                           "run scripts/bootstrap.sh again if the library has changed");
        }
        // the switches of the library, as the compiler with its own configuration sets them
        const std::string todo {"take that out of its configuration or the environment, or give a compiler that does "
                                "not set it"};
        for (const LibrarySwitch& s : library_switches())
        {
            if (s.library != name)
            {
                continue;
            }
            const std::vector<std::string_view> set {definitions_of(answer.out, s.name)};
            const std::string macro {s.name};
            if (set.size() > 1U)
            {
                return refused("defines " + macro + " twice", instead);
            }
            if (s.value == nullptr && !set.empty())
            {
                return refused("defines " + macro +
                                   ": the compiler's own configuration sets this switch of the library, and cerastes "
                                   "verifies the library without it",
                               todo);
            }
            if (s.value != nullptr && (set.empty() || set.front() != s.value))
            {
                return refused((set.empty() ? "does not define " + macro
                                            : "gives " + macro + " the value `" + std::string(set.front()) + "`") +
                                   ": the compiler's own configuration sets this switch of the library, and cerastes "
                                   "verifies the library with the value " +
                                   s.value,
                               todo);
            }
        }
        Choice chosen;
        chosen.library = &l;
        return chosen;
    }
    return refused("reads " + said + " from " + joined(library) +
                       ", which is no library of `cerastes --version` (installed: " + installed(table) + ")",
                   "run scripts/bootstrap.sh again if it was installed since, or name an installed one with --stdlib=");
}

std::vector<std::string> system_includes_of(bool c_mode, const Library& library,
                                            const std::vector<std::string>& c_includes)
{
    return c_mode ? c_includes : library.sys_includes;
}

std::optional<std::string> library_missing(const Library& library)
{
    namespace fs = std::filesystem;
    const std::string head {"the C++ library " + label_of(library) + " (the row " + library.value +
                            " of `cerastes --version`) is not installed any more: "};
    const std::string tail {"; run scripts/bootstrap.sh (decision 0083 item 5)"};
    std::error_code ec;
    if (library.directories.empty())
    {
        return head + "its row names no directory" + tail;
    }
    for (const std::string& d : library.directories)
    {
        if (!fs::is_directory(d, ec))
        {
            return head + d + " is not a directory" + tail;
        }
    }
    if (!fs::is_regular_file(fs::path(library.directories.front()) / "cstddef", ec))
    {
        return head + library.directories.front() + " holds no <cstddef>" + tail;
    }
    return std::nullopt;
}

std::string versions_line(const std::vector<Library>& table, bool mark_missing)
{
    std::string out {"C++ libraries (--stdlib=):"};
    for (std::size_t i {0U}; i < table.size(); ++i)
    {
        const Library& l {table[i]};
        out += (i == 0U ? " " : ", ") + l.value + " (" + l.name + " " + std::to_string(l.major) +
               (i == 0U ? ", default" : "") + (mark_missing && library_missing(l) ? ", not installed any more)" : ")");
    }
    return out;
}

std::vector<CxxLibraryRow> back_end_rows(const Library& chosen, bool c_mode, const std::vector<Library>& table)
{
    std::vector<CxxLibraryRow> out;
    if (c_mode)
    {
        return out;
    }
    auto add = [&out](const Library& l)
    {
        std::vector<std::string> dirs {canonical_directories(l)};
        for (const CxxLibraryRow& r : out)
        {
            if (r.dirs == dirs)
            {
                return;
            }
        }
        out.push_back(
            {label_of(l), l.name == "libc++" ? "_LIBCPP_VERSION" : "_GLIBCXX_RELEASE", l.major, std::move(dirs)});
    };
    add(chosen);
    for (const Library& l : table)
    {
        add(l);
    }
    return out;
}

std::string built_with(const std::vector<CxxLibraryRow>& rows, bool read)
{
    return read && !rows.empty() ? rows.front().label : std::string();
}

std::optional<std::string> library_directory_refusal(const std::string& dir, const std::vector<Library>& table)
{
    namespace fs = std::filesystem;
    std::error_code ec;
    // A directory that does not exist has no inode: the part of it that does is resolved, and its parents are asked.
    fs::path at {fs::weakly_canonical(fs::absolute(dir, ec), ec)};
    if (ec)
    {
        at = fs::path(dir);
    }
    while (!at.empty())
    {
        for (const Library& l : table)
        {
            for (const std::string& d : l.directories)
            {
                if (fs::equivalent(at, fs::path(d), ec))
                {
                    return "-I" + dir + " is not supported: it is, or lies under, " + d + ", a directory of the C++ " +
                           "library " + label_of(l) + " (the row " + l.value +
                           " of `cerastes --version`); a C++ library is read only as --stdlib= chooses it (decision " +
                           "0083 item 5)";
                }
            }
        }
        if (at == at.root_path())
        {
            break;
        }
        at = at.parent_path();
    }
    return std::nullopt;
}

} // namespace cerastes::cxx
