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
// The second function, `pp_ambiguities`, is at the end of the file (decision 0074 item 18, question 679): where the text is read in
// two ways there is no identifier to report, and the program is refused.
#include "pp_scan.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <map>
#include <optional>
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

bool raw_string_prefix(const std::string& name)
{
    return name == "R" || name == "LR" || name == "uR" || name == "UR" || name == "u8R";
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

// The name of a macro or of a parameter that starts at s[k], as a compiler may spell it (decision 0011 item 4 (i)): identifier
// characters, universal character names (an ASCII one as its character) and the braced forms `\N{..}` and `\u{..}`, which the
// front end and Clang take in a name (GCC not in c23 and c++20).  `end`, when given, receives the offset after it
std::string spelled_name(const std::string& s, size_t k, size_t* end_of_name = nullptr)
{
    std::string name;
    while (k < s.size())
    {
        std::uint32_t value {0U};
        if (is_id_char(s[k]))
        {
            name += s[k];
            ++k;
        }
        else if (const size_t length {ucn_at(s, k, value)}; length != 0U)
        {
            if (value < 0x80U)
            {
                name += static_cast<char>(value);
            }
            else
            {
                name += s.substr(k, length);
            }
            k += length;
        }
        else if (s.compare(k, 3U, "\\N{") == 0 || s.compare(k, 3U, "\\u{") == 0)
        {
            const size_t end {s.find_first_of("}\n", k + 3U)};
            if (end == std::string::npos || s[end] != '}')
            {
                break;
            }
            name += s.substr(k, end + 1U - k);
            k = end + 1U;
        }
        else
        {
            break;
        }
    }
    if (end_of_name != nullptr)
    {
        *end_of_name = k;
    }
    return name;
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

// How the front end takes an integer constant in a condition (decision 0011 item 4, question 683), against GCC and Clang: alike
// (`none`), or not without a word: above 2^64 - 1 (`above_u64`), or above 2^63 - 1 and decimal without a `u` or with another
// suffix than `u` and `l` (`signedness`: the front end keeps it signed).  A `.` or an exponent makes the number a floating
// constant, which no condition may hold.
enum class IntegerKind
{
    none,
    signedness,
    above_u64
};

IntegerKind integer_kind(const std::string& t)
{
    std::uint64_t base {10U};
    size_t k {0U};
    if (t.size() > 1U && t[0] == '0')
    {
        const bool hex {t[1] == 'x' || t[1] == 'X'};
        const bool binary {t[1] == 'b' || t[1] == 'B'};
        base = hex ? 16U : (binary ? 2U : 8U);
        k = hex || binary ? 2U : 1U;
    }
    std::uint64_t value {0U};
    bool over {false};
    for (; k < t.size(); ++k)
    {
        const unsigned char c {static_cast<unsigned char>(t[k])};
        if (c == '\'')
        {
            continue;
        }
        std::uint64_t digit {0U};
        if (std::isdigit(c) != 0)
        {
            digit = static_cast<std::uint64_t>(c - '0');
        }
        else if (base == 16U && std::isxdigit(c) != 0)
        {
            digit = static_cast<std::uint64_t>(std::tolower(c) - 'a' + 10);
        }
        else
        {
            break;
        }
        if (value > (UINT64_MAX - digit) / base)
        {
            over = true;
        }
        else
        {
            value = value * base + digit;
        }
    }
    const std::string suffix {t.substr(k)};
    if (suffix.find_first_not_of("uUlLzZwWbB") != std::string::npos)
    {
        return IntegerKind::none;
    }
    if (over)
    {
        return IntegerKind::above_u64;
    }
    const bool unsigned_type {base != 10U || suffix.find_first_of("uU") != std::string::npos};
    const bool plain_suffix {suffix.find_first_not_of("uUlL") == std::string::npos};
    return value > static_cast<std::uint64_t>(INT64_MAX) && !(unsigned_type && plain_suffix) ? IntegerKind::signedness
                                                                                             : IntegerKind::none;
}

// Whether `( "NAME" )` and the end of the line follow at s[k], blanks and block comments between: the argument of `#pragma
// push_macro` and `pop_macro` that the front end, GCC and Clang read alike (decision 0011 item 4, question 683)
bool plain_macro_name_argument(const std::string& s, size_t k)
{
    const size_t n {s.size()};
    const auto skip = [&]()
    {
        while (k < n)
        {
            const size_t close {s.compare(k, 2U, "/*") == 0 ? s.find("*/", k + 2U) : std::string::npos};
            if (close != std::string::npos)
            {
                k = close + 2U;
            }
            else if (is_blank(s[k]))
            {
                ++k;
            }
            else
            {
                break;
            }
        }
    };
    const auto take = [&](char c)
    {
        skip();
        if (k >= n || s[k] != c)
        {
            return false;
        }
        ++k;
        return true;
    };
    if (!take('(') || !take('"'))
    {
        return false;
    }
    const size_t first {k};
    while (k < n && is_id_char(s[k]))
    {
        ++k;
    }
    if (k == first || k >= n || s[k] != '"')
    {
        return false;
    }
    ++k;
    if (!take(')'))
    {
        return false;
    }
    skip();
    return k >= n || s[k] == '\n' || s.compare(k, 2U, "//") == 0;
}

// The index after the blanks and the block comments at s[k]
size_t skip_blanks_and_comments(const std::string& s, size_t k)
{
    while (k < s.size())
    {
        const size_t close {s.compare(k, 2U, "/*") == 0 ? s.find("*/", k + 2U) : std::string::npos};
        if (close != std::string::npos)
        {
            k = close + 2U;
        }
        else if (is_blank(s[k]))
        {
            ++k;
        }
        else
        {
            break;
        }
    }
    return k;
}

// An identifier character of the ASCII ones
bool is_plain_id_char(char c)
{
    const unsigned char u {static_cast<unsigned char>(c)};
    return u < 0x80U && (std::isalnum(u) != 0 || c == '_');
}

// Whether `(`, one number of ASCII letters and digits alone, and `)` follow at s[k] (decision 0011 item 4 (f)); gives the number
// as written
bool plain_number_call(const std::string& s, size_t k, std::string& number)
{
    k = skip_blanks_and_comments(s, k);
    if (k >= s.size() || s[k] != '(')
    {
        return false;
    }
    k = skip_blanks_and_comments(s, k + 1U);
    if (k >= s.size() || std::isdigit(static_cast<unsigned char>(s[k])) == 0)
    {
        return false;
    }
    const size_t first {k};
    while (k < s.size() && is_plain_id_char(s[k]) && s[k] != '_')
    {
        ++k;
    }
    number = s.substr(first, k - first);
    k = skip_blanks_and_comments(s, k);
    return k < s.size() && s[k] == ')';
}

// Where the number of a use `M(n)` of a macro's list stands, `M` the name that the text `s` writes from `name` to `after`: 0 unless
// every expansion of the list reads it as that use (decision 0011 item 4 (d)): no parenthesis that can be a call's is open around
// it (the test of (h)), and no `##` takes its `)`.  The caller knows that no `##` stands before `M` and that `M` is no parameter.
// `text` is the number as written.
size_t number_of_use(const std::string& s, size_t name, size_t after, bool cplusplus, std::string& text)
{
    if (!plain_number_call(s, after, text) || pp_defined_uses(s.substr(0U, name), 0U, cplusplus).in_call)
    {
        return 0U;
    }
    const size_t number {skip_blanks_and_comments(s, skip_blanks_and_comments(s, after) + 1U)};
    size_t end {number};
    while (end < s.size() && is_plain_id_char(s[end]))
    {
        ++end;
    }
    end = skip_blanks_and_comments(s, skip_blanks_and_comments(s, end) + 1U);
    return s.compare(end, 2U, "##") == 0 || s.compare(end, 4U, "%:%:") == 0 ? 0U : number;
}

// The index after the identifier of ASCII characters that starts at s[k]; `k` where none starts there
size_t plain_name_end(const std::string& s, size_t k)
{
    if (k >= s.size() || std::isdigit(static_cast<unsigned char>(s[k])) != 0)
    {
        return k;
    }
    while (k < s.size() && is_plain_id_char(s[k]))
    {
        ++k;
    }
    return k;
}

// Whether `t` is an integer constant without a suffix: the digits of its base and nothing else
bool bare_integer(const std::string& t)
{
    if (t.empty() || std::isdigit(static_cast<unsigned char>(t[0])) == 0)
    {
        return false;
    }
    if (t[0] != '0')
    {
        return t.find_first_not_of("0123456789") == std::string::npos;
    }
    if (t.size() > 1U && (t[1] == 'x' || t[1] == 'X'))
    {
        return t.size() > 2U && t.find_first_not_of("0123456789abcdefABCDEF", 2U) == std::string::npos;
    }
    if (t.size() > 1U && (t[1] == 'b' || t[1] == 'B'))
    {
        return t.size() > 2U && t.find_first_not_of("01", 2U) == std::string::npos;
    }
    return t.find_first_not_of("01234567") == std::string::npos;
}

// Whether `t` is an integer suffix of `u` and `l`: the two `l` of `ll` are of one case
bool integer_suffix(const std::string& t)
{
    static constexpr std::array<const char*, 22U> kSuffixes {"u",   "U",   "l",   "L",   "ll",  "LL", "ul",  "uL",
                                                             "Ul",  "UL",  "lu",  "lU",  "Lu",  "LU", "ull", "uLL",
                                                             "Ull", "ULL", "llu", "llU", "LLu", "LLU"};
    return std::find(kSuffixes.begin(), kSuffixes.end(), t) != kSuffixes.end();
}

// Whether s[k] starts an identifier of ASCII characters that nothing but blanks and comments follows on the line
bool one_name_ends_line(const std::string& s, size_t k)
{
    if (k >= s.size() || !is_plain_id_char(s[k]) || std::isdigit(static_cast<unsigned char>(s[k])) != 0)
    {
        return false;
    }
    while (k < s.size() && is_plain_id_char(s[k]))
    {
        ++k;
    }
    k = skip_blanks_and_comments(s, k);
    return k >= s.size() || s[k] == '\n' || s.compare(k, 2U, "//") == 0;
}

// The index after the raw string literal whose quote is at s[q] (`R"delim( ... )delim"`), or npos when the quote starts none or
// the literal is not closed
size_t raw_literal_end(const std::string& s, size_t q)
{
    size_t j {q + 1U};
    while (j < s.size() && j - q - 1U <= 16U && s[j] != '(' && !is_blank(s[j]) && s[j] != ')' && s[j] != '\\' &&
           s[j] != '\n' && s[j] != '"')
    {
        ++j;
    }
    if (j >= s.size() || s[j] != '(')
    {
        return std::string::npos;
    }
    const std::string closing {")" + s.substr(q + 1U, j - q - 1U) + "\""};
    const size_t found {s.find(closing, j + 1U)};
    return found == std::string::npos ? std::string::npos : found + closing.size();
}

// The words of a `#pragma` line from s[k], the character after `pragma`: preprocessing tokens, comments and blanks apart.  A
// block comment goes on over newlines, so the directive ends at the first newline outside one; `end` is that place (or the
// text's end).
void pragma_words(const std::string& s, size_t k, bool cplusplus, PpPragma& out, size_t& end, bool header_names = false)
{
    const size_t n {s.size()};
    bool spaced {false};
    // `header_names` (a directive's words, the name first): after the name of an `#include` line, or the `(` of an `__has_include`,
    // a `<` starts a header name, in which `/*` opens no comment
    const auto header_name_here = [&]()
    {
        if (!header_names || out.words.empty())
        {
            return false;
        }
        const std::string& last {out.words.back()};
        if (out.words.size() == 1U)
        {
            return include_like(spelled_name(last, 0U));
        }
        return out.words.size() >= 2U && last == "(" &&
               (out.words[out.words.size() - 2U] == "__has_include" ||
                out.words[out.words.size() - 2U] == "__has_include_next" ||
                out.words[out.words.size() - 2U] == "__has_embed");
    };
    const auto add = [&](size_t from, size_t to)
    {
        const std::string word {s.substr(from, to - from)};
        if (spaced && !out.words.empty())
        {
            out.text += ' ';
        }
        out.text += word;
        out.words.push_back(word);
        spaced = false;
    };
    // the end of the literal that starts at s[q], or the end of its line
    const auto literal_end = [&](size_t q)
    {
        const size_t close {quoted_end(s, q)};
        if (close != std::string::npos)
        {
            return close;
        }
        const size_t newline {s.find('\n', q)};
        return newline == std::string::npos ? n : newline;
    };
    while (k < n && s[k] != '\n')
    {
        const char c {s[k]};
        std::uint32_t value {0U};
        if (is_blank(c))
        {
            spaced = true;
            ++k;
        }
        else if (c == '/' && k + 1U < n && s[k + 1U] == '*')
        {
            const size_t close {s.find("*/", k + 2U)};
            k = close == std::string::npos ? n : close + 2U;
            spaced = true;
        }
        else if (c == '/' && k + 1U < n && s[k + 1U] == '/')
        {
            while (k < n && s[k] != '\n')
            {
                ++k;
            }
        }
        else if (c == '<' && header_name_here() && s.find_first_of(">\n", k) != std::string::npos &&
                 s[s.find_first_of(">\n", k)] == '>')
        {
            const size_t j {s.find('>', k) + 1U};
            add(k, j);
            k = j;
        }
        else if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
                 (c == '.' && k + 1U < n && std::isdigit(static_cast<unsigned char>(s[k + 1U])) != 0))
        {
            size_t j {k + 1U};
            while (j < n && (is_id_char(s[j]) || s[j] == '.' ||
                             ((s[j] == '+' || s[j] == '-') &&
                              (s[j - 1U] == 'e' || s[j - 1U] == 'E' || s[j - 1U] == 'p' || s[j - 1U] == 'P')) ||
                             (s[j] == '\'' && j + 1U < n && is_plain_id_char(s[j + 1U]))))
            {
                ++j;
            }
            add(k, j);
            k = j;
        }
        else if (is_id_start(c) || ucn_at(s, k, value) != 0U)
        {
            size_t j {k};
            while (j < n)
            {
                if (is_id_char(s[j]))
                {
                    ++j;
                }
                else if (const size_t length {ucn_at(s, j, value)}; length != 0U)
                {
                    j += length;
                }
                else
                {
                    break;
                }
            }
            const std::string name {s.substr(k, j - k)};
            const bool encoding {name == "L" || name == "u" || name == "U" || name == "u8"};
            if (j < n && (s[j] == '"' || s[j] == '\'') && (encoding || (cplusplus && raw_string_prefix(name))))
            {
                // one word with its prefix; a raw string ends at its delimiter, not at a quote inside it
                const size_t raw {s[j] == '"' && cplusplus && raw_string_prefix(name) ? raw_literal_end(s, j)
                                                                                      : std::string::npos};
                j = raw != std::string::npos ? raw : literal_end(j);
            }
            add(k, j);
            k = j;
        }
        else if (c == '"' || c == '\'')
        {
            const size_t j {literal_end(k)};
            add(k, j);
            k = j;
        }
        else
        {
            add(k, k + 1U);
            ++k;
        }
    }
    end = k;
}

// Whether the newline at text[at] is one that a backslash joins to the next line: the backslash stands right before it (a CR of a
// CR LF apart).  Blanks between them are not taken for a join: the narrowest reading
bool joined_newline(const std::string& text, size_t at)
{
    return (at >= 1U && text[at - 1U] == '\\') || (at >= 2U && text[at - 1U] == '\r' && text[at - 2U] == '\\');
}

// The narrowest reading of a directive whose `#` is at text[hash] (record 0076 item 25, after S18's Audit H): the offset of the
// newline that ends its last line (or the text's end), with the lines that a backslash joins to the `#` line; `joined` receives how
// many.  No literal and no comment is read
size_t narrow_directive_end(const std::string& text, size_t hash, unsigned long& joined)
{
    joined = 0U;
    size_t at {text.find('\n', hash)};
    while (at != std::string::npos && joined_newline(text, at))
    {
        ++joined;
        at = text.find('\n', at + 1U);
    }
    return at == std::string::npos ? text.size() : at;
}

// Of an include line whose `#` (or `%:`) ends before s[k], with a `<...>` or `"..."` header name: the line on which the blanks and
// comments behind the name end (0: not such a line, or something else follows the name).  A header name has no escapes and no
// literal stands before it, so the comments are read in one way only
unsigned long include_end_line(const Spliced& sp, size_t k)
{
    const std::string& s {sp.s};
    const size_t n {s.size()};
    k = skip_blanks_and_comments(s, k);
    const size_t after_name {plain_name_end(s, k)};
    const std::string name {s.substr(k, after_name - k)};
    if (name != "include" && name != "include_next" && name != "import")
    {
        return 0U;
    }
    k = skip_blanks_and_comments(s, after_name);
    if (k >= n || (s[k] != '<' && s[k] != '"'))
    {
        return 0U;
    }
    const size_t close {s.find_first_of(s[k] == '<' ? ">\n" : "\"\n", k + 1U)};
    if (close == std::string::npos || s[close] == '\n')
    {
        return 0U;
    }
    k = skip_blanks_and_comments(s, close + 1U);
    if (k + 1U < n && s[k] == '/' && s[k + 1U] == '/')
    {
        k = std::min(s.find('\n', k), n);
    }
    if (k < n && s[k] != '\n')
    {
        return 0U;
    }
    return sp.line[k < n ? k : n - 1U];
}

} // namespace

