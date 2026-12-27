// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See two_readings.h.
#include "two_readings.h"

#include "pp_reasons.h"

#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <set>
#include <sstream>
#include <string_view>
#include <thread>
#include <tuple>
#include <utility>

extern char** environ;

namespace cerastes {
namespace {

// The declaration that <cerastes.h> makes in the erased reading (its guard: a front end that does not offer the attributes must
// not read the program).  It is nothing to the program, so removing it wherever it stands changes no program that compiles.
constexpr const char kGuardMessage[] {
    "\"cerastes.h: the cerastes front end is running (__CERASTES__ is defined) but the cerastes attributes are not "
    "available (check that __cplusplus, __STDC_VERSION__ and __has_cpp_attribute / __has_c_attribute were not "
    "changed); contracts would be dropped\""};

constexpr const char kLemmaAnchorMessage[] {"\"cerastes lemma\""};

constexpr int kTimeoutSeconds {300};

// ---- the tokens of a preprocessor output ----------------------------------------------------------

struct Token
{
    std::string_view text; // into the output it was read from
    size_t file {0U};
    unsigned long line {0U};
    bool directive {false}; // a whole `#` line that is no line marker
};

struct FileEntry
{
    std::string name;
    size_t from_file {0U}; // where the preprocessor was when it first named this file
    // The `#include`'s line: the front end names the includer again, on leaving the file, at the line after the directive.  Until
    // then, the line the includer's output had reached.
    unsigned long from_line {0U};
    bool left {false};
    bool header {false}; // <cerastes.h>
};

struct Stream
{
    std::vector<Token> tokens;
    std::vector<FileEntry> files; // in the order first named
};

bool is_digit(char c)
{
    return c >= '0' && c <= '9';
}

bool is_id_start(char c)
{
    const unsigned char u {static_cast<unsigned char>(c)};
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '$' || u >= 0x80U;
}

bool is_blank(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v';
}

// The length of a universal character name at `s[i]` (0: none).
size_t ucn_length(const std::string& s, size_t i)
{
    if (i + 1U >= s.size() || s[i] != '\\')
    {
        return 0U;
    }
    const char kind {s[i + 1U]};
    // `\N{name}`, and C++23's `\u{hex}`
    if ((kind == 'N' || kind == 'u') && i + 2U < s.size() && s[i + 2U] == '{')
    {
        const size_t close {s.find('}', i + 3U)};
        return close == std::string::npos ? 0U : close + 1U - i;
    }
    if (kind != 'u' && kind != 'U')
    {
        return 0U;
    }
    const size_t digits {kind == 'u' ? 4U : 8U};
    if (i + 2U + digits > s.size())
    {
        return 0U;
    }
    for (size_t k {i + 2U}; k < i + 2U + digits; ++k)
    {
        const char c {s[k]};
        if (!(is_digit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')))
        {
            return 0U;
        }
    }
    return 2U + digits;
}

// The end of the identifier characters that start at `i`.
size_t identifier_end(const std::string& s, size_t i)
{
    while (i < s.size())
    {
        if (is_id_start(s[i]) || is_digit(s[i]))
        {
            ++i;
        }
        else if (const size_t n {ucn_length(s, i)}; n != 0U)
        {
            i += n;
        }
        else
        {
            break;
        }
    }
    return i;
}

// The end of the string or character literal whose quote is at `q`, or npos.
size_t quoted_end(const std::string& s, size_t q)
{
    for (size_t j {q + 1U}; j < s.size();)
    {
        if (s[j] == '\\' && j + 1U < s.size())
        {
            j += 2U;
        }
        else if (s[j] == s[q])
        {
            return j + 1U;
        }
        else if (s[j] == '\n')
        {
            break;
        }
        else
        {
            ++j;
        }
    }
    return std::string::npos;
}

// The end of the raw string literal whose quote is at `q` (after its `R`), or npos.
size_t raw_end(const std::string& s, size_t q)
{
    const size_t open {s.find_first_of("()\\ \t\n\v\f\"", q + 1U)};
    if (open == std::string::npos || s[open] != '(' || open - q - 1U > 16U)
    {
        return std::string::npos;
    }
    const std::string close {")" + s.substr(q + 1U, open - q - 1U) + "\""};
    const size_t at {s.find(close, open + 1U)};
    return at == std::string::npos ? at : at + close.size();
}

size_t punctuator_length(const std::string& s, size_t i, bool cplusplus)
{
    static constexpr std::string_view punctuators[] {
        "%:%:", "<<=", ">>=", "...", "->*", "<=>", "::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=", "&&",
        "||",   "*=",  "/=",  "%=",  "+=",  "-=",  "&=", "^=", "|=", "##", ".*", "<:", ":>", "<%", "%>", "%:"};
    // none of these begins a longer one
    if (std::string_view {"()[]{},;?~"}.find(s[i]) != std::string_view::npos)
    {
        return 1U;
    }
    // `<::` not followed by `:` or `>` is `<` and `::` in C++
    if (cplusplus && s.compare(i, 3U, "<::") == 0 && (i + 3U >= s.size() || (s[i + 3U] != ':' && s[i + 3U] != '>')))
    {
        return 1U;
    }
    for (const std::string_view p : punctuators)
    {
        if (s.compare(i, p.size(), p) == 0)
        {
            return p.size();
        }
    }
    return 1U;
}

// The end of the preprocessing token at `i`, or npos (an unterminated literal, a stray backslash).  The text is the front end's
// preprocessor output under --separate_pp_tokens: two tokens whose boundary a macro expansion made have white space between
// them, and the others stand as the source wrote them, so a longest match gives the front end's tokens.  The classes here are
// the front end's or wider (every byte above ASCII is an identifier character): wider can only join what both readings spell
// alike, while narrower would cut one token of one reading into two of the other's.
size_t token_end(const std::string& s, size_t i, bool cplusplus)
{
    const char c {s[i]};
    size_t literal {std::string::npos}; // the end of a string or character literal
    if (is_digit(c) || (c == '.' && i + 1U < s.size() && is_digit(s[i + 1U])))
    {
        size_t j {i + 1U};
        while (j < s.size())
        {
            const char d {s[j]};
            if ((d == 'e' || d == 'E' || d == 'p' || d == 'P') && j + 1U < s.size() &&
                (s[j + 1U] == '+' || s[j + 1U] == '-'))
            {
                j += 2U;
            }
            else if (d == '\'' && j + 1U < s.size() && (is_id_start(s[j + 1U]) || is_digit(s[j + 1U])))
            {
                j += 2U;
            }
            else if (d == '.' || is_id_start(d) || is_digit(d))
            {
                ++j;
            }
            else if (const size_t n {ucn_length(s, j)}; n != 0U)
            {
                j += n;
            }
            else
            {
                break;
            }
        }
        return j;
    }
    if (is_id_start(c) || ucn_length(s, i) != 0U)
    {
        const size_t j {identifier_end(s, i)};
        const std::string_view name {std::string_view(s).substr(i, j - i)};
        if (j < s.size() && s[j] == '"' && cplusplus &&
            (name == "R" || name == "LR" || name == "uR" || name == "UR" || name == "u8R"))
        {
            literal = raw_end(s, j);
        }
        else if (j < s.size() && (s[j] == '"' || s[j] == '\'') &&
                 (name == "L" || name == "u" || name == "U" || name == "u8"))
        {
            literal = quoted_end(s, j);
        }
        else
        {
            return j;
        }
    }
    else if (c == '"' || c == '\'')
    {
        literal = quoted_end(s, i);
    }
    else if (c == '\\')
    {
        // a backslash that begins no universal character name: no program that compiles has one, and what the front end took it
        // for is not known here
        return std::string::npos;
    }
    else
    {
        return i + punctuator_length(s, i, cplusplus);
    }
    // a user-defined literal's suffix belongs to its literal
    if (literal != std::string::npos && cplusplus && literal < s.size() &&
        (is_id_start(s[literal]) || ucn_length(s, literal) != 0U))
    {
        return identifier_end(s, literal);
    }
    return literal;
}

// `# 12 "file"` or `#line 12 "file"`, with or without flags: a line marker.
bool line_marker(std::string_view l, unsigned long& number, std::string& name, bool& named)
{
    size_t i {1U};
    auto blanks = [&]
    {
        while (i < l.size() && is_blank(l[i]))
        {
            ++i;
        }
    };
    blanks();
    if (l.compare(i, 4U, "line") == 0)
    {
        i += 4U;
        blanks();
    }
    if (i >= l.size() || !is_digit(l[i]))
    {
        return false;
    }
    number = 0U;
    while (i < l.size() && is_digit(l[i]))
    {
        number = number * 10U + static_cast<unsigned long>(l[i] - '0');
        ++i;
    }
    blanks();
    named = false;
    if (i < l.size() && l[i] == '"')
    {
        named = true;
        name.clear();
        for (++i; i < l.size() && l[i] != '"'; ++i)
        {
            if (l[i] == '\\' && i + 1U < l.size())
            {
                ++i;
                if (l[i] >= '0' && l[i] <= '7')
                {
                    int v {0};
                    for (int k {0}; k < 3 && i < l.size() && l[i] >= '0' && l[i] <= '7'; ++k, ++i)
                    {
                        v = v * 8 + (l[i] - '0');
                    }
                    --i;
                    name += static_cast<char>(v);
                    continue;
                }
            }
            name += l[i];
        }
        if (i >= l.size())
        {
            return false;
        }
        ++i;
    }
    while (i < l.size() && (is_blank(l[i]) || is_digit(l[i])))
    {
        ++i;
    }
    return i == l.size();
}

// False when the text cannot be split (token_end).
bool tokenize(const std::string& text, bool cplusplus, Stream& out, unsigned long& bad_line, size_t& bad_file)
{
    std::set<std::string> seen;
    size_t file {0U};
    unsigned long line {1U};
    bool at_start {true};
    out.files.push_back({"", 0U, 0U, false, false});
    for (size_t i {0U}; i < text.size();)
    {
        const char c {text[i]};
        if (c == '\n')
        {
            ++line;
            at_start = true;
            ++i;
        }
        else if (is_blank(c))
        {
            ++i;
        }
        else if (at_start && c == '#')
        {
            size_t end {text.find('\n', i)};
            if (end == std::string::npos)
            {
                end = text.size();
            }
            size_t last {end};
            while (last > i && is_blank(text[last - 1U]))
            {
                --last;
            }
            const std::string_view l {std::string_view(text).substr(i, last - i)};
            unsigned long number {0U};
            std::string name;
            bool named {false};
            if (line_marker(l, number, name, named))
            {
                if (named)
                {
                    size_t at {0U};
                    while (at < out.files.size() && out.files[at].name != name)
                    {
                        ++at;
                    }
                    for (FileEntry& f : out.files)
                    {
                        // the includer is named again: the file it included is left
                        if (!f.left && f.from_file == at && number > 1U)
                        {
                            f.from_line = number - 1U;
                            f.left = true;
                        }
                    }
                    if (at == out.files.size())
                    {
                        out.files.push_back({name, file, line, false, false});
                    }
                    file = at;
                }
                // the newline that ends the marker counts one
                line = number == 0U ? 0U : number - 1U;
            }
            else
            {
                out.tokens.push_back({l, file, line, true});
            }
            i = end;
        }
        else
        {
            const size_t end {token_end(text, i, cplusplus)};
            if (end == std::string::npos)
            {
                bad_line = line;
                bad_file = file;
                return false;
            }
            out.tokens.push_back({std::string_view(text).substr(i, end - i), file, line, false});
            // a raw string literal holds newlines
            line += static_cast<unsigned long>(std::count(text.begin() + static_cast<std::ptrdiff_t>(i),
                                                          text.begin() + static_cast<std::ptrdiff_t>(end), '\n'));
            at_start = false;
            i = end;
        }
    }
    return true;
}

// ---- what the header's macros add ------------------------------------------------------------------

constexpr size_t kNone {static_cast<size_t>(-1)};

bool is_token(const std::vector<Token>& t, size_t i, std::string_view text)
{
    return i < t.size() && !t[i].directive && t[i].text == text;
}

bool opens(const std::vector<Token>& t, size_t i)
{
    return is_token(t, i, "(") || is_token(t, i, "[") || is_token(t, i, "{") || is_token(t, i, "<:") ||
           is_token(t, i, "<%");
}

bool closes(const std::vector<Token>& t, size_t i)
{
    return is_token(t, i, ")") || is_token(t, i, "]") || is_token(t, i, "}") || is_token(t, i, ":>") ||
           is_token(t, i, "%>");
}

char kind_of(std::string_view bracket)
{
    if (bracket == "(" || bracket == ")")
    {
        return '(';
    }
    return bracket == "[" || bracket == "]" || bracket == "<:" || bracket == ":>" ? '[' : '{';
}

// The index after the group that opens at `i`, or kNone when it does not close.
size_t group_end(const std::vector<Token>& t, size_t i)
{
    std::string open;
    for (; i < t.size(); ++i)
    {
        if (opens(t, i))
        {
            open += kind_of(t[i].text);
        }
        else if (closes(t, i))
        {
            if (open.empty() || open.back() != kind_of(t[i].text))
            {
                return kNone;
            }
            open.pop_back();
            if (open.empty())
            {
                return i + 1U;
            }
        }
    }
    return kNone;
}

bool is_identifier(const std::vector<Token>& t, size_t i)
{
    return i < t.size() && !t[i].directive && is_id_start(t[i].text[0U]);
}

// The tokens of `kept` end in <cerastes.h>'s lemma anchor, `static_assert(true, "cerastes lemma");`.
bool after_lemma_anchor(const std::vector<Token>& kept)
{
    if (kept.size() < 7U)
    {
        return false;
    }
    const size_t n {kept.size() - 7U};
    return (is_token(kept, n, "static_assert") || is_token(kept, n, "_Static_assert")) && is_token(kept, n + 1U, "(") &&
           (is_token(kept, n + 2U, "1") || is_token(kept, n + 2U, "true")) && is_token(kept, n + 3U, ",") &&
           is_token(kept, n + 4U, kLemmaAnchorMessage) && is_token(kept, n + 5U, ")") && is_token(kept, n + 6U, ";");
}

struct Erased
{
    std::vector<Token> tokens;
    // a group that does not close, or a `#` line inside what would be taken away: its place and why
    std::optional<Token> bad;
    std::string why;
};

// The declaration of <cerastes.h>'s guard at `i`, in the one spelling the header writes for the language.
bool is_guard(const std::vector<Token>& t, size_t i, bool cplusplus)
{
    return is_token(t, i, cplusplus ? "static_assert" : "_Static_assert") && is_token(t, i + 1U, "(") &&
           is_token(t, i + 2U, cplusplus ? "false" : "0") && is_token(t, i + 3U, ",") &&
           is_token(t, i + 4U, kGuardMessage) && is_token(t, i + 5U, ")") && is_token(t, i + 6U, ";");
}

// `annotated`: take away what the macros add for cerastes; else what <cerastes.h> adds for another compiler.  A group written
// by hand stands in both readings and is taken away from both.
Erased take_away(const Stream& s, bool annotated, bool cplusplus)
{
    const std::vector<Token>& t {s.tokens};
    Erased r;
    std::set<size_t> closing; // the `)` of a cerastes_unfolding's comma expression
    auto fail = [&](size_t at, const char* why)
    {
        r.bad = t[at];
        r.why = why;
    };
    // True (and the failure recorded) when a `#` line or a `_Pragma` stands in [from, to): taking it away would hide what one
    // reading does with it (the preprocessor keeps `_Pragma(..)` as tokens).
    auto holds_directive = [&](size_t from, size_t to)
    {
        for (size_t k {from}; k < to; ++k)
        {
            if (t[k].directive || t[k].text == "_Pragma" || t[k].text == "__pragma")
            {
                fail(k, "a \"#\" line or a _Pragma stands inside an annotation");
                return true;
            }
        }
        return false;
    };
    for (size_t i {0U}; i < t.size();)
    {
        if (closing.count(i) != 0U)
        {
            ++i;
            continue;
        }
        if (is_token(t, i, "[") && is_token(t, i + 1U, "[") && is_token(t, i + 2U, "cerastes") &&
            is_token(t, i + 3U, "::") && is_identifier(t, i + 4U))
        {
            const size_t end {group_end(t, i)};
            if (end == kNone)
            {
                fail(i, "an annotation does not close");
                return r;
            }
            // one attribute, as the macros write it: a name, or a name and its arguments
            size_t after {i + 5U};
            if (is_token(t, after, "("))
            {
                after = group_end(t, after);
                if (after == kNone)
                {
                    fail(i, "an annotation does not close");
                    return r;
                }
            }
            if (after + 2U == end && is_token(t, after, "]"))
            {
                if (holds_directive(i, end))
                {
                    return r;
                }
                const bool lemma {annotated && t[i + 4U].text == "ghost" && after_lemma_anchor(r.tokens)};
                i = end;
                if (lemma && is_token(t, i, ";"))
                {
                    ++i;
                }
                continue;
            }
        }
        if (annotated && is_token(t, i, "(") && is_token(t, i + 1U, "cerastes_unfolding_") && is_token(t, i + 2U, "("))
        {
            // `(cerastes_unfolding_(P), (e))` is `(e)`
            const size_t first {group_end(t, i + 2U)};
            const size_t second {first != kNone && is_token(t, first, ",") && is_token(t, first + 1U, "(")
                                     ? group_end(t, first + 1U)
                                     : kNone};
            if (second != kNone && is_token(t, second, ")"))
            {
                if (holds_directive(i, first + 1U))
                {
                    return r;
                }
                closing.insert(second);
                i = first + 1U;
                continue;
            }
        }
        if (!annotated && is_guard(t, i, cplusplus) && s.files[t[i].file].header)
        {
            i += 7U;
            continue;
        }
        r.tokens.push_back(t[i]);
        ++i;
    }
    return r;
}

// ---- the comparison ---------------------------------------------------------------------------------

// Up to four tokens from `i`, quoted, for the message.
std::string shown(const std::vector<Token>& t, size_t i)
{
    if (i >= t.size())
    {
        return "the end of the program";
    }
    std::string s;
    for (size_t k {i}; k < t.size() && k < i + 4U && s.size() < 80U; ++k)
    {
        s += s.empty() ? "" : " ";
        s += t[k].text;
        if (t[k].directive)
        {
            break;
        }
    }
    if (s.size() > 80U)
    {
        s = s.substr(0U, 77U) + "...";
    }
    return "\"" + s + "\"";
}

bool is_string_literal(const Token& t)
{
    return !t.directive && t.text.size() >= 2U && t.text.back() == '"';
}

ReadingDifference at_token(const Stream& s, const Token& t, std::string what)
{
    ReadingDifference d;
    d.file = s.files[t.file].name;
    d.line = t.line;
    d.token = t.directive ? std::string() : std::string(t.text);
    d.what = std::move(what);
    return d;
}

// Which files of a stream are system files, asked once each; a file without a name is none.
struct SystemFiles
{
    const Stream& stream;
    const std::function<bool(const std::string&)>& system_file;
    std::vector<std::optional<bool>> asked;

    SystemFiles(const Stream& s, const std::function<bool(const std::string&)>& f)
        : stream {s}, system_file {f}, asked(s.files.size())
    {}

    bool operator()(size_t file)
    {
        if (!asked[file])
        {
            asked[file] = !stream.files[file].name.empty() && system_file(stream.files[file].name);
        }
        return *asked[file];
    }
};

// ---- queries of the evaluation mode (record 0020, item 4 of the amendment of 2026-12-26) ------------

// The identifier `name` asks whether it is evaluated while the program is compiled.
bool is_mode_query(std::string_view name)
{
    // a literal with a prefix begins like an identifier
    if (name.find_first_of("\"'") != std::string_view::npos)
    {
        return false;
    }
    return name.find("constant_evaluated") != std::string_view::npos || name == "__builtin_constant_p" ||
           name == "__builtin_object_size" || name == "__builtin_dynamic_object_size" || name == "__is_valid_range" ||
           name == "consteval";
}

// The first token at or behind `i` that is neither a `#` line nor part of a `_Pragma` operator (the preprocessor keeps both).
size_t next_significant(const std::vector<Token>& t, size_t i)
{
    while (i < t.size())
    {
        if (t[i].directive)
        {
            ++i;
        }
        else if (is_token(t, i, "_Pragma") && is_token(t, i + 1U, "("))
        {
            const size_t end {group_end(t, i + 1U)};
            if (end == kNone)
            {
                return i;
            }
            i = end;
        }
        else
        {
            break;
        }
    }
    return i;
}

// A token that only a statement holds: every statement that does something is ended by a `;` or begins with one of these.  A
// statement expression without any of them has no effect; a braced initializer list that is an argument, `f({1, 2})`, holds
// none (but in a lambda, which is refused on its own).
bool begins_or_ends_statement(const Token& t)
{
    static constexpr std::string_view words[] {";",   "if",   "while",  "for", "switch", "do",
                                               "try", "goto", "return", "asm", "__asm",  "__asm__"};
    return !t.directive && std::find(std::begin(words), std::end(words), t.text) != std::end(words);
}

// The indices of `(`, `{`, `}` and `)` of the statement expression that holds a statement and opens at `i`; nothing when none
// does.
std::optional<std::array<size_t, 4>> statement_expression_at(const std::vector<Token>& t, size_t i)
{
    if (!is_token(t, i, "("))
    {
        return std::nullopt;
    }
    const size_t open {next_significant(t, i + 1U)};
    if (!is_token(t, open, "{") && !is_token(t, open, "<%"))
    {
        return std::nullopt;
    }
    const size_t after {group_end(t, open)};
    if (after == kNone)
    {
        return std::nullopt;
    }
    const size_t close {next_significant(t, after)};
    if (!is_token(t, close, ")"))
    {
        return std::nullopt;
    }
    for (size_t k {open + 1U}; k + 1U < after; ++k)
    {
        if (begins_or_ends_statement(t[k]))
        {
            return std::array<size_t, 4> {i, open, after - 1U, close};
        }
    }
    return std::nullopt;
}

} // namespace

std::optional<std::vector<std::string>> reading_tokens(const std::string& text, bool cplusplus)
{
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(text, cplusplus, s, line, file))
    {
        return std::nullopt;
    }
    std::vector<std::string> out;
    for (const Token& t : s.tokens)
    {
        out.emplace_back(t.text);
    }
    return out;
}

std::optional<ReadingDifference> split_pragma_operator(const std::string& annotated, bool cplusplus,
                                                       const std::function<bool(const std::string&)>& system_file)
{
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(annotated, cplusplus, s, line, file))
    {
        ReadingDifference d;
        d.file = s.files[file].name;
        d.line = line;
        return d;
    }
    const std::vector<Token>& t {s.tokens};
    SystemFiles in_system_file {s, system_file};
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (!is_token(t, i, "_Pragma"))
        {
            continue;
        }
        const bool whole {is_token(t, i + 1U, "(") && i + 2U < t.size() && is_string_literal(t[i + 2U]) &&
                          is_token(t, i + 3U, ")") && t[i + 1U].file == t[i].file && t[i + 2U].file == t[i].file &&
                          t[i + 3U].file == t[i].file};
        if (whole && in_system_file(t[i].file))
        {
            continue;
        }
        size_t at {i};
        for (size_t k {i}; k < t.size() && k < i + 4U; ++k)
        {
            if (!in_system_file(t[k].file))
            {
                at = k;
                break;
            }
        }
        return at_token(s, t[at], "");
    }
    return std::nullopt;
}

