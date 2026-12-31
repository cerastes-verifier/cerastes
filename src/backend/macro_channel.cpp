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
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <vector>

#include "annotation_checks.h"
#include "config_macros.h"
#include "diagnostics.h"
#include "edg_il.h"
#include "il_query.h"
#include "pp_scan.h"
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

namespace {

// A protected file by its name (seq_is_protected's three tests): a file record of the tree has no position of its own to ask by
bool name_is_protected(const char* full_name)
{
    const VerifyConfig& cfg {verify_config()};
    const std::string c {canonical_path(full_name)};
    return !c.empty() && (is_system_file(cfg.system_dirs, cfg.cerastes_header, c, cfg.library_dirs) ||
                          is_library_file(cfg.library_dirs, c) || is_vlibc_source_file(cfg.vlibc_source_dirs, c));
}

// Record 0076 items 25 and 26: every file record but the primary one, with the line of the primary file that brings it in
void collect_include_files(IncludeFacts& out, std::map<a_source_file_ptr, std::size_t>& index)
{
    a_source_file_ptr primary {il_header.primary_source_file};
    struct Pending
    {
        a_source_file_ptr file;
        unsigned long include_line;
        std::string includer;
    };
    std::vector<Pending> pending;
    for (a_source_file_ptr f {primary->first_child_file}; f != nullptr; f = f->next)
    {
        // the line before the file's first one holds the directive that opens it (as system_read.cpp places an include)
        const Where w {f->first_seq_number > 1U ? physical_where(f->first_seq_number - 1U) : Where()};
        pending.push_back({f, w.file == primary ? static_cast<unsigned long>(w.line) : 0UL, std::string()});
    }
    // a file that the front end opens beside the primary one: no line brings it in
    for (a_source_file_ptr f {primary->next}; f != nullptr; f = f->next)
    {
        pending.push_back({f, 0UL, std::string()});
    }
    while (!pending.empty())
    {
        const Pending p {pending.back()};
        pending.pop_back();
        // a record without a name is one of a `#line`, which no verified file may hold: its text is its parent's
        if (p.file->full_name != nullptr)
        {
            index.emplace(p.file, out.files.size());
            out.files.push_back({p.file->full_name, !name_is_protected(p.file->full_name), p.include_line, p.includer});
        }
        for (a_source_file_ptr c {p.file->first_child_file}; c != nullptr; c = c->next)
        {
            pending.push_back(
                {c, p.include_line, p.file->full_name != nullptr ? std::string(p.file->full_name) : p.includer});
        }
    }
}

} // namespace

void collect_include_facts(IncludeFacts& out)
{
    out = IncludeFacts {};
    a_source_file_ptr primary {il_header.primary_source_file};
    if (primary == nullptr || primary->full_name == nullptr)
    {
        return; // the driver takes what was not collected for an internal error
    }
    out.collected = true;
    out.primary = primary->full_name;
    std::map<a_source_file_ptr, std::size_t> index;
    collect_include_files(out, index);
    // a run that opens no user header asks nothing more
    bool user_header {false};
    for (const IncludeFile& f : out.files)
    {
        user_header = user_header || f.user;
    }
    if (!user_header)
    {
        return;
    }
    for (a_macro_ptr m {il_header.macros}; m != nullptr; m = m->next)
    {
        const Where w {physical_where(m->source_corresp.decl_position.seq)};
        if (w.file == primary)
        {
            out.primary_macros.push_back(
                {static_cast<unsigned long>(w.line), macro_name_of(m), static_cast<bool>(m->is_undef)});
        }
    }
    auto place = [](const Where& w)
    {
        return std::pair<std::string, unsigned long> {
            w.file != nullptr && w.file->full_name != nullptr ? w.file->full_name : "",
            static_cast<unsigned long>(w.line)};
    };
    auto user_file = [&](const Where& w, std::size_t& at)
    {
        const auto it {w.file != nullptr ? index.find(w.file) : index.end()};
        if (it == index.end() || !out.files[it->second].user)
        {
            return false;
        }
        at = it->second;
        return true;
    };
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    // of each record with a macro, its outermost invocation (a parent is recorded before its children); 0 for a placeholder
    std::vector<a_macro_invocation_record_index> roots(static_cast<std::size_t>(count), 0);
    std::set<a_macro_ptr> listed;
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            break;
        }
        if (r->assoc_macro == nullptr)
        {
            if (r->parent_macro_index >= NO_PARENT_MACRO_INVOCATION)
            {
                tree.problem = "the macro invocation record " + std::to_string(i) + " has no macro and a parent";
            }
            continue;
        }
        a_macro_invocation_record_index root {i};
        if (r->parent_macro_index != NO_PARENT_MACRO_INVOCATION)
        {
            const a_macro_invocation_record_index p {r->parent_macro_index};
            if (p < NO_PARENT_MACRO_INVOCATION || p >= i || roots[static_cast<std::size_t>(p)] == 0)
            {
                tree.problem =
                    "the macro invocation record " + std::to_string(i) + " has the parent " + std::to_string(p);
                break;
            }
            root = roots[static_cast<std::size_t>(p)];
        }
        roots[static_cast<std::size_t>(i)] = root;
        a_macro_invocation_record_ptr outer {tree.at(root)};
        if (outer == nullptr)
        {
            break;
        }
        const Where own {physical_where(r->start.seq)};
        const Where rooted {physical_where(outer->start.seq)};
        const Where end {physical_where(r->end.seq)};
        a_macro_ptr m {r->assoc_macro};
        // item 25 (ii): expanded outside the primary file, or at a place that is not known
        if ((own.file != primary || rooted.file != primary) && listed.insert(m).second)
        {
            // the place named in the report: one that is known, where there is one
            const bool own_known {own.file != nullptr && own.file != primary};
            out.expanded_elsewhere.emplace(macro_name_of(m),
                                           place(own_known ? own : (rooted.file != primary ? rooted : Where())));
        }
        if (i == root && (rooted.file == nullptr || rooted.file == primary))
        {
            out.primary_uses.push_back(
                {static_cast<unsigned long>(rooted.line), static_cast<unsigned long>(end.line), end.file == primary});
        }
        std::size_t at {0U};
        const bool rooted_in_header {user_file(rooted, at)};
        if (rooted_in_header && (end.file == nullptr || (end.file != rooted.file && end.file != own.file)))
        {
            out.unfinished.push_back(at);
        }
        if ((rooted_in_header || user_file(own, at)) && macro_name_of(m) == "__BASE_FILE__")
        {
            out.base_file_uses.push_back(at);
        }
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
    }
}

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