bool pp_accepted_pragma(const std::vector<std::string>& words)
{
    // an ordinary string literal: it starts with its quote (no prefix) and the quote that ends it is its last character
    const auto plain_string = [](const std::string& w)
    {
        return w.size() >= 2U && w[0U] == '"' && quoted_end(w, 0U) == w.size();
    };
    if (words == std::vector<std::string> {"once"})
    {
        return true;
    }
    // Not part of the list: `GCC system_header` has refusals of its own, so the list does not judge it (record 0017, the
    // amendment).  In a program's own header `system_header_pragma_in_verify` or `program_file_read_as_system` report first and
    // end the run; in the primary file it does nothing (the front end warns), and in a library directory's header, which is a
    // system include directory already, it does nothing either (record 0046 item 3).
    if (words == std::vector<std::string> {"GCC", "system_header"})
    {
        return true;
    }
    if (words.size() == 4U && (words[0U] == "push_macro" || words[0U] == "pop_macro") && words[1U] == "(" &&
        words[3U] == ")" && plain_string(words[2U]))
    {
        const std::string& operand {words[2U]};
        return operand.size() > 2U && std::all_of(operand.begin() + 1, operand.end() - 1, is_id_char);
    }
    if (words.size() < 3U || words[0U] != "GCC" || words[1U] != "diagnostic")
    {
        return false;
    }
    if (words.size() == 3U)
    {
        return words[2U] == "push" || words[2U] == "pop";
    }
    return words.size() == 4U && (words[2U] == "ignored" || words[2U] == "warning" || words[2U] == "error") &&
           plain_string(words[3U]);
}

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
    size_t hash_at {0U};     // where the `#` (or `%:`) of that directive stands
    bool after_define {
        false}; // the previous token is the directive name `define` (the next identifier is its macro name)
    bool after_undef {false};       // the previous token is the directive name `undef`
    bool after_test {false};        // the previous token is the directive name `ifdef` or one of its kin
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
    // the name of the macro that a `#define` line defines, as written (`spelled_name`)
    std::string defined_name;
    std::set<std::string> params {base_params};
    bool all_params {false};
    Operand last;        // the previous token of the replacement list
    Operand paste_left;  // the token before the last `##` of the list
    Operand left;        // the left outer operand of the paste that the middle operand follows
    Operand mid;         // the parameter between two pastes
    int paste_state {0}; // 0 none; 1 after the first `##`; 2 after the middle parameter; 3 after the second `##`
    bool stringize_next {false}; // the previous token is a single `#` (or `%:`): a parameter after it is stringized
    bool in_condition {false};   // the line is an `#if` or `#elif` line (`hazards->conditions.back()`)
    bool in_include {false};     // the line is a computed `#include` (`hazards->computed_includes.back()`)
    int defined_state {0};       // 1: the previous token is `defined`; 2: it is the `(` after `defined`
    bool only_defined {false};   // every name on the condition's line so far is `defined` or an operand of it
    bool after_pragma {false};   // the previous token is the directive name `pragma`
    std::string
        last_parameter; // the parameter just read in a parameter list: a `...` after it makes it the variadic one
    // Whether the token stands between `[[` and its `]]` (`PpIdentifier::attribute`).  Never too many: a `;`, the start and the end
    // of a directive's line, and a closing `)` or `}` of something opened before the `[[` end it
    bool attribute {false};
    bool in_directive {false};
    bool after_bracket {false}; // the previous token is `[`
    int brackets {0};           // the `[` that are open
    int groups {0};             // the `(` and `{` that are open
    int attribute_brackets {0}; // `brackets` before the `[[`
    int attribute_groups {0};   // `groups` at the `[[`
    size_t digraph_end {0U};    // the end of a punctuator of two characters that was read at its first
    size_t marked {out.size()}; // the identifiers of `out` that are marked
    auto mark = [&]()
    {
        for (; marked < out.size(); ++marked)
        {
            out[marked].attribute = attribute;
        }
    };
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
        // two parameters pasted to each other (a `)` on the left closes a `__VA_OPT__(..)`, or the paste forms no token)
        if (hazards != nullptr && last.name == "##" && (paste_left.kind == Op::param || paste_left.name == ")") &&
            (kind == Op::param || name == "__VA_OPT__"))
        {
            hazards->parameter_pastes.push_back({name, t.line, t.col});
        }
        // a paste whose left operand is written text (the GNU comma form `, ##` pastes nothing)
        if (hazards != nullptr && last.name == "##" && paste_left.kind != Op::param && paste_left.name != ",")
        {
            hazards->text_pastes.push_back({name, t.line, t.col});
        }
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
        if (last.name != "##")
        {
            paste_left = last; // `x ## ## y` pastes `x` onto `y`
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
        in_condition = false;
        in_include = false;
        after_pragma = false;
        last_parameter.clear();
    };
    // Record 0076 item 25: the directive that the `#` at `hash` starts, its tokens from `from`
    auto note_directive = [&](size_t hash, size_t from)
    {
        // the words of `source` from `k` (the name among them), which `words_of` splits into the name and the rest
        const auto words_of = [&](const std::string& source, size_t k, PpDirective& d, std::vector<std::string>& rest)
        {
            PpPragma tokens;
            size_t end {k};
            pragma_words(source, k, cplusplus, tokens, end, true);
            if (tokens.words.empty())
            {
                return;
            }
            d.name = spelled_name(tokens.words.front(), 0U);
            if (d.name.empty())
            {
                d.name = tokens.words.front();
            }
            rest.assign(tokens.words.begin() + 1, tokens.words.end());
            // a macro's name, as the preprocessor spells it (a name that cannot be read stays as written)
            if ((d.name == "define" || d.name == "undef") && !rest.empty())
            {
                size_t after {0U};
                const std::string spelled {spelled_name(rest.front(), 0U, &after)};
                if (!spelled.empty() && after == rest.front().size())
                {
                    rest.front() = spelled;
                }
            }
        };
        PpDirective d;
        d.line = sp.line[hash];
        d.col = sp.col[hash];
        words_of(s, from, d, d.words);
        // the narrowest reading: the raw text of the `#` line and the lines a backslash joins to it, read alone
        unsigned long joined {0U};
        const size_t narrow {narrow_directive_end(text, sp.raw[hash], joined)};
        d.last_line = d.line + joined;
        const size_t raw_from {from < n ? sp.raw[from] : text.size()};
        if (raw_from <= narrow)
        {
            PpDirective alone;
            words_of(splice_lines(text.substr(raw_from, narrow - raw_from)).s, 0U, alone, d.line_words);
        }
        const unsigned long end_of_include {include_end_line(sp, from)};
        d.include_end_line = std::max(d.last_line, end_of_include);
        // the line of a macro's name: only blanks and comments can stand before it
        if (d.name == "define" || d.name == "undef")
        {
            const size_t word {skip_blanks_and_comments(s, from)};
            const size_t name_at {skip_blanks_and_comments(s, plain_name_end(s, word))};
            d.name_line = name_at < n ? sp.line[name_at] : d.line;
        }
        hazards->directives.push_back(std::move(d));
    };
    // (c) and (d) of decision 0011 item 4: a constant that the front end evaluates otherwise
    auto note_constant = [&](const std::string& token, size_t at)
    {
        if (hazards != nullptr)
        {
            hazards->constants.push_back({token, sp.line[at], sp.col[at]});
            if (in_condition)
            {
                hazards->conditions.back().constants.push_back(token);
            }
        }
    };
    // (j): a string literal; `raw`: a raw string's prefix stands before the quote
    auto note_string = [&](bool raw, size_t at)
    {
        if (hazards != nullptr)
        {
            hazards->strings.push_back({raw ? "R\"" : "\"", sp.line[at], sp.col[at]});
            if (in_condition)
            {
                hazards->conditions.back().string_literal = true;
            }
        }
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
        mark();
        if (c == '\n')
        {
            attribute = attribute && !in_directive;
            in_directive = false;
            end_line();
            line_start = true;
            after_hash = false;
            after_define = false;
            after_undef = false;
            after_test = false;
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
        const bool was_after_bracket {after_bracket};
        after_bracket = false;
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
        const bool was_after_test {after_test};
        after_define = false;
        after_undef = false;
        after_test = false;
        const bool was_after_paste {after_paste};
        const bool was_after_comma {after_comma};
        const bool was_paste_after_comma {paste_after_comma};
        const bool was_after_pragma {after_pragma};
        const bool was_header_ok {header_ok};
        const int was_defined {defined_state};
        defined_state = 0;
        after_pragma = false;
        after_comma = c == ',';
        line_start = false;
        after_hash = false;
        header_ok = false;
        after_paste = false;
        if (was_header_ok && c != '<' && c != '"' && hazards != nullptr)
        {
            in_include = true;
            hazards->computed_includes.push_back({sp.line[i], {}, {}, {}, {}, one_name_ends_line(s, i), {}});
        }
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
            hash_at = was_line_start ? i : hash_at;
            if (was_line_start && !macro_text)
            {
                in_directive = true;
                attribute = false;
            }
            if (was_line_start && hazards != nullptr && !macro_text)
            {
                note_directive(i, i + len);
            }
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
            if (integer_kind(s.substr(i, j - i)) != IntegerKind::none)
            {
                note_constant(s.substr(i, j - i), i);
            }
            i = j;
            continue;
        }
        // (i): the name that a `#define` gives a macro (stage 1) or a parameter (stage 3); a universal character name of a
        // character outside ASCII keeps its backslash
        if ((define_stage == 1 || define_stage == 3) && hazards != nullptr && (is_id_start(c) || c == '\\'))
        {
            const std::string spelled {spelled_name(s, i)};
            if (define_stage == 1)
            {
                defined_name = spelled;
            }
            if (std::any_of(spelled.begin(), spelled.end(),
                            [](char x)
                            {
                                return static_cast<unsigned char>(x) >= 0x80U || x == '\\';
                            }))
            {
                hazards->non_ascii_names.push_back({defined_name, sp.line[i], sp.col[i]});
            }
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
                const bool raw_prefix {cplusplus && s[i] == '"' && raw_string_prefix(name)};
                if (s[i] == '"' && (encoding || raw_string_prefix(name)))
                {
                    // a raw prefix is noted in C too, which reads no raw string (fail closed)
                    note_string(raw_string_prefix(name), start);
                }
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
                    if (s[i] == '\'' && name != "L")
                    {
                        note_constant(s.substr(start, (end != std::string::npos ? end : i + 1U) - start), start);
                    }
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
                after_test = name == "ifdef" || name == "ifndef" || name == "elifdef" || name == "elifndef";
                after_pragma = name == "pragma";
                if (name == "pragma" && hazards != nullptr)
                {
                    PpPragma pragma;
                    pragma.line = sp.line[hash_at];
                    pragma.col = sp.col[hash_at];
                    size_t end {i};
                    pragma_words(s, i, cplusplus, pragma, end);
                    // the line of the directive's last character (`end` is at its newline, or past the text's end)
                    pragma.last_line = end > 0U && end <= n ? sp.line[end - 1U] : pragma.line;
                    hazards->pragmas.push_back(std::move(pragma));
                }
                if ((name == "if" || name == "elif") && hazards != nullptr)
                {
                    in_condition = true;
                    only_defined = true;
                    hazards->conditions.push_back(
                        {sp.line[start], {}, {}, {}, {}, false, pp_defined_uses(s, i, cplusplus)});
                }
                continue;
            }
            out.push_back({name, sp.line[start], sp.col[start]});
            if (in_condition)
            {
                PpCondition& condition {hazards->conditions.back()};
                condition.names.push_back(name);
                if (name == "defined")
                {
                    defined_state = 1;
                }
                else if (was_defined == 0 || !only_defined)
                {
                    only_defined = false;
                    std::string number;
                    if (plain_number_call(s, i, number))
                    {
                        condition.numbered.push_back({name, number});
                    }
                    else
                    {
                        condition.bare.push_back(name);
                    }
                }
            }
            if (in_include)
            {
                hazards->computed_includes.back().names.push_back(name);
            }
            if (was_after_pragma && (name == "push_macro" || name == "pop_macro") && hazards != nullptr &&
                !plain_macro_name_argument(s, i))
            {
                hazards->pragma_arguments.push_back({name, sp.line[start], sp.col[start]});
            }
            if ((was_after_define || was_after_undef) && hazards != nullptr)
            {
                hazards->macro_operands.push_back({name, sp.line[start], sp.col[start]});
            }
            if ((was_after_test || (in_condition && was_defined != 0 && name != "defined")) && hazards != nullptr)
            {
                hazards->presence_operands.push_back({name, sp.line[start], sp.col[start]});
            }
            if ((name == "__has_embed" || name == "__has_include" || name == "__has_include_next") &&
                hazards != nullptr)
            {
                hazards->embeds.push_back({name, sp.line[start], sp.col[start]});
            }
            if (define_stage == 3)
            {
                params.insert(name); // a parameter of the macro
                last_parameter = name;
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
                // a use `M(n)` of a macro's list, for (d)'s numbers of a system list (decision 0011 item 4)
                if (hazards != nullptr && macro_text && kind == Op::ident && !was_after_paste)
                {
                    std::string text_of_number;
                    if (const size_t number {number_of_use(s, start, i, cplusplus, text_of_number)}; number != 0U)
                    {
                        hazards->number_calls.push_back({name, text_of_number, sp.line[number], sp.col[number]});
                    }
                }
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
            // The GNU comma form (decision 0011 item 4): the front end deletes the comma before an empty variadic argument
            if (was_after_paste && was_paste_after_comma && hazards != nullptr &&
                (name == "__VA_ARGS__" || std::find(variadic.begin(), variadic.end(), name) != variadic.end()))
            {
                hazards->comma_pastes.push_back({name, sp.line[start], sp.col[start]});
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
            if (c == '"')
            {
                note_string(false, i);
            }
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
                if (!last_parameter.empty())
                {
                    variadic.push_back(last_parameter); // `args /* */ ...` too
                    last_parameter.clear();
                }
                i += 3U;
                continue;
            }
            else if (c == ',')
            {
                last_parameter.clear();
            }
            else
            {
                all_params = true;
            }
        }
        else
        {
            note(Op::other, std::string(1U, c), i);
        }
        if (c == '(' && was_defined == 1)
        {
            defined_state = 2;
        }
        if (i >= digraph_end)
        {
            const char next {i + 1U < n ? s[i + 1U] : '\0'};
            // in C++ `<::` is `<` and `::` unless a `:` or a `>` follows (lex.pptoken)
            const bool angle_colon {c == '<' && next == ':' &&
                                    !(cplusplus && i + 2U < n && s[i + 2U] == ':' &&
                                      (i + 3U >= n || (s[i + 3U] != ':' && s[i + 3U] != '>')))};
            if (c == '[' || angle_colon)
            {
                ++brackets;
                if (!attribute && was_after_bracket)
                {
                    attribute = true;
                    attribute_brackets = brackets - 2;
                    attribute_groups = groups;
                }
                after_bracket = true;
            }
            else if (c == ']' || (c == ':' && next == '>'))
            {
                --brackets;
                attribute = attribute && brackets > attribute_brackets;
            }
            else if (c == '(' || c == '{' || (c == '<' && next == '%'))
            {
                ++groups;
            }
            else if (c == ')' || c == '}' || (c == '%' && next == '>'))
            {
                --groups;
                attribute = attribute && groups >= attribute_groups;
            }
            else if (c == ';')
            {
                attribute = false;
            }
            if (angle_colon || (c == ':' && (next == '>' || next == ':')) || (c == '<' && next == '%') ||
                (c == '%' && next == '>'))
            {
                digraph_end = i + 2U;
            }
        }
        ++i;
    }
    mark();
    end_line();
    return true;
}

} // namespace