std::vector<ReadingDifference> evaluation_mode_findings(const std::string& annotated, bool cplusplus,
                                                        const std::function<bool(const std::string&)>& system_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(annotated, cplusplus, s, line, file))
    {
        ReadingDifference d;
        d.file = s.files[file].name;
        d.line = line;
        d.what = "text that cannot be split into tokens";
        found.push_back(std::move(d));
        return found;
    }
    const std::vector<Token>& t {s.tokens};
    SystemFiles in_system_file {s, system_file};
    std::set<std::pair<std::string, unsigned long>> lines;
    auto add = [&](size_t at, std::string what)
    {
        if (lines.emplace(s.files[t[at].file].name, t[at].line).second)
        {
            found.push_back(at_token(s, t[at], std::move(what)));
        }
    };
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (is_identifier(t, i) && is_mode_query(t[i].text) && !in_system_file(t[i].file))
        {
            add(i, "a query of whether the code is evaluated at compile time (`" + std::string(t[i].text) +
                       "`): compilers may answer it differently (record 0020)");
        }
        // Record 0084 C6 (question 2016): the front end's own selection by type.  No other compiler has it, and it leaves no
        // trace in what the front end hands on, so what it picked reads as written.
        else if (is_identifier(t, i) && t[i].text == "__generic" && !in_system_file(t[i].file))
        {
            add(i,
                "the keyword `__generic`, a selection by type that is the front end's own: no other compiler has it, "
                "and it leaves no trace of what it picked (record 0084)");
        }
        else if (cplusplus)
        {
            if (const auto group {statement_expression_at(t, i)})
            {
                // at the first of its four brackets that a verified file holds
                for (const size_t at : *group)
                {
                    if (!in_system_file(t[at].file))
                    {
                        add(at, "a statement expression");
                        break;
                    }
                }
            }
        }
    }
    return found;
}

