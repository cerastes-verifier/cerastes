// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
#include "report.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <set>
#include <sstream>
#include <tuple>
#include <utility>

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

// The C function whose Viper method is named `method` (decision 0088 item 2a): `f_<name>__<id>`, or `f_<name>__<id>__wf`, the method of its contract, which
// gives the same name.  Empty for every other method: `program_start`, the dispatchers of function pointers, the methods of a `pure` function or a getter.
std::string c_function_of(std::string method)
{
    static const std::string wf {"__wf"};
    // only at the end: a C function's own name may end in `__wf`, and its method is then `f_<name>__wf__<id>`
    if (method.size() > wf.size() && method.compare(method.size() - wf.size(), wf.size(), wf) == 0)
    {
        method.resize(method.size() - wf.size());
    }
    const size_t id {method.rfind("__")};
    if (method.rfind("f_", 0U) != 0U || id == std::string::npos || id <= 2U || id + 2U == method.size() ||
        method.find_first_not_of("0123456789", id + 2U) != std::string::npos)
    {
        return {};
    }
    return method;
}

// Every declaration head of a Viper program, in order: its line and the C function that owns what stands below it, empty when none does.  A head is a line that
// starts at column 0 and is neither a comment nor a brace; only a `method` head can have an owner.
std::vector<std::pair<int, std::string>> declaration_heads(const std::string& vpr)
{
    static const std::string method {"method "};
    std::vector<std::pair<int, std::string>> heads;
    std::istringstream in(vpr);
    std::string line;
    int number {0};
    while (std::getline(in, line))
    {
        ++number;
        if (line.empty() || line.front() == ' ' || line.front() == '{' || line.front() == '}' ||
            line.rfind("//", 0U) == 0U)
        {
            continue;
        }
        std::string owner;
        const size_t open {line.find('(')};
        if (line.rfind(method, 0U) == 0U && open != std::string::npos)
        {
            owner = c_function_of(line.substr(method.size(), open - method.size()));
        }
        heads.emplace_back(number, std::move(owner));
    }
    return heads;
}

// The owner of line `line`: that of the nearest head at or above it, empty when there is none.
std::string owner_of(const std::vector<std::pair<int, std::string>>& heads, int line)
{
    const auto after {std::upper_bound(heads.begin(), heads.end(), line,
                                       [](int l, const std::pair<int, std::string>& h)
                                       {
                                           return l < h.first;
                                       })};
    return after == heads.begin() ? std::string() : std::prev(after)->second;
}

// A failed row of category `internal` whose C function is known, held back until all errors of the run are read.
struct InternalFailure
{
    std::string owner;
    std::string text; // the line it gives as a tool failure
    InternalNote note;
};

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

MappedVerdict map_errors(const SiliconVerdict& verdict, const std::vector<MapRow>& map, const std::string& vpr_name,
                         const std::string& vpr)
{
    MappedVerdict out;
    std::set<std::string> failures;
    // decision 0088 item 2: the internal rows that may turn out explained, and the C functions that have a user error
    const std::vector<std::pair<int, std::string>> heads {declaration_heads(vpr)};
    std::vector<InternalFailure> internals;
    std::set<std::string> with_error;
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
            std::string text {first->file + ":" + std::to_string(first->line) + ": " + first->message +
                              " (cerastes bug: " + e.message + ")"};
            // Record 0088 item 2b: a line that holds two rows is not covered; nor is a row that stands in no C function's method.
            std::string owner {pair ? std::string() : owner_of(heads, e.line)};
            if (owner.empty())
            {
                failures.insert(std::move(text));
            }
            else
            {
                // held per Silicon error, so that equal texts of two functions are not merged before the test
                internals.push_back({std::move(owner), std::move(text), {first->file, first->line, first->message}});
            }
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
        // the function of an error is that of its own row in the program, not of its C line (record 0088 item 2a)
        with_error.insert(owner_of(heads, e.line));
    }
    // Record 0088 item 2a: the rows are notes only when nothing else failed and every one of them stands in a function with an error of its own.  `owner` is
    // never empty, so an error outside every C function explains nothing.
    const bool explained {failures.empty() && std::all_of(internals.begin(), internals.end(),
                                                          [&with_error](const InternalFailure& f)
                                                          {
                                                              return with_error.count(f.owner) != 0U;
                                                          })};
    for (InternalFailure& f : internals)
    {
        if (explained)
        {
            out.notes.push_back(std::move(f.note));
        }
        else
        {
            failures.insert(std::move(f.text));
        }
    }
    std::sort(out.notes.begin(), out.notes.end(),
              [](const InternalNote& a, const InternalNote& b)
              {
                  return std::tie(a.file, a.line, a.message) < std::tie(b.file, b.line, b.message);
              });
    out.notes.erase(std::unique(out.notes.begin(), out.notes.end(),
                                [](const InternalNote& a, const InternalNote& b)
                                {
                                    return std::tie(a.file, a.line, a.message) == std::tie(b.file, b.line, b.message);
                                }),
                    out.notes.end());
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

std::string render_note(const InternalNote& n)
{
    return n.file + ":" + std::to_string(n.line) +
           ": note: an internal check of cerastes failed as well: " + n.message +
           " (mend the errors of this function first; a note that stays without them is a bug in cerastes)\n";
}

} // namespace cerastes