std::vector<a_macro_ptr> program_macros_in_protected_conditions()
{
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    std::vector<a_macro_ptr> found;
    std::set<a_macro_ptr> seen;
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            break;
        }
        a_macro_ptr m {r->assoc_macro};
        if (m == nullptr || seen.count(m) != 0U || !is_program_defined(m) || !root_is_in_if_directive(tree, r))
        {
            continue;
        }
        // vlibc's own macro in vlibc's own condition is that file's text
        a_macro_invocation_record_ptr d {deciding_record(tree, r)};
        if (d != nullptr && is_vlibc_own_use(m, d->start.seq))
        {
            continue;
        }
        seen.insert(m);
        found.push_back(m);
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
    }
    return found;
}

#if !EXTRA_SOURCE_POSITIONS_IN_IL
// clang-format off
#error "record 0075 item 10 (l) reads the end of an operator's parentheses (a_macro_invocation_record.end): set EXTRA_SOURCE_POSITIONS_IN_IL"
// clang-format on
#endif

namespace {

bool is_file_query(a_macro_ptr m)
{
    const std::string n {macro_name_of(m)};
    return n == "__has_include" || n == "__has_include_next" || n == "__has_embed";
}

// The outermost invocation of record `i` (`i` itself when it occurred in program text); 0 when the tree is inconsistent (`tree.problem`).
a_macro_invocation_record_index root_of(Tree& tree, a_macro_invocation_record_index i)
{
    for (unsigned long guard {0U}; guard <= il_header.max_macro_invocation_depth + 1U; ++guard)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            return 0;
        }
        if (r->assoc_macro == nullptr)
        {
            tree.problem =
                "the macro invocation record " + std::to_string(i) + " is a placeholder inside an invocation";
            return 0;
        }
        if (r->parent_macro_index == NO_PARENT_MACRO_INVOCATION)
        {
            return i;
        }
        // A parent is recorded before its children (macro.c, register_macro_invocation); anything else is unexpected.
        if (r->parent_macro_index < NO_PARENT_MACRO_INVOCATION || r->parent_macro_index >= i)
        {
            tree.problem = "the macro invocation record " + std::to_string(i) + " has the parent " +
                           std::to_string(r->parent_macro_index);
            return 0;
        }
        i = r->parent_macro_index;
    }
    tree.problem = "the macro invocation tree is deeper than its recorded depth";
    return 0;
}

bool in_verified_text(const a_simple_source_position& p)
{
    return p.seq != 0U && seq_in_verified_file(p.seq);
}

DiagPos place_of(const a_simple_source_position& s)
{
    a_source_position p {};
    p.seq = s.seq;
    p.column = s.column;
    return diag_position(p);
}

} // namespace