namespace {

// `PpIdentifier` or `PpNumberUse`: by place, then name (one number stands at a place)
template <typename T>
void sort_unique(std::vector<T>& a)
{
    std::sort(a.begin(), a.end(),
              [](const T& x, const T& y)
              {
                  // of the readings' copies of one identifier the one outside an attribute comes first and is kept
                  if constexpr (requires { x.attribute; })
                  {
                      return std::tie(x.line, x.col, x.name, x.attribute) <
                             std::tie(y.line, y.col, y.name, y.attribute);
                  }
                  else
                  {
                      return std::tie(x.line, x.col, x.name) < std::tie(y.line, y.col, y.name);
                  }
              });
    a.erase(std::unique(a.begin(), a.end(),
                        [](const T& x, const T& y)
                        {
                            return x.line == y.line && x.col == y.col && x.name == y.name;
                        }),
            a.end());
}

// The readings of a text: an unterminated literal runs to the end of the line (the front end's reading) or its quote stands alone
// (gcc's and clang's), and a `'` before `$`, a byte from 0x80 or a universal character name continues a pp-number (the reader's old
// reading) or does not (the front end's, gcc's and clang's).  Reading 0 is the front end's
constexpr size_t kReadings {4U};

bool to_line_end_in(size_t reading)
{
    return (reading & 1U) == 0U;
}

bool wide_separator_in(size_t reading)
{
    return (reading & 2U) != 0U;
}

} // namespace

bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers, std::vector<PpIdentifier>* unchecked_pastes,
                    const std::string& variadic_param, PpHazards* hazards, const std::set<std::string>* macro_params)
{
    // A union of what each reading finds (`kReadings`): never a miss
    struct Reading
    {
        std::vector<PpIdentifier> ids;
        std::vector<PpIdentifier> nums;
        std::vector<PpIdentifier> unchecked;
        PpHazards hz;
    };
    std::vector<Reading> readings(kReadings);
    bool ok {true};
    for (size_t k {0U}; k < readings.size(); ++k)
    {
        Reading& r {readings[k]};
        ok = read_identifiers(text, cplusplus, to_line_end_in(k), wide_separator_in(k), r.ids,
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
        // the union over the readings (never the intersection): a `#pragma` line that any reading sees is judged
        std::vector<PpPragma> pragmas;
        for (const Reading& r : readings)
        {
            pragmas.insert(pragmas.end(), r.hz.pragmas.begin(), r.hz.pragmas.end());
        }
        const auto key = [](const PpPragma& x)
        {
            return std::tie(x.line, x.col, x.last_line, x.words);
        };
        std::sort(pragmas.begin(), pragmas.end(),
                  [&](const PpPragma& x, const PpPragma& y)
                  {
                      return key(x) < key(y);
                  });
        pragmas.erase(std::unique(pragmas.begin(), pragmas.end(),
                                  [&](const PpPragma& x, const PpPragma& y)
                                  {
                                      return key(x) == key(y);
                                  }),
                      pragmas.end());
        hazards->pragmas.insert(hazards->pragmas.end(), pragmas.begin(), pragmas.end());
        merge_hz(&PpHazards::empty_middle, hazards->empty_middle);
        merge_hz(&PpHazards::unterminated, hazards->unterminated);
        merge_hz(&PpHazards::embeds, hazards->embeds);
        merge_hz(&PpHazards::comma_pastes, hazards->comma_pastes);
        merge_hz(&PpHazards::pragma_arguments, hazards->pragma_arguments);
        merge_hz(&PpHazards::constants, hazards->constants);
        merge_hz(&PpHazards::text_pastes, hazards->text_pastes);
        merge_hz(&PpHazards::parameter_pastes, hazards->parameter_pastes);
        merge_hz(&PpHazards::non_ascii_names, hazards->non_ascii_names);
        merge_hz(&PpHazards::strings, hazards->strings);
        // one entry for each line, over the readings
        auto merge_lines = [&](auto field, std::vector<PpCondition>& dest)
        {
            std::map<unsigned long, PpCondition> merged;
            for (const Reading& r : readings)
            {
                for (const PpCondition& x : r.hz.*field)
                {
                    const auto [it, first] {merged.try_emplace(x.line, x)};
                    if (first)
                    {
                        continue;
                    }
                    PpCondition& c {it->second};
                    c.names.insert(c.names.end(), x.names.begin(), x.names.end());
                    c.constants.insert(c.constants.end(), x.constants.begin(), x.constants.end());
                    c.bare.insert(c.bare.end(), x.bare.begin(), x.bare.end());
                    c.numbered.insert(c.numbered.end(), x.numbered.begin(), x.numbered.end());
                    // an exemption, so every reading must say so
                    c.one_name = c.one_name && x.one_name;
                    c.string_literal = c.string_literal || x.string_literal;
                }
            }
            for (auto& [line, c] : merged)
            {
                for (std::vector<std::string>* list : {&c.names, &c.constants, &c.bare})
                {
                    std::sort(list->begin(), list->end());
                    list->erase(std::unique(list->begin(), list->end()), list->end());
                }
                std::sort(c.numbered.begin(), c.numbered.end(),
                          [](const PpNumbered& l, const PpNumbered& r)
                          {
                              return std::tie(l.name, l.number) < std::tie(r.name, r.number);
                          });
                c.numbered.erase(std::unique(c.numbered.begin(), c.numbered.end(),
                                             [](const PpNumbered& l, const PpNumbered& r)
                                             {
                                                 return l.name == r.name && l.number == r.number;
                                             }),
                                 c.numbered.end());
                dest.push_back(std::move(c));
            }
        };
        merge_lines(&PpHazards::conditions, hazards->conditions);
        merge_lines(&PpHazards::computed_includes, hazards->computed_includes);
        // an operand, and a use `M(n)`, only where every reading says so (exemptions, so the intersection, not the union)
        auto intersect_hz = [&](auto field, auto& dest)
        {
            auto common {readings[0].hz.*field};
            sort_unique(common);
            for (size_t k {1U}; k < readings.size(); ++k)
            {
                auto other {readings[k].hz.*field};
                sort_unique(other);
                decltype(other) keep;
                for (const auto& x : common)
                {
                    if (std::binary_search(other.begin(), other.end(), x,
                                           [](const auto& l, const auto& r)
                                           {
                                               return std::tie(l.line, l.col, l.name) < std::tie(r.line, r.col, r.name);
                                           }))
                    {
                        keep.push_back(x);
                    }
                }
                common = std::move(keep);
            }
            dest.insert(dest.end(), common.begin(), common.end());
        };
        intersect_hz(&PpHazards::macro_operands, hazards->macro_operands);
        intersect_hz(&PpHazards::presence_operands, hazards->presence_operands);
        intersect_hz(&PpHazards::number_calls, hazards->number_calls);
    }
    return ok;
}

std::set<std::string> pp_unexpanded_names(const PpDirective& d)
{
    const bool define {d.name == "define"};
    const bool test {d.name == "ifdef" || d.name == "ifndef" || d.name == "elifdef" || d.name == "elifndef"};
    std::set<std::string> operands;
    std::set<std::string> expanded;
    for (const std::vector<std::string>* words : {&d.words, &d.line_words})
    {
        const std::vector<std::string>& w {*words};
        std::set<size_t> at;
        if (test && !w.empty())
        {
            at.insert(0U);
        }
        for (size_t i {0U}; i < w.size(); ++i)
        {
            if (w[i] == "defined")
            {
                at.insert(i + 1U < w.size() && w[i + 1U] == "(" ? i + 2U : i + 1U);
            }
        }
        // (the first word of a `#define` is the macro's name, which is not read there)
        for (size_t i {define ? 1U : 0U}; i < w.size(); ++i)
        {
            (at.count(i) != 0U ? operands : expanded).insert(w[i]);
        }
    }
    for (const std::string& name : expanded)
    {
        operands.erase(name);
    }
    return operands;
}

bool pp_directives(const std::string& text, bool cplusplus, std::vector<std::vector<PpDirective>>& readings,
                   std::string& why)
{
    readings.assign(kReadings, {});
    bool ok {true};
    for (size_t k {0U}; k < kReadings; ++k)
    {
        std::vector<PpIdentifier> ids;
        PpHazards hazards;
        ok = read_identifiers(text, cplusplus, to_line_end_in(k), wide_separator_in(k), ids, nullptr, nullptr,
                              std::string(), &hazards, nullptr, why) &&
             ok;
        readings[k] = std::move(hazards.directives);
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

bool pp_may_hold_constant(const std::string& text, const std::set<std::string, std::less<>>& names)
{
    // a null character: `pp_raw_lines` reads it as a blank, which this test does not
    if (text.find('\0') != std::string::npos)
    {
        return true;
    }
    const Spliced sp {splice_lines(text)};
    const std::string& s {sp.s};
    if (s.find("\\u") != std::string::npos || s.find("\\U") != std::string::npos || s.find("\\N{") != std::string::npos)
    {
        return true;
    }
    for (size_t i {0U}; i < s.size();)
    {
        if (!is_id_char(s[i]))
        {
            ++i;
            continue;
        }
        size_t e {i};
        bool high {false};
        while (e < s.size() && is_id_char(s[e]))
        {
            high = high || static_cast<unsigned char>(s[e]) >= 0x80U;
            ++e;
        }
        const std::string_view run {std::string_view(s).substr(i, e - i)};
        if (high || names.find(run) != names.end() ||
            (e < s.size() && s[e] == '"' && raw_string_prefix(std::string(run))) ||
            (e < s.size() && s[e] == '\'' && (run == "u" || run == "U" || run == "u8")))
        {
            return true;
        }
        i = e;
    }
    size_t length {0U};
    for (const char c : s)
    {
        if (std::isxdigit(static_cast<unsigned char>(c)) != 0 || c == 'x' || c == 'X')
        {
            // a number starts with a digit
            if (length != 0U || std::isdigit(static_cast<unsigned char>(c)) != 0)
            {
                ++length;
                if (length == 18U)
                {
                    return true;
                }
            }
        }
        else if (c != '\'')
        {
            length = 0U;
        }
    }
    return false;
}

namespace {

// An identifier character of ASCII, for `pp_raw_lines`: a byte from 0x80 ends a number or a prefix there
bool is_ascii_word(char c)
{
    return is_id_char(c) && static_cast<unsigned char>(c) < 0x80U;
}

// The end of the text of a condition that starts at s[from]: the end of the line, and past the `*/` of every `/*` before that
// end, a `/*` inside another comment's text included (Audit F3: a comment can open inside a false one, `<a/*b> */* c`)
size_t raw_condition_end(const std::string& s, size_t from)
{
    const auto end_of_line = [&](size_t at)
    {
        const size_t newline {s.find('\n', at)};
        return newline == std::string::npos ? s.size() : newline;
    };
    size_t end {end_of_line(from)};
    for (size_t p {from}; p < end; ++p)
    {
        if (s.compare(p, 2U, "/*") != 0)
        {
            continue;
        }
        const size_t close {s.find("*/", p + 2U)};
        if (close == std::string::npos)
        {
            // none for a later `/*` either
            break;
        }
        end = std::max(end, end_of_line(close + 2U));
    }
    return end;
}

// Whether s[from, end) holds a raw string's prefix directly before a `"`
bool raw_string_opens(const std::string& s, size_t from, size_t end)
{
    for (size_t k {from}; k < end; ++k)
    {
        if (!is_ascii_word(s[k]) || (k != from && is_ascii_word(s[k - 1U])))
        {
            continue;
        }
        size_t e {k};
        while (e < end && is_ascii_word(s[e]))
        {
            ++e;
        }
        if (e < end && s[e] == '"' && raw_string_prefix(s.substr(k, e - k)))
        {
            return true;
        }
    }
    return false;
}

// The names of s[from, end): every run of identifier characters and universal character names, and its ASCII pieces where it
// holds a byte from 0x80; one that starts with a digit is a number
void raw_names(const std::string& s, size_t from, size_t end, PpCondition& condition)
{
    const auto add = [&](const std::string& name, size_t after)
    {
        if (name.empty() || std::isdigit(static_cast<unsigned char>(name[0])) != 0)
        {
            return;
        }
        condition.names.push_back(name);
        std::string number;
        if (plain_number_call(s, after, number))
        {
            condition.numbered.push_back({name, number});
        }
        else
        {
            condition.bare.push_back(name);
        }
    };
    for (size_t k {from}; k < end;)
    {
        std::string name;
        size_t e {k};
        bool high {false};
        while (e < end)
        {
            std::uint32_t value {0U};
            if (is_id_char(s[e]))
            {
                high = high || static_cast<unsigned char>(s[e]) >= 0x80U;
                name += s[e];
                ++e;
            }
            else if (const size_t length {ucn_at(s, e, value)}; length != 0U)
            {
                name += value < 0x80U ? std::string(1U, static_cast<char>(value)) : s.substr(e, length);
                e += length;
            }
            else
            {
                break;
            }
        }
        if (e == k)
        {
            ++k;
            continue;
        }
        add(name, e);
        if (high)
        {
            for (size_t p {k}; p < e; ++p)
            {
                size_t q {p};
                while (q < e && is_ascii_word(s[q]))
                {
                    ++q;
                }
                if (q != p)
                {
                    add(s.substr(p, q - p), q);
                    p = q - 1U;
                }
            }
        }
        k = e;
    }
}

// The constants of (c) and (d) in s[from, end): a number that starts at any digit after no ASCII identifier character, and a
// `u`, `U` or `u8` directly before a `'`
void raw_constants(const std::string& s, size_t from, size_t end, PpCondition& condition)
{
    for (size_t k {from}; k < end; ++k)
    {
        const bool starts {k == from || !is_ascii_word(s[k - 1U])};
        if (!starts || !is_ascii_word(s[k]))
        {
            continue;
        }
        size_t e {k};
        if (std::isdigit(static_cast<unsigned char>(s[k])) != 0)
        {
            while (e < end &&
                   (is_ascii_word(s[e]) || s[e] == '.' || (s[e] == '\'' && e + 1U < end && is_ascii_word(s[e + 1U]))))
            {
                ++e;
            }
            const std::string token {s.substr(k, e - k)};
            if (integer_kind(token) != IntegerKind::none)
            {
                condition.constants.push_back(token);
            }
            continue;
        }
        while (e < end && is_ascii_word(s[e]))
        {
            ++e;
        }
        const std::string_view word {std::string_view(s).substr(k, e - k)};
        if (e < end && s[e] == '\'' && (word == "u" || word == "U" || word == "u8"))
        {
            const size_t close {quoted_end(s, e)};
            condition.constants.push_back(s.substr(k, (close != std::string::npos ? close : e + 1U) - k));
        }
    }
}

// (i) for the `#define` whose name is at or after s[from], its parameters included
void raw_definition(const Spliced& sp, size_t from, std::vector<PpIdentifier>& out)
{
    const std::string& s {sp.s};
    const size_t at {skip_blanks_and_comments(s, from)};
    size_t end {at};
    if (at >= s.size() || (!is_id_start(s[at]) && s[at] != '\\'))
    {
        return;
    }
    const std::string name {spelled_name(s, at, &end)};
    const auto outside_ascii = [](const std::string& text)
    {
        return std::any_of(text.begin(), text.end(),
                           [](char x)
                           {
                               return static_cast<unsigned char>(x) >= 0x80U || x == '\\';
                           });
    };
    if (outside_ascii(name))
    {
        out.push_back({name, sp.line[at], sp.col[at]});
    }
    if (end >= s.size() || s[end] != '(')
    {
        return;
    }
    // the parameter list: up to the first `)` outside a block comment, or the end of the line; its comments are read too
    size_t close {end + 1U};
    while (close < s.size() && s[close] != ')' && s[close] != '\n')
    {
        const size_t comment {s.compare(close, 2U, "/*") == 0 ? s.find("*/", close + 2U) : std::string::npos};
        close = comment != std::string::npos ? comment + 2U : close + 1U;
    }
    for (size_t k {end + 1U}; k < close;)
    {
        size_t e {k};
        if (is_id_start(s[k]) || s[k] == '\\')
        {
            if (outside_ascii(spelled_name(s, k, &e)))
            {
                out.push_back({name, sp.line[k], sp.col[k]});
                return;
            }
        }
        k = std::max(e, k + 1U);
    }
}

} // namespace

PpRawLines pp_raw_lines(const std::string& text)
{
    PpRawLines r;
    // a null character is a blank here, so a splice over one (GCC's) is joined too
    std::string blanked {text};
    std::replace(blanked.begin(), blanked.end(), '\0', ' ');
    const Spliced sp {splice_lines(blanked)};
    const std::string& s {sp.s};
    for (size_t i {0U}; i < s.size(); ++i)
    {
        const size_t hash {s[i] == '#' ? 1U : (s.compare(i, 2U, "%:") == 0 ? 2U : 0U)};
        if (hash == 0U)
        {
            continue;
        }
        const size_t word {skip_blanks_and_comments(s, i + hash)};
        size_t e {word};
        while (e < s.size() && is_ascii_word(s[e]))
        {
            ++e;
        }
        const std::string_view directive {std::string_view(s).substr(word, e - word)};
        if (directive == "define")
        {
            raw_definition(sp, e, r.non_ascii_names);
        }
        else if (directive == "if" || directive == "elif")
        {
            PpCondition condition;
            condition.line = sp.line[word];
            const size_t end {raw_condition_end(s, e)};
            raw_names(s, e, end, condition);
            raw_constants(s, e, end, condition);
            if (raw_string_opens(s, e, end))
            {
                r.raw_strings.push_back(condition.line);
            }
            r.conditions.push_back(std::move(condition));
        }
    }
    return r;
}

// ---- decision 0074 item 18, "The rule for them" (M4.6 session 11, question 679): the places read in two ways --------------------
namespace {

// The UTF-8 character at s[i] (its first byte 0x80 or above): its length in bytes (0: no UTF-8 character, an overlong form, a
// surrogate or past U+10FFFF) and code point.
size_t utf8_at(const std::string& s, size_t i, std::uint32_t& value)
{
    const unsigned char lead {static_cast<unsigned char>(s[i])};
    size_t length {0U};
    std::uint32_t least {0U};
    if (lead >= 0xC2U && lead <= 0xDFU)
    {
        length = 2U;
        value = lead & 0x1FU;
        least = 0x80U;
    }
    else if (lead >= 0xE0U && lead <= 0xEFU)
    {
        length = 3U;
        value = lead & 0x0FU;
        least = 0x800U;
    }
    else if (lead >= 0xF0U && lead <= 0xF4U)
    {
        length = 4U;
        value = lead & 0x07U;
        least = 0x10000U;
    }
    if (length == 0U || i + length > s.size())
    {
        return 0U;
    }
    for (size_t k {1U}; k < length; ++k)
    {
        const unsigned char next {static_cast<unsigned char>(s[i + k])};
        if (next < 0x80U || next > 0xBFU)
        {
            return 0U;
        }
        value = (value << 6U) | (next & 0x3FU);
    }
    const bool surrogate {value >= 0xD800U && value <= 0xDFFFU};
    return value < least || value > 0x10FFFFU || surrogate ? 0U : length;
}

// The characters outside ASCII that a name may hold in a verified file (decision 0074 item 18 (4a')): letters that the front end,
// GCC 16 and Clang 21 all take as part of a name, its first character included, in c23 and c++20 (a sweep of every code point,
// M4.6 session 11).  A curated list of letters, not the full intersection: what is left out (combining marks and digits outside
// ASCII among it) is refused.  Ascending.
struct CodeRange
{
    std::uint32_t first;
    std::uint32_t last;
};

constexpr std::array<CodeRange, 26U> kNameLetters {{
    // Latin-1: the feminine ordinal, the micro sign, the masculine ordinal, then the letters (not U+00D7 and U+00F7)
    {0x00AAU, 0x00AAU},
    {0x00B5U, 0x00B5U},
    {0x00BAU, 0x00BAU},
    {0x00C0U, 0x00D6U},
    {0x00D8U, 0x00F6U},
    // Latin, to the end of Extended-B
    {0x00F8U, 0x024FU},
    // Greek and Cyrillic
    {0x0386U, 0x0386U},
    {0x0388U, 0x038AU},
    {0x038CU, 0x038CU},
    {0x038EU, 0x03A1U},
    {0x03A3U, 0x03F5U},
    {0x03F7U, 0x0481U},
    {0x048AU, 0x052FU},
    // Armenian, Hebrew, Arabic, Devanagari (the letters, no vowel sign), Georgian
    {0x0531U, 0x0556U},
    {0x0561U, 0x0587U},
    {0x05D0U, 0x05EAU},
    {0x0620U, 0x064AU},
    {0x0904U, 0x0939U},
    {0x10D0U, 0x10FAU},
    // Latin Extended Additional
    {0x1E00U, 0x1EFFU},
    // Hiragana, Katakana, the CJK ideographs and the Hangul syllables
    {0x3041U, 0x3096U},
    {0x30A1U, 0x30FAU},
    {0x30FCU, 0x30FEU},
    {0x3400U, 0x4DBFU},
    {0x4E00U, 0x9FFFU},
    {0xAC00U, 0xD7A3U},
}};

bool name_letter(std::uint32_t c)
{
    return std::any_of(kNameLetters.begin(), kNameLetters.end(),
                       [c](const CodeRange& r)
                       {
                           return c >= r.first && c <= r.last;
                       });
}

// Which `<...>` and `"..."` of an `#include`, `#include_next`, `#import` or `#embed` line are header names
enum class HeaderNames
{
    none, // no header name (a skipped group for the front end and Clang)
    first_angle, // the first token after the directive's name, `<...>` only (Clang, live: its `"..."` is a string with escapes)
    first, // the first token after the directive's name, `<...>` or `"..."` without escapes (the front end, live)
    every  // every `<...>` of the line, and every string and character literal of it read without escapes (GCC)
};

// One way in which a compiler reads a line.  A `<` with no `>` on its line is an ordinary token, and a character or string literal
// that is not closed takes the rest of its line, in every reading.
struct LineReading
{
    bool separator; // a `'` after a pp-number, before a letter, digit or `_`, is a digit separator
    HeaderNames headers;
    // the rest of a `#warning`, `#error` or `#pragma mark` line is raw text: no comment, no literal
    bool raw_diagnostic_lines;
};

constexpr std::array<LineReading, 5U> kLineReadings {{
    {true, HeaderNames::first, false},      // the front end, live text
    {false, HeaderNames::none, false},      // the front end, a skipped group
    {true, HeaderNames::every, false},      // GCC, live or skipped
    {true, HeaderNames::first_angle, true}, // Clang, live text
    {true, HeaderNames::none, false},       // Clang, a skipped group
}};

// Which cause is told where a line has several: rule (3), the floor (2), then (6), (5), (4), and last the comparison (1), which the
// others explain better where they hold too
enum class Rank
{
    bytes,
    floor,
    directive,
    hash,
    token,
    readings
};

struct LineFindings
{
    // line, only_if_read (so that a place reported whatever the reader found comes first), rank, cause
    std::set<std::tuple<unsigned long, bool, Rank, std::string>> places;

    void add(unsigned long line, Rank rank, const std::string& cause, bool only_if_read = false)
    {
        places.insert({line, only_if_read, rank, cause});
    }

    // one place for each line
    std::vector<PpAmbiguity> list() const
    {
        std::vector<PpAmbiguity> out;
        for (const auto& [line, only_if_read, rank, cause] : places)
        {
            if (out.empty() || out.back().line != line)
            {
                out.push_back({line, cause, only_if_read});
            }
        }
        return out;
    }
};

// How the characters of a text are spelled.  A file holds them as written.  The front end's text of a macro of a system file or of
// its own predefinitions writes a character of a name outside ASCII as a universal character name.  It reads the bytes of a macro
// of the command line one at a time and not as UTF-8 (`-DX=ê` defines another name than a compiler does), so there no character
// outside ASCII is read as the compilers read it.
enum class Spelling
{
    source,
    macro_of_the_front_end,
    command_line
};

// What a reading is asked about: the language, whether the whole text is the replacement list of an object-like macro, whether it
// is a macro's text (no line of it is a directive), and how it spells its characters
struct AskedText
{
    bool cplusplus {false};
    bool object_list {false};
    bool macro_text {false};
    Spelling spelling {Spelling::source};
};

const char* const kUcnCause {
    "a universal character name (`\\u`, `\\U` or `\\N`) outside a comment and a literal, which the compilers do not all take as "
    "part of a name: write the name with ASCII letters"};
const char* const kCommandLineCause {
    "a character outside ASCII or a universal character name outside a literal, in a macro of the command line, whose bytes the "
    "front end does not read as the compilers do: write it in ASCII"};
const char* const kSuffixCause {
    "a raw string's prefix right after the closing quote of a literal (Clang reads a raw string there in a skipped group, GCC and "
    "the front end a suffix of the literal): put a space between them"};
const char* const kTouchingNameCause {
    "a name right after the closing quote of a string or character literal, which the compilers do not all read alike (GCC ends "
    "the literal there where the name is a macro's and expands it, the front end reads a user-defined literal's suffix): put a "
    "space between them"};
const char* const kLiteralBytesCause {
    "a byte that is no UTF-8 character in a string or character literal (the front end converts such bytes where the literal is "
    "or becomes one with a prefix, GCC and Clang do not): write it as a `\\x` escape"};
const char* const kRawBlankCause {
    "a raw string literal that holds a backslash, blanks and a line's end (GCC writes one space in place of the blanks, Clang "
    "and the front end keep them): remove the blanks or the backslash"};
const char* const kRawDirectiveCause {
    "a raw string literal that goes over a line's end in a directive (the front end keeps a line's end there as the two "
    "characters `\\n` and drops a backslash at a line's end, GCC and Clang do not): write it on one line, or outside the "
    "macro"};
const char* const kNumberSuffixCause {
    "a raw string's prefix right after a number, which the compilers do not all end in the same place: put a space before the "
    "prefix"};
const char* const kSignCause {
    "a `+` or `-` after an `e`, `E`, `p` or `P` that comes right after a digit separator (the front end goes on with the number, "
    "GCC and Clang end it): put a space before the sign"};
const char* const kHashCause {
    "a `#` that is the first token of its line after a comment or raw string literal that began on an earlier line (the front end "
    "takes it for a directive, GCC and Clang do not): start the `#` line after the line that ends it"};
const char* const kPasteCause {
    "a paste that forms a `#` in an object-like macro, which GCC reads as an assertion and the front end does not: remove it"};
const char* const kPercentCause {
    "a `%` that no operand follows, which a paste can join to a `:` to form a `#` that GCC reads as an assertion and the front "
    "end does not: remove it"};
const char* const kFloorCommentCause {
    "a block comment that does not close on its line, on an `#include`, `#include_next`, `#import`, `#embed`, `#warning`, "
    "`#error` or `#pragma mark` line, which the compilers read each in their own way: close it on the line, or write it on lines "
    "of its own"};
const char* const kFloorBackslashCause {
    "a backslash on an `#include`, `#include_next`, `#import` or `#embed` line (Clang reads an escape in a header name, the front "
    "end and GCC do not): write the path with `/`"};
const char* const kDelimiterCause {
    "a raw string's prefix whose quote no delimiter and `(` follow (at most 16 letters, digits and punctuation, on the line, no "
    "line splice), which the compilers do not all read alike: put a space between the prefix and the quote, or write a raw string "
    "literal in full"};
const char* const kRawCloseCause {
    "a raw string literal whose closing `)`, delimiter and quote a line splice divides (the front end ends the literal there, "
    "GCC and Clang do not): remove the splice"};
const char* const kLateAngleCause {
    "a `<` on an `#include` line that is not the first token after the directive's name (Clang reads a header name there, even "
    "after a macro or in a macro's arguments, the front end and GCC read tokens): write the header name first, or name it with a "
    "macro that holds a `\"...\"` string"};
const char* const kAssertionCause {
    "a `#` token in a condition or in an object-like macro, which GCC reads as an assertion (`#cpu(x86_64)`) and the front end "
    "does not: remove it"};
const char* const kElifdefCause {
    "an `#elifdef` or `#elifndef` directive (in C++20, G++ passes over it in a skipped group and the front end does not): write "
    "`#elif defined(...)` or `#elif !defined(...)`"};

// `U+00D7`
std::string code_point_name(std::uint32_t c)
{
    const char* const digits {"0123456789ABCDEF"};
    std::string hex;
    for (std::uint32_t v {c}; v != 0U || hex.size() < 4U; v >>= 4U)
    {
        hex.insert(hex.begin(), digits[v & 0xFU]);
    }
    return "U+" + hex;
}

// (4a'): s[from, to) is code (no comment, literal or header name): every backslash and `u`, `U` or `N` and every character outside
// ASCII that no name may hold is a place; in a macro of the command line every character outside ASCII is one.
void check_code(const Spliced& sp, size_t from, size_t to, Spelling spelling, LineFindings& found)
{
    const std::string& s {sp.s};
    for (size_t k {from}; k < to;)
    {
        const unsigned char c {static_cast<unsigned char>(s[k])};
        if (c == '\\' && k + 1U < s.size() && (s[k + 1U] == 'u' || s[k + 1U] == 'U' || s[k + 1U] == 'N'))
        {
            // the front end's own spelling of a letter: `\uXXXX` or `\UXXXXXXXX`, judged by the character it names
            std::uint32_t named {0U};
            const size_t length {spelling == Spelling::macro_of_the_front_end ? ucn_at(s, k, named) : 0U};
            if (length != 0U && name_letter(named))
            {
                k += length;
                continue;
            }
            found.add(sp.line[k], Rank::token, spelling == Spelling::command_line ? kCommandLineCause : kUcnCause,
                      true);
        }
        if (c < 0x80U)
        {
            ++k;
            continue;
        }
        if (spelling == Spelling::command_line)
        {
            found.add(sp.line[k], Rank::token, kCommandLineCause, true);
            ++k;
            continue;
        }
        std::uint32_t value {0U};
        const size_t length {utf8_at(s, k, value)};
        if (length == 0U)
        {
            found.add(sp.line[k], Rank::token,
                      "a byte that is no UTF-8 character outside a comment and a literal: save the file as UTF-8",
                      true);
            ++k;
            continue;
        }
        if (!name_letter(value))
        {
            found.add(
                sp.line[k], Rank::token,
                "the character " + code_point_name(value) +
                    " outside a comment and a literal, which is not among the letters that the front end, GCC and Clang "
                    "all read as part of a name: write it in ASCII",
                true);
        }
        k += length;
    }
}

// Whether a name starts at s[i] that the compilers may not all take for the suffix of the literal that ends there: every name but
// one that begins with one `_` and no second (question 2029: GCC 16 ends the literal before any other name where it is a macro's
// at that moment, the front end never does).  A universal character name is one too.
bool name_after_literal(const std::string& s, size_t i)
{
    if (i >= s.size())
    {
        return false;
    }
    if (s[i] == '_')
    {
        return i + 1U < s.size() && s[i + 1U] == '_';
    }
    std::uint32_t value {0U};
    return is_id_start(s[i]) || ucn_at(s, i, value) != 0U;
}

// (4c): a raw string's prefix and its quote right at s[i], after the closing quote of a literal; else, where `names` says that the
// reading's literal is one there, another name that not all take for its suffix
void check_after_literal(const Spliced& sp, size_t i, bool cplusplus, bool names, LineFindings& found)
{
    if (!cplusplus)
    {
        return;
    }
    for (const char* prefix : {"R\"", "LR\"", "uR\"", "UR\"", "u8R\""})
    {
        const std::string opening {prefix};
        if (sp.s.compare(i, opening.size(), opening) == 0)
        {
            found.add(sp.line[i], Rank::token, kSuffixCause, true);
            return;
        }
    }
    if (names && name_after_literal(sp.s, i))
    {
        found.add(sp.line[i], Rank::token, kTouchingNameCause, true);
    }
}

// (4a'') s[from, to) is a literal's content: a byte there that is no UTF-8 character
void check_literal_bytes(const std::string& s, size_t from, size_t to, unsigned long line, LineFindings& found)
{
    for (size_t k {from}; k < to;)
    {
        if (static_cast<unsigned char>(s[k]) < 0x80U)
        {
            ++k;
            continue;
        }
        std::uint32_t value {0U};
        const size_t length {utf8_at(s, k, value)};
        if (length == 0U)
        {
            found.add(line, Rank::token, kLiteralBytesCause, true);
            return;
        }
        k += length;
    }
}

// Whether text[from, to) holds a backslash, one blank or more, and a line's end (rule (4''') of pp_scan.h)
bool holds_blank_splice(const std::string& text, size_t from, size_t to)
{
    for (size_t k {text.find('\\', from)}; k < to; k = text.find('\\', k + 1U))
    {
        const size_t j {text.find_first_not_of(" \t\f\v", k + 1U)};
        if (j != std::string::npos && j > k + 1U && j < to && (text[j] == '\n' || text.compare(j, 2U, "\r\n") == 0))
        {
            return true;
        }
    }
    return false;
}

// (2), the floor, which rests on no table and no reading: a logical line whose directive is `include`, `include_next`, `import`,
// `embed`, `warning`, `error` or `pragma mark`, live or skipped, may hold no `/*` that no `*/` after it on the line closes, and the
// first four no backslash after the directive's name.  A `#` is taken for one that opens such a line wherever only blanks and
// block comments precede it since the start of a line or since a `*/`.
void check_line_floor(const Spliced& sp, LineFindings& found)
{
    const std::string& s {sp.s};
    const size_t n {s.size()};
    // past the blanks and the block comments at k
    const auto skip = [&](size_t k)
    {
        while (k < n)
        {
            if (is_blank(s[k]) || s[k] == '\0')
            {
                ++k;
                continue;
            }
            const size_t close {s.compare(k, 2U, "/*") == 0 ? s.find("*/", k + 2U) : std::string::npos};
            if (close == std::string::npos)
            {
                break;
            }
            k = close + 2U;
        }
        return k;
    };
    const auto word_at = [&](size_t k)
    {
        size_t e {k};
        while (e < n && is_id_char(s[e]))
        {
            ++e;
        }
        return s.substr(k, e - k);
    };
    std::vector<size_t> starts {0U};
    for (size_t k {0U}; k < n; ++k)
    {
        if (s[k] == '\n')
        {
            starts.push_back(k + 1U);
        }
        else if (s.compare(k, 2U, "*/") == 0)
        {
            starts.push_back(k + 2U);
        }
    }
    for (const size_t start : starts)
    {
        size_t k {skip(start)};
        if (k < n && s[k] == '#' && s.compare(k, 2U, "##") != 0)
        {
            ++k;
        }
        else if (s.compare(k, 2U, "%:") == 0 && s.compare(k, 4U, "%:%:") != 0)
        {
            k += 2U;
        }
        else
        {
            continue;
        }
        k = skip(k);
        const std::string name {word_at(k)};
        const bool header {include_like(name)};
        k += name.size();
        if (!header && name != "warning" && name != "error")
        {
            if (name != "pragma")
            {
                continue;
            }
            k = skip(k);
            if (word_at(k) != "mark")
            {
                continue;
            }
            k += 4U;
        }
        const std::string rest {s.substr(k, std::min(s.find('\n', k), n) - k)};
        for (size_t open {rest.find("/*")}; open != std::string::npos; open = rest.find("/*", open + 1U))
        {
            if (rest.find("*/", open + 2U) == std::string::npos)
            {
                found.add(sp.line[k + open], Rank::floor, kFloorCommentCause);
            }
        }
        if (const size_t backslash {rest.find('\\')}; header && backslash != std::string::npos)
        {
            found.add(sp.line[k + backslash], Rank::floor, kFloorBackslashCause);
        }
    }
}

// A character of a raw string's delimiter that the front end, GCC and Clang all take: a letter, a digit or a punctuator of the
// basic set (the front end takes any character up to the `(` in a skipped group, Clang does not)
bool delimiter_character(char c)
{
    static const std::string punctuation {"_{}[]#<>%:;.?*+-/^&|~!=,'"};
    const unsigned char u {static_cast<unsigned char>(c)};
    return (u < 0x80U && std::isalnum(u) != 0) || punctuation.find(c) != std::string::npos;
}

// One reading of the text: `states` receives, for each newline of the spliced copy, what the reading is in there: "" code, "/*" a
// block comment, or the closing `)delimiter"` of the raw string literal it is in.  `found` receives what this reading sees of rules
// (2), (4) and (6).  `text` is the text as written, which a raw string is read from.
void read_line_ends(const Spliced& sp, const std::string& text, const AskedText& ask, const LineReading& reading,
                    std::vector<std::string>& states, LineFindings& found)
{
    const std::string& s {sp.s};
    const size_t n {s.size()};
    const auto end_of_line = [&](size_t from)
    {
        const size_t end {s.find('\n', from)};
        return end == std::string::npos ? n : end;
    };
    bool line_start {true};             // only blanks and comments since the newline: a `#` here starts a directive
    bool directive_line {false};        // the line is a directive's, from its `#` on, whatever follows it
    bool after_hash {false};            // the next token names the directive
    bool after_name {false};            // the previous token is the directive's name
    bool pragma_name {false};           // the previous token is the directive name `pragma`
    bool macro_name_next {false};       // the previous token is the directive name `define`
    bool object_list {ask.object_list}; // in the replacement list of an object-like macro
    std::string directive;              // the line's directive, or empty
    size_t header_end {0U};             // a `<...>` of an include line that this reading takes for tokens ends here
    bool token_on_line {false};         // a token started on this line of the spliced copy
    bool percent_last {false};          // the previous token is `%`
    std::string end_state;              // what the reading is in at the end of the text
    // the next character from position k that is neither blank nor in a comment: the newline or the end where the line has none
    const auto next_code = [&](size_t k)
    {
        while (k < n)
        {
            if (is_blank(s[k]) || s[k] == '\0')
            {
                ++k;
            }
            else if (s.compare(k, 2U, "/*") == 0)
            {
                const size_t close {s.find("*/", k + 2U)};
                k = close == std::string::npos ? n : close + 2U;
            }
            else if (s.compare(k, 2U, "//") == 0)
            {
                k = end_of_line(k);
            }
            else
            {
                break;
            }
        }
        return k;
    };
    const auto code = [&](size_t from, size_t to)
    {
        check_code(sp, std::max(from, header_end), to, ask.spelling, found);
    };
    // Whether what the reading takes for a literal is one whose value or end matters.  Not in the front end's skipped groups, where
    // a digit separator opens a character literal (`0x1'ff'ff`), and not in the text of a `#error`, `#warning` or `#pragma` line.
    // A `#pragma` line may be left out only because `pp_accepted_pragma` accepts no line with a word behind a literal: a wider list
    // there needs rule (4') on those lines.
    const auto literal_is_read = [&]
    {
        return reading.separator && directive != "error" && directive != "warning" && directive != "pragma";
    };
    // after a literal that ends before s[at]
    const auto after_literal = [&](size_t at)
    {
        check_after_literal(sp, at, ask.cplusplus, literal_is_read(), found);
    };
    size_t i {0U};
    while (i < n)
    {
        const char c {s[i]};
        if (c == '\n')
        {
            states.emplace_back();
            token_on_line = false;
            percent_last = false;
            line_start = true;
            directive_line = false;
            after_hash = false;
            after_name = false;
            pragma_name = false;
            macro_name_next = false;
            object_list = ask.object_list;
            directive.clear();
            ++i;
            continue;
        }
        if (is_blank(c) || c == '\0')
        {
            ++i;
            continue;
        }
        if (c == '/' && i + 1U < n && s[i + 1U] == '*')
        {
            const size_t close {s.find("*/", i + 2U)};
            for (size_t k {i + 2U}; k < std::min(close, n); ++k)
            {
                if (s[k] == '\n')
                {
                    states.emplace_back("/*");
                    token_on_line = false;
                }
            }
            if (close == std::string::npos)
            {
                end_state = "/*";
            }
            i = close == std::string::npos ? n : close + 2U;
            continue;
        }
        if (c == '/' && i + 1U < n && s[i + 1U] == '/')
        {
            i = end_of_line(i);
            continue;
        }
        const bool was_line_start {line_start};
        const bool was_after_hash {after_hash};
        const bool was_after_name {after_name};
        const bool was_pragma_name {pragma_name};
        const bool was_macro_name_next {macro_name_next};
        const bool was_token_on_line {token_on_line};
        const bool was_percent_last {percent_last};
        token_on_line = true;
        percent_last = false;
        line_start = false;
        after_hash = false;
        after_name = false;
        pragma_name = false;
        macro_name_next = false;
        // Clang keeps reading header names while the first token of the line is expanded: after a macro that expands to nothing
        // and in a macro's arguments `<...>` is one name for it and tokens for the front end and GCC
        if (include_like(directive) && c == '<' && !was_after_name && reading.headers == HeaderNames::first)
        {
            found.add(sp.line[i], Rank::directive, kLateAngleCause);
        }
        if (include_like(directive) && c == '<')
        {
            const size_t close {s.find('>', i + 1U)};
            if (close != std::string::npos && close < end_of_line(i))
            {
                if (reading.headers == HeaderNames::every || (was_after_name && reading.headers != HeaderNames::none))
                {
                    i = close + 1U;
                    continue;
                }
                header_end = close + 1U; // tokens for this reading, a header name for others: (4a') does not read it
            }
        }
        if (include_like(directive) && ((c == '"' && (reading.headers == HeaderNames::every ||
                                                      (was_after_name && reading.headers == HeaderNames::first))) ||
                                        (c == '\'' && reading.headers == HeaderNames::every)))
        {
            // no escapes: the next quote of the kind closes it (GCC reads every literal of the line so, a prefixed one too)
            const size_t eol {end_of_line(i)};
            const size_t quote {s.find(c, i + 1U)};
            const bool closed {quote != std::string::npos && quote < eol};
            const size_t end {closed ? quote + 1U : eol};
            i = end;
            if (closed)
            {
                after_literal(i);
            }
            continue;
        }
        if (c == '#' || (c == '%' && i + 1U < n && s[i + 1U] == ':'))
        {
            const size_t length {c == '#' ? 1U : 2U};
            const bool paste {(c == '#' && i + 1U < n && s[i + 1U] == '#') ||
                              (c == '%' && i + 3U < n && s[i + 2U] == '%' && s[i + 3U] == ':')};
            if (paste)
            {
                const size_t right {next_code(i + 2U * length)};
                if (object_list && (was_percent_last || (right < n && s[right] == ':')))
                {
                    found.add(sp.line[i], Rank::directive, kPasteCause);
                }
                i += 2U * length;
                continue;
            }
            // (5): a `#` that only the front end takes for one that starts a directive
            if (!was_line_start && !was_token_on_line)
            {
                found.add(sp.line[i], Rank::hash, kHashCause);
            }
            if (was_line_start)
            {
                after_hash = true;
                directive_line = true;
            }
            else if (directive == "if" || directive == "elif" || object_list)
            {
                found.add(sp.line[i], Rank::directive, kAssertionCause);
            }
            i += length;
            continue;
        }
        std::uint32_t ucn_value {0U};
        if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
            (c == '.' && i + 1U < n && std::isdigit(static_cast<unsigned char>(s[i + 1U])) != 0))
        {
            size_t j {i + 1U};
            while (j < n)
            {
                const char d {s[j]};
                if (is_id_char(d) || d == '.')
                {
                    ++j;
                }
                else if (const size_t length {ucn_at(s, j, ucn_value)}; length != 0U)
                {
                    j += length;
                }
                else if ((d == '+' || d == '-') &&
                         (s[j - 1U] == 'e' || s[j - 1U] == 'E' || s[j - 1U] == 'p' || s[j - 1U] == 'P'))
                {
                    if (j >= i + 2U && s[j - 2U] == '\'')
                    {
                        found.add(sp.line[j], Rank::token, kSignCause, true);
                    }
                    ++j;
                }
                else if (d == '\'' && reading.separator && j + 1U < n &&
                         static_cast<unsigned char>(s[j + 1U]) < 0x80U &&
                         (std::isalnum(static_cast<unsigned char>(s[j + 1U])) != 0 || s[j + 1U] == '_'))
                {
                    j += 2U;
                }
                else
                {
                    break;
                }
            }
            code(i, j);
            // (4) (b): a number's last letter `R` before a quote is a raw string's prefix for a compiler that ends the number sooner
            if (ask.cplusplus && j < n && s[j] == '"' && s[j - 1U] == 'R')
            {
                found.add(sp.line[j], Rank::token, kNumberSuffixCause, true);
            }
            i = j;
            continue;
        }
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
                else if (const size_t length {ucn_at(s, i, ucn_value)}; length != 0U)
                {
                    name += ucn_value < 0x80U ? std::string(1U, static_cast<char>(ucn_value)) : s.substr(i, length);
                    i += length;
                }
                else
                {
                    break;
                }
            }
            code(start, i);
            if (ask.cplusplus && i < n && s[i] == '"' && raw_string_prefix(name))
            {
                size_t j {i + 1U};
                while (j < n && j - i - 1U < 16U && delimiter_character(s[j]))
                {
                    ++j;
                }
                if (j < n && s[j] == '(')
                {
                    const std::string closing {")" + s.substr(i + 1U, j - i - 1U) + "\""};
                    const size_t close {text.find(closing, sp.raw[j] + 1U)};
                    // a splice between the quote and the `(`, which the front end takes for a character of the delimiter
                    if (sp.raw[j] - sp.raw[i] != j - i)
                    {
                        found.add(sp.line[start], Rank::token, kDelimiterCause, true);
                    }
                    // the front end ends the literal at the first closing sequence of the text with the splices removed, GCC and
                    // Clang at the first one of the text as written: the two must be one place
                    const size_t joined {s.find(closing, j + 1U)};
                    if (joined != std::string::npos && sp.raw[joined] != close)
                    {
                        found.add(sp.line[joined], Rank::token, kRawCloseCause, true);
                    }
                    const size_t end {close == std::string::npos ? text.size() : close + closing.size()};
                    // (4'') the front end rewrites such a literal of a directive, and a macro's holds what it rewrote.  The text of a
                    // `#warning` or `#error` line is no value of the program
                    if (directive_line && directive != "warning" && directive != "error" &&
                        text.find('\n', sp.raw[i]) < end)
                    {
                        found.add(sp.line[start], Rank::token, kRawDirectiveCause, true);
                    }
                    size_t k {j + 1U};
                    for (; k < n && sp.raw[k] < end; ++k)
                    {
                        if (s[k] == '\n')
                        {
                            states.push_back(closing);
                            token_on_line = false;
                        }
                    }
                    if (close == std::string::npos)
                    {
                        end_state = closing;
                    }
                    if (holds_blank_splice(text, sp.raw[i], end))
                    {
                        found.add(sp.line[start], Rank::token, kRawBlankCause, true);
                    }
                    if (literal_is_read())
                    {
                        check_literal_bytes(text, sp.raw[i], end, sp.line[start], found);
                    }
                    i = k;
                    after_literal(i);
                    continue;
                }
                found.add(sp.line[start], Rank::token, kDelimiterCause, true);
            }
            if (was_after_hash)
            {
                directive = name;
                after_name = true;
                pragma_name = name == "pragma";
                macro_name_next = name == "define";
                if (ask.cplusplus && (name == "elifdef" || name == "elifndef"))
                {
                    found.add(sp.line[start], Rank::directive, kElifdefCause);
                }
                if (reading.raw_diagnostic_lines && (name == "warning" || name == "error"))
                {
                    i = end_of_line(i);
                }
                continue;
            }
            if (reading.raw_diagnostic_lines && was_pragma_name && name == "mark")
            {
                i = end_of_line(i);
            }
            if (was_macro_name_next)
            {
                object_list = !(i < n && s[i] == '(');
            }
            continue;
        }
        if (c == '"' || c == '\'')
        {
            const size_t end {quoted_end(s, i)};
            if (end == std::string::npos)
            {
                i = end_of_line(i);
                continue;
            }
            if (literal_is_read())
            {
                check_literal_bytes(s, i, end, sp.line[i], found);
            }
            i = end;
            after_literal(i);
            continue;
        }
        // (6): a `%` that no operand follows is a paste's operand (`CAT(%, :)` forms `#`); `<%` is a brace
        if (c == '%' && !(i > 0U && s[i - 1U] == '<'))
        {
            percent_last = true;
            const size_t right {next_code(i + 1U)};
            const bool line_ends {right >= n || s[right] == '\n'};
            const bool ends_list {
                line_ends && (ask.macro_text || directive == "define" || directive == "if" || directive == "elif")};
            if (ends_list || (!line_ends && (s[right] == ',' || s[right] == ')' || s.compare(right, 2U, "##") == 0 ||
                                             s.compare(right, 4U, "%:%:") == 0)))
            {
                found.add(sp.line[i], Rank::directive, kPercentCause);
            }
        }
        code(i, i + 1U);
        ++i;
    }
    states.push_back(end_state);
}

// What made the readings differ, from which of them differ (their order: `kLineReadings`)
std::string two_readings_cause(const std::array<std::string, kLineReadings.size()>& at)
{
    const std::string& live {at[0]};
    const std::string& skipped {at[1]};
    const std::string& gcc {at[2]};
    const std::string& clang {at[3]};
    const std::string& clang_skipped {at[4]};
    std::string where {"on this line"};
    if (live == gcc && live == clang && live == clang_skipped)
    {
        where =
            "after a `'` in a number on this line (a digit separator, which the front end reads as the start of a character "
            "literal in a skipped group)";
    }
    else if (live == gcc && live == skipped && live == clang_skipped)
    {
        where = "on this `#warning`, `#error` or `#pragma mark` line (which Clang reads as plain text)";
    }
    else if (skipped == clang_skipped)
    {
        where = "on this `#include` line (whose header names and quotes they do not all read alike)";
    }
    return "a comment or raw string literal that only some of them open " + where + ": write it on a line of its own";
}

} // namespace

