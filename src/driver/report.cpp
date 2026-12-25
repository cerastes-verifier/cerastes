// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "report.h"

#include <algorithm>
#include <cstdlib>
#include <set>
#include <sstream>
#include <tuple>

namespace cerastes {
namespace {

std::vector<std::string> split_tabs(const std::string& line)
{
    std::vector<std::string> out;
    size_t start {0U};
    for (;;)
    {
        size_t t {line.find('\t', start)};
        if (t == std::string::npos)
        {
            out.push_back(line.substr(start));
            return out;
        }
        out.push_back(line.substr(start, t - start));
        start = t + 1U;
    }
}

bool parse_int(const std::string& s, int* out)
{
    if (s.empty())
    {
        return false;
    }
    char* end {nullptr};
    long v {std::strtol(s.c_str(), &end, 10)};
    if (*end != '\0' || v < 0 || v > 100000000L)
    {
        return false;
    }
    *out = static_cast<int>(v);
    return true;
}

// The brackets a map row may carry, one id and one reason each; any other is refused (decision 0059 item 7; record 0077 item 12).
bool marked_id_ok(const std::string& id, const std::string& reason)
{
    return (id == "assert.failed" && reason == "insufficient.permission") ||
           (id == "fold.failed" && (reason == "assertion.false" || reason == "insufficient.permission"));
}

// Rows of one line and id that say the same thing: the map may repeat an entry.
bool same_entry(const MapRow& a, const MapRow& b)
{
    return a.category == b.category && a.file == b.file && a.line == b.line && a.message == b.message &&
           a.expected_reason == b.expected_reason;
}

} // namespace

std::vector<MapRow> parse_position_map(const std::string& text, std::string* problem)
{
    std::vector<MapRow> rows;
    std::istringstream in(text);
    std::string line;
    int number {0};
    while (std::getline(in, line))
    {
        ++number;
        if (line.empty())
        {
            continue;
        }
        std::vector<std::string> f {split_tabs(line)};
        MapRow r;
        if ((f.size() != 7U && f.size() != 8U) || !parse_int(f[0U], &r.vpr_line) || !parse_int(f[4U], &r.line) ||
            !parse_int(f[5U], &r.column))
        {
            if (problem)
            {
                *problem = "the position map line " + std::to_string(number) + " is malformed";
            }
            return rows;
        }
        r.viper_id = f[1U];
        const size_t open {r.viper_id.find('[')};
        if (open != std::string::npos)
        {
            // `assert.failed[insufficient.permission]`, a marked range row, or one of the two rows of a K2 walk's `fold` line; any other bracket is refused
            const std::string base {r.viper_id.substr(0U, open)};
            std::string reason {r.viper_id.substr(open + 1U)};
            const bool closed {!reason.empty() && reason.back() == ']'};
            if (closed)
            {
                reason.pop_back();
            }
            if (!closed || !marked_id_ok(base, reason))
            {
                if (problem)
                {
                    *problem = "the position map line " + std::to_string(number) + " has a malformed error id";
                }
                return rows;
            }
            r.viper_id = base;
            r.expected_reason = reason;
        }
        r.category = f[2U];
        r.file = f[3U];
        r.message = f[6U];
        if (f.size() == 8U)
        {
            // `<file>:<line>:<text>`: the file may contain no colon (paths are repository-relative or absolute
            // without one); the text may.
            const std::string& n {f[7U]};
            size_t a {n.find(':')};
            size_t b {a == std::string::npos ? a : n.find(':', a + 1U)};
            if (b == std::string::npos || !parse_int(n.substr(a + 1U, b - a - 1U), &r.note_line))
            {
                if (problem)
                {
                    *problem = "the position map line " + std::to_string(number) + " has a malformed note";
                }
                return rows;
            }
            r.has_note = true;
            r.note_file = n.substr(0U, a);
            r.note_text = n.substr(b + 1U);
        }
        rows.push_back(std::move(r));
    }
    return rows;
}

MappedVerdict map_errors(const SiliconVerdict& verdict, const std::vector<MapRow>& map, const std::string& vpr_name)
{
    MappedVerdict out;
    std::set<std::string> failures;
    if (!verdict.problem.empty())
    {
        failures.insert(verdict.problem);
    }
    for (const SiliconError& e : verdict.errors)
    {
        if (e.viper_id == "unknown" || e.reason == "unknown")
        {
            failures.insert("Silicon reported an error that is not a known kind: " + e.message);
            continue;
        }
        if (e.reason == "timeout")
        {
            failures.insert("the solver timed out: " + e.message);
            continue;
        }
        if (e.file != vpr_name || e.line <= 0)
        {
            failures.insert("Silicon reported an error without a position in the program: " + e.message);
            continue;
        }
        // the different entries for this line and id
        std::vector<const MapRow*> hits;
        for (const MapRow& r : map)
        {
            if (r.vpr_line != e.line || r.viper_id != e.viper_id)
            {
                continue;
            }
            const bool seen {std::any_of(hits.begin(), hits.end(),
                                         [&r](const MapRow* h)
                                         {
                                             return same_entry(*h, r);
                                         })};
            if (!seen)
            {
                hits.push_back(&r);
            }
        }
        if (hits.empty())
        {
            failures.insert("Silicon reported " + e.viper_id + " at line " + std::to_string(e.line) +
                            " of the program, which the position map does not explain: " + e.message);
            continue;
        }
        const MapRow* first {hits.front()};
        // One line may hold two entries of one id only when both are marked and their reasons differ (record 0077 item 12): Silicon's reason picks the row.
        const bool pair {hits.size() == 2U && !hits[0U]->expected_reason.empty() &&
                         !hits[1U]->expected_reason.empty() && hits[0U]->expected_reason != hits[1U]->expected_reason};
        if (pair)
        {
            if (hits[1U]->expected_reason == e.reason)
            {
                first = hits[1U];
            }
            else if (hits[0U]->expected_reason != e.reason)
            {
                failures.insert("Silicon reported " + e.viper_id + " at line " + std::to_string(e.line) +
                                " of the program for the reason \"" + e.reason +
                                "\", which neither of the two rows on that line checks: " + e.message);
                continue;
            }
        }
        else if (hits.size() != 1U)
        {
            failures.insert("the position map has several different entries for " + e.viper_id + " at line " +
                            std::to_string(e.line) + " of the program");
            continue;
        }
        if (first->category == "internal")
        {
            // Only a defect of the encoder can fail one of these checks (0011 item 11).
            failures.insert(first->file + ":" + std::to_string(first->line) + ": " + first->message +
                            " (cerastes bug: " + e.message + ")");
            continue;
        }
        // The checks the encoder emits are assertions, preconditions, postconditions and invariants: each can fail only
        // because an assertion does not hold.  Any other reason (a division by zero Viper found, insufficient
        // permission, ...) is something the encoder did not mean to say (decision 0011 item 11).
        // A marked row is the exception: it accepts exactly its expected reason.  A marked range row (decision 0059 item 7) is a permission assertion, its failure is
        // the missing permission, and a failed assertion on it is something the encoder did not mean to say; the `fold` line of a K2 walk has one row per reason
        // (record 0077 item 12).
        // The second row of a `decreases` line with an instance measure (decision 0074 item 20): silver's predicateinstance
        // plugin reports the permission it could not find on the measured instance, id `predicateinstance.no.access`, and
        // only that reason is the row's failure.  No other row carries the id.
        const bool instance {e.viper_id == "predicateinstance.no.access"};
        const bool termination {e.viper_id == "termination.failed"};
        const bool marked {!first->expected_reason.empty()};
        const bool reason_ok {
            marked
                ? e.reason == first->expected_reason
                : (termination ? (e.reason == "tuple.false" || e.reason == "tuple.condition.false" ||
                                  e.reason == "termination.condition.false")
                               : (instance ? e.reason == "insufficient.permission" : e.reason == "assertion.false"))};
        if (!reason_ok)
        {
            failures.insert(
                "Silicon reported " + e.viper_id + " at line " + std::to_string(e.line) +
                " of the program for the reason \"" + e.reason + "\", not " +
                (marked ? "the reason \"" + first->expected_reason + "\" that the row checks"
                        : (termination
                               ? "a termination measure that fails"
                               : (instance ? "the missing permission \"insufficient.permission\" on a measured instance"
                                           : "a failed assertion"))) +
                ": " + e.message);
            continue;
        }
        UserError u;
        u.file = first->file;
        u.line = first->line;
        u.category = first->category;
        u.message = first->message;
        u.has_note = first->has_note;
        u.note_file = first->note_file;
        u.note_line = first->note_line;
        u.note_text = first->note_text;
        out.errors.push_back(std::move(u));
    }
    std::sort(out.errors.begin(), out.errors.end(),
              [](const UserError& a, const UserError& b)
              {
                  return std::tie(a.file, a.line, a.category, a.message, a.note_file, a.note_line, a.note_text) <
                         std::tie(b.file, b.line, b.category, b.message, b.note_file, b.note_line, b.note_text);
              });
    out.errors.erase(std::unique(out.errors.begin(), out.errors.end(),
                                 [](const UserError& a, const UserError& b)
                                 {
                                     return render_error(a) == render_error(b);
                                 }),
                     out.errors.end());
    out.failures.assign(failures.begin(), failures.end());
    return out;
}

std::string render_error(const UserError& e)
{
    std::string s {e.file + ":" + std::to_string(e.line) + ": error: " + e.category + ": " + e.message + "\n"};
    if (e.has_note)
    {
        s += e.note_file + ":" + std::to_string(e.note_line) + ": note: " + e.note_text + "\n";
    }
    return s;
}

} // namespace cerastes
