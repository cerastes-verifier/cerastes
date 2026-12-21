// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See pp_scan.h.  The rules, each the preprocessor's own (translation phases 2 and 3 and the lexical grammar of the pp-token):
//  * a UTF-8 byte order mark at the start of the file is skipped (the front end does: left in place it would join the first identifier);
//  * a backslash, optional blanks and a newline are removed (the blanks with the front end's warning "white space between
//    backslash and newline in line splice ignored", which splices all the same); trigraphs are off in the modes cerastes
//    runs (the front end says "support for trigraphs is disabled");
//  * a block comment and a line comment are blank; an ordinary string literal holds no identifier (the reader takes it for one token
//    that the front end lexes again from the same opening quote: true when the text before it is a complete token, FALSE when the
//    paste's left operand ends in an unterminated character or string literal or a stray quote, which Audit G7 (round 7) found
//    re-splits an ordinary string into live tokens through an unchecked paste: that is why an unterminated literal is refused and
//    `## p ##` is refused, below); the content of a **character literal** and the delimiter and content of a
//    **raw string literal** (C++; read from the text as written, its splices not removed) are NOT skipped: every identifier run of
//    them is reported (a letter-led run as an identifier at its own place, a digit-led run as a number piece), because a `##`
//    that does not form one valid token, or that the front end does not check, makes it lex the joined text again, and `X ## R"x(")
//    _Pragma("p") )x"` is `XR`, the ordinary string `"x("` and then live tokens (Audit G5), and `0x1 ## 'a _Pragma("p") Q \'x'` is
//    the pp-number `0x1'a` (the quote is a digit separator) followed by live tokens (Audit G6).  The encoding prefix of any literal
//    is a piece;
//  * a `##` or `%:%:` whose right operand is `__VA_OPT__`, `__VA_ARGS__` or a named variadic parameter is reported apart
//    (`unchecked_pastes`; not the GNU `, ## __VA_ARGS__`): the front end records a paste for the invalid-paste check (#1665) only when
//    both operands are non-empty text (an empty middle operand of `a ## b ## c` records none for `c`; Audit G6) and, in GNU mode,
//    the right one is not a variadic argument, and never for `__VA_OPT__` (Audit G5);
//  * (round 7, `PpHazards`) in the replacement list of a function-like macro (a `#define` line, its parameter list read for the
//    names; or the text of one macro with its parameter names given) a parameter `p` between two pastes, `## p ##`, is reported
//    (`empty_middle`) unless both outer operands are identifiers written in the list; and an unterminated character or string
//    literal, any prefix, is reported (`unterminated`);
//  * after `#include` (and `include_next`, `import`, `embed`) and after `(` of `__has_include`, `__has_include_next` and
//    `__has_embed`, `<` starts a header name up to `>` on the line;
//  * a pp-number (digit or `.` and a digit, then letters, digits, `_`, `.`, `e+`, `e-`, `p+`, `p-`, and a digit separator
//    `'`) is no identifier, but every maximal run of identifier characters in it is reported: a run that starts with a letter as an
//    identifier, one that starts with a digit as a number (the front end lexes the text of an invalid `##` again, #1665, so
//    `X ## 1e+_Pragma` yields the identifier `_Pragma`);
//  * an identifier is a letter, `_`, `$` or a byte of a multibyte character, then the same and digits; a universal character
//    name `\uXXXX` or `\UXXXXXXXX` is one too (and is the ASCII character when it designates one: the front end warns and
//    accepts, so `__COUNTER__` is `__COUNTER__`);
//  * an unterminated string or character literal is read both ways and the identifiers either way finds are all kept: the front end
//    takes the rest of the line for the literal (a probe of this session), gcc and clang leave the quote alone and read the rest of the
//    line as tokens (a fuzz against the front end's preprocessor showed that one reading alone misses an identifier the other expands).
#include "pp_scan.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <tuple>

