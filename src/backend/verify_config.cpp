// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "verify_config.h"

#include <climits>
#include <cstdlib>

namespace cerastes {

VerifyConfig& verify_config()
{
    static VerifyConfig c;
    return c;
}

int front_end_exit_status(const VerifyOutput& out, int edg_status)
{
    if (out.internal_inconsistency)
    {
        return 3;
    }
    return edg_status != 0 ? 2 : 0;
}

std::string canonical_path(const std::string& path)
{
    if (path.empty())
    {
        return "";
    }
    char buf[PATH_MAX];
    if (::realpath(path.c_str(), buf) == nullptr)
    {
        return "";
    }
    return buf;
}

bool says_major_version(const std::string& text, const std::string& macro, int major)
{
    const std::size_t at {text.find(macro)};
    if (at == std::string::npos)
    {
        return false;
    }
    std::size_t k {at + macro.size()};
    while (k < text.size() && (text[k] == ' ' || text[k] == '\t'))
    {
        ++k;
    }
    long value {0};
    const std::size_t from {k};
    while (k < text.size() && text[k] >= '0' && text[k] <= '9' && value < 100000000L)
    {
        value = value * 10L + static_cast<long>(text[k] - '0');
        ++k;
    }
    const bool digits {k != from};
    while (k < text.size() && (text[k] == ' ' || text[k] == '\t' || text[k] == '\n' || text[k] == '\r'))
    {
        ++k;
    }
    if (!digits || k != text.size())
    {
        return false;
    }
    return (macro == "_LIBCPP_VERSION" ? value / 10000L : value) == static_cast<long>(major);
}

bool path_is_under(const std::string& path, const std::string& dir)
{
    if (dir.empty() || path.size() <= dir.size())
    {
        return false;
    }
    if (path.compare(0U, dir.size(), dir) != 0)
    {
        return false;
    }
    // Whole components: the next character must start a new one, unless the directory is "/" itself.
    return dir.back() == '/' || path[dir.size()] == '/';
}

std::string user_system_directory()
{
    return canonical_path("/usr/local/include");
}

std::vector<std::string> platform_include_options(const std::vector<std::string>& dirs, const std::string& user_dir)
{
    std::vector<std::string> out;
    for (const std::string& d : dirs)
    {
        const bool ordinary {!user_dir.empty() && canonical_path(d) == user_dir};
        out.push_back((ordinary ? "-I" : "--sys_include=") + d);
    }
    return out;
}

std::vector<std::string> system_directories(const std::vector<std::string>& dirs,
                                            const std::vector<std::string>& user_dirs,
                                            const std::vector<std::string>& library_dirs)
{
    std::vector<std::string> users;
    users.push_back(user_system_directory());
    for (const std::string& u : user_dirs)
    {
        users.push_back(canonical_path(u));
    }
    std::vector<std::string> out;
    for (const std::string& d : dirs)
    {
        std::string c {canonical_path(d)};
        if (c.empty())
        {
            continue;
        }
        bool user {false};
        for (const std::string& u : users)
        {
            if (!u.empty() && u == c)
            {
                user = true;
            }
        }
        if (user)
        {
            continue;
        }
        bool library {false};
        for (const std::string& l : library_dirs)
        {
            if (!l.empty() && (l == c || path_is_under(c, l)))
            {
                library = true;
            }
        }
        if (library)
        {
            continue;
        }
        bool seen {false};
        for (const std::string& o : out)
        {
            if (o == c)
            {
                seen = true;
            }
        }
        if (!seen)
        {
            out.push_back(c);
        }
    }
    return out;
}

bool is_library_file(const std::vector<std::string>& library_dirs, const std::string& path)
{
    std::string c {canonical_path(path)};
    if (c.empty())
    {
        return false;
    }
    for (const std::string& d : library_dirs)
    {
        if (path_is_under(c, d))
        {
            return true;
        }
    }
    return false;
}

bool is_library_file(const std::string& path)
{
    return is_library_file(verify_config().library_dirs, path);
}

bool is_vlibc_source_file(const std::vector<std::string>& vlibc_source_dirs, const std::string& path)
{
    // The same decision as a library file's: canonical path, whole components, strictly below.
    return is_library_file(vlibc_source_dirs, path);
}

bool is_system_file(const std::vector<std::string>& system_dirs, const std::string& cerastes_header,
                    const std::string& path, const std::vector<std::string>& library_dirs)
{
    std::string c {canonical_path(path)};
    if (c.empty())
    {
        return false; // cannot be resolved: not a system file (fail closed)
    }
    for (const std::string& d : library_dirs)
    {
        if (path_is_under(c, d))
        {
            return false; // a library file is verified (decision 0046 item 3)
        }
    }
    if (!cerastes_header.empty() && c == cerastes_header)
    {
        return true;
    }
    for (const std::string& d : system_dirs)
    {
        if (path_is_under(c, d))
        {
            return true;
        }
    }
    return false;
}

bool is_system_file(const std::string& path)
{
    const VerifyConfig& c {verify_config()};
    return is_system_file(c.system_dirs, c.cerastes_header, path, c.library_dirs);
}

bool is_program_file(const std::vector<std::string>& system_dirs, const std::string& cerastes_header,
                     const std::vector<std::string>& library_dirs, const std::vector<std::string>& vlibc_source_dirs,
                     const std::string& path)
{
    return !is_system_file(system_dirs, cerastes_header, path, library_dirs) && !is_library_file(library_dirs, path) &&
           !is_vlibc_source_file(vlibc_source_dirs, path);
}

} // namespace cerastes
