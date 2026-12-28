// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "cxx_library.h"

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

} // namespace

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
