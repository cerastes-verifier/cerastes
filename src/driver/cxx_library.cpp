// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "cxx_library.h"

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

std::string versions_line(const std::vector<Library>& table)
{
    std::string out {"C++ libraries (--stdlib=):"};
    for (std::size_t i {0U}; i < table.size(); ++i)
    {
        const Library& l {table[i]};
        out += (i == 0U ? " " : ", ") + l.value + " (" + l.name + " " + std::to_string(l.major) +
               (i == 0U ? ", default)" : ")");
    }
    return out;
}

} // namespace cerastes::cxx
