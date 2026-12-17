// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The macro channel into protected files (macro_channel.h; decision 0011 item 4, "No program macro inside a trusted file").
//
// EDG fields used (third_party/edg/src/il_def.h):
//   il_header.num_macro_invocation_records, .root_macro_invocation_record_block (19071-19090): the invocation tree, set by
//     fe_wrapup before back_end(); record 0 is the unused NO_PARENT_MACRO_INVOCATION slot, a record with `assoc_macro == NULL`
//     is a placeholder for a multi-level pop (17505-17547).
//   a_macro_invocation_record.assoc_macro: the `#define` entry of the invoked macro (17522); .parent_macro_index: the
//     invocation in whose expansion this one occurred, or NO_PARENT_MACRO_INVOCATION for one in program text; .start: the
//     ORIGINAL position of the macro name (17526: a macro definition line when the invocation is part of another macro's
//     replacement list, the argument's own text when it came from an argument).
//   a_macro.is_predefined / .is_command_line_definition (17468-17475), .source_corresp.decl_position (the `#define` line).
#include "macro_channel.h"

#include <algorithm>
#include <cctype>
#include <cstring>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "render.h"
#include "verify_config.h"

namespace cerastes {

namespace {

// 0075 item 15 (V2): the one place that names vlibc's own source files (a verified file that is neither a system nor a library file).
// Commit M, cut without V2, makes both functions `return false;`.  A vlibc source file is protected (the body verified against the header's
// contract is the text it wrote: a macro of the program invoked from it would rewrite what is verified), and a macro that a vlibc source
// file defines and expands in a vlibc source file is that file's own use of its own macro (a twin that defines `return` and then includes
// vlibc's header is the channel: the header is a library file).
bool in_vlibc_source(a_seq_number seq)
{
    return seq_in_vlibc_source_file(seq);
}

bool is_vlibc_own_use(a_macro_ptr m, a_seq_number start)
{
    return in_vlibc_source(m->source_corresp.decl_position.seq) && in_vlibc_source(start);
}

// A protected file (verify_config.h): a system file by canonical path (which is also <cerastes.h>: "not a verified file", render.cpp),
// a library file (decision 0046 item 3), or one of vlibc's own source files.
bool seq_is_protected(a_seq_number seq)
{
    if (seq == 0U)
    {
        return false;
    }
    return seq_is_in_system_file(seq) || seq_in_library_file(seq) || in_vlibc_source(seq);
}

std::string macro_name_of(a_macro_ptr m)
{
    if (m->source_corresp.name != nullptr)
    {
        return m->source_corresp.name;
    }
    if (m->text == nullptr)
    {
        return "";
    }
    const char* t {m->text};
    t += std::strncmp(t, "#undef", 6U) == 0 ? 6 : std::strncmp(t, "#define", 7U) == 0 ? 7 : 0;
    while (*t == ' ' || *t == '\t')
    {
        ++t;
    }
    const char* e {t};
    while (std::isalnum(static_cast<unsigned char>(*e)) || *e == '_')
    {
        ++e;
    }
    return std::string(t, e);
}

// A macro of the program: not predefined, and defined on the command line (except the driver's own `__CERASTES__`) or in a verified
// file that is not a library file (a vlibc source file is one: is_vlibc_own_use), or with no position at all (fail closed).
bool is_program_defined(a_macro_ptr m)
{
    if (m->is_predefined)
    {
        return false;
    }
    if (m->is_command_line_definition)
    {
        return macro_name_of(m) != "__CERASTES__";
    }
    const a_seq_number seq {m->source_corresp.decl_position.seq};
    if (seq == 0U)
    {
        return true;
    }
    return seq_in_verified_file(seq) && !seq_in_library_file(seq);
}

// The directive classifier (decision 0011 item 4, "No program macro inside a trusted file"; Audit M B1).  A line of a protected file is exempt
// when it belongs to a logical line that begins (after blanks) with `#`, then blanks, then `if` or `elif` and a character that is not part of an
// identifier, AND that logical line begins in code: the file is read from its top, backslash-newline continuations joined, with the state of block
// comments, line comments, string and character literals and (in C++) raw string literals kept, so that a line that begins inside a comment or
// a literal is no directive.  Where the text can be read two ways (the front end's reading is not known from the file alone), it is read every way
// and the line is exempt only when every reading says so (fail closed): a backslash followed by blanks before the newline is a splice or is not;
// `R"x(` begins a raw string or does not (C and C++); a quote with no closing quote on its logical line swallows the rest of the line or is
// one stray character; `'` after a number is a digit separator or begins a character literal.  A file with a lone carriage return or a trigraph
// `??/` (read by no one the same way) has no exempt line.
struct ExemptLines
{
    bool ok {false};
    std::vector<bool> exempt; // by 1-based physical line; index 0 unused
};

struct Reading
{
    bool lenient_splice;
    bool raw_strings;
    bool stray_quote;
    bool digit_separator;
};

bool is_ident_char(char c)
{
    return std::isalnum(static_cast<unsigned char>(c)) != 0 || c == '_';
}

// Where a logical line starts under one reading: its first physical line, the lexical state there (0 code, 1 block comment, 2 line comment,
// 3 raw string) and, in a raw string, the closing sequence.  Audit M2 B1': the readings that differ in the digit separator, the stray quote
// or the lenient splice are compared on these.
struct LineStart
{
    unsigned long first_phys;
    int state;
    std::string raw_close;