void report_file_queries_of_the_program(const std::set<std::pair<std::string, unsigned long>>& written)
{
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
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
    std::vector<a_macro_invocation_record_index> operators;
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r != nullptr && r->assoc_macro != nullptr && is_file_query(r->assoc_macro))
        {
            operators.push_back(i);
        }
    }
    for (a_macro_invocation_record_index k : operators)
    {
        if (!tree.problem.empty())
        {
            break;
        }
        a_macro_invocation_record_ptr op {tree.at(k)};
        if (op == nullptr)
        {
            break;
        }
        const std::string name {macro_name_of(op->assoc_macro)};
        if (op->start.seq != 0U)
        {
            // Written where (h) refused it (`__has_include` itself, or the written left operand of `__has_include ## _next`): refused
            // on that line already.
            const Where w {physical_where(op->start.seq)};
            if (w.file != nullptr && w.file->full_name != nullptr &&
                written.count({std::string(w.file->full_name), static_cast<unsigned long>(w.line)}) != 0U)
            {
                continue;
            }
        }
        const a_macro_invocation_record_index root {root_of(tree, k)};
        if (root == 0)
        {
            break;
        }
        // The records of the evaluation, in index order.  The front end records an operator after it has read the operand, so every
        // invocation made while it read the operand lies between the operator's name and the operator's own record.  For an operator
        // that is its own root: the run of records just before it whose roots lie at or after its name (a root with no position is
        // taken, and steers); the end of the parentheses is no bound, since a macro of the program can supply the `)` and the record's
        // `end` is then that macro's line (Audit 1, issue 1).  For an operator nested in a root: every record from the root to the
        // operator, whatever its root (an operand read from the text after the root's expansion is a root of its own, recorded in
        // between: Audit 1, issue 2).  Then the rest of the root's expansion: the records after the operator whose root is the root.
        std::vector<a_macro_invocation_record_ptr> members;
        bool unplaced_operand {false};
        if (root == k)
        {
            std::vector<a_macro_invocation_record_ptr> operand;
            // an operator with no position is steered (below) whatever its operand
            for (a_macro_invocation_record_index j {k - 1}; j > 0 && op->start.seq != 0U; --j)
            {
                a_macro_invocation_record_ptr r {tree.at(j)};
                if (r == nullptr)
                {
                    break;
                }
                if (r->assoc_macro == nullptr)
                {
                    continue; // a placeholder for a multi-level pop
                }
                const a_macro_invocation_record_index jr {root_of(tree, j)};
                a_macro_invocation_record_ptr rr {jr != 0 ? tree.at(jr) : nullptr};
                if (rr == nullptr)
                {
                    break;
                }
                if (rr->start.seq == 0U)
                {
                    unplaced_operand = true;
                }
                else if (std::make_pair(rr->start.seq, rr->start.column) <
                         std::make_pair(op->start.seq, op->start.column))
                {
                    break;
                }
                operand.push_back(r);
            }
            members.assign(operand.rbegin(), operand.rend());
            members.push_back(op);
        }
        else
        {
            for (a_macro_invocation_record_index j {root}; j <= k; ++j)
            {
                a_macro_invocation_record_ptr r {tree.at(j)};
                if (r == nullptr)
                {
                    break;
                }
                if (r->assoc_macro != nullptr)
                {
                    members.push_back(r);
                }
            }
        }
        for (a_macro_invocation_record_index j {k + 1}; j < count; ++j)
        {
            a_macro_invocation_record_ptr r {tree.at(j)};
            if (r == nullptr)
            {
                break;
            }
            if (r->assoc_macro == nullptr)
            {
                continue;
            }
            if (root_of(tree, j) != root)
            {
                break;
            }
            members.push_back(r);
        }
        if (!tree.problem.empty())
        {
            break;
        }
        a_macro_invocation_record_ptr top {tree.at(root)};
        bool steered {top->start.seq == 0U || unplaced_operand};
        for (a_macro_invocation_record_ptr r : members)
        {
            if (from_program(r->assoc_macro) || in_verified_text(r->start))
            {
                steered = true;
            }
        }
        // An operand written as text has no record (re-read 2, issue 1: a system header that ends with the bare operator name, the
        // operand in the includer's text).  `end` is the original position of the `)` (of the token after it, for `__has_embed`):
        // one in the program's text steers; and an operator that is its own root keeps its operand only between its name and that
        // end, in the same file, so an end that is unknown, before the name or in another file (an operand finished across a file's
        // end, or a `)` from a macro, whose record decides above) steers too.
        if (in_verified_text(op->end))
        {
            steered = true;
        }
        if (root == k && op->start.seq != 0U)
        {
            const Where from {physical_where(op->start.seq)};
            const Where to {op->end.seq != 0U ? physical_where(op->end.seq) : Where()};
            if (to.file == nullptr || to.file != from.file ||
                std::make_pair(op->end.seq, op->end.column) < std::make_pair(op->start.seq, op->start.column))
            {
                steered = true;
            }
        }
        if (!steered)
        {
            continue;
        }
        const std::string what {
            "`" + name +
            "` evaluated through a macro or the program's text (formed by pasting tokens, in the expansion of a macro of the program, "
            "of the command line or of a system header that the program's text invokes, or with a macro or text of the program in its "
            "operand: a condition on which files exist on the machine that verifies, which a proof must not state: M8, record 0075 "
            "item 10 (l), question 647)"};
        // Where: the program's line that evaluates it, else the first record in the program's text, else the end of the operand in
        // the program's text, else the `#define` of its macro of the program, else the operator's own place (a system file's line,
        // naming a command-line macro that steers it), else no position.
        DiagPos at;
        bool placed {false};
        if (in_verified_text(top->start))
        {
            at = place_of(top->start);
            placed = true;
        }
        for (a_macro_invocation_record_ptr r : members)
        {
            if (!placed && in_verified_text(r->start))
            {
                at = place_of(r->start);
                placed = true;
            }
        }
        if (!placed && in_verified_text(op->end))
        {
            at = place_of(op->end);
            placed = true;
        }
        std::string through;
        for (a_macro_invocation_record_ptr r : members)
        {
            if (placed || !from_program(r->assoc_macro))
            {
                continue;
            }
            if (r->assoc_macro->source_corresp.decl_position.seq != 0U)
            {
                at = diag_position(r->assoc_macro->source_corresp.decl_position);
                placed = true;
            }
            else if (through.empty())
            {
                through =
                    " (through the macro \"" + macro_name_of(r->assoc_macro) + "\", " +
                    (r->assoc_macro->is_command_line_definition ? "defined on the command line" : "of the program") +
                    ")";
            }
        }
        if (!placed && op->start.seq != 0U)
        {
            at = place_of(op->start);
        }
        report_at(Diag::unsupported_expression, at, {what + through});
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
    }
}

namespace {

// Whether record `i`, or one that it lies in, is the invocation of a platform alias (record 0011 (6)) that the program does not define
bool through_alias(Tree& tree, a_macro_invocation_record_index i, const NameReads& target)
{
    for (unsigned long guard {0U}; guard <= il_header.max_macro_invocation_depth + 1U; ++guard)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr || r->assoc_macro == nullptr)
        {
            return false;
        }
        if (target.alias(macro_name_of(r->assoc_macro)) && !is_program_defined(r->assoc_macro))
        {
            return true;
        }
        if (r->parent_macro_index == NO_PARENT_MACRO_INVOCATION)
        {
            return false;
        }
        i = r->parent_macro_index;
    }
    return false;
}

} // namespace