std::optional<ReadingDifference> compare_readings(const std::string& annotated, const std::string& erased,
                                                  bool cplusplus, const std::string& header)
{
    Stream a;
    Stream e;
    for (const auto& [text, stream, which] :
         {std::tuple<const std::string*, Stream*, const char*> {&annotated, &a, "cerastes's"},
          std::tuple<const std::string*, Stream*, const char*> {&erased, &e, "another compiler's"}})
    {
        unsigned long line {0U};
        size_t file {0U};
        if (!tokenize(*text, cplusplus, *stream, line, file))
        {
            ReadingDifference d;
            d.file = stream->files[file].name;
            d.line = line;
            d.what = std::string(which) + " reading of the program cannot be split into tokens here";
            return d;
        }
    }
    for (FileEntry& f : e.files)
    {
        std::error_code ec;
        f.header = !f.name.empty() && (f.name == header || std::filesystem::equivalent(f.name, header, ec));
    }
    const Erased kept_a {take_away(a, true, cplusplus)};
    if (kept_a.bad)
    {
        return at_token(a, *kept_a.bad, kept_a.why + " (cerastes's reading)");
    }
    const Erased kept_e {take_away(e, false, cplusplus)};
    if (kept_e.bad)
    {
        return at_token(e, *kept_e.bad, kept_e.why + " (another compiler's reading)");
    }
    const std::vector<Token>& x {kept_a.tokens};
    const std::vector<Token>& y {kept_e.tokens};
    size_t i {0U};
    while (i < x.size() && i < y.size() && x[i].text == y[i].text && x[i].directive == y[i].directive)
    {
        ++i;
    }
    if (i < x.size() || i < y.size())
    {
        const std::string what {"cerastes reads " + shown(x, i) + " here and another compiler reads " + shown(y, i)};
        ReadingDifference d;
        if (i < x.size())
        {
            d = at_token(a, x[i], what);
        }
        else
        {
            d = at_token(e, y[i], what);
            d.token.clear();
        }
        d.literals = i < x.size() && i < y.size() && is_string_literal(x[i]) && is_string_literal(y[i]);
        return d;
    }
    // A file that only the other compiler reads: no check of cerastes has read its text.
    std::set<std::string> read;
    for (const FileEntry& f : a.files)
    {
        read.insert(f.name);
    }
    for (const FileEntry& f : e.files)
    {
        if (read.count(f.name) == 0U)
        {
            ReadingDifference d;
            d.file = e.files[f.from_file].name;
            d.line = f.from_line;
            d.what = "another compiler reads the file \"" + f.name + "\", which cerastes does not read";
            return d;
        }
    }
    return std::nullopt;
}