std::vector<PpAmbiguity> pp_ambiguities(const std::string& text, bool cplusplus)
{
    LineFindings found;
    // (3): the bytes as written
    unsigned long line {1U};
    for (size_t k {0U}; k < text.size(); ++k)
    {
        if (text[k] == '\n')
        {
            ++line;
        }
        else if (text[k] == '\r' && (k + 1U == text.size() || text[k + 1U] != '\n'))
        {
            found.add(line, Rank::bytes,
                      "a carriage return that no newline follows (the front end does not end a line at it): use LF or "
                      "CR LF line ends");
        }
        else if (text[k] == '\0')
        {
            found.add(line, Rank::bytes, "a null character (the compilers skip it): remove it");
        }
    }
    const Spliced sp {splice_lines(text)};
    check_line_floor(sp, found);
    const AskedText ask {cplusplus, false, false, Spelling::source};
    std::array<std::vector<std::string>, kLineReadings.size()> states;
    for (size_t k {0U}; k < kLineReadings.size(); ++k)
    {
        read_line_ends(sp, text, ask, kLineReadings[k], states[k], found);
    }
    // (1): the first newline, or the end of the text, where the readings differ.  Every reading gives one state for each newline of
    // the spliced copy and one for its end
    std::vector<unsigned long> lines;
    for (size_t i {0U}; i < sp.s.size(); ++i)
    {
        if (sp.s[i] == '\n')
        {
            lines.push_back(sp.line[i]);
        }
    }
    lines.push_back(sp.line.empty() ? 1U : sp.line.back());
    for (size_t place {0U}; place < lines.size(); ++place)
    {
        std::array<std::string, kLineReadings.size()> at;
        for (size_t k {0U}; k < kLineReadings.size(); ++k)
        {
            at[k] = states[k].at(place);
        }
        if (std::any_of(at.begin(), at.end(),
                        [&](const std::string& state)
                        {
                            return state != at[0];
                        }))
        {
            found.add(lines[place], Rank::readings, two_readings_cause(at), true);
            break;
        }
    }
    return found.list();
}