// Decision 0011 item 4, "No configuration macro read in a verified file" (M4.6 session 10, questions 667 and 672).  The text routes come from
// annotation_checks.cpp (`config_macro_text_reads`); the fourth route is read here from the front end's macro invocation records: a record of
// a listed macro whose outermost invocation lies in a verified file (the same predicate as the text scan's: not a system file, a library file and a
// vlibc source included), a check that does not rest on reading the text.  A line of a verified file is reported once, by the first route in the order
// direct read, reached name, formed name, expansion record; a macro of the command line once, with no position.
void collect_name_reads(const std::vector<ConfigRead>& reads, const NameReads& target,
                        const std::function<void(const DiagPos&, const std::string&, const std::string&)>& sink)
{
    // (file, line, with `every_read` the name) -> the read that reports it
    using Line = std::tuple<std::string, unsigned long, std::string>;
    auto line_of = [&](const DiagPos& at, const std::string& name)
    {
        return Line {at.full_name, at.line, target.every_read ? name : std::string()};
    };
    std::map<Line, size_t> best;
    std::set<std::string> command_line;
    for (size_t k {0U}; k < reads.size(); ++k)
    {
        const ConfigRead& r {reads[k]};
        if (!r.at.known)
        {
            if (command_line.insert(r.what).second)
            {
                sink(DiagPos(), r.what, r.name);
            }
            continue;
        }
        const auto [it, fresh] {best.emplace(line_of(r.at, r.name), k)};
        if (!fresh && static_cast<int>(r.route) < static_cast<int>(reads[it->second].route))
        {
            it->second = k;
        }
    }
    std::set<Line> lines; // the lines the text routes report
    for (const auto& [key, k] : best)
    {
        lines.insert(key);
        sink(reads[k].at, reads[k].what, reads[k].name);
    }
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    std::map<a_macro_ptr, std::string>
        listed; // one answer per macro: a header invokes the same few macros thousands of times
    auto listed_macro = [&](a_macro_ptr m)
    {
        auto it {listed.find(m)};
        if (it == listed.end())
        {
            const std::string n {macro_name_of(m)};
            it = listed.emplace(m, target.names.count(n) != 0U ? n : std::string()).first;
        }
        return it->second;
    };
    std::set<std::string> unplaced; // a listed macro whose outermost invocation has no position, once per name
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            break;
        }
        if (r->assoc_macro == nullptr)
        {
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
        const std::string name {listed_macro(r->assoc_macro)};
        if (name.empty() || (target.alias && through_alias(tree, i, target)))
        {
            continue;
        }
        const a_macro_invocation_record_index root {root_of(tree, i)};
        if (root == 0)
        {
            break;
        }
        if (target.build_check_expansion && target.build_check_expansion(root))
        {
            continue; // record 0083 item 6: the expansion of a build check
        }
        a_macro_invocation_record_ptr top {tree.at(root)};
        if (top == nullptr)
        {
            break;
        }
        const std::string top_name {macro_name_of(top->assoc_macro)};
        const std::string what {(top_name == name ? target.noun + "\"" + name + "\" is read here"
                                                  : "the macro \"" + top_name + "\" written here expands to " +
                                                        target.noun + "\"" + name + "\"") +
                                ", and " + target.clause(name)};
        if (top->start.seq == 0U)
        {
            // the outermost invocation has no position: refused with no position (fail closed)
            if (unplaced.insert(name).second)
            {
                sink(DiagPos(),
                     "the macro \"" + name + "\" is expanded where the front end recorded no position, and " +
                         target.clause(name),
                     name);
            }
            continue;
        }
        if (!seq_in_verified_file(top->start.seq))
        {
            continue; // a system file's own text: trusted for what it says
        }
        const DiagPos at {place_of(top->start)};
        // before the line is taken: an excused read must not hide another name of the line
        if ((target.excused && target.excused(name, at)) || !lines.insert(line_of(at, name)).second)
        {
            continue;
        }
        sink(at, what, name);
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
    }
}