namespace cerastes {
namespace {

struct Spliced
{
    std::string s;
    std::vector<unsigned long> line;
    std::vector<unsigned long> col;
    std::vector<size_t> raw; // the offset of each kept character in the text as written
};

Spliced splice_lines(const std::string& t)
{
    Spliced r;
    r.s.reserve(t.size());
    unsigned long line {1U};
    unsigned long col {1U};
    // A UTF-8 byte order mark at the start of the file is no character of it (the front end skips it: a probe of this session; left in
    // place it would join the file's first identifier)
    size_t i {t.compare(0U, 3U, "\xEF\xBB\xBF") == 0 ? 3U : 0U};
    for (; i < t.size();)
    {
        if (t[i] == '\\')
        {
            size_t j {i + 1U};
            while (j < t.size() && (t[j] == ' ' || t[j] == '\t' || t[j] == '\f' || t[j] == '\v' || t[j] == '\r'))
            {
                ++j;
            }
            if (j < t.size() && t[j] == '\n')
            {
                ++line;
                col = 1U;
                i = j + 1U;
                continue;
            }
        }
        r.s += t[i];
        r.line.push_back(line);
        r.col.push_back(col);
        r.raw.push_back(i);
        if (t[i] == '\n')
        {
            ++line;
            col = 1U;
        }
        else
        {
            ++col;
        }
        ++i;
    }
    return r;
}

bool is_blank(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v';
}

bool is_id_start(char c)
{
    const unsigned char u {static_cast<unsigned char>(c)};
    return std::isalpha(u) != 0 || c == '_' || c == '$' || u >= 0x80U;
}

bool is_id_char(char c)
{
    return is_id_start(c) || std::isdigit(static_cast<unsigned char>(c)) != 0;
}

bool is_hex(char c)
{
    return std::isxdigit(static_cast<unsigned char>(c)) != 0;
}

// The universal character name at s[i] (`\u` and 4 hex digits, `\U` and 8): its length (0: none) and value.
size_t ucn_at(const std::string& s, size_t i, std::uint32_t& value)
{
    if (i + 1U >= s.size() || s[i] != '\\' || (s[i + 1U] != 'u' && s[i + 1U] != 'U'))
    {
        return 0U;
    }
    const size_t digits {s[i + 1U] == 'u' ? 4U : 8U};
    if (i + 2U + digits > s.size())
    {
        return 0U;
    }
    value = 0U;
    for (size_t k {0U}; k < digits; ++k)
    {
        const char c {s[i + 2U + k]};
        if (!is_hex(c))
        {
            return 0U;
        }
        value = value * 16U + static_cast<std::uint32_t>(std::isdigit(static_cast<unsigned char>(c)) != 0
                                                             ? c - '0'
                                                             : std::tolower(static_cast<unsigned char>(c)) - 'a' + 10);
    }
    return 2U + digits;
}

bool directive_name(const std::string& n)
{
    static const char* const names[] {"if",    "ifdef",  "ifndef",   "elif",         "elifdef", "elifndef",
                                      "else",  "endif",  "include",  "include_next", "import",  "define",
                                      "undef", "line",   "error",    "warning",      "pragma",  "ident",
                                      "sccs",  "assert", "unassert", "embed"};
    for (const char* d : names)
    {
        if (n == d)
        {
            return true;
        }
    }
    return false;
}

bool include_like(const std::string& n)
{
    return n == "include" || n == "include_next" || n == "import" || n == "embed";
}

// A string or character literal that starts at s[q] (the quote): the index after its closing quote, or npos when the line ends
// first (an escape takes the next character).
size_t quoted_end(const std::string& s, size_t q)
{
    const char quote {s[q]};
    for (size_t j {q + 1U}; j < s.size();)
    {
        if (s[j] == '\\' && j + 1U < s.size())
        {
            j += 2U;
        }
        else if (s[j] == quote)
        {
            return j + 1U;
        }
        else if (s[j] == '\n')
        {
            return std::string::npos;
        }
        else
        {
            ++j;
        }
    }
    return std::string::npos;
}

} // namespace

namespace {

// One reading of the text.  `to_line_end`: an unterminated string or character literal runs to the end of the line (the front end's
// reading); else its opening quote stands alone and the text after it is read as tokens again (gcc's and clang's reading).
bool read_identifiers(const std::string& text, bool cplusplus, bool to_line_end, bool wide_separator,
                      std::vector<PpIdentifier>& out, std::vector<PpIdentifier>* numbers,
                      std::vector<PpIdentifier>* unchecked_pastes, const std::string& variadic_param,
                      PpHazards* hazards, const std::set<std::string>* macro_params, std::string& why)
{
    const Spliced sp {splice_lines(text)};
    const std::string& s {sp.s};
    const size_t n {s.size()};
    bool line_start {true};  // only blanks and comments since the newline: a `#` here starts a directive
    bool after_hash {false}; // the next token names the directive
    bool after_define {
        false}; // the previous token is the directive name `define` (the next identifier is its macro name)
    bool after_undef {false};       // the previous token is the directive name `undef`
    bool header_ok {false};         // after `#include` and the like: `<` starts a header name
    bool after_paste {false};       // the previous token is `##` (or `%:%:`)
    bool after_comma {false};       // the previous token is `,`
    bool paste_after_comma {false}; // the `##` that after_paste holds follows a `,`
    std::vector<std::string> variadic {
        variadic_param}; // names of variadic parameters (`args...`) of the line's `#define`
    // Round 7 (record 0074 item 18, "The unchecked paste"): the `## p ##` sites of a function-like macro's replacement list.  The
    // front end checks a paste for forming one token only after a non-empty operand, so with the middle argument empty the paste onto
    // the right operand is not checked and the joined text is lexed again; only two identifiers written in the list are safe to join.
    // `define_stage`: 0 outside a macro definition; 1 after `#define` (the next identifier is the macro's name); 3 in the parameter
    // list (read for its names: `all_params` when it holds anything else, so that every identifier counts as a parameter); 4 in the
    // replacement list (the text of a macro, `macro_params` given, starts there).
    enum class Op
    {
        none,
        ident, // an identifier written in the list: not a parameter, `__VA_ARGS__`, `__VA_OPT__` or a stringized parameter
        param,
        other // a number, a literal, a punctuator, `#`, a stringized parameter, `__VA_OPT__`
    };
    struct Operand
    {
        Op kind {Op::none};
        std::string name;
        unsigned long line {0U};
        unsigned long col {0U};
    };
    const bool macro_text {macro_params != nullptr};
    const std::set<std::string> base_params {macro_text ? *macro_params : std::set<std::string> {}};
    int define_stage {macro_text ? 4 : 0};
    std::set<std::string> params {base_params};
    bool all_params {false};
    Operand last;        // the previous token of the replacement list
    Operand left;        // the left outer operand of the paste that the middle operand follows
    Operand mid;         // the parameter between two pastes
    int paste_state {0}; // 0 none; 1 after the first `##`; 2 after the middle parameter; 3 after the second `##`
    bool stringize_next {false}; // the previous token is a single `#` (or `%:`): a parameter after it is stringized
    size_t i {0U};
    // The line and column (1-based, in the file as written: a splice does not renumber, the byte order mark is no column) of the
    // byte at offset `off` of `text`; the raw string literals' contents are read from `text` and not from the spliced copy
    std::vector<size_t> newlines;
    auto position_of = [&](size_t off)
    {
        if (newlines.empty())
        {
            for (size_t k {0U}; k < text.size(); ++k)
            {
                if (text[k] == '\n')
                {
                    newlines.push_back(k);
                }
            }
            newlines.push_back(text.size()); // a sentinel, so the vector is never empty
        }
        const size_t before {
            static_cast<size_t>(std::lower_bound(newlines.begin(), newlines.end(), off) - newlines.begin())};
        size_t line_start {before == 0U ? 0U : newlines[before - 1U] + 1U};
        if (before == 0U && text.compare(0U, 3U, "\xEF\xBB\xBF") == 0)
        {
            line_start = 3U;
        }
        return std::pair<unsigned long, unsigned long> {static_cast<unsigned long>(before + 1U),
                                                        static_cast<unsigned long>(off - line_start + 1U)};
    };
    auto flag_middle = [&]()
    {
        if (hazards != nullptr)
        {
            hazards->empty_middle.push_back({mid.name, mid.line, mid.col});
        }
    };
    // a token of the replacement list (any other place: nothing to track)
    auto note = [&](Op kind, const std::string& name, size_t at)
    {
        if (define_stage != 4)
        {
            return;
        }
        const Operand t {kind, name, sp.line[at], sp.col[at]};
        if (paste_state == 1)
        {
            if (kind == Op::param)
            {
                mid = t;
                paste_state = 2;
            }
            else
            {
                paste_state = 0;
            }
        }
        else if (paste_state == 3)
        {
            // the right outer operand: both outer operands must be identifiers written in the list
            if (left.kind != Op::ident || kind != Op::ident)
            {
                flag_middle();
            }
            if (kind == Op::param)
            {
                left = mid; // a chain: this parameter is the next middle, with a parameter on its left
                mid = t;
                paste_state = 2;
            }
            else
            {
                paste_state = 0;
            }
        }
        else if (paste_state == 2)
        {
            paste_state = 0;
        }
        last = t;
        stringize_next = false;
    };
    auto note_paste = [&]()
    {
        if (define_stage != 4)
        {
            return;
        }
        if (paste_state == 2)
        {
            paste_state = 3;
        }
        else
        {
            if (paste_state == 3)
            {
                flag_middle(); // `a ## p ## ## c`: the right operand is no identifier
            }
            left = paste_state == 0 ? last : Operand {Op::other, "##", 0U, 0U};
            paste_state = 1;
        }
        last = Operand {Op::other, "##", 0U, 0U};
        stringize_next = false;
    };
    // the end of a line (or of the text): a `a ## p ##` with no right operand is no identifier join either
    auto end_line = [&]()
    {
        if (paste_state == 3)
        {
            flag_middle();
        }
        paste_state = 0;
        last = Operand {};
        stringize_next = false;
        define_stage = macro_text ? 4 : 0;
        params = base_params;
        all_params = false;
    };
    // anything but a name, a `,`, `...` and `)` in a parameter list: the list is not read, every identifier counts as a parameter
    auto unexpected_in_params = [&]()
    {
        if (define_stage == 3)
        {
            all_params = true;
        }
    };
    // Every maximal run of identifier characters (and universal character names) of src[from, to) (`src` is `text` for a raw string
    // literal, `s`, the spliced copy, for a character literal): a run that starts with a letter, `_` or a universal character name
    // is an identifier, one that starts with a digit goes to `numbers`.  A raw string literal and a character literal are lexed again
    // when a failed or unchecked `##` joins them to the token before: `X ## R"x(") _Pragma("p") )x"` is `XR`, the string `"x("`, then
    // live tokens (Audit G5), and `0x1 ## 'a _Pragma("p") Q \'x'` is the pp-number `0x1'a` (the quote is a digit separator) followed by
    // live tokens (Audit G6); so the delimiter and the content are read as the identifiers they can become, and everything in them
    // that could be a token is a piece
    auto report_runs = [&](const std::string& src, bool spliced, size_t from, size_t to)
    {
        for (size_t k {from}; k < to;)
        {
            std::uint32_t uv {0U};
            const size_t ulen {ucn_at(src, k, uv)};
            if (!is_id_char(src[k]) && ulen == 0U)
            {
                ++k;
                continue;
            }
            const size_t first {k};
            std::string name;
            while (k < to)
            {
                if (is_id_char(src[k]))
                {
                    name += src[k];
                    ++k;
                }
                else if (const size_t len {ucn_at(src, k, uv)}; len != 0U)
                {
                    name += uv < 0x80U ? std::string(1U, static_cast<char>(uv)) : src.substr(k, len);
                    k += len;
                }
                else
                {
                    break;
                }
            }
            const auto [ln, cl] {spliced ? std::pair<unsigned long, unsigned long> {sp.line[first], sp.col[first]}
                                         : position_of(first)};
            if (std::isdigit(static_cast<unsigned char>(name[0])) == 0)
            {
                out.push_back({name, ln, cl});
            }
            else if (numbers != nullptr)
            {
                numbers->push_back({name, ln, cl});
            }
        }
    };
    // `<...>` at s[i] on the line: the index after the `>`, or npos
    auto header_name_end = [&](size_t at)
    {
        for (size_t j {at + 1U}; j < n && s[j] != '\n'; ++j)
        {
            if (s[j] == '>')
            {
                return j + 1U;
            }
        }
        return std::string::npos;
    };
    while (i < n)
    {
        const char c {s[i]};
        if (c == '\n')
        {
            end_line();
            line_start = true;
            after_hash = false;
            after_define = false;
            after_undef = false;
            header_ok = false;
            after_paste = false;
            after_comma = false;
            variadic.assign(1U, variadic_param);
            ++i;
            continue;
        }
        if (is_blank(c))
        {
            ++i;
            continue;
        }
        if (c == '/' && i + 1U < n && s[i + 1U] == '*')
        {
            const size_t end {s.find("*/", i + 2U)};
            i = end == std::string::npos ? n : end + 2U;
            continue;
        }
        if (c == '/' && i + 1U < n && s[i + 1U] == '/')
        {
            while (i < n && s[i] != '\n')
            {
                ++i;
            }
            continue;
        }
        // a header name
        if (c == '<' && header_ok)
        {
            const size_t end {header_name_end(i)};
            header_ok = false;
            line_start = false;
            after_paste = false;
            if (end != std::string::npos)
            {
                i = end;
                continue;
            }
            ++i; // no `>`: not a header name, read the line as tokens
            continue;
        }
        const bool was_line_start {line_start};
        const bool was_after_hash {after_hash};
        const bool was_after_define {after_define};
        const bool was_after_undef {after_undef};
        after_define = false;
        after_undef = false;
        const bool was_after_paste {after_paste};
        const bool was_after_comma {after_comma};
        const bool was_paste_after_comma {paste_after_comma};
        after_comma = c == ',';
        line_start = false;
        after_hash = false;
        header_ok = false;
        after_paste = false;
        if (c == '#' || (c == '%' && i + 1U < n && s[i + 1U] == ':'))
        {
            const size_t len {c == '#' ? 1U : 2U};
            // `##` and `%:%:` are the paste operator (`#` `#` and the like with a blank between are two tokens)
            const bool paste {(c == '#' && i + 1U < n && s[i + 1U] == '#') ||
                              (c == '%' && i + 3U < n && s[i + 2U] == '%' && s[i + 3U] == ':')};
            if (paste)
            {
                unexpected_in_params();
                note_paste();
                after_paste = true;
                paste_after_comma = was_after_comma;
                i += c == '#' ? 2U : 4U;
                continue;
            }
            unexpected_in_params();
            note(Op::other, "#", i);
            stringize_next = define_stage == 4;
            after_hash = was_line_start;
            i += len;
            continue;
        }
        // a number
        if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
            (c == '.' && i + 1U < n && std::isdigit(static_cast<unsigned char>(s[i + 1U])) != 0))
        {
            size_t j {i + 1U};
            // Whether the run so far holds `$`, a byte from 0x80 or a universal character name: the front end's lexer takes them for
            // identifier characters of a pp-number (lexical.c, is_identifier_char), gcc takes `$` and clang does not.
            bool exotic {false};
            bool wide_taken {
                false}; // the old reading continued over a quote before `$` and the like: what follows is that reading's, read apart
            std::uint32_t number_ucn {0U};
            while (j < n)
            {
                const char d {s[j]};
                if (is_id_char(d) || d == '.')
                {
                    exotic = exotic || (!wide_taken && (d == '$' || static_cast<unsigned char>(d) >= 0x80U));
                    ++j;
                }
                else if (const size_t ulen {ucn_at(s, j, number_ucn)}; ulen != 0U)
                {
                    exotic = exotic || !wide_taken;
                    j += ulen;
                }
                else if ((d == '+' || d == '-') &&
                         (s[j - 1U] == 'e' || s[j - 1U] == 'E' || s[j - 1U] == 'p' || s[j - 1U] == 'P'))
                {
                    ++j;
                }
                else if (d == '\'' && j + 1U < n)
                {
                    // A digit separator.  The front end's lexer (lexical.c, `skip_digit_separator`, with `fetch_pp_tokens`, which a
                    // directive and a macro's argument and replacement list are read with) continues a pp-number over a `'` only when
                    // the next byte is an ASCII letter, a digit or `_` (`dig_or_nondig`); gcc and clang the same.  Before `$`, a byte from
                    // 0x80 or a universal character name the number ends and the quote opens a character literal; the old reading
                    // (the `wide_separator` one) continued over it, and both are read (the union), so that a quote paired one off cannot
                    // hide a token.  After a number that holds `$`, a high byte or a UCN the compilers disagree (gcc: `0$'x'` is the number
                    // `0$` and a literal, clang and the front end read it otherwise): refused, the text cannot be read exactly.
                    if (exotic)
                    {
                        why =
                            "a quote after the number at line " + std::to_string(sp.line[i]) +
                            ", which holds `$`, a byte from 0x80 or a universal character name, is read differently by gcc and clang";
                        return false;
                    }
                    const unsigned char e {static_cast<unsigned char>(s[j + 1U])};
                    const bool ascii_id {(std::isalnum(e) != 0 && e < 0x80U) || e == '_'};
                    if (ascii_id)
                    {
                        ++j;
                    }
                    else if (wide_separator && (is_id_char(s[j + 1U]) || ucn_at(s, j + 1U, number_ucn) != 0U))
                    {
                        wide_taken = true;
                        ++j;
                    }
                    else
                    {
                        break;
                    }
                }
                else
                {
                    break;
                }
            }
            // Every maximal run of identifier characters inside the pp-number is a token the preprocessor can hand on: a `##` that does
            // not form one valid token only warns in the front end (#1665), which lexes the joined text again, so `X ## 1e+_Pragma`
            // becomes `X1e`, `+` and the identifier `_Pragma` (Audit G4).  A run that starts with a letter or `_` is reported as an
            // identifier (`_Pragma` there is a written `_Pragma`); a run that starts with a digit (`1`, `1e`, `0x1F`, `202002L`) goes to
            // `numbers`, which the pool of pieces takes (annotation_checks.cpp, R4d).
            for (size_t k {i}; k < j;)
            {
                if (!is_id_char(s[k]))
                {
                    ++k;
                    continue;
                }
                size_t e {k};
                while (e < j && is_id_char(s[e]))
                {
                    ++e;
                }
                if (std::isdigit(static_cast<unsigned char>(s[k])) == 0)
                {
                    out.push_back({s.substr(k, e - k), sp.line[k], sp.col[k]});
                }
                else if (numbers != nullptr)
                {
                    numbers->push_back({s.substr(k, e - k), sp.line[k], sp.col[k]});
                }
                k = e;
            }
            unexpected_in_params();
            note(Op::other, s.substr(i, j - i), i);
            i = j;
            continue;
        }
        // an identifier, which may be the prefix of a literal
        std::uint32_t ucn_value {0U};
        if (is_id_start(c) || ucn_at(s, i, ucn_value) != 0U)
        {
            const size_t start {i};
            std::string name;
            while (i < n)
            {
                if (is_id_char(s[i]))
                {
                    name += s[i];
                    ++i;
                }
                else if (const size_t len {ucn_at(s, i, ucn_value)}; len != 0U)
                {
                    if (ucn_value < 0x80U)
                    {
                        name += static_cast<char>(ucn_value);
                    }
                    else
                    {
                        name += s.substr(i, len);
                    }
                    i += len;
                }
                else
                {
                    break;
                }
            }
            if (i < n && (s[i] == '"' || s[i] == '\''))
            {
                const bool encoding {name == "L" || name == "u" || name == "U" || name == "u8"};
                const bool raw_prefix {cplusplus && s[i] == '"' &&
                                       (name == "R" || name == "LR" || name == "uR" || name == "UR" || name == "u8R")};
                if (raw_prefix)
                {
                    // R"delim( ... )delim": the content is read from the text as written
                    size_t j {i + 1U};
                    while (j < n && j - i - 1U <= 16U && s[j] != '(' && !is_blank(s[j]) && s[j] != ')' &&
                           s[j] != '\\' && s[j] != '\n' && s[j] != '"')
                    {
                        ++j;
                    }
                    if (j < n && s[j] == '(')
                    {
                        const std::string closing {")" + s.substr(i + 1U, j - i - 1U) + "\""};
                        const size_t from {sp.raw[j] + 1U};
                        const size_t found {text.find(closing, from)};
                        if (found == std::string::npos)
                        {
                            why =
                                "a raw string literal at line " + std::to_string(sp.line[start]) + " is not terminated";
                            return false;
                        }
                        const size_t end_raw {found + closing.size()};
                        // the prefix (`R`, `u8R`) is a piece, the delimiter and the content are read for identifiers
                        unexpected_in_params();
                        note(Op::other, name, start);
                        if (numbers != nullptr)
                        {
                            numbers->push_back({name, sp.line[start], sp.col[start]});
                        }
                        report_runs(text, false, sp.raw[i] + 1U, end_raw - 1U);
                        i = static_cast<size_t>(std::lower_bound(sp.raw.begin(), sp.raw.end(), end_raw) -
                                                sp.raw.begin());
                        continue;
                    }
                }
                if (encoding || raw_prefix)
                {
                    unexpected_in_params();
                    note(Op::other, name, start);
                    if (numbers != nullptr)
                    {
                        // the prefix (`L`, `u8`, `R`) can be the right end of a name a paste forms (`X ## L"a"`): a piece
                        numbers->push_back({name, sp.line[start], sp.col[start]});
                    }
                    const size_t end {quoted_end(s, i)};
                    if (end != std::string::npos)
                    {
                        if (s[i] == '\'')
                        {
                            report_runs(s, true, i + 1U, end - 1U); // a character literal's content (Audit G6)
                        }
                        i = end;
                    }
                    else
                    {
                        // an unterminated literal (round 7: refused, a quote that is no literal is what a re-split can start from)
                        if (hazards != nullptr)
                        {
                            hazards->unterminated.push_back(
                                {s.substr(start, i - start + 1U), sp.line[start], sp.col[start]});
                        }
                        if (to_line_end)
                        {
                            while (i < n && s[i] != '\n')
                            {
                                ++i;
                            }
                        }
                        else
                        {
                            ++i; // its quote stands alone
                        }
                    }
                    continue;
                }
            }
            if (was_after_hash && directive_name(name))
            {
                if (name == "embed" && hazards != nullptr)
                {
                    hazards->embeds.push_back({"#embed", sp.line[start], sp.col[start]});
                }
                header_ok = include_like(name);
                if (name == "define")
                {
                    define_stage = 1; // the next identifier is the macro's name
                    params.clear();
                    all_params = false;
                    after_define = true;
                }
                after_undef = name == "undef";
                continue;
            }
            out.push_back({name, sp.line[start], sp.col[start]});
            if ((was_after_define || was_after_undef) && hazards != nullptr)
            {
                hazards->macro_operands.push_back({name, sp.line[start], sp.col[start]});
            }
            if ((name == "__has_embed" || name == "__has_include" || name == "__has_include_next") &&
                hazards != nullptr)
            {
                hazards->embeds.push_back({name, sp.line[start], sp.col[start]});
            }
            if (define_stage == 3)
            {
                params.insert(name); // a parameter of the macro
            }
            else if (define_stage == 4)
            {
                const bool variadic_name {name == "__VA_ARGS__" ||
                                          std::find(variadic.begin(), variadic.end(), name) != variadic.end()};
                const bool parameter {all_params || variadic_name || params.count(name) != 0U};
                Op kind {Op::ident};
                if (name == "__VA_OPT__" || stringize_next)
                {
                    kind = Op::other;
                }
                else if (parameter)
                {
                    kind = Op::param;
                }
                note(kind, name, start);
            }
            // A paste whose right operand is `__VA_OPT__`, `__VA_ARGS__` or the named variadic parameter (`args...`) is not checked
            // by the front end for forming one token (macro.c: a paste is recorded for #1665 only when both sections are text and,
            // in GNU mode, the right one is not a variadic argument; `__VA_OPT__` is never recorded).  The GNU comma form
            // `, ## __VA_ARGS__` is no paste at all (a `,` joins no token, so the argument is lexed as it was written).
            if (was_after_paste && unchecked_pastes != nullptr &&
                (name == "__VA_OPT__" ||
                 ((name == "__VA_ARGS__" || std::find(variadic.begin(), variadic.end(), name) != variadic.end()) &&
                  !was_paste_after_comma)))
            {
                unchecked_pastes->push_back({name, sp.line[start], sp.col[start]});
            }
            {
                // `name...`: a named variadic parameter
                size_t j {i};
                while (j < n && is_blank(s[j]))
                {
                    ++j;
                }
                if (j < n && s.compare(j, 3U, "...") == 0)
                {
                    variadic.push_back(name);
                }
            }
            if (name == "__has_include" || name == "__has_include_next" || name == "__has_embed")
            {
                size_t j {i};
                while (j < n && is_blank(s[j]))
                {
                    ++j;
                }
                if (j < n && s[j] == '(')
                {
                    ++j;
                    while (j < n && is_blank(s[j]))
                    {
                        ++j;
                    }
                    if (j < n && s[j] == '<')
                    {
                        const size_t end {header_name_end(j)};
                        if (end != std::string::npos)
                        {
                            i = end;
                        }
                    }
                }
            }
            if (define_stage == 1)
            {
                // the macro's name: a `(` right after it opens the parameter list (a function-like macro), else the replacement list
                // of an object-like macro follows (it has no parameters, so no `## p ##`)
                if (i < n && s[i] == '(')
                {
                    define_stage = 3;
                    ++i;
                }
                else
                {
                    define_stage = 4;
                }
            }
            continue;
        }
        if (c == '"' || c == '\'')
        {
            unexpected_in_params();
            note(Op::other, std::string(1U, c), i);
            const size_t end {quoted_end(s, i)};
            if (end != std::string::npos)
            {
                if (c == '\'')
                {
                    report_runs(s, true, i + 1U, end - 1U); // a character literal's content (Audit G6)
                }
                i = end;
            }
            else
            {
                if (hazards != nullptr)
                {
                    hazards->unterminated.push_back({std::string(1U, c), sp.line[i], sp.col[i]});
                }
                if (to_line_end)
                {
                    while (i < n && s[i] != '\n')
                    {
                        ++i;
                    }
                }
                else
                {
                    ++i;
                }
            }
            continue;
        }
        if (define_stage == 3)
        {
            if (c == ')')
            {
                define_stage = 4;
            }
            else if (c == '.' && s.compare(i, 3U, "...") == 0)
            {
                params.insert("__VA_ARGS__"); // `...`, and the `...` of `args...`
                i += 3U;
                continue;
            }
            else if (c != ',')
            {
                all_params = true;
            }
        }
        else
        {
            note(Op::other, std::string(1U, c), i);
        }
        ++i;
    }
    end_line();
    return true;
}

} // namespace