std::vector<PpAmbiguity> pp_macro_ambiguities(const std::string& text, bool cplusplus, bool command_line,
                                              bool object_like)
{
    LineFindings found;
    if (text.find('\r') != std::string::npos)
    {
        found.add(1U, Rank::bytes, "a carriage return (the front end does not end a line at it): remove it");
    }
    // The `( ` keeps the name from being read as anything but a token of the list; no line of the text is a directive
    const Spliced sp {splice_lines("( " + text)};
    const AskedText ask {cplusplus, command_line && object_like, true,
                         command_line ? Spelling::command_line : Spelling::macro_of_the_front_end};
    for (const LineReading& reading : kLineReadings)
    {
        std::vector<std::string> states;
        read_line_ends(sp, "( " + text, ask, reading, states, found);
    }
    return found.list();
}

PpDefined pp_defined_uses(const std::string& text, size_t from, bool cplusplus)
{
    // The operators that C++ spells as words: they are no names, and no macro's (GCC and Clang refuse a `#define` of one)
    static constexpr std::array<const char*, 11U> kWordOperators {"and", "or",     "not",    "bitand", "bitor", "compl",
                                                                  "xor", "not_eq", "and_eq", "or_eq",  "xor_eq"};
    enum class Before
    {
        nothing,
        operation,
        defined,
        value
    };
    PpDefined out;
    const std::string& s {text};
    const size_t n {s.size()};
    std::vector<bool> calls; // the open parentheses: whether each can be a call's
    size_t open_calls {0U};
    Before before {Before::nothing};
    const auto name_end = [&](size_t k)
    {
        while (k < n && is_id_char(s[k]))
        {
            ++k;
        }
        return k;
    };
    const auto starts_name = [&](size_t k)
    {
        return k < n && is_id_start(s[k]);
    };
    // what stands after a `defined` at s[k]: a name, `(name)`, or nothing (the operand comes from where the list is used)
    const auto operand = [&](size_t k)
    {
        k = skip_blanks_and_comments(s, k);
        if (k >= n || s[k] == '\n' || s.compare(k, 2U, "//") == 0 || starts_name(k))
        {
            return true;
        }
        if (s[k] != '(')
        {
            return false;
        }
        k = skip_blanks_and_comments(s, k + 1U);
        if (!starts_name(k))
        {
            return false;
        }
        k = skip_blanks_and_comments(s, name_end(k));
        return k < n && s[k] == ')';
    };
    for (size_t k {from}; k < n;)
    {
        k = skip_blanks_and_comments(s, k);
        if (k >= n || s[k] == '\n' || s.compare(k, 2U, "//") == 0)
        {
            break;
        }
        const char c {s[k]};
        if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
            (c == '.' && k + 1U < n && std::isdigit(static_cast<unsigned char>(s[k + 1U])) != 0))
        {
            ++k;
            while (k < n)
            {
                const char d {s[k]};
                if (is_id_char(d) || d == '.')
                {
                    ++k;
                }
                else if ((d == '+' || d == '-') &&
                         (s[k - 1U] == 'e' || s[k - 1U] == 'E' || s[k - 1U] == 'p' || s[k - 1U] == 'P'))
                {
                    ++k;
                }
                else if (d == '\'' && k + 1U < n && is_plain_id_char(s[k + 1U]))
                {
                    k += 2U;
                }
                else
                {
                    break;
                }
            }
            before = Before::value;
        }
        else if (is_id_start(c))
        {
            const size_t end {name_end(k)};
            const std::string name {s.substr(k, end - k)};
            k = end;
            if (name == "defined")
            {
                out.defined = true;
                out.refused = out.refused || open_calls != 0U || !operand(k);
                before = Before::defined;
            }
            else if (cplusplus && std::find(kWordOperators.begin(), kWordOperators.end(), name) != kWordOperators.end())
            {
                before = Before::operation;
            }
            else
            {
                if (open_calls != 0U)
                {
                    out.in_argument.push_back(name);
                }
                before = Before::value;
            }
        }
        else if (c == '"' || c == '\'')
        {
            const size_t end {quoted_end(s, k)};
            k = end == std::string::npos ? n : end;
            before = Before::value;
        }
        else if (c == '(')
        {
            const bool call {before == Before::value};
            calls.push_back(call);
            open_calls += call ? 1U : 0U;
            before = Before::operation;
            ++k;
        }
        else if (c == ')')
        {
            if (calls.empty())
            {
                out.balanced = false;
            }
            else
            {
                open_calls -= calls.back() ? 1U : 0U;
                calls.pop_back();
            }
            before = Before::value;
            ++k;
        }
        else
        {
            before = c == ']' || c == '}' || c == '\\' ? Before::value : Before::operation;
            ++k;
        }
    }
    out.balanced = out.balanced && calls.empty();
    out.in_call = open_calls != 0U;
    return out;
}