namespace {

// Where `text` holds `name(N)`, in no directive, N one decimal literal without a suffix, at the line and at the column as the front
// end counts it (1-based, in characters): the name's column as the text scan counts it (in bytes).  Nothing otherwise.
std::optional<unsigned long> written_build_check(const std::string& text, unsigned long line, unsigned long column,
                                                 const std::string& name, bool cplusplus)
{
    const std::optional<PpTextTokens> read {pp_text_tokens(text, cplusplus)};
    if (!read)
    {
        return std::nullopt;
    }
    unsigned long at_line {1U};
    // neither counts a byte order mark
    std::size_t line_start {text.compare(0U, 3U, "\xEF\xBB\xBF") == 0 ? 3U : 0U};
    std::size_t seen {0U};
    const std::vector<PpTextToken>& tokens {read->tokens};
    for (std::size_t k {0U}; k + 3U < tokens.size(); ++k)
    {
        for (; seen < tokens[k].offset; ++seen)
        {
            if (text[seen] == '\n')
            {
                ++at_line;
                line_start = seen + 1U;
            }
        }
        if (at_line != line || tokens[k].offset < line_start)
        {
            continue;
        }
        // the characters before it on its line: every byte but the continuation bytes of UTF-8
        const auto characters {std::count_if(text.begin() + static_cast<std::ptrdiff_t>(line_start),
                                             text.begin() + static_cast<std::ptrdiff_t>(tokens[k].offset),
                                             [](char b)
                                             {
                                                 return (static_cast<unsigned char>(b) & 0xC0U) != 0x80U;
                                             })};
        if (static_cast<unsigned long>(characters) + 1U != column)
        {
            continue;
        }
        if (tokens[k].text != name || tokens[k].directive != 0U || tokens[k + 1U].text != "(" ||
            !tokens[k + 2U].text.empty() || text[tokens[k + 3U].offset] != ')')
        {
            return std::nullopt;
        }
        std::size_t i {tokens[k + 2U].offset};
        const std::size_t end {tokens[k + 3U].offset};
        if (text[i] < '1' || text[i] > '9')
        {
            return std::nullopt;
        }
        while (i < end && text[i] >= '0' && text[i] <= '9')
        {
            ++i;
        }
        // between the digits and the `)`: blanks, spliced lines and comments alone
        while (i < end)
        {
            if (std::isspace(static_cast<unsigned char>(text[i])) != 0)
            {
                ++i;
            }
            else if (text.compare(i, 2U, "\\\n") == 0)
            {
                i += 2U;
            }
            else if (text.compare(i, 2U, "/*") == 0)
            {
                const std::size_t close {text.find("*/", i + 2U)};
                if (close == std::string::npos)
                {
                    return std::nullopt;
                }
                i = close + 2U;
            }
            else if (text.compare(i, 2U, "//") == 0)
            {
                const std::size_t newline {text.find('\n', i)};
                i = newline == std::string::npos ? end : newline;
            }
            else
            {
                return std::nullopt;
            }
        }
        return tokens[k].offset - line_start + 1U;
    }
    return std::nullopt;
}

// The line of a condition that names __CERASTES__ of a conditional group, at any depth, that holds line `line` of `text`, the
// conditions of its `#elif` and `#else` branches included; 0 where the text cannot be read, and nothing where there is none
std::optional<unsigned long> cerastes_condition(const std::string& text, unsigned long line, bool cplusplus)
{
    std::vector<std::vector<PpDirective>> readings;
    std::string why;
    if (!pp_directives(text, cplusplus, readings, why))
    {
        return 0UL;
    }
    for (const std::vector<PpDirective>& reading : readings)
    {
        // of each open group: whether it opened before the line, and the first of its conditions that names the macro, or 0
        std::vector<std::pair<bool, unsigned long>> open;
        for (const PpDirective& d : reading)
        {
            const bool opens {d.name == "if" || d.name == "ifdef" || d.name == "ifndef"};
            if (opens)
            {
                open.emplace_back(d.line < line, 0UL);
            }
            if (open.empty())
            {
                continue;
            }
            if (opens || d.name == "elif" || d.name == "elifdef" || d.name == "elifndef")
            {
                if (open.back().second == 0UL && (std::ranges::count(d.words, "__CERASTES__") != 0 ||
                                                  std::ranges::count(d.line_words, "__CERASTES__") != 0))
                {
                    open.back().second = d.line;
                }
            }
            else if (d.name == "endif")
            {
                if (open.back().first && open.back().second != 0UL && line < d.line)
                {
                    return open.back().second;
                }
                open.pop_back();
            }
        }
    }
    return std::nullopt;
}

// The records of the include tree from `node` down to `want`; false when `want` is not below `node`
bool include_chain(a_source_file_ptr node, a_source_file_ptr want, std::vector<a_source_file_ptr>& path)
{
    path.push_back(node);
    if (node == want)
    {
        return true;
    }
    for (a_source_file_ptr c {node->first_child_file}; c != nullptr; c = c->next)
    {
        if (include_chain(c, want, path))
        {
            return true;
        }
    }
    path.pop_back();
    return false;
}

// Why line `line` of the inclusion `f` is not taken to be read by the compilers of the build: a group that holds it, or that holds
// an `#include` that leads to `f` from the primary file, has a condition that names __CERASTES__; or one of those places is not
// known.  "" otherwise
std::string unread_by_the_build(a_source_file_ptr f, unsigned long line, bool cplusplus)
{
    const std::string unknown {"the build's check is not accepted here: where its file is included is not known"};
    std::vector<a_source_file_ptr> path;
    if (il_header.primary_source_file == nullptr || !include_chain(il_header.primary_source_file, f, path))
    {
        return unknown;
    }
    for (std::size_t i {path.size()}; i-- > 0U;)
    {
        const a_source_file_ptr at {path[i]};
        if (at->full_name == nullptr)
        {
            return unknown;
        }
        std::ifstream in(at->full_name, std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        if (!in)
        {
            return unknown;
        }
        if (const std::optional<unsigned long> condition {cerastes_condition(text, line, cplusplus)})
        {
            return "the build's check is not accepted in a group whose condition names __CERASTES__, nor in a file that "
                   "such a group includes (line " +
                   std::to_string(*condition) + " of " + (at->file_name != nullptr ? at->file_name : at->full_name) +
                   "): a compiler of your build may not read the line there";
        }
        if (i == 0U)
        {
            break;
        }
        // the line before the first one of a file holds the `#include` that opens it
        if (at->included_by_preinclude || at->first_seq_number <= 1U)
        {
            return unknown;
        }
        const Where w {physical_where(at->first_seq_number - 1U)};
        if (w.file != path[i - 1U])
        {
            return unknown;
        }
        line = w.line;
    }
    return "";
}

// Whether line `line` of `text` stands in a conditional group of its own file
bool in_conditional_group(const std::string& text, unsigned long line, bool cplusplus)
{
    std::vector<std::vector<PpDirective>> readings;
    std::string why;
    if (!pp_directives(text, cplusplus, readings, why) || readings.empty())
    {
        return false;
    }
    unsigned long open {0U};
    for (const PpDirective& d : readings.front())
    {
        if (d.line >= line)
        {
            break;
        }
        if (d.name == "if" || d.name == "ifdef" || d.name == "ifndef")
        {
            ++open;
        }
        else if (d.name == "endif" && open != 0U)
        {
            --open;
        }
    }
    return open != 0U;
}

// The column as the front end counts it (1-based, in characters) of the text scan's column (1-based, in bytes) of line `line`
unsigned long character_column(const std::string& text, unsigned long line, unsigned long column)
{
    std::size_t start {text.compare(0U, 3U, "\xEF\xBB\xBF") == 0 ? 3U : 0U};
    for (unsigned long at {1U}; at < line && start < text.size(); ++at)
    {
        const std::size_t newline {text.find('\n', start)};
        start = newline == std::string::npos ? text.size() : newline + 1U;
    }
    unsigned long characters {1U};
    for (std::size_t i {start}; i + 1U < start + column && i < text.size(); ++i)
    {
        characters += (static_cast<unsigned char>(text[i]) & 0xC0U) != 0x80U ? 1U : 0U;
    }
    return characters;
}

// Record 0083 item 6, the exemption of the build's check from `config_macro_read`.  An invocation is exempt when all of this holds:
// its macro is one of the two as <cerastes.h> defines it; it stands in the program's text itself (no parent record) and in a
// verified file; the text there is `NAME(N)` outside every directive, N one decimal literal; no other macro's invocation spans it
// (an argument that is expanded before it is substituted has no parent); every macro that its expansion invokes is one the program
// did not define.  And the build reads the line as cerastes does: neither the line nor an `#include` that leads to its file stands
// in a group whose condition names __CERASTES__, and no verified file defines or undefines a macro that a build check of the program
// reads.
// The text scan reads a file once, so that a place is exempt only when every inclusion of it is.
struct BuildChecks
{
    using Place = std::tuple<std::string, unsigned long, unsigned long, std::string>; // (file, line, column, name)
    std::set<a_macro_invocation_record_index> records;
    std::set<Place> places;
    std::map<Place, std::string> refused; // a check written as one is, with why it is not exempt
    std::set<std::pair<std::string, unsigned long>>
        expanded; // (file, line) of every line that a macro's invocation covers
};

// `unread_by_the_build` of the inclusions of the file of path `full_name` at or below `node`: the first that gives a reason
std::string unread_in_an_inclusion(a_source_file_ptr node, const std::string& full_name, unsigned long line,
                                   bool cplusplus)
{
    if (node->full_name != nullptr && node->full_name == full_name)
    {
        const std::string why {unread_by_the_build(node, line, cplusplus)};
        if (!why.empty())
        {
            return why;
        }
    }
    for (a_source_file_ptr c {node->first_child_file}; c != nullptr; c = c->next)
    {
        const std::string why {unread_in_an_inclusion(c, full_name, line, cplusplus)};
        if (!why.empty())
        {
            return why;
        }
    }
    return "";
}

// Why the check named at `at`, of which no invocation is known to be refused, is not exempt where it is written as a check is, in a
// conditional group and on a line that no macro's invocation covers: the preprocessor skips the group.  "" otherwise
std::string skipped_check(const BuildChecks& checks, const std::string& name, const DiagPos& at)
{
    if (checks.expanded.count({at.full_name, at.line}) != 0U)
    {
        return "";
    }
    std::ifstream in(at.full_name, std::ios::binary);
    const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    const bool cplusplus {il_header.source_language != sl_C};
    if (!in || !in_conditional_group(text, at.line, cplusplus) ||
        !written_build_check(text, at.line, character_column(text, at.line, at.col), name, cplusplus))
    {
        return "";
    }
    // a group that names __CERASTES__ is not one for another platform
    if (il_header.primary_source_file != nullptr)
    {
        const std::string unread {
            unread_in_an_inclusion(il_header.primary_source_file, at.full_name, at.line, cplusplus)};
        if (!unread.empty())
        {
            return unread;
        }
    }
    return "the line stands in a group that the preprocessor skips here, and a check is accepted only where it is read; the "
           "line for another platform belongs into a header that is included from that group";
}

BuildChecks exempt_build_checks()
{
    BuildChecks out;
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    std::map<a_macro_ptr, bool> checks;
    std::vector<a_macro_invocation_record_index> candidates;
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr || r->assoc_macro == nullptr || r->parent_macro_index != NO_PARENT_MACRO_INVOCATION ||
            r->start.seq == 0U)
        {
            continue;
        }
        auto it {checks.find(r->assoc_macro)};
        if (it == checks.end())
        {
            it = checks.emplace(r->assoc_macro, is_build_check_macro(r->assoc_macro)).first;
        }
        if (it->second && seq_in_verified_file(r->start.seq))
        {
            candidates.push_back(i);
        }
    }
    auto before = [](const a_simple_source_position& a, const a_simple_source_position& b)
    {
        return std::make_pair(a.seq, a.column) < std::make_pair(b.seq, b.column);
    };
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr || r->assoc_macro == nullptr || r->start.seq == 0U || !seq_in_verified_file(r->start.seq))
        {
            continue;
        }
        const Where first {physical_where(r->start.seq)};
        const Where last {r->end.seq == 0U ? first : physical_where(r->end.seq)};
        if (first.file == nullptr || first.file->full_name == nullptr)
        {
            continue;
        }
        for (a_line_number line {first.line}; line <= (last.file == first.file ? last.line : first.line); ++line)
        {
            out.expanded.insert({first.file->full_name, line});
        }
    }
    std::vector<a_macro_ptr> used;
    for (const a_macro_invocation_record_index candidate : candidates)
    {
        used.push_back(tree.at(candidate)->assoc_macro);
    }
    const std::optional<std::string> change {candidates.empty() ? std::nullopt
                                                                : own_macro_change(build_check_names(used))};
    for (const a_macro_invocation_record_index candidate : candidates)
    {
        a_macro_invocation_record_ptr c {tree.at(candidate)};
        const Where w {physical_where(c->start.seq)};
        if (w.file == nullptr || w.file->full_name == nullptr)
        {
            continue;
        }
        std::ifstream in(w.file->full_name, std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        const std::string name {macro_name_of(c->assoc_macro)};
        const unsigned long column {static_cast<unsigned long>(c->start.column)};
        const std::optional<unsigned long> written {
            written_build_check(text, w.line, column, name, il_header.source_language != sl_C)};
        if (!in || !written)
        {
            continue;
        }
        bool alone {true};
        for (a_macro_invocation_record_index i {1}; alone && i < count && tree.problem.empty(); ++i)
        {
            a_macro_invocation_record_ptr r {tree.at(i)};
            if (r == nullptr || r->assoc_macro == nullptr || i == candidate)
            {
                continue;
            }
            if (root_of(tree, i) == candidate)
            {
                alone = !is_program_defined(r->assoc_macro);
            }
            else if (r->start.seq != 0U && r->end.seq != 0U)
            {
                alone = !(before(r->start, c->start) && !before(r->end, c->start));
            }
        }
        if (!alone || !tree.problem.empty())
        {
            continue;
        }
        const BuildChecks::Place place {w.file->full_name, w.line, *written, name};
        const std::string unread {unread_by_the_build(w.file, w.line, il_header.source_language != sl_C)};
        if (!unread.empty())
        {
            out.refused[place] = unread;
        }
        else if (change)
        {
            out.refused[place] = "no build's check is accepted in a program that defines or undefines a macro that the "
                                 "line reads, here " +
                                 *change + ": a build in which the name is defined otherwise could pass the line";
        }
        else
        {
            out.records.insert(candidate);
            out.places.insert(place);
        }
    }
    for (const auto& [place, why] : out.refused)
    {
        out.places.erase(place);
    }
    return out;
}