// ---- the two runs -----------------------------------------------------------------------------------

namespace {

// What two_readings_signal_cleanup() needs; plain data, set before a child exists and cleared after it is reaped.
volatile sig_atomic_t g_pids[2] {0, 0};
char g_files[6][1024] {"", "", "", "", "", ""};
char g_dir[1024] {""};

std::string own_executable()
{
#if defined(__APPLE__)
    std::uint32_t size {0U};
    ::_NSGetExecutablePath(nullptr, &size);
    std::vector<char> buf(size + 1U, '\0');
    if (::_NSGetExecutablePath(buf.data(), &size) != 0)
    {
        return "";
    }
    return buf.data();
#else
    return "/proc/self/exe";
#endif
}

bool read_file(const std::string& path, std::string& out)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
    {
        return false;
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    if (in.bad())
    {
        return false;
    }
    out = ss.str();
    return true;
}

// The first error that the front end printed in `text` (`"file", line N: error #M: message`, or without a position).
ReadingDifference first_error(const std::string& text)
{
    ReadingDifference d;
    std::istringstream in(text);
    std::string l;
    while (std::getline(in, l))
    {
        std::string head;
        std::string rest {l};
        if (!l.empty() && l[0U] == '"')
        {
            const size_t q {l.find("\", line ", 1U)};
            const size_t colon {q == std::string::npos ? q : l.find(": ", q + 8U)};
            if (colon == std::string::npos)
            {
                continue;
            }
            d.file = l.substr(1U, q - 1U);
            d.line = std::strtoul(l.c_str() + q + 8U, nullptr, 10);
            rest = l.substr(colon + 2U);
        }
        size_t at {rest.rfind("catastrophic error", 0U) == 0U || rest.rfind("Catastrophic error", 0U) == 0U ? 13U : 0U};
        if (rest.compare(at, 5U, "error") != 0 && rest.compare(at, 5U, "Error") != 0 &&
            rest.rfind("Command-line error", 0U) != 0U)
        {
            d = ReadingDifference {};
            continue;
        }
        d.what = "another compiler's reading of the program fails (" + rest + ")";
        return d;
    }
    d.what = "another compiler's reading of the program fails";
    return d;
}

std::string source_line(const std::string& path, unsigned long line)
{
    std::ifstream in(path);
    std::string s;
    for (unsigned long i {1U}; std::getline(in, s); ++i)
    {
        if (i == line)
        {
            if (!s.empty() && s.back() == '\r')
            {
                s.pop_back();
            }
            std::replace(s.begin(), s.end(), '\0', ' ');
            return s;
        }
    }
    return "";
}

// The message of the refusal's tag, from the back end's table of diagnostics.
constexpr const char* message_of_tag(std::string_view tag)
{
    // The formatter lays an indented #define's body out from column 0, so the macro's lines stay as written.
    // clang-format off
    #define CERASTES_DIAG(name, severity, message) \
        if (tag == #name)                          \
        {                                          \
            return message;                        \
        }
    // clang-format on
    #include "diagnostics.def"
    #undef CERASTES_DIAG
    return "";
}

constexpr std::string_view kMessage {message_of_tag("annotation_changes_program")};
static_assert(!kMessage.empty(), "diagnostics.def lacks the tag");

constexpr std::string_view kPragmaMessage {message_of_tag("preprocessor_state_change")};
static_assert(!kPragmaMessage.empty(), "diagnostics.def lacks the tag");

constexpr std::string_view kExpressionMessage {message_of_tag("unsupported_expression")};
static_assert(!kExpressionMessage.empty(), "diagnostics.def lacks the tag");

// `message` with its `%s` replaced by `args` in order.
std::string filled(std::string_view message, std::initializer_list<std::string_view> args)
{
    std::string out {message};
    size_t at {0U};
    for (const std::string_view arg : args)
    {
        at = out.find("%s", at);
        if (at == std::string::npos)
        {
            break;
        }
        out.replace(at, 2U, arg);
        at += arg.size();
    }
    return out;
}

// Where `token` stands as a token of `line`, when it does so once; else npos.
size_t only_place(const std::string& line, const std::string& token, bool cplusplus)
{
    size_t place {std::string::npos};
    for (size_t i {0U}; i < line.size() && !token.empty();)
    {
        const size_t end {is_blank(line[i]) ? i + 1U : token_end(line, i, cplusplus)};
        if (end == std::string::npos)
        {
            break;
        }
        if (line.compare(i, end - i, token) == 0)
        {
            if (place != std::string::npos)
            {
                return std::string::npos;
            }
            place = i;
        }
        i = end;
    }
    return place;
}

// One error, printed as the back end prints its diagnostics (src/backend/diagnostics.cpp).
std::string render_error(const ReadingDifference& d, std::string_view tag, const std::string& message, bool cplusplus)
{
    std::string out;
    if (!d.file.empty() && d.line != 0U)
    {
        out = "\"" + d.file + "\", line " + std::to_string(d.line) + ": ";
    }
    out += "error #cerastes-" + std::string(tag) + ": " + message + "\n";
    if (!d.file.empty() && d.line != 0U)
    {
        const std::string text {source_line(d.file, d.line)};
        if (!text.empty())
        {
            // the caret under the token where the line writes it once, else under the line's first character
            size_t col {only_place(text, d.token, cplusplus)};
            if (col == std::string::npos)
            {
                col = text.find_first_not_of(" \t");
            }
            out += "  " + text + "\n  ";
            for (size_t i {0U}; col != std::string::npos && i < col; ++i)
            {
                out += text[i] == '\t' ? '\t' : ' ';
            }
            out += "^\n";
        }
    }
    out += "\n";
    return out;
}

// The front end's summary line, which these errors come too late for.
std::string summary(size_t errors, const std::string& primary)
{
    return std::to_string(errors) + (errors == 1U ? " error" : " errors") + " detected in the compilation of \"" +
           primary + "\".\n";
}

// A refusal of one error.
std::string render(const ReadingDifference& d, std::string_view tag, const std::string& message,
                   const std::string& primary, bool cplusplus)
{
    return render_error(d, tag, message, cplusplus) + summary(1U, primary);
}

} // namespace

TwoReadings::~TwoReadings()
{
    stop();
}

void TwoReadings::stop()
{
    for (int k {0}; k < 2; ++k)
    {
        Child& c {m_children[k]};
        if (c.pid > 0)
        {
            ::kill(c.pid, SIGKILL);
            while (::waitpid(c.pid, &c.status, 0) < 0 && errno == EINTR)
            {
            }
            c.pid = 0;
            g_pids[k] = 0;
        }
    }
    if (!m_dir.empty())
    {
        std::error_code ec;
        std::filesystem::remove_all(m_dir, ec);
        m_dir.clear();
        g_dir[0] = '\0';
        for (char* f : g_files)
        {
            f[0] = '\0';
        }
    }
}

bool TwoReadings::start_listing(const std::vector<std::string>& edg, const std::string& primary, bool cplusplus,
                                const std::string& header, bool fail_one, std::string& why)
{
    m_listing = true;
    m_fail_listing = fail_one;
    return start(edg, primary, cplusplus, header, why);
}

bool TwoReadings::finish_listing(std::string (&listings)[2], std::string& why)
{
    if (!wait(why))
    {
        return false;
    }
    for (int k {0}; k < 2; ++k)
    {
        const Child& c {m_children[k]};
        if (!WIFEXITED(c.status) || WEXITSTATUS(c.status) != 0)
        {
            why = "the preprocessor failed to list the lines it reads";
            return false;
        }
        if (!read_file(c.listing, listings[k]))
        {
            why = "cannot read the preprocessor's listing";
            return false;
        }
    }
    return true;
}

bool TwoReadings::start(const std::vector<std::string>& edg, const std::string& primary, bool cplusplus,
                        const std::string& header, std::string& why)
{
    m_edg = edg;
    m_edg.insert(m_edg.end() - 1, "-E");
    m_header = header;
    m_primary = primary;
    m_cplusplus = cplusplus;
    return spawn(why);
}

std::optional<std::string> TwoReadings::output(bool erased) const
{
    std::string out;
    if (m_dir.empty() || !read_file(m_children[erased ? 1 : 0].out, out))
    {
        return std::nullopt;
    }
    return out;
}

bool TwoReadings::spawn(std::string& why)
{
    std::error_code ec;
    std::filesystem::path base {std::filesystem::temp_directory_path(ec)};
    if (ec)
    {
        base = "/tmp";
    }
    std::string templ {(base / "cerastes-readings-XXXXXX").string()};
    std::vector<char> buf(templ.begin(), templ.end());
    buf.push_back('\0');
    if (::mkdtemp(buf.data()) == nullptr)
    {
        why = std::string("cannot create a temporary directory: ") + std::strerror(errno);
        return false;
    }
    m_dir = buf.data();
    std::snprintf(g_dir, sizeof g_dir, "%s", m_dir.c_str());
    const std::string self {own_executable()};
    if (self.empty())
    {
        why = "cannot find the running executable";
        return false;
    }
    for (int k {0}; k < 2; ++k)
    {
        Child& c {m_children[k]};
        const char* reading {k == 0 ? kAnnotatedReading : kErasedReading};
        c.out = m_dir + "/" + reading + ".i";
        c.err = m_dir + "/" + reading + ".err";
        std::snprintf(g_files[2 * k], sizeof g_files[0], "%s", c.out.c_str());
        std::snprintf(g_files[2 * k + 1], sizeof g_files[0], "%s", c.err.c_str());
        std::vector<std::string> args {self, kPreprocessCommand, reading};
        args.insert(args.end(), m_edg.begin(), m_edg.end());
        if (m_listing)
        {
            // the self-test hook `listing_failure`: the second run cannot open its listing
            c.listing = m_dir + (m_fail_listing && k == 1 ? "/missing/" : "/") + reading + ".lst";
            std::snprintf(g_files[4 + k], sizeof g_files[0], "%s", c.listing.c_str());
            // before the source file, which stays last
            args.insert(args.end() - 1, {"--list", c.listing});
        }
        std::vector<char*> argv;
        for (std::string& s : args)
        {
            argv.push_back(s.data());
        }
        argv.push_back(nullptr);
        posix_spawn_file_actions_t fa;
        posix_spawn_file_actions_init(&fa);
        posix_spawn_file_actions_addopen(&fa, 0, "/dev/null", O_RDONLY, 0U);
        posix_spawn_file_actions_addopen(&fa, 1, c.out.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600U);
        posix_spawn_file_actions_addopen(&fa, 2, c.err.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0600U);
        posix_spawnattr_t attr;
        posix_spawnattr_init(&attr);
        sigset_t none;
        sigset_t all;
        sigemptyset(&none);
        sigfillset(&all);
        posix_spawnattr_setsigmask(&attr, &none);
        posix_spawnattr_setsigdefault(&attr, &all);
        posix_spawnattr_setflags(&attr, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF);
        pid_t pid {0};
        const int rc {::posix_spawn(&pid, self.c_str(), &fa, &attr, argv.data(), environ)};
        posix_spawn_file_actions_destroy(&fa);
        posix_spawnattr_destroy(&attr);
        if (rc != 0)
        {
            why = std::string("cannot run the preprocessor: ") + std::strerror(rc);
            return false;
        }
        c.pid = pid;
        g_pids[k] = pid;
    }
    return true;
}

bool TwoReadings::wait(std::string& why)
{
    const auto deadline {std::chrono::steady_clock::now() + std::chrono::seconds(kTimeoutSeconds)};
    for (int k {0}; k < 2; ++k)
    {
        Child& c {m_children[k]};
        for (;;)
        {
            const pid_t w {::waitpid(c.pid, &c.status, WNOHANG)};
            if (w == c.pid)
            {
                c.pid = 0;
                g_pids[k] = 0;
                break;
            }
            if (w < 0 && errno != EINTR)
            {
                why = std::string("cannot wait for the preprocessor: ") + std::strerror(errno);
                return false;
            }
            if (std::chrono::steady_clock::now() >= deadline)
            {
                why = "the preprocessor did not finish within " + std::to_string(kTimeoutSeconds) + " seconds";
                return false;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }
    }
    return true;
}

ReadingsResult TwoReadings::finish()
{
    auto tool_failure = [](const std::string& why)
    {
        return ReadingsResult {3, "cerastes: error: " + why + " (the program was not checked)\n"};
    };
    // A difference between two string literals is run again: `__TIME__` and `__DATE__` follow the clock of each run.  Only a pair of
    // runs that read the same tokens passes.
    for (int attempt {0};; ++attempt)
    {
        std::string why;
        if (!wait(why))
        {
            return tool_failure(why);
        }
        std::string out[2];
        std::string err[2];
        for (int k {0}; k < 2; ++k)
        {
            const Child& c {m_children[k]};
            if (!read_file(c.out, out[k]) || !read_file(c.err, err[k]))
            {
                return tool_failure("cannot read the preprocessor's output");
            }
            if (!WIFEXITED(c.status))
            {
                return tool_failure("the preprocessor was killed by a signal");
            }
        }
        const bool internal {err[0].find("nternal error") != std::string::npos ||
                             err[1].find("nternal error") != std::string::npos};
        if (WEXITSTATUS(m_children[0].status) != 0)
        {
            // the front end has just accepted this program
            return tool_failure("the preprocessor failed on the program as cerastes reads it");
        }
        std::optional<ReadingDifference> d;
        if (const int status {WEXITSTATUS(m_children[1].status)}; status != 0)
        {
            d = first_error(err[1]);
            // EDG's statuses for errors and catastrophic errors in the program.  An error of the program has a position; an
            // output that cannot be written (status 4 too) is the tool's failure.
            if (internal || (status != 2 && status != 4) || d->file.empty())
            {
                return tool_failure("the preprocessor failed");
            }
        }
        else
        {
            d = compare_readings(out[0], out[1], m_cplusplus, m_header);
        }
        if (!d)
        {
            return ReadingsResult {};
        }
        if (d->literals && attempt < 2)
        {
            stop();
            if (!spawn(why))
            {
                return tool_failure(why);
            }
            continue;
        }
        return ReadingsResult {
            2, render(*d, "annotation_changes_program", filled(kMessage, {d->what}), m_primary, m_cplusplus)};
    }
}

ReadingsResult TwoReadings::check_pragma_operators(const std::function<bool(const std::string&)>& system_file) const
{
    const std::optional<std::string> annotated {output(false)};
    if (!annotated)
    {
        return ReadingsResult {
            3, "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n"};
    }
    const std::optional<ReadingDifference> d {split_pragma_operator(*annotated, m_cplusplus, system_file)};
    if (!d)
    {
        return ReadingsResult {};
    }
    const std::string message {
        filled(kPragmaMessage,
               {"\"_Pragma\" that does not stand with its whole operand in one system header", kStateChangeOperand})};
    return ReadingsResult {2, render(*d, "preprocessor_state_change", message, m_primary, m_cplusplus)};
}

ReadingsResult TwoReadings::check_evaluation_modes(const std::function<bool(const std::string&)>& system_file) const
{
    const std::optional<std::string> annotated {output(false)};
    if (!annotated)
    {
        return ReadingsResult {
            3, "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n"};
    }
    const std::vector<ReadingDifference> found {evaluation_mode_findings(*annotated, m_cplusplus, system_file)};
    if (found.empty())
    {
        return ReadingsResult {};
    }
    std::string err;
    for (const ReadingDifference& d : found)
    {
        err += render_error(d, "unsupported_expression", filled(kExpressionMessage, {d.what}), m_cplusplus);
    }
    return ReadingsResult {2, err + summary(found.size(), m_primary)};
}

void two_readings_signal_cleanup()
{
    for (volatile sig_atomic_t& p : g_pids)
    {
        if (p > 0)
        {
            ::kill(static_cast<pid_t>(p), SIGKILL);
        }
    }
    for (const char* f : g_files)
    {
        if (f[0] != '\0')
        {
            ::unlink(f);
        }
    }
    if (g_dir[0] != '\0')
    {
        ::rmdir(g_dir);
    }
}

} // namespace cerastes