namespace {

void sort_unique(std::vector<PpIdentifier>& a)
{
    std::sort(a.begin(), a.end(),
              [](const PpIdentifier& x, const PpIdentifier& y)
              {
                  return std::tie(x.line, x.col, x.name) < std::tie(y.line, y.col, y.name);
              });
    a.erase(std::unique(a.begin(), a.end(),
                        [](const PpIdentifier& x, const PpIdentifier& y)
                        {
                            return x.line == y.line && x.col == y.col && x.name == y.name;
                        }),
            a.end());
}

} // namespace

bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers, std::vector<PpIdentifier>* unchecked_pastes,
                    const std::string& variadic_param, PpHazards* hazards, const std::set<std::string>* macro_params)
{
    // The readings of the text (a union of what each finds: never a miss): an unterminated literal runs to the end of the line (the front end's
    // reading) or its quote stands alone (gcc's and clang's), and a `'` before `$`, a byte from 0x80 or a universal character name continues a
    // pp-number (the reader's old reading) or does not (the front end's, gcc's and clang's); 2 x 2 readings
    struct Reading
    {
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> nums;
        std::vector<PpIdentifier> unchecked;
        PpHazards hz;
    };
    std::vector<Reading> readings(4U);
    bool ok {true};
    for (size_t k {0U}; k < readings.size(); ++k)
    {
        Reading& r {readings[k]};
        ok = read_identifiers(text, cplusplus, (k & 1U) == 0U, (k & 2U) != 0U, r.ids,
                              numbers != nullptr ? &r.nums : nullptr,
                              unchecked_pastes != nullptr ? &r.unchecked : nullptr, variadic_param,
                              hazards != nullptr ? &r.hz : nullptr, macro_params, why) &&
             ok;
    }
    auto merge = [&](auto field, auto& dest)
    {
        std::vector<PpIdentifier> all;
        for (const Reading& r : readings)
        {
            all.insert(all.end(), (r.*field).begin(), (r.*field).end());
        }
        sort_unique(all);
        dest.insert(dest.end(), all.begin(), all.end());
    };
    auto merge_hz = [&](auto field, auto& dest)
    {
        std::vector<PpIdentifier> all;
        for (const Reading& r : readings)
        {
            all.insert(all.end(), (r.hz.*field).begin(), (r.hz.*field).end());
        }
        sort_unique(all);
        dest.insert(dest.end(), all.begin(), all.end());
    };
    merge(&Reading::ids, out);
    if (numbers != nullptr)
    {
        merge(&Reading::nums, *numbers);
    }
    if (unchecked_pastes != nullptr)
    {
        merge(&Reading::unchecked, *unchecked_pastes);
    }
    if (hazards != nullptr)
    {
        merge_hz(&PpHazards::empty_middle, hazards->empty_middle);
        merge_hz(&PpHazards::unterminated, hazards->unterminated);
        merge_hz(&PpHazards::embeds, hazards->embeds);
        // an operand only where every reading says so (an exemption, so the intersection, not the union)
        std::vector<PpIdentifier> common {readings[0].hz.macro_operands};
        sort_unique(common);
        for (size_t k {1U}; k < readings.size(); ++k)
        {
            std::vector<PpIdentifier> other {readings[k].hz.macro_operands};
            sort_unique(other);
            std::vector<PpIdentifier> keep;
            for (const PpIdentifier& x : common)
            {
                if (std::binary_search(other.begin(), other.end(), x,
                                       [](const PpIdentifier& l, const PpIdentifier& r)
                                       {
                                           return std::tie(l.line, l.col, l.name) < std::tie(r.line, r.col, r.name);
                                       }))
                {
                    keep.push_back(x);
                }
            }
            common = std::move(keep);
        }
        hazards->macro_operands.insert(hazards->macro_operands.end(), common.begin(), common.end());
    }
    return ok;
}