bool pp_plain_string(const std::string& list)
{
    return !list.empty() && list.front() == '"' && quoted_end(list, 0U) == list.size();
}

bool pp_one_identifier(const std::string& list)
{
    return !list.empty() && std::isdigit(static_cast<unsigned char>(list.front())) == 0 &&
           std::all_of(list.begin(), list.end(), is_plain_id_char);
}

bool pp_parenthesized(const std::string& list)
{
    if (list.size() < 2U || list.front() != '(' || list.back() != ')' || list.find_first_of("\"'") != std::string::npos)
    {
        return false;
    }
    size_t depth {0U};
    for (size_t k {0U}; k < list.size(); ++k)
    {
        if (list[k] == '(')
        {
            ++depth;
        }
        else if (list[k] == ')')
        {
            if (depth == 0U || (--depth == 0U && k + 1U != list.size()))
            {
                return false;
            }
        }
    }
    return depth == 0U;
}

bool pp_number_call(const std::string& list, std::string& name, std::string& number)
{
    const size_t k {plain_name_end(list, 0U)};
    // the list's one `)` is its last character, so it is the one that `plain_number_call` reads after the number
    std::string written;
    if (k == 0U || list.find(')') != list.size() - 1U || !plain_number_call(list, k, written) || !bare_integer(written))
    {
        return false;
    }
    name = list.substr(0U, k);
    number = written;
    return true;
}