// Sets the exemption on the targets (the records' problems are the pass's own, which reports them)
void exempt_in(NameReads& target, const BuildChecks& checks)
{
    target.build_check = [&checks](const std::string& name, const DiagPos& at)
    {
        return checks.places.count({at.full_name, at.line, at.col, name}) != 0U;
    };
    target.build_check_refusal = [&checks](const std::string& name, const DiagPos& at)
    {
        const auto found {checks.refused.find({at.full_name, at.line, at.col, name})};
        return found == checks.refused.end() ? skipped_check(checks, name, at) : found->second;
    };
    target.build_check_expansion = [&checks](long record)
    {
        return checks.records.count(static_cast<a_macro_invocation_record_index>(record)) != 0U;
    };
}

} // namespace

bool report_config_macro_reads(const IlEntities& entities)
{
    // The written groups' reads are reported here.  What the measured groups (record 0011 (6)) alone refuse is kept for the
    // driver, so that a program that another rule refuses too keeps that rule's error
    const size_t before {reported_count()};
    const BuildChecks checks {exempt_build_checks()};
    NameReads written {config_macro_targets(false)};
    exempt_in(written, checks);
    collect_name_reads(config_macro_text_reads(written), written,
                       [](const DiagPos& at, const std::string& what, const std::string&)
                       {
                           report_at(Diag::config_macro_read, at, {what});
                       });
    if (reported_count() != before)
    {
        return true;
    }
    NameReads measured {config_macro_targets(true)};
    exempt_in(measured, checks);
    std::vector<ConfigRead> reads {config_macro_text_reads(measured)};
    for (ConfigRead& r : config_macro_condition_reads())
    {
        reads.push_back(std::move(r));
    }
    // each error once, in the order in which reported ones are printed
    std::set<std::tuple<unsigned long, unsigned long, unsigned long, std::string>> kept;
    std::set<std::pair<std::string, unsigned long>> lines;
    collect_name_reads(reads, measured,
                       [&](const DiagPos& at, const std::string& what, const std::string&)
                       {
                           if (at.known)
                           {
                               lines.insert({at.full_name, at.line});
                           }
                           kept.insert({at.seq, at.line, at.col, rendered_error(Diag::config_macro_read, at, {what})});
                       });
    for (const ConfigRead& r : config_macro_program_reads(entities))
    {
        if (!r.at.known || lines.insert({r.at.full_name, r.at.line}).second)
        {
            kept.insert({r.at.seq, r.at.line, r.at.col, rendered_text_error(Diag::config_macro_read, r.at, r.what)});
        }
    }
    for (const auto& error : kept)
    {
        verify_config().out.kept_reads += std::get<3>(error);
        ++verify_config().out.kept_reads_count;
    }
    return reported_count() != before;
}