PpRawScan pp_raw_scan(const std::string& text)
{
    PpRawScan r;
    const Spliced sp {splice_lines(text)};
    const std::string& s {sp.s};
    r.paste = s.find("##") != std::string::npos || s.find("%:%:") != std::string::npos;
    for (size_t i {0U}; i < s.size();)
    {
        if (!is_id_char(s[i]))
        {
            ++i;
            continue;
        }
        size_t e {i};
        while (e < s.size() && is_id_char(s[e]))
        {
            ++e;
        }
        r.runs.push_back({s.substr(i, e - i), sp.line[i], sp.col[i]});
        // A byte from 0x80 is an identifier character here but the front end, gcc and clang split a character that is no identifier character
        // (U+00D7, `x` in `×__CONCAT`) from the name after it (Audit A3's B2): the pieces between high bytes are runs too (the unsplit run stays)
        for (size_t k {i}; k < e;)
        {
            if (static_cast<unsigned char>(s[k]) >= 0x80U)
            {
                ++k;
                continue;
            }
            size_t m {k};
            while (m < e && static_cast<unsigned char>(s[m]) < 0x80U)
            {
                ++m;
            }
            if (k != i || m != e)
            {
                r.runs.push_back({s.substr(k, m - k), sp.line[k], sp.col[k]});
            }
            k = m;
        }
        i = e;
    }
    return r;
}

} // namespace cerastes
