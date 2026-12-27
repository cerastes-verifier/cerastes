// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See pragma_gate.h.  The listing's lines (lexical.c, gen_raw_listing_output_for_curr_line and gen_rlisting_line_info): a
// source line starts with `N` (read) or `S` (in a skipped group), each physical line with its own code; `X` is the
// expansion of the line before; `L <line> "<name>"` enters the primary file, ` 1` an included one, ` 2` returns to the
// includer, and with no kind later on it is a `#line` or a linemarker; a diagnostic starts with its severity letter and a
// blank.
#include "pragma_gate.h"

#include <sys/stat.h>

#include <cstddef>
#include <cstdio>
#include <filesystem>
#include <optional>
#include <set>
#include <tuple>
#include <utility>

namespace cerastes {
namespace {

std::string trimmed(std::string s)
{
    while (!s.empty() &&
           (s.back() == ' ' || s.back() == '\t' || s.back() == '\f' || s.back() == '\v' || s.back() == '\r'))
    {
        s.pop_back();
    }
    return s;
}

using FileId = std::pair<dev_t, ino_t>;

std::optional<FileId> file_id(const std::string& path)
{
    struct stat st {};
    if (::stat(path.c_str(), &st) != 0)
    {
        return std::nullopt;
    }
    return FileId {st.st_dev, st.st_ino};
}

} // namespace

std::vector<std::string> written_lines(const std::string& text)
{
    std::vector<std::string> lines;
    std::size_t from {text.compare(0U, 3U, "\xEF\xBB\xBF") == 0 ? 3U : 0U};
    while (from < text.size())
    {
        const std::size_t end {text.find('\n', from)};
        const std::size_t to {end == std::string::npos ? text.size() : end};
        lines.push_back(trimmed(text.substr(from, to - from)));
        from = to + 1U;
    }
    return lines;
}

Listing parse_listing(const std::string& text)
{
    Listing out;
    std::vector<std::size_t> open; // the entries of the files that are being read
    std::size_t from {0U};
    while (from < text.size())
    {
        const std::size_t end {text.find('\n', from)};
        const std::size_t to {end == std::string::npos ? text.size() : end};
        const std::string line {text.substr(from, to - from)};
        from = to + 1U;
        if (line.empty())
        {
            return Listing {};
        }
        const char code {line[0U]};
        if (code == 'N' || code == 'S')
        {
            if (open.empty())
            {
                return Listing {};
            }
            out.files[open.back()].lines.emplace_back(code, trimmed(line.substr(1U)));
        }
        else if (code == 'L')
        {
            const std::size_t first {line.find('"')};
            const std::size_t last {line.rfind('"')};
            if (line.compare(0U, 2U, "L ") != 0 || first == std::string::npos || last <= first)
            {
                return Listing {};
            }
            const std::string name {line.substr(first + 1U, last - first - 1U)};
            const std::string kind {line.substr(last + 1U)};
            // a name is written unescaped: one that holds a quote or a control character cannot be told from the rest
            for (const char c : name)
            {
                if (c == '"' || static_cast<unsigned char>(c) < 0x20U || c == 0x7F)
                {
                    return Listing {};
                }
            }
            if (kind.empty() && !open.empty())
            {
                // a `#line` or a linemarker renames what is read: the lines are still the file's, and the name is not used
                continue;
            }
            if ((kind.empty() && open.empty()) || (kind == " 1" && !open.empty()))
            {
                open.push_back(out.files.size());
                out.files.push_back({name, {}});
            }
            else if (kind == " 2" && open.size() > 1U)
            {
                open.pop_back();
            }
            else
            {
                return Listing {};
            }
        }
        else if (code != 'X' &&
                 (std::string("RWECrwec?").find(code) == std::string::npos || line.size() < 2U || line[1U] != ' '))
        {
            return Listing {};
        }
    }
    out.usable = !out.files.empty();
    return out;
}

bool skipped_everywhere(const Listing& listing, const std::string& path, const std::vector<std::string>& lines,
                        unsigned long first, unsigned long last)
{
    if (!listing.usable || first == 0U || last < first || last > lines.size())
    {
        return false;
    }
    const std::optional<FileId> wanted {file_id(path)};
    if (!wanted)
    {
        return false;
    }
    bool seen {false};
    for (const ListedFile& f : listing.files)
    {
        const std::optional<FileId> id {file_id(f.name)};
        if (!id)
        {
            return false; // a name that does not resolve could be this file
        }
        if (*id != *wanted)
        {
            continue;
        }
        if (f.lines.size() != lines.size())
        {
            return false;
        }
        for (std::size_t i {0U}; i < lines.size(); ++i)
        {
            if (f.lines[i].second != lines[i])
            {
                return false;
            }
        }
        for (unsigned long n {first}; n <= last; ++n)
        {
            if (f.lines[n - 1U].first != 'S')
            {
                return false;
            }
        }
        seen = true;
    }
    return seen;
}

std::vector<std::string> live_unlisted_pragmas(const std::vector<UnlistedPragma>& pragmas, const Listing (&listings)[2])
{
    std::vector<std::string> errors;
    std::set<std::tuple<dev_t, ino_t, unsigned long, unsigned long>> reported; // one report for a line of a file
    for (const UnlistedPragma& p : pragmas)
    {
        bool skipped {false};
        if (p.scanned != nullptr)
        {
            const std::vector<std::string> lines {written_lines(*p.scanned)};
            skipped = skipped_everywhere(listings[0], p.file, lines, p.line, p.last_line) &&
                      skipped_everywhere(listings[1], p.file, lines, p.line, p.last_line);
        }
        if (skipped)
        {
            continue;
        }
        const std::optional<FileId> id {file_id(p.file)};
        if (!id || reported.insert({id->first, id->second, p.line, p.col}).second)
        {
            errors.push_back(p.error);
        }
    }
    return errors;
}

ReadingsResult check_unlisted_pragmas(const std::vector<UnlistedPragma>& pragmas, const std::vector<std::string>& edg,
                                      const std::string& primary, bool cplusplus, const std::string& header,
                                      bool fail_a_listing)
{
    auto tool_failure = [](const std::string& why)
    {
        return ReadingsResult {3, "cerastes: error: " + why + " (the program was not checked)\n"};
    };
    TwoReadings runs;
    std::string why;
    std::string out[2];
    if (!runs.start_listing(edg, primary, cplusplus, header, fail_a_listing, why) || !runs.finish_listing(out, why))
    {
        return tool_failure(why);
    }
    const Listing listings[2] {parse_listing(out[0]), parse_listing(out[1])};
    const std::vector<std::string> errors {live_unlisted_pragmas(pragmas, listings)};
    if (errors.empty())
    {
        return ReadingsResult {};
    }
    std::string err;
    for (const std::string& e : errors)
    {
        err += e;
    }
    // the front end's summary line, which these errors come too late for
    err += std::to_string(errors.size()) + " error" + (errors.size() == 1U ? "" : "s") +
           " detected in the compilation of \"" + primary + "\".\n";
    return ReadingsResult {2, err};
}

} // namespace cerastes