bool pp_suffix_paste(const std::string& definition, const std::string& list, std::string& suffix)
{
    // "NAME(p) ...": the IL writes no blank in a parameter list, `...` in a variadic one, and a blank after an object-like name
    const size_t open {plain_name_end(definition, 0U)};
    if (open == 0U || open >= definition.size() || definition[open] != '(')
    {
        return false;
    }
    const size_t close {plain_name_end(definition, open + 1U)};
    if (close == open + 1U || close >= definition.size() || definition[close] != ')')
    {
        return false;
    }
    const std::string parameter {definition.substr(open + 1U, close - open - 1U)};
    const bool grouped {!list.empty() && list.front() == '('};
    size_t k {skip_blanks_and_comments(list, grouped ? 1U : 0U)};
    const size_t left {plain_name_end(list, k)};
    if (list.substr(k, left - k) != parameter)
    {
        return false;
    }
    k = skip_blanks_and_comments(list, left);
    if (list.compare(k, 2U, "##") != 0)
    {
        return false;
    }
    k = skip_blanks_and_comments(list, k + 2U);
    const size_t right {plain_name_end(list, k)};
    const std::string pasted {list.substr(k, right - k)};
    k = skip_blanks_and_comments(list, right);
    if (grouped)
    {
        if (k >= list.size() || list[k] != ')')
        {
            return false;
        }
        k = skip_blanks_and_comments(list, k + 1U);
    }
    // `L ## L` with the parameter `L` pastes the argument to itself
    if (k != list.size() || pasted == parameter || !integer_suffix(pasted))
    {
        return false;
    }
    suffix = pasted;
    return true;
}

bool pp_constant_passes(const std::string& number, const std::string& suffix)
{
    // `integer_kind` answers `none` for texts that are no integer constant too (`1e5UL`, `09L`)
    return bare_integer(number) && integer_suffix(suffix) && integer_kind(number + suffix) == IntegerKind::none;
}

bool pp_refused_condition_strings(const std::vector<PpIdentifier>& strings, bool system)
{
    return std::any_of(strings.begin(), strings.end(),
                       [&](const PpIdentifier& x)
                       {
                           return !system || x.name != "\"";
                       });
}

bool pp_valid_utf8(const std::string& text)
{
    for (size_t k {0U}; k < text.size();)
    {
        std::uint32_t value {0U};
        const size_t length {static_cast<unsigned char>(text[k]) < 0x80U ? 1U : utf8_at(text, k, value)};
        if (length == 0U)
        {
            return false;
        }
        k += length;
    }
    return true;
}

bool pp_is_name(const std::string& token)
{
    return !token.empty() && is_id_start(token.front());
}

std::optional<PpTextTokens> pp_text_tokens(const std::string& text, bool cplusplus)
{
    const Spliced sp {splice_lines(text)};
    const std::string& s {sp.s};
    const size_t n {s.size()};
    PpTextTokens out;
    bool line_start {true}; // only blanks and comments since the newline: a `#` here starts a directive
    size_t directive {0U};  // the directive of the line, 0: none
    size_t word {0U};       // the tokens of the directive after its `#`, so far
    const auto add = [&](size_t at, std::string token)
    {
        if (directive != 0U)
        {
            PpTextTokens::Directive& d {out.directives[directive - 1U]};
            ++word;
            if (word == 1U)
            {
                d.name = token;
            }
            else if (word == 2U && (d.name == "define" || d.name == "undef"))
            {
                d.defines = token;
            }
        }
        line_start = false;
        out.tokens.push_back({sp.raw[at], std::move(token), directive});
    };
    for (size_t i {0U}; i < n;)
    {
        const char c {s[i]};
        if (c == '\n')
        {
            line_start = true;
            directive = 0U;
            ++i;
        }
        else if (is_blank(c))
        {
            ++i;
        }
        else if (s.compare(i, 2U, "//") == 0)
        {
            i = std::min(s.find('\n', i), n);
        }
        else if (s.compare(i, 2U, "/*") == 0)
        {
            const size_t close {s.find("*/", i + 2U)};
            if (close == std::string::npos)
            {
                return std::nullopt;
            }
            i = close + 2U; // a comment over lines ends no line: the directive goes on
        }
        else if (line_start && (c == '#' || s.compare(i, 2U, "%:") == 0))
        {
            out.directives.emplace_back();
            directive = out.directives.size();
            word = 0U;
            out.tokens.push_back({sp.raw[i], "", directive});
            line_start = false;
            i += c == '#' ? 1U : 2U;
        }
        else if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
                 (c == '.' && i + 1U < n && std::isdigit(static_cast<unsigned char>(s[i + 1U])) != 0))
        {
            // a pp-number: a digit separator and the sign of an exponent are part of it
            size_t e {i + 1U};
            while (e < n)
            {
                if ((s[e] == '+' || s[e] == '-') && std::strchr("eEpP", s[e - 1U]) != nullptr)
                {
                    ++e;
                }
                else if (s[e] == '\'' && e + 1U < n && is_id_char(s[e + 1U]))
                {
                    e += 2U;
                }
                else if (is_id_char(s[e]) || s[e] == '.')
                {
                    ++e;
                }
                else
                {
                    break;
                }
            }
            add(i, "");
            i = e;
        }
        else if (is_id_start(c))
        {
            size_t e {i};
            while (e < n && is_id_char(s[e]))
            {
                ++e;
            }
            const std::string id {s.substr(i, e - i)};
            if (cplusplus && e < n && s[e] == '"' && raw_string_prefix(id))
            {
                const size_t end {raw_literal_end(s, e)};
                if (end == std::string::npos)
                {
                    return std::nullopt;
                }
                add(i, "");
                i = end;
                continue;
            }
            if (e < n && (s[e] == '"' || s[e] == '\'') && (id == "u8" || id == "u" || id == "U" || id == "L"))
            {
                i = e; // an encoding prefix: one token with the literal
                continue;
            }
            add(i, id);
            i = e;
        }
        else if (c == '"' || c == '\'')
        {
            const size_t end {quoted_end(s, i)};
            add(i, "");
            i = end != std::string::npos ? end : std::min(s.find('\n', i), n);
        }
        else if (c == '<' && directive != 0U && word == 1U && include_like(out.directives[directive - 1U].name))
        {
            const size_t close {s.find_first_of(">\n", i + 1U)};
            add(i, "");
            i = close == std::string::npos ? n : (s[close] == '>' ? close + 1U : close);
        }
        else
        {
            add(i, c == '(' ? std::string(1U, c) : std::string());
            ++i;
        }
    }
    return out;
}

bool pp_above_u64(const std::string& constant)
{
    return std::isdigit(static_cast<unsigned char>(constant[0])) != 0 &&
           integer_kind(constant) == IntegerKind::above_u64;
}

bool pp_comma_use_alike(const std::string& invocation, const std::string& name, unsigned named, bool cplusplus)
{
    const Spliced sp {splice_lines(invocation)};
    const std::string& s {sp.s};
    const size_t n {s.size()};
    if (s.compare(0U, name.size(), name) != 0 || (name.size() < n && is_id_char(s[name.size()])))
    {
        return false;
    }
    size_t depth {0U};
    size_t commas {0U};    // at the call's own depth
    bool variadic {false}; // a token stands in the variadic argument
    for (size_t i {name.size()}; i < n;)
    {
        const char c {s[i]};
        if (is_blank(c) || c == '\n')
        {
            ++i;
            continue;
        }
        if (s.compare(i, 2U, "/*") == 0)
        {
            const size_t close {s.find("*/", i + 2U)};
            if (close == std::string::npos)
            {
                return false;
            }
            i = close + 2U;
            continue;
        }
        if (s.compare(i, 2U, "//") == 0)
        {
            const size_t end {s.find('\n', i)};
            i = end == std::string::npos ? n : end;
            continue;
        }
        if (depth == 0U)
        {
            if (c != '(')
            {
                return false;
            }
            ++depth;
            ++i;
            continue;
        }
        if (c == '#' || s.compare(i, 2U, "%:") == 0 || c == '\\')
        {
            return false; // a directive among the arguments, or a universal character name
        }
        if (c == ')' && depth == 1U)
        {
            if (i + 1U != n)
            {
                return false;
            }
            if (named == 0U)
            {
                return variadic;
            }
            return commas + 1U == named || (commas >= named && variadic);
        }
        // a token of the variadic argument: every one after the comma that ends the last named argument
        if (commas >= named)
        {
            variadic = true;
        }
        if (c == ',' && depth == 1U)
        {
            ++commas;
            ++i;
        }
        else if (c == '(')
        {
            ++depth;
            ++i;
        }
        else if (c == ')')
        {
            --depth;
            ++i;
        }
        else if (c == '"' || c == '\'')
        {
            const size_t end {quoted_end(s, i)};
            if (end == std::string::npos)
            {
                return false;
            }
            i = end;
        }
        else if (std::isdigit(static_cast<unsigned char>(c)) != 0 ||
                 (c == '.' && i + 1U < n && std::isdigit(static_cast<unsigned char>(s[i + 1U])) != 0))
        {
            // a number, its digit separators included: a `'` of one opens no literal
            size_t j {i + 1U};
            while (j < n)
            {
                const char d {s[j]};
                if (is_id_char(d) || d == '.')
                {
                    ++j;
                }
                else if ((d == '+' || d == '-') &&
                         (s[j - 1U] == 'e' || s[j - 1U] == 'E' || s[j - 1U] == 'p' || s[j - 1U] == 'P'))
                {
                    ++j;
                }
                else if (d == '\'' && j + 1U < n &&
                         (std::isalnum(static_cast<unsigned char>(s[j + 1U])) != 0 || s[j + 1U] == '_'))
                {
                    j += 2U;
                }
                else
                {
                    break;
                }
            }
            i = j;
        }
        else if (is_id_start(c))
        {
            size_t j {i + 1U};
            while (j < n && is_id_char(s[j]))
            {
                ++j;
            }
            if (cplusplus && j < n && s[j] == '"' && s[j - 1U] == 'R')
            {
                return false; // a raw string literal: its end is not looked for
            }
            i = j;
        }
        else
        {
            ++i;
        }
    }
    return false; // no closing parenthesis
}

} // namespace cerastes