    bool operator==(const LineStart& o) const
    {
        return first_phys == o.first_phys && state == o.state && raw_close == o.raw_close;
    }
};

// One reading; returns the per-physical-line flags (all false when the reading cannot decide) and, in `starts`, where each logical line begins.
std::vector<bool> read_with(const std::string& text, std::size_t physical_lines, const Reading& rd,
                            std::vector<LineStart>& starts)
{
    const std::size_t n_text {text.size()};
    // Phase 2: the spliced characters, each with its physical line and whether a splice was removed just before it.
    std::vector<char> ch;
    std::vector<unsigned long> phys;
    std::vector<bool> after_splice;
    ch.reserve(n_text);
    phys.reserve(n_text);
    unsigned long ln {1U};
    bool spliced {false};
    for (std::size_t i {0U}; i < n_text;)
    {
        const char c {text[i]};
        if (c == '\\')
        {
            std::size_t j {i + 1U};
            while (rd.lenient_splice && j < n_text &&
                   (text[j] == ' ' || text[j] == '\t' || text[j] == '\f' || text[j] == '\v'))
            {
                ++j;
            }
            if (j < n_text && text[j] == '\r')
            {
                ++j;
            }
            if (j < n_text && text[j] == '\n')
            {
                i = j + 1U;
                ++ln;
                spliced = true;
                continue;
            }
        }
        ch.push_back(c);
        phys.push_back(ln);
        after_splice.push_back(spliced);
        spliced = false;
        if (c == '\n')
        {
            ++ln;
        }
        ++i;
    }
    const std::size_t n {ch.size()};

    struct Line
    {
        unsigned long first_phys;
        bool exempt;
    };
    std::vector<Line> lines;
    enum class St
    {
        code,
        block,
        line,
        raw
    };
    St st {St::code};
    std::string raw_close;
    std::size_t k {0U};
    bool poisoned {false};

    auto looks_like_if = [&](std::size_t at)
    {
        std::size_t i {at};
        auto blanks = [&]()
        {
            while (i < n && (ch[i] == ' ' || ch[i] == '\t'))
            {
                ++i;
            }
        };
        blanks();
        if (i >= n || ch[i] != '#')
        {
            return false;
        }
        ++i;
        blanks();
        for (const char* kw : {"if", "elif"})
        {
            const std::size_t len {std::strlen(kw)};
            bool match {i + len <= n};
            for (std::size_t q {0U}; match && q < len; ++q)
            {
                match = ch[i + q] == kw[q];
            }
            if (match && (i + len >= n || !is_ident_char(ch[i + len])))
            {
                return true;
            }
        }
        return false;
    };
    auto start_line = [&](std::size_t at)
    {
        if (at < n)
        {
            lines.push_back({phys[at], st == St::code && looks_like_if(at)});
            starts.push_back({phys[at], static_cast<int>(st), st == St::raw ? raw_close : std::string {}});
        }
    };
    start_line(0U);
    // consumes the character at k, starting a logical line after a newline (in the state `st` the newline leaves)
    auto advance = [&]()
    {
        const bool nl {ch[k] == '\n'};
        ++k;
        if (nl)
        {
            start_line(k);
        }
    };
    static const char* const raw_prefixes[] {"R", "LR", "uR", "UR", "u8R"};
    while (k < n && !poisoned)
    {
        const char c {ch[k]};
        switch (st)
        {
            case St::block:
                if (c == '*' && k + 1U < n && ch[k + 1U] == '/')
                {
                    k += 2U;
                    st = St::code;
                }
                else
                {
                    advance();
                }
                break;
            case St::line:
                if (c == '\n')
                {
                    st = St::code;
                }
                advance();
                break;
            case St::raw:
            {
                if (after_splice[k])
                {
                    poisoned = true; // a splice inside a raw string is not one: the two readings differ
                    break;
                }
                bool close {c == ')' && k + raw_close.size() <= n};
                for (std::size_t q {0U}; close && q < raw_close.size(); ++q)
                {
                    close = ch[k + q] == raw_close[q] && (q == 0U || !after_splice[k + q]);
                }
                if (close)
                {
                    k += raw_close.size();
                    st = St::code;
                }
                else
                {
                    advance();
                }
                break;
            }
            case St::code:
            {
                if (c == '/' && k + 1U < n && ch[k + 1U] == '*')
                {
                    st = St::block;
                    k += 2U;
                }
                else if (c == '/' && k + 1U < n && ch[k + 1U] == '/')
                {
                    st = St::line;
                    k += 2U;
                }
                else if (std::isalpha(static_cast<unsigned char>(c)) != 0 || c == '_')
                {
                    std::size_t e {k};
                    while (e < n && is_ident_char(ch[e]))
                    {
                        ++e;
                    }
                    const std::string id {ch.begin() + static_cast<std::ptrdiff_t>(k),
                                          ch.begin() + static_cast<std::ptrdiff_t>(e)};
                    bool prefix {false};
                    for (const char* p : raw_prefixes)
                    {
                        prefix = prefix || id == p;
                    }
                    k = e;
                    if (rd.raw_strings && prefix && k < n && ch[k] == '"')
                    {
                        // R"delim( ... )delim": the delimiter is up to 16 characters other than blanks, parentheses, backslash and quotes
                        std::size_t d {k + 1U};
                        std::string delim;
                        while (d < n && delim.size() <= 16U && ch[d] != '(' && ch[d] != ')' && ch[d] != '\\' &&
                               ch[d] != '"' && ch[d] != ' ' && ch[d] != '\t' && ch[d] != '\n' && ch[d] != '\r' &&
                               ch[d] != '\f' && ch[d] != '\v')
                        {
                            delim.push_back(ch[d]);
                            ++d;
                        }
                        if (d < n && ch[d] == '(' && delim.size() <= 16U)
                        {
                            raw_close = ")" + delim + "\"";
                            st = St::raw;
                            k = d + 1U;
                        }
                    }
                }
                else if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
                         (c == '.' && k + 1U < n && std::isdigit(static_cast<unsigned char>(ch[k + 1U])) != 0))
                {
                    // a preprocessing number, with `'` inside it a digit separator in one reading
                    ++k;
                    while (k < n)
                    {
                        const char d {ch[k]};
                        if (is_ident_char(d) || d == '.')
                        {
                            ++k;
                        }
                        else if ((d == '+' || d == '-') &&
                                 (ch[k - 1U] == 'e' || ch[k - 1U] == 'E' || ch[k - 1U] == 'p' || ch[k - 1U] == 'P'))
                        {
                            ++k;
                        }
                        else if (d == '\'' && rd.digit_separator && k + 1U < n && is_ident_char(ch[k + 1U]))
                        {
                            k += 2U;
                        }
                        else
                        {
                            break;
                        }
                    }
                }
                else if (c == '"' || c == '\'')
                {
                    std::size_t e {k + 1U};
                    bool closed {false};
                    while (e < n && ch[e] != '\n')
                    {
                        if (ch[e] == '\\' && e + 1U < n && ch[e + 1U] != '\n')
                        {
                            e += 2U;
                        }
                        else if (ch[e] == c)
                        {
                            closed = true;
                            break;
                        }
                        else
                        {
                            ++e;
                        }
                    }
                    if (closed)
                    {
                        k = e + 1U;
                    }
                    else
                    {
                        k = rd.stray_quote ? k + 1U : std::min(e, n);
                    }
                }
                else
                {
                    advance();
                }
                break;
            }
        }
    }
    std::vector<bool> out(physical_lines + 2U, false);
    if (poisoned)
    {
        return out;
    }
    for (std::size_t i {0U}; i < lines.size(); ++i)
    {
        const unsigned long from {lines[i].first_phys};
        const unsigned long to {i + 1U < lines.size() ? lines[i + 1U].first_phys : physical_lines + 1U};
        for (unsigned long l {from}; l < to && l <= physical_lines; ++l)
        {
            out[l] = lines[i].exempt;
        }
    }
    return out;
}

// Every reading of `text`; a line is exempt only when all readings say so.  The front end's reading of a quote after a number (a digit
// separator in live text, the start of a character literal in a skipped group) and of the other ambiguities depends on where the line is,
// which this pass does not know: so the readings that differ in the digit separator, the stray quote or the lenient splice (the raw-string
// reading is fixed by the language of the run, and is not compared) must agree on where every logical line starts and in which state; if any
// two disagree, the file has no exempt line (Audit M2 B1').
ExemptLines classify_text(const std::string& text)
{
    ExemptLines r;
    r.ok = true;
    std::size_t physical {1U};
    bool lone_cr {false};
    for (std::size_t i {0U}; i < text.size(); ++i)
    {
        if (text[i] == '\n')
        {
            ++physical;
        }
        else if (text[i] == '\r' && (i + 1U >= text.size() || text[i + 1U] != '\n'))
        {
            lone_cr = true;
        }
    }
    r.exempt.assign(physical + 2U, false);
    if (lone_cr || text.find("?\?/") != std::string::npos)
    {
        return r; // not exempt anywhere (fail closed)
    }
    r.exempt.assign(physical + 2U, true);
    std::vector<LineStart> first_starts[2];
    bool have_first[2] {false, false};
    bool disagree {false};
    for (unsigned mask {0U}; mask < 16U; ++mask)
    {
        const Reading rd {(mask & 1U) != 0U, (mask & 2U) != 0U, (mask & 4U) != 0U, (mask & 8U) != 0U};
        std::vector<LineStart> starts;
        const std::vector<bool> one {read_with(text, physical, rd, starts)};
        const std::size_t group {rd.raw_strings ? 1U : 0U};
        if (!have_first[group])
        {
            first_starts[group] = starts;
            have_first[group] = true;
        }
        else if (!(first_starts[group] == starts))
        {
            disagree = true;
        }
        for (std::size_t l {0U}; l < r.exempt.size(); ++l)
        {
            r.exempt[l] = r.exempt[l] && l < one.size() && one[l];
        }
    }
    if (disagree)
    {
        r.exempt.assign(physical + 2U, false);
        return r;
    }
    r.exempt[0] = false;
    return r;
}

const ExemptLines& exempt_lines_of(a_source_file_ptr f)
{
    static std::map<a_source_file_ptr, ExemptLines> cache;
    auto it {cache.find(f)};
    if (it != cache.end())
    {
        return it->second;
    }
    ExemptLines el;
    if (f != nullptr && f->full_name != nullptr)
    {
        std::ifstream in {f->full_name, std::ios::binary};
        if (in)
        {
            const std::string text {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
            el = classify_text(text);
        }
    }
    return cache.emplace(f, std::move(el)).first->second;
}

struct Where
{
    a_source_file_ptr file {nullptr};
    a_line_number line {0U};
};

Where physical_where(a_seq_number seq)
{
    Where w;
    a_boolean at_end {FALSE};
    conv_seq_to_physical_file_and_line(seq, &w.file, &w.line, &at_end);
    return w;
}

// The invocation tree as the pass reads it: any record it cannot find, or that is not of a kind it expects, is an internal error (the pass reports it and
// the run is a tool failure, exit status 3), never a skip.
struct Tree
{
    a_macro_invocation_record_block_ptr root;
    std::string problem; // the first inconsistency found, "" for none

    a_macro_invocation_record_ptr at(a_macro_invocation_record_index i)
    {
        a_macro_invocation_record_ptr r {nullptr};
        if (i > 0 && i < il_header.num_macro_invocation_records)
        {
            set_macro_inv_record_ptr_to_index(root, i, r);
        }
        if (r == nullptr && problem.empty())
        {
            problem = "the macro invocation record " + std::to_string(i) + " is not in the tree (of " +
                      std::to_string(il_header.num_macro_invocation_records) + ")";
        }
        return r;
    }
};

// The record that decides where `r` was invoked: `r` itself when its position is known; a name in the replacement list of a predefined or
// command-line macro has none (start.seq == 0), and is decided by its nearest ancestor with a position.  Null when no ancestor has one.
a_macro_invocation_record_ptr deciding_record(Tree& tree, a_macro_invocation_record_ptr r)
{
    for (unsigned long guard {0U}; guard <= il_header.max_macro_invocation_depth + 1U; ++guard)
    {
        if (r->start.seq != 0U)
        {
            return r;
        }
        if (r->parent_macro_index == NO_PARENT_MACRO_INVOCATION)
        {
            return nullptr;
        }
        r = tree.at(r->parent_macro_index);
        if (r == nullptr)
        {
            return nullptr;
        }
    }
    if (tree.problem.empty())
    {
        tree.problem = "the macro invocation tree is deeper than its recorded depth";
    }
    return nullptr;
}

// Whether the outermost invocation of record `r` lies in an `#if` or `#elif` line of a protected file.
bool root_is_in_if_directive(Tree& tree, a_macro_invocation_record_ptr r)
{
    // The tree is no deeper than max_macro_invocation_depth; the bound keeps a malformed tree from looping.
    for (unsigned long guard {0U};
         r->parent_macro_index != NO_PARENT_MACRO_INVOCATION && guard <= il_header.max_macro_invocation_depth + 1U;
         ++guard)
    {
        r = tree.at(r->parent_macro_index);
        if (r == nullptr)
        {
            return false;
        }
    }
    if (r->parent_macro_index != NO_PARENT_MACRO_INVOCATION || !seq_is_protected(r->start.seq))
    {
        return false;
    }
    const Where w {physical_where(r->start.seq)};
    if (w.file == nullptr)
    {
        return false;
    }
    const ExemptLines& el {exempt_lines_of(w.file)};
    return el.ok && w.line < el.exempt.size() && el.exempt[w.line];
}

} // namespace

bool line_is_if_or_elif_directive(const std::string& text, unsigned long line)
{
    const ExemptLines el {classify_text(text)};
    return line != 0U && line < el.exempt.size() && el.exempt[line];
}

bool report_program_macros_in_protected_files()
{
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    std::set<a_macro_ptr> reported;
    // One answer per macro: a header invokes the same few macros thousands of times.
    std::map<a_macro_ptr, bool> program_defined;
    auto from_program = [&](a_macro_ptr m)
    {
        auto it {program_defined.find(m)};
        if (it == program_defined.end())
        {
            it = program_defined.emplace(m, is_program_defined(m)).first;
        }
        return it->second;
    };
    bool any {false};
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            break;
        }
        if (r->assoc_macro == nullptr)
        {
            // EDG: a null macro only for a negative parent, a placeholder for a multi-level pop (il_def.h:17505-17524); anything else is unexpected
            if (r->parent_macro_index >= NO_PARENT_MACRO_INVOCATION)
            {
                tree.problem = "the macro invocation record " + std::to_string(i) + " has no macro and a parent";
            }
            continue;
        }
        if (r->parent_macro_index < NO_PARENT_MACRO_INVOCATION)
        {
            tree.problem = "the macro invocation record " + std::to_string(i) + " has a macro and a negative parent";
            break;
        }
        a_macro_ptr m {r->assoc_macro};
        if (reported.count(m) != 0U || !from_program(m))
        {
            continue;
        }
        // Where it was invoked: its own position, else its nearest ancestor's; with none known the position is unplaced, which is protected for a
        // program macro (fail closed).
        a_macro_invocation_record_ptr d {deciding_record(tree, r)};
        if (!tree.problem.empty())
        {
            break;
        }
        const bool unplaced {d == nullptr};
        if (!unplaced && !seq_is_protected(d->start.seq))
        {
            continue;
        }
        if (!unplaced && (is_vlibc_own_use(m, d->start.seq) || root_is_in_if_directive(tree, r)))
        {
            continue;
        }
        if (!tree.problem.empty())
        {
            break;
        }
        reported.insert(m);
        any = true;
        const Where w {unplaced ? Where() : physical_where(d->start.seq)};
        const std::string file {w.file != nullptr && w.file->file_name != nullptr ? w.file->file_name
                                : unplaced ? "no position the front end recorded"
                                           : "a file the front end did not name"};
        const std::string how {m->is_command_line_definition ? "defined on the command line" : "defined here"};
        const std::string name {macro_name_of(m)};
        const std::vector<std::string> args {
            name, how, file, unplaced || w.line == 0U ? std::string("unknown") : std::to_string(w.line)};
        if (m->is_command_line_definition || m->source_corresp.decl_position.seq == 0U)
        {
            report_at(Diag::program_macro_in_system_file, DiagPos(), args);
        }
        else
        {
            report(Diag::program_macro_in_system_file, m->source_corresp.decl_position, args);
        }
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
        return true;
    }
    return any;
}

} // namespace cerastes