// Decision 0011 item 4 (question 683), the GNU comma form `, ## __VA_ARGS__`.  Whether the front end deletes the comma as GCC and
// Clang do is a fact of each use: it is positively accepted for a call written in the program's text (its record's name and closing
// parenthesis lie in the outermost invocation, which is in a verified file, on lines that are UTF-8) whose variadic argument is
// omitted with every named parameter given, or holds a token as written; every other use rooted in a verified file is refused.  A
// use in a system file's condition is rooted there and is not read here: the program's macros that such a condition expands are
// refused when they reach the form (annotation_checks.cpp, `report_evaluated_otherwise`).
void report_gnu_comma_uses(
    const std::function<void(const DiagPos&, const std::string& macro, const std::string& parameter)>& refuse)
{
    Tree tree {il_header.root_macro_invocation_record_block, ""};
    const a_macro_invocation_record_index count {il_header.num_macro_invocation_records};
    std::map<a_macro_ptr, std::optional<GnuCommaForm>> forms; // one reading per macro
    std::map<std::string, std::string> files;                 // a verified file's text
    const bool cplusplus {il_header.source_language != sl_C};
    // The offset of a position in its file's text (1-based line and column, the front end's: a column is a character of UTF-8, a tab
    // one, the byte order mark none), or npos
    const auto offset_of = [](const std::string& text, unsigned long line, unsigned long col)
    {
        size_t at {line == 1U && text.compare(0U, 3U, "\xEF\xBB\xBF") == 0 ? 3U : 0U};
        for (unsigned long k {1U}; k < line; ++k)
        {
            at = text.find('\n', at);
            if (at == std::string::npos)
            {
                return std::string::npos;
            }
            ++at;
        }
        for (unsigned long k {1U}; k < col && at < text.size(); ++k)
        {
            ++at;
            while (at < text.size() && (static_cast<unsigned char>(text[at]) & 0xC0U) == 0x80U)
            {
                ++at;
            }
        }
        return col == 0U || at >= text.size() ? std::string::npos : at;
    };
    // Whether the call of record `r` is written so that the three delete the comma alike
    const auto alike = [&](a_macro_invocation_record_ptr r, const GnuCommaForm& form)
    {
        const DiagPos first {place_of(r->start)};
        const DiagPos last {place_of(r->end)};
        if (!first.known || !last.known || first.full_name != last.full_name)
        {
            return false;
        }
        auto it {files.find(first.full_name)};
        if (it == files.end())
        {
            std::ifstream in(first.full_name, std::ios::binary);
            if (!in)
            {
                return false;
            }
            it = files
                     .emplace(first.full_name,
                              std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()))
                     .first;
        }
        const std::string& text {it->second};
        const size_t from {offset_of(text, first.line, first.col)};
        const size_t to {offset_of(text, last.line, last.col)};
        if (from == std::string::npos || to == std::string::npos || to < from)
        {
            return false;
        }
        // The front end counts a column in characters, and a byte that is no UTF-8 as one of its own: on a line that holds one
        // the offsets above may be another text than the call's, so the call is not read.  The lines are those of the call and
        // the ones that line splices join to its first.
        size_t line_from {text.rfind('\n', from)};
        while (line_from != std::string::npos && line_from != 0U)
        {
            const size_t last_byte {text.find_last_not_of(" \t\f\v\r", line_from - 1U)};
            if (last_byte == std::string::npos || text[last_byte] != '\\')
            {
                break;
            }
            line_from = text.rfind('\n', last_byte);
        }
        line_from = line_from == std::string::npos ? 0U : line_from + 1U;
        const size_t line_end {std::min(text.find('\n', to), text.size())};
        if (!pp_valid_utf8(text.substr(line_from, line_end - line_from)))
        {
            return false;
        }
        return pp_comma_use_alike(text.substr(from, to - from + 1U), macro_name_of(r->assoc_macro), form.named,
                                  cplusplus);
    };
    const auto before = [](const a_simple_source_position& a, const a_simple_source_position& b)
    {
        return std::tie(a.seq, a.column) <= std::tie(b.seq, b.column);
    };
    for (a_macro_invocation_record_index i {1}; i < count && tree.problem.empty(); ++i)
    {
        a_macro_invocation_record_ptr r {tree.at(i)};
        if (r == nullptr)
        {
            break;
        }
        if (r->assoc_macro == nullptr)
        {
            continue;
        }
        auto it {forms.find(r->assoc_macro)};
        if (it == forms.end())
        {
            it = forms.emplace(r->assoc_macro, gnu_comma_form(r->assoc_macro)).first;
        }
        if (!it->second)
        {
            continue;
        }
        const a_macro_invocation_record_index root {root_of(tree, i)};
        if (root == 0)
        {
            break;
        }
        a_macro_invocation_record_ptr top {tree.at(root)};
        if (top == nullptr)
        {
            break;
        }
        const std::string name {macro_name_of(r->assoc_macro)};
        if (top->start.seq == 0U)
        {
            refuse(DiagPos(), name, it->second->parameter); // fail closed: no position to read the call at
            continue;
        }
        if (!seq_in_verified_file(top->start.seq))
        {
            continue; // a system file's own text
        }
        const bool written {i == root || (r->start.seq != 0U && r->end.seq != 0U && before(top->start, r->start) &&
                                          before(r->end, top->end))};
        if (written && alike(r, *it->second))
        {
            continue;
        }
        refuse(place_of(top->start), name, it->second->parameter);
    }
    if (!tree.problem.empty())
    {
        verify_config().out.internal_inconsistency = true; // a tool failure, exit status 3 (decision 0022 item 12)
        report_at(Diag::internal_inconsistency, DiagPos(), {"the macro invocation tree: " + tree.problem});
    }
}

} // namespace cerastes
