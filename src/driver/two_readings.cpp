// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// See two_readings.h.
#include "two_readings.h"

#include "config_macros.h"
#include "pp_reasons.h"
#include "pp_scan.h"
#include "verify_config.h"

#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <sys/stat.h>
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
#include <iterator>
#include <map>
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
    // compare_build alone sets these two: how many tokens stand before this one in its output, and, where it is a token of
    // cerastes's headers, the file that makes it one (mark_header_tokens); else npos
    size_t index {0U};
    size_t owner {static_cast<size_t>(-1)};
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

// A line marker that names a file
struct Marker
{
    size_t tokens {0U};        // how many tokens stand before it
    size_t file {0U};          // into Stream::files
    unsigned long number {0U}; // the line it gives the next one
    unsigned long at {0U};     // the line that the output had reached where it stands
};

struct Stream
{
    std::vector<Token> tokens;
    std::vector<FileEntry> files; // in the order first named
    std::vector<Marker> markers;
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
                // the front end writes a newline of a name as `\n`, a quote and a backslash behind a backslash
                if (l[i] == 'n')
                {
                    name += '\n';
                    continue;
                }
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
                    out.markers.push_back({out.tokens.size(), at, number, line});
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

// ---- the operand of a `noexcept(E)` specifier (record 0011, amendment of 2026-12-28, session 2, (7)) ----

// The tokens after which `noexcept` can only be the operator: a specifier follows the end of a declarator or of what may stand
// behind its parameter list (`)`, `]`, `&`, `&&`, `const`, `mutable`, ...), and none of these.  Closed on this side, so that
// a token that is not known here leaves the word a specifier.
bool precedes_an_operand(std::string_view token)
{
    constexpr std::string_view tokens[] {"(",  ",",  "=",  "{",  ";", "!", "?", ":", "[", "<", "||", "==",
                                         "!=", "<=", ">=", "<<", "+", "-", "*", "/", "%", "^", "|",  "return"};
    return std::find(std::begin(tokens), std::end(tokens), token) != std::end(tokens);
}

// `true`, `false` or an integer literal with no suffix but the language's own
bool is_truth_or_integer_literal(std::string_view token)
{
    if (token == "true" || token == "false")
    {
        return true;
    }
    if (token.empty() || !is_digit(token.front()))
    {
        return false;
    }
    std::string_view digits {"0123456789"};
    size_t i {0U};
    if (token.size() > 1U && token[0U] == '0' && (token[1U] == 'x' || token[1U] == 'X'))
    {
        digits = "0123456789abcdefABCDEF";
        i = 2U;
    }
    else if (token.size() > 1U && token[0U] == '0' && (token[1U] == 'b' || token[1U] == 'B'))
    {
        digits = "01";
        i = 2U;
    }
    const size_t first {i};
    while (i < token.size() && (digits.find(token[i]) != std::string_view::npos || (token[i] == '\'' && i > first)))
    {
        ++i;
    }
    if (i == first)
    {
        return false;
    }
    std::string suffix {token.substr(i)};
    for (char& c : suffix)
    {
        c = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
    }
    constexpr std::string_view suffixes[] {"", "u", "l", "ll", "ul", "ull", "lu", "llu", "z", "uz", "zu"};
    return std::find(std::begin(suffixes), std::end(suffixes), suffix) != std::end(suffixes);
}

// ---- queries of the evaluation mode (record 0020, item 4 of the amendment of 2026-12-26) ------------

// The identifier `name` asks whether it is evaluated while the program is compiled.
bool is_mode_query(std::string_view name)
{
    // a literal with a prefix begins like an identifier
    if (name.find_first_of("\"'") != std::string_view::npos)
    {
        return false;
    }
    // `__is_valid_range` is libc++'s helper; `__valid_range`, `__valid_range_aux`, `__check_singular` and `__can_advance` are
    // libstdc++'s (<debug/helper_functions.h>, <debug/safe_iterator.h>)
    return name.find("constant_evaluated") != std::string_view::npos || name == "__builtin_constant_p" ||
           name == "__builtin_object_size" || name == "__builtin_dynamic_object_size" || name == "__is_valid_range" ||
           name == "__valid_range" || name == "__valid_range_aux" || name == "__check_singular" ||
           name == "__can_advance" || name == "consteval";
}

// The keywords that take the real or the imaginary part of a number (record 0084 C6, question 2034).
bool is_complex_part_word(std::string_view name)
{
    return name == "__real__" || name == "__real" || name == "__imag__" || name == "__imag";
}

// Record 0084 (question 2038): whether the number token `t` is an integer literal that g++ types as signed where the front end
// and Clang take it as unsigned: above 2^63 - 1, without a `u`, and decimal (`__int128` for g++) or with the suffix `z`
// (`long`).  A floating number is none, and neither is a user-defined literal: an integer or imaginary number without a `u`
// ends in letters of `lLzZiIjJ` alone.
bool typed_signed_by_gcc_alone(std::string_view t)
{
    if (t.empty() || !is_digit(t[0]))
    {
        return false;
    }
    const bool hex {t.size() > 1U && t[0] == '0' && (t[1] == 'x' || t[1] == 'X')};
    const bool binary {t.size() > 1U && t[0] == '0' && (t[1] == 'b' || t[1] == 'B')};
    const bool decimal {t[0] != '0'};
    const std::uint64_t base {hex ? 16U : (binary ? 2U : (decimal ? 10U : 8U))};
    std::uint64_t value {0U};
    bool over {false};
    size_t k {hex || binary ? 2U : 0U};
    for (; k < t.size(); ++k)
    {
        const char c {t[k]};
        std::uint64_t digit {0U};
        if (c == '\'')
        {
            continue;
        }
        if (is_digit(c))
        {
            digit = static_cast<std::uint64_t>(c - '0');
        }
        else if (hex && c >= 'a' && c <= 'f')
        {
            digit = static_cast<std::uint64_t>(c - 'a') + 10U;
        }
        else if (hex && c >= 'A' && c <= 'F')
        {
            digit = static_cast<std::uint64_t>(c - 'A') + 10U;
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
    const std::string_view suffix {t.substr(k)};
    return (over || value > static_cast<std::uint64_t>(INT64_MAX)) &&
           suffix.find_first_not_of("lLzZiIjJ") == std::string_view::npos &&
           (decimal || suffix.find_first_of("zZ") != std::string_view::npos);
}

// Whether the pp-number `t` is 9223372036854775808 written in decimal, whatever its separators and suffix.
bool is_smallest_magnitude(std::string_view t)
{
    std::string digits;
    for (const char c : t)
    {
        if (is_digit(c))
        {
            digits += c;
        }
        else if (c != '\'')
        {
            break;
        }
    }
    return digits == "9223372036854775808";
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

// ---- the include lines of an output (record 0011, amendment of 2026-12-28) --------------------------

// One entry into an included file, in the order of the output
struct IncludeEntry
{
    size_t file {0U};        // into Stream::files
    size_t includer {0U};    // into Stream::files
    size_t parent {kNone};   // the includer's own entry, kNone for the primary file's
    unsigned long line {0U}; // the `#include`'s line in the includer (0: not known)
    size_t tokens {0U};      // how many tokens stand before it
};

std::vector<IncludeEntry> include_entries(const Stream& s)
{
    std::vector<IncludeEntry> entries;
    std::vector<std::pair<size_t, size_t>> open; // the file and its entry
    for (const Marker& m : s.markers)
    {
        if (open.empty())
        {
            open.emplace_back(m.file, kNone);
            continue;
        }
        if (m.file == open.back().first)
        {
            continue;
        }
        size_t back {open.size()};
        while (back > 0U && open[back - 1U].first != m.file)
        {
            --back;
        }
        if (back == 0U)
        {
            entries.push_back({m.file, open.back().first, open.back().second, m.at, m.tokens});
            open.emplace_back(m.file, entries.size() - 1U);
        }
        else
        {
            // a return: the includer is named again at the line behind its `#include`
            if (m.number > 1U)
            {
                entries[open[back].second].line = m.number - 1U;
            }
            open.resize(back);
        }
    }
    return entries;
}

// ---- what stands in front of empty braces (record 0084 C7 (v)) ------------------------------------

// The tokens of a reading without its directive lines, and what the braces at one place stand behind.  Each answer is either
// "no type is named there" or a name to ask `names` about.  A name is asked before its surroundings, which count in one place
// alone (`at_name`): telling a declaration from an expression by what stands further back needs a parser, and a walk over
// `<`, `>` and `->` was led astray by a comparison.  What none of the forms explains is refused.
class EmptyBraces
{
public:
    EmptyBraces(const std::vector<Token>& tokens, const BracedNames& names) : t {tokens}, m_names {names} {}

    struct Refusal
    {
        size_t at {0U};
        std::string what;    // what stands in front of the braces
        bool shared {false}; // a name that a variable or member of the program has too
    };

    // Whether the token `i` opens a pair of empty braces.
    bool empty_braces(size_t i) const
    {
        return (is(i, "{") || is(i, "<%")) && (is(i + 1U, "}") || is(i + 1U, "%>"));
    }

    // Nothing where the braces that the token `i` opens are accepted.
    std::optional<Refusal> judge(size_t i) const
    {
        if (i == 0U || head_of_a_class_or_namespace(i))
        {
            return std::nullopt;
        }
        const size_t p {i - 1U};
        if (is(p, ")"))
        {
            return behind_parenthesis(p);
        }
        if (is_pointer_operator(p) || is_qualifier(p))
        {
            size_t k {p};
            while (k > 0U && (is_pointer_operator(k) || is_qualifier(k)))
            {
                --k;
            }
            if (is(k, ")"))
            {
                return behind_parenthesis(k);
            }
            return is_name(k) || is(k, ">") || is(k, ">>") ? at_name(k) : std::nullopt;
        }
        if (is(p, ">") || is(p, ">>"))
        {
            return at_name(p);
        }
        // `final` and `override` behind a function's parameters are no names, unless a type has that name
        if ((is(p, "override") || is(p, "final")) && p > 0U &&
            (is(p - 1U, ")") || is_qualifier(p - 1U) || is_pointer_operator(p - 1U) || is(p - 1U, "noexcept") ||
             is(p - 1U, "override") || is(p - 1U, "final")) &&
            (bits(p) & (braced_name::kClass | braced_name::kClassTemplate | braced_name::kPlainType |
                        braced_name::kOtherType)) == 0U)
        {
            return std::nullopt;
        }
        return is_name(p) ? at_name(p) : std::nullopt;
    }

private:
    bool is(size_t i, std::string_view text) const
    {
        return i < t.size() && t[i].text == text;
    }

    bool is_word(size_t i) const
    {
        // (a name may begin with a universal character name)
        return i < t.size() && (is_id_start(t[i].text[0U]) || t[i].text[0U] == '\\') && t[i].text.back() != '"' &&
               t[i].text.back() != '\'';
    }

    static bool one_of(std::string_view word, const std::set<std::string_view>& words)
    {
        return words.count(word) != 0U;
    }

    static bool fundamental(std::string_view word)
    {
        static const std::set<std::string_view> words {"bool",    "char",    "signed",   "unsigned", "short",
                                                       "int",     "long",    "float",    "double",   "void",
                                                       "wchar_t", "char8_t", "char16_t", "char32_t", "__int128"};
        return one_of(word, words);
    }

    // a keyword, or a word of the compilers' own, that is no name of a type
    static bool keyword(std::string_view word)
    {
        static const std::set<std::string_view> words {
            "alignof",  "and",           "and_eq",     "asm",          "auto",          "bitand",       "bitor",
            "break",    "case",          "catch",      "class",        "co_await",      "co_return",    "co_yield",
            "compl",    "concept",       "const",      "consteval",    "constexpr",     "constinit",    "continue",
            "decltype", "default",       "delete",     "do",           "else",          "enum",         "explicit",
            "export",   "extern",        "false",      "for",          "friend",        "goto",         "if",
            "inline",   "mutable",       "namespace",  "new",          "noexcept",      "not",          "not_eq",
            "nullptr",  "operator",      "or",         "or_eq",        "private",       "protected",    "public",
            "register", "requires",      "return",     "sizeof",       "static",        "struct",       "switch",
            "template", "this",          "throw",      "true",         "try",           "typedef",      "typeid",
            "typename", "union",         "using",      "virtual",      "volatile",      "while",        "xor",
            "xor_eq",   "alignas",       "__alignof",  "__alignof__",  "__extension__", "__real",       "__real__",
            "__imag",   "__imag__",      "__restrict", "__restrict__", "__inline__",    "thread_local", "__thread",
            "typeof",   "typeof_unqual", "__typeof",   "__typeof__"};
        return one_of(word, words);
    }

    bool is_name(size_t i) const
    {
        return is_word(i) && !fundamental(t[i].text) && !keyword(t[i].text);
    }

    static bool reserved(std::string_view word)
    {
        return word.size() > 1U && word[0U] == '_' && (word[1U] == '_' || (word[1U] >= 'A' && word[1U] <= 'Z'));
    }

    // The `braced_name` bits of the name at `i`.
    unsigned bits(size_t i) const
    {
        const auto it {m_names.find(t[i].text)};
        return it == m_names.end() ? 0U : it->second;
    }

    bool is_qualifier(size_t i) const
    {
        return is(i, "const") || is(i, "volatile") || is(i, "__restrict") || is(i, "__restrict__");
    }

    bool is_pointer_operator(size_t i) const
    {
        return is(i, "*") || is(i, "&") || is(i, "&&") || is(i, "bitand") || is(i, "and");
    }

    // A word in front of a declared name, which makes what follows no construction.  A reserved word of the compilers' own
    // may be an operator that needs no parentheses (`__extension__`, `__datasizeof`): it is none.
    bool declaration_word(size_t i) const
    {
        static const std::set<std::string_view> words {
            "auto",     "const",        "volatile", "constexpr",  "constinit",    "static",
            "inline",   "extern",       "mutable",  "virtual",    "friend",       "explicit",
            "register", "thread_local", "__thread", "__restrict", "__restrict__", "__inline__"};
        if (!is_word(i))
        {
            return false;
        }
        const std::string_view word {t[i].text};
        // behind a qualifier a name stands (`T const n{}`), not a placement `new`'s `)`
        if (is_qualifier(i))
        {
            size_t k {i};
            while (k > 0U && is_qualifier(k))
            {
                --k;
            }
            return is_word(k) && (fundamental(t[k].text) || is_name(k));
        }
        return (is_name(i) && !reserved(word)) || fundamental(word) || one_of(word, words);
    }

    // The bracket that the closing one at `i` closes.
    std::optional<size_t> opening(size_t i) const
    {
        size_t depth {0U};
        for (size_t k {i + 1U}; k > 0U; --k)
        {
            if (closes(t, k - 1U))
            {
                ++depth;
            }
            else if (opens(t, k - 1U) && --depth == 0U)
            {
                return k - 1U;
            }
        }
        return std::nullopt;
    }

    // The `<` of the template argument list that the `>` or `>>` at `i` closes, by the tokens alone: what the names in the
    // list are is not asked, for a label or a parameter is in no table (`sizeof &&pair < 5`).  Walking back over whole
    // bracketed groups, each `>` counts up and each `<` down, to the `<` where the count is zero.  Outside brackets the first
    // `>` ends a list, so a less-than can only end the count too early, and then the list's own `<` stands further left in the
    // same statement and bracket: any `<` there means that there is no answer.  The `>` of `operator>` closes no list, so
    // the word `operator` means that too.
    std::optional<size_t> opening_angle(size_t i) const
    {
        long depth {is(i, ">>") ? 2 : 1};
        std::optional<size_t> found;
        for (size_t k {i}; k > 0U;)
        {
            --k;
            if (closes(t, k))
            {
                const std::optional<size_t> o {opening(k)};
                if (!o)
                {
                    return std::nullopt;
                }
                k = *o;
            }
            else if (is(k, ";") || opens(t, k))
            {
                break;
            }
            else if (is(k, "operator"))
            {
                return std::nullopt;
            }
            else if (is(k, "<"))
            {
                if (found)
                {
                    return std::nullopt;
                }
                if (--depth == 0)
                {
                    found = k;
                }
            }
            else if (!found && is(k, ">"))
            {
                ++depth;
            }
            else if (!found && is(k, ">>"))
            {
                depth += 2;
            }
        }
        return found;
    }

    // Whether the braces at `i` are the body of a class, enumeration or namespace without a base clause:
    // `key [attributes] [name] [final]`.  Behind a `:` the last name, and behind template arguments the name in front of
    // them, is judged as a name.
    bool head_of_a_class_or_namespace(size_t i) const
    {
        size_t k {i};
        if (k > 0U && is(k - 1U, "final"))
        {
            --k;
        }
        while (k > 0U)
        {
            --k;
            if (is(k, "class") || is(k, "struct") || is(k, "union") || is(k, "enum") || is(k, "namespace"))
            {
                return true;
            }
            if (is(k, "]") || is(k, ":>"))
            {
                const std::optional<size_t> o {opening(k)};
                if (!o || !(is(*o + 1U, "[") || is(*o + 1U, "<:")))
                {
                    return false;
                }
                k = *o;
            }
            else if (is(k, ")"))
            {
                const std::optional<size_t> o {opening(k)};
                if (!o || *o == 0U ||
                    !(is(*o - 1U, "alignas") || is(*o - 1U, "__attribute__") || is(*o - 1U, "__attribute") ||
                      is(*o - 1U, "__declspec")))
                {
                    return false;
                }
                k = *o - 1U;
            }
            else if (!is_name(k) && !is(k, "::"))
            {
                return false;
            }
        }
        return false;
    }

    // Behind a `)`: the end of a function's, condition's, lambda's or attribute's list, or a builtin with its operand, or a
    // type in parentheses (a compound literal).
    std::optional<Refusal> behind_parenthesis(size_t p) const
    {
        const std::optional<size_t> open {opening(p)};
        if (!open)
        {
            return Refusal {p, "`)`"};
        }
        if (*open == 0U)
        {
            return in_parentheses(*open, p);
        }
        const size_t b {*open - 1U};
        const std::string_view word {t[b].text};
        const bool attribute {word == "__attribute__" || word == "__attribute" || word == "__declspec" ||
                              word == "__asm__" || word == "__asm"};
        const bool builtin {word == "decltype" || word == "typeof" || word == "typeof_unqual" ||
                            (is_word(b) && word.substr(0U, 2U) == "__" && !attribute)};
        if (builtin)
        {
            // a trailing return type is a type that the declaration writes
            if (b > 0U && is(b - 1U, "->"))
            {
                return std::nullopt;
            }
            return Refusal {b, "`" + std::string(word) + "(..)`"};
        }
        if (*open + 1U == p || attribute || word == "if" || word == "while" || word == "for" || word == "switch" ||
            word == "catch" || word == "constexpr" || word == "noexcept" || word == "requires" || word == "alignas" ||
            word == "asm")
        {
            return std::nullopt;
        }
        if (b > 0U && (is(b - 1U, "operator") || (word == ")" && b > 1U && is(b - 1U, "(") && is(b - 2U, "operator"))))
        {
            return std::nullopt;
        }
        if ((is_name(b) && !reserved(word)) || fundamental(word))
        {
            return std::nullopt;
        }
        return in_parentheses(*open, p);
    }

    // `(..){}` with no function's name in front: the last name in the parentheses is judged (`(T){}`, `(int*){}`).
    std::optional<Refusal> in_parentheses(size_t open, size_t close) const
    {
        size_t k {close - 1U};
        while (k > open && (is_pointer_operator(k) || is_qualifier(k)))
        {
            --k;
        }
        if (k > open && is_word(k) && fundamental(t[k].text))
        {
            return std::nullopt;
        }
        if (k > open && (is_name(k) || is(k, ">") || is(k, ">>")))
        {
            return at_name(k);
        }
        return Refusal {close, "`(..)`"};
    }

    // A name, with template arguments where `k` is a `>`, directly in front of the braces (or of their `*`).
    std::optional<Refusal> at_name(size_t k) const
    {
        using namespace braced_name;
        if (is(k, ">") || is(k, ">>"))
        {
            const std::optional<size_t> o {opening_angle(k)};
            if (!o || *o == 0U)
            {
                return Refusal {k, "`>`"};
            }
            const size_t n {*o - 1U};
            const std::string shown {"`" + std::string(t[n].text) + "<..>`"};
            if (!is_name(n))
            {
                return Refusal {k, "`>`"};
            }
            // the `<` is the list's, so a variable or a function of the name does not matter; a type or alias of it does
            if ((bits(n) & kClassTemplate) != 0U && (bits(n) & (kOtherType | kPlainType)) == 0U &&
                !(n > 0U && (is(n - 1U, ".") || is(n - 1U, "->"))))
            {
                return std::nullopt;
            }
            return Refusal {n, shown};
        }
        // the name first: every type of it may stand there, or it names no type and is a variable's or a function's
        const unsigned what {bits(k)};
        if (what != 0U && (what & kOtherType) == 0U)
        {
            return std::nullopt;
        }
        // The one place where the surroundings count: a declarator.  Two words side by side are a declaration, ...
        if (k > 0U && !is(k - 1U, "::") && declaration_word(k - 1U))
        {
            return std::nullopt;
        }
        // ... and `*`, `&` and qualifiers that follow a fundamental type's word declare too
        size_t j {k};
        while (j > 0U && (is_pointer_operator(j - 1U) || is_qualifier(j - 1U)))
        {
            --j;
        }
        if (j < k && j > 0U && is_word(j - 1U) && fundamental(t[j - 1U].text))
        {
            return std::nullopt;
        }
        return Refusal {k, "`" + std::string(t[k].text) + "`", (what & kValue) != 0U};
    }

    const std::vector<Token>& t;
    const BracedNames& m_names;
};

// ---- a template argument list, as written (record 0084 C9) --------------------------------------

// The lists of the reading that the front end keeps nothing of once another naming made the same instance.  `t` is the reading
// without its directive lines, `names` the back end's (verify_config.h).  Every question is answered by the tokens and by what
// all entities of a name are: each argument is parsed by the grammar of C9 (ii), and what does not parse is refused.
class WrittenLists
{
public:
    // (the empty name: the back end saw an entity of the program's in a namespace of the library's, and with it a place
    // where an unqualified name finds the library's)
    WrittenLists(const std::vector<Token>& tokens, const BracedNames& names)
        : t {tokens}, m_names {names}, m_library_open {names.count("") != 0U}
    {}

    struct Refusal
    {
        size_t at {0U}; // the template's name
        std::string what;
    };

    // What the text of the program says about which names an unqualified lookup finds.  `written` says whether the token `i`
    // stands outside the chosen library's files, `program` whether it stands in a verified file.
    void read_text(const std::function<bool(size_t)>& written, const std::function<bool(size_t)>& program)
    {
        read_scopes();
        for (size_t i {0U}; i < t.size(); ++i)
        {
            if (is(i, "using") && written(i))
            {
                read_using(i);
            }
            if (is(i, "namespace") && !is(i - 1U, "using"))
            {
                read_namespace(i, program(i));
            }
        }
    }

    // Marks the parentheses of every `static_assert`, where each compiler judges a list with its own types.
    std::vector<bool> asserted() const
    {
        std::vector<bool> out(t.size(), false);
        for (size_t i {0U}; i + 1U < t.size(); ++i)
        {
            if (is(i, "static_assert") && is(i + 1U, "("))
            {
                const size_t end {group_end(t, i + 1U)};
                for (size_t k {i + 1U}; k < t.size() && k <= end; ++k)
                {
                    out[k] = true;
                }
            }
        }
        return out;
    }

    // Nothing where the `<` at `i` begins no list, or one that the rule accepts.
    std::optional<Refusal> judge(size_t i)
    {
        using namespace written_name;
        if (i == 0U || !is(i, "<") || !is_word(i - 1U))
        {
            return std::nullopt;
        }
        const size_t n {i - 1U};
        const unsigned what {bits(n)};
        constexpr unsigned kNamesList {kTypeTemplate | kOtherTemplate | kExplicitHeader};
        if (is(n - 1U, "operator") || (what & (kNamesList | kExplicitMember)) == 0U)
        {
            return std::nullopt;
        }
        const bool member {is(n - 1U, ".") || is(n - 1U, "->")};
        const bool qualified {is(n - 1U, "::")};
        // (a member template of <cerastes.h> is named through its class only)
        if ((what & kNamesList) == 0U && !member && !qualified && !is(n - 1U, "template"))
        {
            return std::nullopt;
        }
        const bool found {(what & kFindable) != 0U || found_by_text(n, kStdTemplate)};
        // (a member template that a `.` names is judged where a list is written on the header's of that name)
        if (member ? (what & (kExplicitHeader | kExplicitMember)) == 0U
                   : !(qualified || is(n - 1U, "template") || found))
        {
            return std::nullopt;
        }
        if (!closes_somewhere(i))
        {
            return std::nullopt;
        }
        // `C::name <` where every `C` is a class of the program names a member of it
        if (qualified && n > 1U && is_word(n - 2U) && (bits(n - 2U) & kVerifiedClass) != 0U &&
            (bits(n - 2U) & kOtherEntity) == 0U)
        {
            return std::nullopt;
        }
        if ((what & kExplicitHeader) != 0U)
        {
            return Refusal {n, "a template argument list on `" + std::string(t[n].text) +
                                   "` of <cerastes.h>, of which the front end keeps the instance alone (write the call "
                                   "without the list; record 0084 C9)"};
        }
        m_k = i;
        m_half = false;
        m_local = i >= m_locals.size() || m_locals[i];
        if (list())
        {
            return std::nullopt;
        }
        return Refusal {
            n, "a template argument that is computed: the front end keeps only what the first naming of "
               "the same type wrote (" +
                   (m_k < t.size() ? shown(t, m_k) + " in the list of `" : std::string("no end of the list of `")) +
                   std::string(t[n].text) + "`; record 0084 C9)"};
    }

private:
    bool is(size_t i, std::string_view text) const
    {
        return i < t.size() && t[i].text == text;
    }

    bool is_word(size_t i) const
    {
        return i < t.size() && (is_id_start(t[i].text[0U]) || t[i].text[0U] == '\\') && t[i].text.back() != '"' &&
               t[i].text.back() != '\'';
    }

    unsigned bits(size_t i) const
    {
        const auto it {m_names.find(t[i].text)};
        return it == m_names.end() ? 0U : it->second;
    }

    // Record 0084 C9 (ii): whether a local variable or a parameter can be seen at each token.  None can where no bracket
    // is open but the braces of namespaces and of `extern "C"` and no `(` was read since the declaration began.
    void read_scopes()
    {
        m_locals.assign(t.size(), true);
        std::vector<bool> open; // of every open bracket: whether it is such a brace
        size_t others {0U};
        bool parameters {false};
        for (size_t i {0U}; i < t.size(); ++i)
        {
            m_locals[i] = others > 0U || parameters;
            if (opener(i))
            {
                open.push_back(namespace_brace(i));
                parameters = !open.back() && (parameters || (others == 0U && is(i, "(")));
                others += open.back() ? 0U : 1U;
            }
            else if (closer(i) && !open.empty())
            {
                others -= open.back() ? 0U : 1U;
                open.pop_back();
                // (a `}` ends a declaration where one can follow it, not before a member initializer's `,`, a body's
                // `{` or the `>` of a list that holds braces)
                parameters =
                    parameters && !((is(i, "}") || is(i, "%>")) && others == 0U && declaration_follows(i + 1U));
            }
            else if (others == 0U && is(i, ";"))
            {
                parameters = false;
            }
        }
    }

    // (a word that stands for a binary operator continues an expression; `[[` begins an attribute, one `[` a subscript; no
    // `}` of an expression has `::` behind it)
    bool declaration_follows(size_t i) const
    {
        static constexpr std::string_view kOperators[] {"and", "and_eq", "bitand", "bitor", "not_eq",
                                                        "or",  "or_eq",  "xor",    "xor_eq"};
        const bool word {is_word(i) &&
                         std::find(std::begin(kOperators), std::end(kOperators), t[i].text) == std::end(kOperators)};
        return i >= t.size() || word || is(i, "}") || is(i, "%>") || is(i, ";") || is(i, "::") ||
               (is(i, "[") && is(i + 1U, "["));
    }

    // Whether the `{` at `i` is surely that of a namespace or of a linkage block.
    bool namespace_brace(size_t i) const
    {
        if (!is(i, "{"))
        {
            return false;
        }
        size_t k {i};
        while (k > 0U && (is_word(k - 1U) || is(k - 1U, "::")) && !is(k - 1U, "namespace"))
        {
            --k;
        }
        const bool linkage {i >= 2U && (is(i - 1U, "\"C\"") || is(i - 1U, "\"C++\"")) && is(i - 2U, "extern")};
        return linkage || (k > 0U && is(k - 1U, "namespace"));
    }

    // `namespace ..`: every word up to the `{`, `=` or `;` is read, whatever stands between (`namespace [[]] std`).  One
    // that opens a library's namespace in a verified file lets its names be found there; the words before a `=` are an
    // alias's own.
    void read_namespace(size_t i, bool program)
    {
        std::vector<std::string_view> words;
        size_t depth {0U};
        size_t k {i + 1U};
        for (; k < t.size() && !(depth == 0U && (is(k, "{") || is(k, "<%") || is(k, "=") || is(k, ";"))); ++k)
        {
            if (is(k, "(") || is(k, "[") || is(k, "<:"))
            {
                ++depth;
            }
            else if ((is(k, ")") || is(k, "]") || is(k, ":>")) && depth > 0U)
            {
                --depth;
            }
            else if (is_word(k))
            {
                words.push_back(t[k].text);
            }
        }
        if (is(k, "="))
        {
            m_aliases.insert(words.begin(), words.end());
        }
        else if (program)
        {
            for (const std::string_view w : words)
            {
                const auto it {m_names.find(w)};
                m_library_open =
                    m_library_open || (it != m_names.end() && (it->second & written_name::kLibraryNamespace) != 0U);
            }
        }
    }

    // What a using-directive for the namespace at `j` lets an unqualified name find: `std` and `cerastes` what these have,
    // a namespace of the program's alone nothing that its own declarations do not say, and any other everything.
    void read_directive(size_t j)
    {
        std::vector<size_t> words;
        if (is(j, "::"))
        {
            ++j;
        }
        while (is_word(j))
        {
            words.push_back(j);
            if (!is(j + 1U, "::"))
            {
                ++j;
                break;
            }
            j += 2U;
        }
        const bool whole {!words.empty() && is(j, ";") &&
                          std::none_of(words.begin(), words.end(),
                                       [&](size_t w)
                                       {
                                           return m_aliases.count(t[w].text) != 0U;
                                       })};
        if (whole && words.size() == 1U && is(words.front(), "std"))
        {
            m_std = true;
            return;
        }
        if (whole && words.size() == 1U && is(words.front(), "cerastes"))
        {
            m_cerastes = true;
            return;
        }
        const bool own {
            whole && std::all_of(words.begin(), words.end(),
                                 [&](size_t w)
                                 {
                                     return (bits(w) & (written_name::kNamespace | written_name::kLibraryNamespace)) ==
                                            written_name::kNamespace;
                                 })};
        m_every = m_every || !own;
    }

    // `using namespace ..;` as above; `using a::b, c::d;` makes the names that end its parts findable, and `using enum` the
    // enumerators of an enumeration.
    void read_using(size_t i)
    {
        if (is(i + 1U, "namespace"))
        {
            read_directive(i + 2U);
            return;
        }
        m_every_constant = m_every_constant || is(i + 1U, "enum");
        // (twice, so that neither reading takes a word from the other)
        read_used(i, false);
        read_used(i, true);
    }

    // The words of the using-declaration at `i`, which a `;` ends; an alias declares a name of its own.  With `brackets` a
    // `;`, `=` and `,` inside them end and part nothing, as in `decltype(f(C{.k = 1}))::x, a::b`, and a `=` behind a `::`
    // or a `<` is no alias's.
    void read_used(size_t i, bool brackets)
    {
        std::string_view last;
        std::vector<std::string_view> words; // every one, since an attribute can stand behind the name
        size_t depth {0U};
        bool no_alias {false};
        for (size_t k {i + 1U}; k < t.size() && !(depth == 0U && is(k, ";")); ++k)
        {
            if (brackets && opener(k))
            {
                ++depth;
            }
            else if (brackets && closer(k) && depth > 0U)
            {
                --depth;
            }
            no_alias = no_alias || (brackets && depth == 0U && (is(k, "::") || is(k, "<")));
            if (depth == 0U && is(k, "=") && !no_alias)
            {
                return;
            }
            if (depth == 0U && is(k, ","))
            {
                m_declared.insert(last);
            }
            else if (is_word(k))
            {
                last = t[k].text;
                words.push_back(last);
            }
        }
        m_declared.insert(last);
        m_used.insert(words.begin(), words.end());
    }

    // Whether what the text says lets the name at `n` be found unqualified; `in_std` is the bit that `using namespace std`
    // asks for.
    bool found_by_text(size_t n, unsigned in_std) const
    {
        return m_every || m_library_open || m_declared.count(t[n].text) != 0U || (m_std && (bits(n) & in_std) != 0U) ||
               (m_cerastes && (bits(n) & written_name::kCerastesName) != 0U);
    }

    bool opener(size_t i) const
    {
        return is(i, "(") || is(i, "[") || is(i, "{") || is(i, "<:") || is(i, "<%");
    }

    bool closer(size_t i) const
    {
        return is(i, ")") || is(i, "]") || is(i, "}") || is(i, ":>") || is(i, "%>");
    }

    // Whether a token that begins with `>` stands behind the `<` at `i` before the `;` or the bracket that ends its group.
    // Without one the `<` is a comparison.  Counting the `<` between would be led astray by one in parentheses.
    bool closes_somewhere(size_t i) const
    {
        size_t depth {0U};
        for (size_t k {i + 1U}; k < t.size(); ++k)
        {
            if (opener(k))
            {
                ++depth;
            }
            else if (closer(k))
            {
                if (depth == 0U)
                {
                    break;
                }
                --depth;
            }
            else if (depth == 0U && is(k, ";"))
            {
                break;
            }
            else if (depth == 0U && t[k].text[0U] == '>')
            {
                return true;
            }
        }
        return false;
    }

    // ---- C9 (ii), the grammar: one function a rule.  Each reads from `m_k` and says whether what it read is of its form;
    // where not, `m_k` stands at the token that does not fit.

    bool take(std::string_view text)
    {
        if (!is(m_k, text))
        {
            return false;
        }
        ++m_k;
        return true;
    }

    // The `>` that ends a list; a `>>` ends two.
    bool close()
    {
        if (take(">"))
        {
            return true;
        }
        if (!is(m_k, ">>"))
        {
            return false;
        }
        m_half = !m_half;
        if (!m_half)
        {
            ++m_k;
        }
        return true;
    }

    // list: `<` [ argument { `,` argument } ] `>`
    bool list()
    {
        ++m_k;
        if (close())
        {
            return true;
        }
        while (argument())
        {
            if (!take(","))
            {
                return close();
            }
        }
        return false;
    }

    // argument: an integer literal, `true`, `false`, or a type
    bool argument()
    {
        if (m_k < t.size() && is_truth_or_integer_literal(t[m_k].text))
        {
            ++m_k;
            return true;
        }
        Declarator d;
        return type(d, /*parameter=*/false);
    }

    // What a declarator was, for what may stand behind it
    struct Declarator
    {
        bool composite {false}; // a group, a bound or a parameter list
    };

    // type: { `const` | `volatile` } among the words of a fundamental type or one name, then a declarator without a name
    bool type(Declarator& d, bool parameter)
    {
        bool fundamental {false};
        bool named {false};
        while (true)
        {
            if (take("const") || take("volatile"))
            {
                continue;
            }
            if (!named && is_fundamental(m_k))
            {
                fundamental = true;
                ++m_k;
                continue;
            }
            if (!named && !fundamental && (is_word(m_k) || is(m_k, "::")) && !is(m_k, "noexcept"))
            {
                if (!name(parameter))
                {
                    return false;
                }
                named = true;
                continue;
            }
            break;
        }
        return (named || fundamental) && declarator(d);
    }

    static bool is_one_of(std::string_view word, const std::set<std::string_view>& words)
    {
        return words.count(word) != 0U;
    }

    bool is_fundamental(size_t i) const
    {
        static const std::set<std::string_view> words {"bool",    "char",    "signed",   "unsigned", "short",
                                                       "int",     "long",    "float",    "double",   "void",
                                                       "wchar_t", "char8_t", "char16_t", "char32_t", "__int128"};
        return i < t.size() && is_one_of(t[i].text, words);
    }

    // a word that names no parameter
    bool is_keyword(size_t i) const
    {
        static const std::set<std::string_view> words {
            "const",    "volatile", "noexcept", "__restrict", "__restrict__", "struct",   "class",    "union",   "enum",
            "typename", "sizeof",   "alignof",  "decltype",   "new",          "delete",   "throw",    "typeid",  "true",
            "false",    "nullptr",  "this",     "and",        "or",           "not",      "bitand",   "bitor",   "xor",
            "compl",    "and_eq",   "or_eq",    "xor_eq",     "not_eq",       "operator", "requires", "template"};
        return is_one_of(t[i].text, words);
    }

    // What stands in front of a part of a name: nothing, the leading `::`, namespaces alone (which may be the program's,
    // the library's, or both), or something whose members the text does not tell (a class, an instance, a typedef).
    struct Qualifier
    {
        enum class Kind
        {
            None,
            Global,
            Namespace,
            Member
        };
        Kind kind {Kind::None};
        bool program {false};
        bool library {false};
        bool std_namespace {false}; // the namespace is `std` itself
    };

    Qualifier qualifier_of(size_t n, bool templated, const Qualifier& before) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        if (templated || before.kind == Qualifier::Kind::Member || (what & kNamespace) == 0U ||
            (what & (kAcceptedType | kOtherType | kVerifiedClass)) != 0U)
        {
            return Qualifier {Qualifier::Kind::Member};
        }
        const bool std_namespace {before.kind != Qualifier::Kind::Namespace && is(n, "std") &&
                                  m_aliases.count("std") == 0U};
        return Qualifier {Qualifier::Kind::Namespace, (what & kProgramNamespace) != 0U,
                          (what & kLibraryNamespace) != 0U, std_namespace};
    }

    // name: [ `struct` | `class` | `union` | `enum` | `typename` ] [ `::` ] part { `::` part }, a part being a word with or
    // without a list; the parts before the last are namespaces or types.  Behind an instance only a member that hands on
    // what it was given.
    bool name(bool parameter)
    {
        const bool elaborated {take("struct") || take("class") || take("union") || take("enum")};
        if (!elaborated)
        {
            take("typename");
        }
        Qualifier q {take("::") ? Qualifier {Qualifier::Kind::Global} : Qualifier {}};
        bool instance {false};
        while (true)
        {
            if (!is_word(m_k))
            {
                return false;
            }
            const size_t n {m_k++};
            if (instance && !written_name::handed_on(t[n].text))
            {
                m_k = n;
                return false;
            }
            const bool templated {is(m_k, "<")};
            if (templated)
            {
                if (!template_named(n, q))
                {
                    m_k = n;
                    return false;
                }
                if (!list())
                {
                    return false;
                }
                instance = true;
            }
            if (is(m_k, "::") && is_word(m_k + 1U))
            {
                if (!templated)
                {
                    if (!qualifies(n))
                    {
                        m_k = n;
                        return false;
                    }
                    instance = instance || (bits(n) & written_name::kInstanceName) != 0U;
                }
                q = qualifier_of(n, templated, q);
                ++m_k;
                continue;
            }
            if (!templated && !type_named(n, q, elaborated, parameter))
            {
                m_k = n;
                return false;
            }
            return true;
        }
    }

    // Whether a value of the program's of the name at `n` can be what this naming finds.
    bool program_value(size_t n, const Qualifier& q) const
    {
        // (no `::` finds a local or a parameter)
        return ((bits(n) & written_name::kProgramValue) != 0U &&
                (q.kind != Qualifier::Kind::Namespace || q.program || m_library_open)) ||
               ((bits(n) & written_name::kProgramLocal) != 0U && q.kind == Qualifier::Kind::None && m_local) ||
               // (without `::` found in the enumeration's braces, which count as a local's do, and behind a `using`)
               ((bits(n) & written_name::kScopedEnumerator) != 0U &&
                (q.kind != Qualifier::Kind::None || m_local || m_every_constant || m_used.count(t[n].text) != 0U));
    }

    // Whether the name at `n` can be a value behind `q`: a program's, or one of the library's where this naming can reach
    // it, a member behind a class alone, any other behind `::` or where an unqualified name finds it.
    bool value_named(size_t n, const Qualifier& q) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        if (program_value(n, q))
        {
            return true;
        }
        if (q.kind == Qualifier::Kind::Member)
        {
            return (what & (kConstant | kLibraryMember | kMemberFunction)) != 0U;
        }
        // (a `using` brings an enumeration's constants to where no class is written)
        if ((what & kLibraryMember) != 0U && (m_every_constant || m_used.count(t[n].text) != 0U) &&
            q.kind == Qualifier::Kind::None)
        {
            return true;
        }
        return (what & kConstant) != 0U &&
               ((q.kind == Qualifier::Kind::Namespace && q.library) || (what & kGlobalConstant) != 0U ||
                m_every_constant || found_by_text(n, kStdConstant));
    }

    // Whether the name at `n` is a type wherever it stands for one.  A function's name hides the type's: in a parameter, or
    // with `(` behind, the text would be a value.
    bool type_named(size_t n, const Qualifier& q, bool elaborated, bool parameter) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        const bool type {(what & kAcceptedType) != 0U && (what & kOtherType) == 0U};
        return type && (elaborated || (!value_named(n, q) && !((parameter || is(m_k, "(")) && function_hides(n))));
    }

    // Whether a function of the name at `n` can be what the name finds.  Behind `std::` or `cerastes::` only one of that
    // namespace; unqualified, one of the program's or of no namespace, and one of another namespace where the text lets it
    // be found.
    bool function_hides(size_t n) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        if ((what & kFunctionName) == 0U)
        {
            return false;
        }
        const bool qualified {is(n - 1U, "::")};
        if (qualified && n > 1U && is(n - 2U, "std"))
        {
            return (what & kStdFunction) != 0U;
        }
        if (qualified && n > 1U && is(n - 2U, "cerastes"))
        {
            return (what & kCerastesFunction) != 0U;
        }
        return (what & kGlobalFunction) != 0U || qualified || m_every || m_library_open ||
               m_declared.count(t[n].text) != 0U || (m_std && (what & kStdFunction) != 0U) ||
               (m_cerastes && (what & kCerastesFunction) != 0U);
    }

    bool qualifies(size_t n) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        return (what & kOtherType) == 0U && (what & (kAcceptedType | kNamespace)) != 0U;
    }

    // Whether an alias template of the name at `n` can be what this naming finds: `std::name` one of `std`'s, an
    // unqualified name one of the program's or of no namespace, or one of a namespace that the text lets it be found in.
    bool alias_named(size_t n, const Qualifier& q) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        if ((what & kAliasTemplate) == 0U)
        {
            return false;
        }
        const auto std_has {[&]
                            {
                                const auto it {m_names.find("std::" + std::string(t[n].text))};
                                return it != m_names.end() && (it->second & kAliasTemplate) != 0U;
                            }};
        if (q.kind == Qualifier::Kind::None)
        {
            return m_every || m_library_open || m_declared.count(t[n].text) != 0U ||
                   (what & (kProgramAlias | kFindable)) != 0U || (m_std && std_has()) ||
                   (m_cerastes && (what & kCerastesName) != 0U);
        }
        return !q.std_namespace || m_library_open || std_has();
    }

    // Whether the name at `n` with the list behind it is a class template that a list may hold: no alias template, no
    // trait.  A library's constant of the name, `std::partial_ordering::greater`, does not stand where a list follows;
    // where a class qualifies it (`std::numeric_limits<T>::is_signed < ..`, `X<T>::name<..>()`) or a literal follows
    // (`std::less < 0`) the `<` is no list of it.
    bool template_named(size_t n, const Qualifier& q) const
    {
        using namespace written_name;
        const unsigned what {bits(n)};
        if ((what & kTypeTemplate) == 0U || (what & kTraitTemplate) != 0U || refused_template(t[n].text) ||
            alias_named(n, q) || program_value(n, q))
        {
            return false;
        }
        const bool member {q.kind == Qualifier::Kind::Member};
        if ((what & (kConstant | kLibraryMember)) == 0U && !(member && (what & kMemberFunction) != 0U))
        {
            return true;
        }
        const bool literal {n + 2U < t.size() && is_truth_or_integer_literal(t[n + 2U].text)};
        return !literal && !member;
    }

    // `C::*`, the class of a pointer to member; reads nothing where there is none
    bool member_pointer()
    {
        const size_t at {m_k};
        const bool half {m_half};
        Qualifier q {take("::") ? Qualifier {Qualifier::Kind::Global} : Qualifier {}};
        bool instance {false};
        while (is_word(m_k))
        {
            const size_t n {m_k++};
            if (instance && !written_name::handed_on(t[n].text))
            {
                break;
            }
            const bool templated {is(m_k, "<")};
            if (templated && !(template_named(n, q) && list()))
            {
                break;
            }
            instance = instance || templated;
            if (!is(m_k, "::"))
            {
                break;
            }
            if (is(m_k + 1U, "*"))
            {
                if (!templated && !type_named(n, q, /*elaborated=*/false, /*parameter=*/false))
                {
                    break;
                }
                m_k += 2U;
                return true;
            }
            if (!templated)
            {
                if (!qualifies(n))
                {
                    break;
                }
                instance = instance || (bits(n) & written_name::kInstanceName) != 0U;
            }
            q = qualifier_of(n, templated, q);
            ++m_k;
        }
        m_k = at;
        m_half = half;
        return false;
    }

    void pointer_qualifiers()
    {
        while (take("const") || take("volatile") || take("__restrict") || take("__restrict__"))
        {
        }
    }

    // declarator: { `*` | `C::*` } [ `&` | `&&` ] [ `(` declarator `)` ] { `[` [ integer ] `]` | parameters }, the group
    // beginning with `*`, `&`, `&&` or `C::*`, and at most one parameter list
    bool declarator(Declarator& d)
    {
        while (take("*") || member_pointer())
        {
            pointer_qualifiers();
        }
        if (!take("&"))
        {
            take("&&");
        }
        if (is(m_k, "("))
        {
            ++m_k;
            const size_t inner {m_k};
            const bool half {m_half};
            const bool pointer {is(m_k, "*") || is(m_k, "&") || is(m_k, "&&") || member_pointer()};
            m_k = inner;
            m_half = half;
            if (pointer)
            {
                Declarator grouped;
                if (!declarator(grouped) || !take(")"))
                {
                    return false;
                }
                d.composite = true;
            }
            else
            {
                --m_k;
            }
        }
        bool parameters {false};
        while (true)
        {
            if (take("[") || take("<:"))
            {
                if (m_k < t.size() && is_digit(t[m_k].text[0U]) && is_truth_or_integer_literal(t[m_k].text))
                {
                    ++m_k;
                }
                if (!take("]") && !take(":>"))
                {
                    return false;
                }
            }
            else if (!parameters && take("("))
            {
                if (!parameter_list())
                {
                    return false;
                }
                parameters = true;
                while (take("const") || take("volatile") || take("&") || take("&&") ||
                       (!is(m_k + 1U, "(") && take("noexcept")))
                {
                }
            }
            else
            {
                return true;
            }
            d.composite = true;
        }
    }

    // parameters, behind `(`: [ parameter { `,` parameter } ] [ [ `,` ] `...` ] `)`, a parameter being a type with a name
    // behind it or none
    bool parameter_list()
    {
        if (take(")"))
        {
            return true;
        }
        while (true)
        {
            if (take("..."))
            {
                return take(")");
            }
            Declarator d;
            if (!type(d, /*parameter=*/true))
            {
                return false;
            }
            // (a name stands behind the type only, not behind a declarator that would hold it)
            if (!d.composite && is_word(m_k) && !is_keyword(m_k))
            {
                ++m_k;
            }
            if (take("..."))
            {
                return take(")");
            }
            if (take(")"))
            {
                return true;
            }
            if (!take(","))
            {
                return false;
            }
        }
    }

    const std::vector<Token>& t;
    const BracedNames& m_names;
    std::set<std::string_view> m_declared; // names of using-declarations
    std::set<std::string_view> m_aliases;  // names of namespace aliases
    bool m_std {false};                    // `using namespace std;`
    bool m_cerastes {false};               // `using namespace cerastes;`
    bool m_every {false};                  // a using-directive of another namespace
    bool m_every_constant {false};         // `using enum`
    std::set<std::string_view> m_used;     // the words of every using-declaration
    bool m_library_open;
    std::vector<bool> m_locals; // of every token: whether a local or a parameter can be seen there
    bool m_local {true};        // that of the list that is read
    size_t m_k {0U};            // where the grammar reads
    bool m_half {false};        // the first `>` of the `>>` at `m_k` is taken
};

// The column in `line` of the one `name` that braces or template arguments follow.
size_t column_before_braces(const std::string& line, const std::string& name)
{
    size_t found {std::string::npos};
    size_t count {0U};
    for (size_t at {line.find(name)}; at != std::string::npos && !name.empty(); at = line.find(name, at + 1U))
    {
        const size_t next {line.find_first_not_of(" \t", at + name.size())};
        if ((at == 0U || !(is_id_start(line[at - 1U]) || (line[at - 1U] >= '0' && line[at - 1U] <= '9'))) &&
            next != std::string::npos && (line[next] == '{' || line[next] == '<' || line[next] == '*'))
        {
            found = at;
            ++count;
        }
    }
    return count == 1U ? found : std::string::npos;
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
    auto add = [&](size_t at, std::string what, bool ambiguous_text = false)
    {
        if (lines.emplace(s.files[t[at].file].name, t[at].line).second)
        {
            found.push_back(at_token(s, t[at], std::move(what)));
            found.back().ambiguous_text = ambiguous_text;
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
        // Record 0084 C6 (question 2034): over an operand that is not complex the front end drops the word and hands the operand on
        // as it stands, so that a type taken from `__real__ x` is the operand's there; for GCC and Clang it is no plain name.
        else if (is_identifier(t, i) && is_complex_part_word(t[i].text) && !in_system_file(t[i].file))
        {
            add(i,
                "the keyword `" + std::string(t[i].text) +
                    "`: over an operand that is not complex the front end drops the word, and for GCC and Clang `__real__ x` "
                    "is no plain name (`decltype(__real__ x)` is a reference there): write what is meant without it "
                    "(record 0084)");
        }
        // Record 0084 (question 2038): the text behind the macro expansion, so that a literal that a macro writes is seen and
        // one that a macro gives its `u` is not; what no compiler evaluates is not in it
        else if (cplusplus && !t[i].directive && typed_signed_by_gcc_alone(t[i].text) && !in_system_file(t[i].file))
        {
            // behind a `-` it is the usual spelling of the smallest `long long`, where a `u` would change the value
            add(i,
                "the integer literal `" + std::string(t[i].text) +
                    "` above 9223372036854775807 without a `u`, which g++ types as signed (`__int128`, or `long` with a "
                    "`z`) and the front end and Clang as unsigned: " +
                    (i > 0U && is_token(t, i - 1U, "-") && is_smallest_magnitude(t[i].text)
                         ? "write `-9223372036854775807 - 1` or `LLONG_MIN`"
                         : "write a `u` behind it, in the definition where a macro writes it"),
                true);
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

std::vector<ReadingDifference> computed_noexcept_findings(const std::string& annotated,
                                                          const std::function<bool(const std::string&)>& system_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(annotated, true, s, line, file))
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
    // the next token that is no `#` line, else t.size()
    auto next = [&](size_t i)
    {
        for (++i; i < t.size() && t[i].directive; ++i)
        {
        }
        return i;
    };
    size_t before {kNone};
    for (size_t i {0U}; i < t.size(); i = next(i))
    {
        const size_t previous {before};
        before = i;
        if (!is_token(t, i, "noexcept") || in_system_file(t[i].file))
        {
            continue;
        }
        size_t j {next(i)};
        if (!is_token(t, j, "(") || (previous != kNone && precedes_an_operand(t[previous].text)))
        {
            continue;
        }
        size_t depth {0U};
        for (; is_token(t, j, "("); j = next(j))
        {
            ++depth;
        }
        bool literal {j < t.size() && is_truth_or_integer_literal(t[j].text)};
        for (; literal && depth > 0U; --depth)
        {
            j = next(j);
            literal = is_token(t, j, ")");
        }
        if (!literal && lines.emplace(s.files[t[i].file].name, t[i].line).second)
        {
            found.push_back(at_token(
                s, t[i],
                "a `noexcept(E)` specifier with an operand that is not a literal (the front end's value of E is part of the "
                "function's type, and a compiler can compute another one; write `noexcept`, `noexcept(true)` or "
                "`noexcept(false)`)"));
        }
    }
    return found;
}

// ---- functions with the GNU attribute `noreturn` (record 0011, amendment of 2026-12-28, session 2, (8)) ----

// Whether `word`, followed by `(`, introduces an operand that the front end may drop, so that the back end sees no mention in it:
// `decltype`, `sizeof`, `noexcept`, `typeid` and their kin, `__builtin_constant_p`, and the front end's trait builtins (the
// keywords of third_party/edg/src/fe_init.c and the `type_transform_names` of symbol_tbl.c)
bool drops_operand(std::string_view word)
{
    constexpr std::string_view words[] {"decltype",
                                        "__decltype",
                                        "typeof",
                                        "__typeof__",
                                        "__typeof",
                                        "typeof_unqual",
                                        "sizeof",
                                        "alignof",
                                        "_Alignof",
                                        "__alignof__",
                                        "__alignof",
                                        "noexcept",
                                        "typeid",
                                        "__underlying_type",
                                        "__array_rank",
                                        "__array_extent",
                                        "__decay",
                                        "__make_signed",
                                        "__make_unsigned",
                                        "__bases",
                                        "__direct_bases",
                                        "__integer_pack",
                                        "__datasizeof",
                                        "__edg_is_deducible",
                                        "__builtin_types_compatible_p",
                                        "__builtin_has_attribute",
                                        "__builtin_constant_p"};
    constexpr std::string_view stems[] {"__is_", "__has_", "__reference_", "__builtin_is_", "__remove_", "__add_"};
    return std::find(std::begin(words), std::end(words), word) != std::end(words) ||
           std::any_of(std::begin(stems), std::end(stems),
                       [word](std::string_view stem)
                       {
                           return word.substr(0U, stem.size()) == stem;
                       });
}

std::vector<ReadingDifference> optimized_call_findings(const std::string& erased, const std::set<std::string>& names,
                                                       bool cplusplus,
                                                       const std::function<bool(const std::string&)>& system_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(erased, cplusplus, s, line, file))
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
    for (size_t i {0U}; i < t.size(); ++i)
    {
        const std::string name {t[i].text};
        if (t[i].directive || names.count(name) == 0U || in_system_file(t[i].file))
        {
            continue;
        }
        size_t j {i + 1U};
        while (j < t.size() && t[j].directive)
        {
            ++j;
        }
        if (j >= t.size() || t[j].text != "(" || !lines.insert({s.files[t[i].file].name, t[i].line}).second)
        {
            continue;
        }
        ReadingDifference d;
        d.file = s.files[t[i].file].name;
        d.line = t[i].line;
        d.token = name;
        d.what = optimized_call_what(name);
        found.push_back(std::move(d));
    }
    return found;
}

std::vector<ReadingDifference> formed_name_findings(const std::string& reading,
                                                    const std::map<std::string, std::string>& names, bool cplusplus,
                                                    const std::function<bool(const std::string&)>& system_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(reading, cplusplus, s, line, file))
    {
        ReadingDifference d;
        d.file = s.files[file].name;
        d.line = line;
        d.what = "text that cannot be split into tokens";
        found.push_back(std::move(d));
        return found;
    }
    SystemFiles in_system_file {s, system_file};
    std::set<std::pair<std::string, unsigned long>> lines;
    for (const Token& token : s.tokens)
    {
        const auto named {names.find(std::string {token.text})};
        if (token.directive || named == names.end() || in_system_file(token.file) ||
            !lines.insert({s.files[token.file].name, token.line}).second)
        {
            continue;
        }
        ReadingDifference d;
        d.file = s.files[token.file].name;
        d.line = token.line;
        d.token = named->first;
        d.what = named->second;
        found.push_back(std::move(d));
    }
    return found;
}

std::vector<ReadingDifference> noreturn_findings(const std::string& erased,
                                                 const std::function<bool(const std::string&)>& system_file,
                                                 const NoreturnFacts& facts)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long bad_line {0U};
    size_t bad_file {0U};
    if (!tokenize(erased, true, s, bad_line, bad_file))
    {
        ReadingDifference d;
        d.file = s.files[bad_file].name;
        d.line = bad_line;
        d.what = "text that cannot be split into tokens";
        found.push_back(std::move(d));
        return found;
    }
    SystemFiles in_system_file {s, system_file};
    // the tokens without the `#` lines
    std::vector<Token> t;
    for (const Token& token : s.tokens)
    {
        if (!token.directive)
        {
            t.push_back(token);
        }
    }
    auto is = [&](size_t i, std::string_view text)
    {
        return i < t.size() && t[i].text == text;
    };
    auto is_word = [&](size_t i)
    {
        return i < t.size() && is_id_start(t[i].text[0U]);
    };
    auto opens = [&](size_t i)
    {
        return is(i, "(") || is(i, "[") || is(i, "{") || is(i, "<:") || is(i, "<%");
    };
    // the token that closes the bracket at `i`; the last token where none does
    auto close_of = [&](size_t i)
    {
        size_t depth {0U};
        for (size_t k {i}; k < t.size(); ++k)
        {
            if (opens(k))
            {
                ++depth;
            }
            else if ((is(k, ")") || is(k, "]") || is(k, "}") || is(k, ":>") || is(k, "%>")) && --depth == 0U)
            {
                return k;
            }
        }
        return t.size() - 1U;
    };
    // Whether the `<` at `i` may open a template argument list: behind a name or `template`, or behind an operator's name (not
    // the `<` of `operator<` itself)
    auto may_open = [&](size_t i)
    {
        return i > 0U && ((is_word(i - 1U) && !is(i - 1U, "operator")) || (i > 1U && is(i - 2U, "operator")) ||
                          (i > 2U && is(i - 3U, "operator")));
    };
    // Where the list that the `<` at `i` may open ends: the `>` or `>>` that matches it, the groups within passed over whole.
    // A `<` within that is a comparison leaves it unmatched: then the last `>` or `>>` of the group that holds the `<`, before
    // that group's next `;`.  0 where there is none, and the `<` is a comparison.
    auto angle_of = [&](size_t i)
    {
        int depth {1};
        size_t last {0U};
        for (size_t k {i + 1U}; k < t.size(); ++k)
        {
            if (opens(k))
            {
                k = close_of(k);
            }
            else if (is(k, ")") || is(k, "]") || is(k, "}") || is(k, ":>") || is(k, "%>") || is(k, ";"))
            {
                break;
            }
            // (a token behind `operator` is the operator's name)
            else if (is(k - 1U, "operator"))
            {
                continue;
            }
            else if (is(k, "<") && (may_open(k) || is(k - 1U, "]")))
            {
                ++depth;
            }
            else if (is(k, ">") || is(k, ">>"))
            {
                last = k;
                depth -= is(k, ">") ? 1 : 2;
                if (depth <= 0)
                {
                    break;
                }
            }
        }
        return last;
    };
    auto operator_word = [](std::string_view w)
    {
        constexpr std::string_view words[] {"and",    "or",    "bitand", "bitor", "xor",
                                            "and_eq", "or_eq", "xor_eq", "not_eq"};
        return std::find(std::begin(words), std::end(words), w) != std::end(words);
    };
    // the token behind the unary operand that begins at `i`: prefix operators, then everything that can continue a primary
    // expression or a cast.  A token too many only refuses more.
    auto behind_operand = [&](size_t i)
    {
        size_t k {i};
        while (is(k, "&") || is(k, "&&") || is(k, "bitand") || is(k, "*") || is(k, "+") || is(k, "-") || is(k, "!") ||
               is(k, "not") || is(k, "~") || is(k, "compl") || is(k, "++") || is(k, "--"))
        {
            ++k;
        }
        while (k < t.size())
        {
            if (opens(k))
            {
                k = close_of(k) + 1U;
            }
            else if (is(k, "<") && is_word(k - 1U) && angle_of(k) != 0U)
            {
                k = angle_of(k) + 1U;
            }
            else if ((is_word(k) && !operator_word(t[k].text)) || is(k, "::") || is(k, ".") || is(k, "->") ||
                     is(k, "++") || is(k, "--") || std::isdigit(static_cast<unsigned char>(t[k].text[0U])) != 0 ||
                     t[k].text[0U] == '"' || t[k].text[0U] == '\'')
            {
                ++k;
            }
            else
            {
                break;
            }
        }
        return k;
    };
    // a `[[cerastes::...]]` group written by hand stands in this reading too: no compiler evaluates what it holds
    std::vector<bool> contract(t.size(), false);
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (is(i, "[") && is(i + 1U, "[") &&
            ((is(i + 2U, "cerastes") && is(i + 3U, "::")) || (is(i + 2U, "using") && is(i + 3U, "cerastes"))))
        {
            const size_t end {close_of(i)};
            for (; i < end; ++i)
            {
                contract[i] = true;
            }
            contract[end] = true;
        }
    }
    // the tokens of the operands that the front end may drop
    std::vector<bool> dropped(t.size(), false);
    auto drop = [&](size_t from, size_t behind)
    {
        for (size_t k {from}; k < behind && k < t.size(); ++k)
        {
            dropped[k] = true;
        }
    };
    for (size_t i {0U}; i < t.size(); ++i)
    {
        const std::string_view word {t[i].text};
        if (contract[i])
        {
            continue;
        }
        if (word == "requires")
        {
            // a requires-expression with or without a parameter list; a requires-clause's `(` is taken for the list too
            size_t k {i + 1U};
            if (is(k, "("))
            {
                drop(k, close_of(k) + 1U);
                k = close_of(k) + 1U;
            }
            if (is(k, "{") || is(k, "<%"))
            {
                drop(k, close_of(k) + 1U);
            }
        }
        else if (word == "sizeof" || word == "alignof" || word == "_Alignof" || word == "__alignof__" ||
                 word == "__alignof")
        {
            drop(i + 1U, behind_operand(is(i + 1U, "...") ? i + 2U : i + 1U));
        }
        else if (is(i + 1U, "(") && drops_operand(word))
        {
            drop(i + 1U, close_of(i + 1U) + 1U);
        }
        else if (word == "<" && !in_system_file(t[i].file) && may_open(i))
        {
            // a template argument
            if (const size_t end {angle_of(i)}; end != 0U)
            {
                drop(i + 1U, end);
            }
        }
    }
    std::set<std::pair<std::string, unsigned long>> lines {facts.reported};
    for (size_t i {0U}; i < t.size(); ++i)
    {
        const std::string name {t[i].text};
        if (!dropped[i] || contract[i] || facts.names.count(name) == 0U || in_system_file(t[i].file))
        {
            continue;
        }
        // the one excuse: a direct call
        const std::string_view before {i > 0U ? t[i - 1U].text : std::string_view()};
        if (is(i + 1U, "(") && before != "." && before != "->" && before != "&" && before != "bitand" && before != "*")
        {
            continue;
        }
        if (lines.emplace(canonical_path(s.files[t[i].file].name), t[i].line).second)
        {
            found.push_back(at_token(
                s, t[i],
                "`" + name +
                    "`, the name of a function with the GNU attribute `noreturn`, under `decltype`, `sizeof`, `noexcept`, a "
                    "type trait, in a template argument or in a requires-expression, where it is no direct call: Clang keeps "
                    "the attribute in the function's type, GCC and cerastes do not (record 0011)"));
        }
    }
    return found;
}

std::optional<IncludeStream> include_stream(const std::string& annotated, bool cplusplus,
                                            const std::function<std::optional<IncludeKind>(const std::string&)>& kind)
{
    Stream s;
    unsigned long bad_line {0U};
    size_t bad_file {0U};
    if (!tokenize(annotated, cplusplus, s, bad_line, bad_file))
    {
        return std::nullopt;
    }
    IncludeStream out;
    // entry 0 is the output before its first marker, which names no file
    std::vector<std::optional<IncludeKind>> kinds(s.files.size());
    for (size_t k {1U}; k < s.files.size(); ++k)
    {
        kinds[k] = kind(s.files[k].name);
        if (!kinds[k])
        {
            return std::nullopt;
        }
        out.files.insert(s.files[k].name);
    }
    const std::vector<Token>& t {s.tokens};
    for (const Token& token : t)
    {
        if (!token.directive && (token.text == "#" || token.text == "%:" || token.text == "##"))
        {
            if (token.file == 0U)
            {
                return std::nullopt;
            }
            out.hash_files.insert(s.files[token.file].name);
        }
    }
    // a `#` inside a line is where a line marker went that a macro call over the end of a file put there: the markers cannot be
    // followed past it, and the run is refused for it
    if (!out.hash_files.empty())
    {
        return out;
    }
    // the includes, as the markers show them: a file's first line enters it, a later line of a file below returns to it
    std::vector<size_t> open;
    bool user_inside {false};
    size_t leave {0U};
    for (const Marker& m : s.markers)
    {
        if (open.empty())
        {
            open.push_back(m.file);
        }
        else if (m.file == open.back())
        {
            continue;
        }
        else if (m.number == 1U)
        {
            open.push_back(m.file);
            user_inside = user_inside || *kinds[m.file] == IncludeKind::user_header;
        }
        else
        {
            while (!open.empty() && open.back() != m.file)
            {
                open.pop_back();
            }
            if (open.empty())
            {
                return std::nullopt;
            }
            if (open.size() == 1U)
            {
                if (user_inside)
                {
                    leave = m.tokens;
                    out.return_line = m.number;
                }
                user_inside = false;
            }
        }
    }
    if (open.size() > 1U || (!s.tokens.empty() && kinds.size() < 2U))
    {
        return std::nullopt;
    }
    // N1 and N3 (item 26) over the tokens before the last return
    std::vector<std::pair<char, size_t>> brackets; // the kind and the token of each open one
    size_t last {kNone};
    // what ends open, at the token `at` (the first such is kept)
    const auto ends_open = [&](size_t at, const std::string& what)
    {
        if (out.end_what.empty())
        {
            out.end_what = what;
            out.end_file = s.files[t[at].file].name;
            out.end_line = t[at].line;
        }
    };
    for (size_t i {0U}; i < leave; ++i)
    {
        if (t[i].directive)
        {
            continue;
        }
        if (t[i].file == 0U)
        {
            return std::nullopt;
        }
        if (out.own_line == 0U && *kinds[t[i].file] == IncludeKind::primary)
        {
            out.own_line = t[i].line;
        }
        if (opens(t, i))
        {
            brackets.emplace_back(kind_of(t[i].text), i);
        }
        else if (closes(t, i))
        {
            if (brackets.empty() || brackets.back().first != kind_of(t[i].text))
            {
                out.unfinished = true;
                ends_open(i, "a `" + std::string(t[i].text) + "` closes nothing");
            }
            else
            {
                brackets.pop_back();
            }
        }
        last = i;
    }
    if (!brackets.empty())
    {
        out.unfinished = true;
        const size_t at {brackets.back().second};
        ends_open(at, "a `" + std::string(t[at].text) + "` is not closed");
    }
    if (last == kNone)
    {
        return out;
    }
    if (is_token(t, last, "}") || is_token(t, last, "%>"))
    {
        size_t next {leave};
        while (next < t.size() && t[next].directive)
        {
            ++next;
        }
        if (next < t.size())
        {
            // an identifier or a keyword that is no spelling of an operator, or `[[`
            constexpr std::array<std::string_view, 9U> kOperators {"and",    "or",     "xor",   "bitand", "bitor",
                                                                   "not_eq", "and_eq", "or_eq", "xor_eq"};
            const bool word {is_identifier(t, next) && t[next].text.find_first_of("\"'") == std::string_view::npos &&
                             std::find(kOperators.begin(), kOperators.end(), t[next].text) == kOperators.end()};
            out.continued = !word && !(is_token(t, next, "[") && is_token(t, next + 1U, "["));
            if (out.continued)
            {
                ends_open(last, "the last `}` can be continued by the text after the include");
            }
        }
    }
    else if (!is_token(t, last, ";"))
    {
        out.unfinished = true;
        ends_open(last, "there is no `;` after the last `" + std::string(t[last].text) + "`");
    }
    return out;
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
volatile sig_atomic_t g_pids[4] {0, 0, 0, 0};
// the output and the errors of each run, then the raw listing of each
char g_files[12][1024] {"", "", "", "", "", "", "", "", "", "", "", ""};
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

// The first error that the front end printed in `text` (`"file", line N: error #M: message`, or without a position);
// `reading` names what failed.
ReadingDifference first_error(const std::string& text, const std::string& reading)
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
        d.what = reading + " fails (" + rest + ")";
        return d;
    }
    d.what = reading + " fails";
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

constexpr std::string_view kAmbiguousMessage {message_of_tag("ambiguous_source_text")};
static_assert(!kAmbiguousMessage.empty(), "diagnostics.def lacks the tag");

constexpr std::string_view kUserFirstMessage {message_of_tag("user_header_passed_by")};
static_assert(!kUserFirstMessage.empty(), "diagnostics.def lacks the tag");

constexpr std::string_view kLineMessage {message_of_tag("line_directive_in_verify")};
static_assert(!kLineMessage.empty(), "diagnostics.def lacks the tag");

constexpr std::string_view kHeaderNameMessage {message_of_tag("verifier_header_name")};
static_assert(!kHeaderNameMessage.empty(), "diagnostics.def lacks the tag");

// Whether two names of an output are one file for the report: the same name, the same place, or the same bytes.
bool one_file(const std::string& a, const std::string& b)
{
    if (a == b)
    {
        return true;
    }
    if (const std::string c {canonical_path(a)}; !c.empty() && c == canonical_path(b))
    {
        return true;
    }
    std::string x;
    std::string y;
    return read_file(a, x) && read_file(b, y) && x == y;
}

// The directory that an option of a command line gives to the front end, or "".
std::string option_directory(const std::string& word)
{
    for (const std::string_view option : {std::string_view {"--sys_include="}, std::string_view {"-I"}})
    {
        if (word.rfind(option, 0U) == 0U)
        {
            return word.substr(option.size());
        }
    }
    return std::string {};
}

// A directory as the compilers tell it from another: by device and inode, so that one directory under two names (a bind mount)
// is one; the path as written where stat fails.
std::string directory_identity(const std::string& path)
{
    struct stat info {};
    if (::stat(path.c_str(), &info) != 0)
    {
        return "path " + path;
    }
    return std::to_string(info.st_dev) + " " + std::to_string(info.st_ino);
}

// The spelling of a user's directory `dir` that the third reading gives the front end: the user's own, but the canonical name
// where the front end, which takes `..` out of a directory's name textually to find repeats, would make another place of it
// (`link/..`): it would drop such a directory, or another one, as a repeat.
std::string third_reading_spelling(const std::string& dir)
{
    const std::string c {canonical_path(dir)};
    if (c.empty())
    {
        return dir;
    }
    const std::string shortened {canonical_path(std::filesystem::path(dir).lexically_normal().string())};
    return shortened == c ? dir : c;
}

bool printable_ascii(const std::string& name)
{
    return std::all_of(name.begin(), name.end(),
                       [](char c)
                       {
                           return c >= ' ' && c <= '~';
                       });
}

// The first file of `other` that `run` did not open, as an index into `other.files`: not by its name, not at its place
// (canonical path), and no file that `run` opened has its bytes.  A file that cannot be read is none of them.
std::optional<size_t> unread_file(const Stream& run, const Stream& other)
{
    std::set<std::string> names;
    std::set<std::string> places;
    for (const FileEntry& f : run.files)
    {
        names.insert(f.name);
        if (const std::string c {canonical_path(f.name)}; !c.empty())
        {
            places.insert(c);
        }
    }
    std::optional<std::set<std::string>> texts; // read only when a file is at no place that the run knows
    for (size_t k {0U}; k < other.files.size(); ++k)
    {
        const std::string& name {other.files[k].name};
        if (name.empty() || names.count(name) != 0U)
        {
            continue;
        }
        if (const std::string c {canonical_path(name)}; !c.empty() && places.count(c) != 0U)
        {
            continue;
        }
        if (!texts)
        {
            texts.emplace();
            for (const std::string& n : names)
            {
                std::string bytes;
                if (!n.empty() && read_file(n, bytes))
                {
                    texts->insert(std::move(bytes));
                }
            }
        }
        std::string bytes;
        if (!read_file(name, bytes) || texts->count(bytes) == 0U)
        {
            return k;
        }
    }
    return std::nullopt;
}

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
            size_t col {d.column != std::string::npos ? d.column : only_place(text, d.token, cplusplus)};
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

// ---- the user's directories first (decision 0011, amendment of 2026-12-28) --------------------------

std::vector<std::string> user_directories_first(const std::vector<std::string>& driver,
                                                const std::vector<std::string>& user_dirs,
                                                const std::vector<std::string>& platform_dirs)
{
    std::set<std::string> platform;
    for (const std::string& d : platform_dirs)
    {
        platform.insert(directory_identity(d));
    }
    std::vector<std::string> users;
    std::set<std::string> named; // the directories that the user's words name
    for (const std::string& d : user_dirs)
    {
        const std::string c {canonical_path(d)};
        if (c.empty())
        {
            users.push_back("-I" + d);
            continue;
        }
        const std::string identity {directory_identity(d)};
        if (platform.count(identity) != 0U)
        {
            continue;
        }
        named.insert(identity);
        users.push_back("-I" + third_reading_spelling(d));
    }
    std::vector<std::string> out;
    bool placed {false};
    for (const std::string& w : driver)
    {
        const std::string directory {option_directory(w)};
        if (!directory.empty())
        {
            if (!placed)
            {
                out.insert(out.end(), users.begin(), users.end());
                placed = true;
            }
            if (named.count(directory_identity(directory)) != 0U)
            {
                continue;
            }
        }
        out.push_back(w);
    }
    if (!placed)
    {
        out.insert(out.end(), users.begin(), users.end());
    }
    return out;
}

std::optional<std::string> include_directory_refusal(const std::string& dir)
{
    if (!dir.empty() && dir[0U] == '=')
    {
        return "-I" + dir +
               " is not supported: gcc takes a directory name that starts with `=` from its sysroot (decision 0011, "
               "amendment of 2026-12-28)";
    }
    // Every spelling that a command line hands to the front end: the user's, and the canonical one where the driver writes it.
    if (!printable_ascii(dir))
    {
        return "-I" + dir +
               " is not supported: the directory's name holds a byte that is not printable ASCII, which the front end "
               "writes in a line marker so that it cannot be read back (decision 0011, amendment of 2026-12-28)";
    }
    if (!printable_ascii(third_reading_spelling(dir)))
    {
        return "-I" + dir +
               " is not supported: it has `..` behind a symbolic link, so cerastes has to give the front end the "
               "directory's canonical name, and that holds a byte that is not printable ASCII, which the front end writes "
               "in a line marker so that it cannot be read back; name the directory without `..` (decision 0011, amendment "
               "of 2026-12-28)";
    }
    struct stat info {};
    if (::stat(dir.c_str(), &info) == 0 && !S_ISDIR(info.st_mode))
    {
        return "-I" + dir +
               " is not a directory: clang reads a header map from such a path, which cerastes does not (decision 0011, "
               "amendment of 2026-12-28)";
    }
    return std::nullopt;
}

std::optional<std::string> private_directory_refusal(const std::vector<std::string>& driver,
                                                     const std::vector<std::string>& user_dirs)
{
    std::set<std::string> drivers;
    for (const std::string& w : driver)
    {
        if (const std::string d {option_directory(w)}; !d.empty())
        {
            drivers.insert(directory_identity(d));
        }
    }
    // a file name that a directory of the user's may not hold, and why
    constexpr std::array<std::pair<std::string_view, std::string_view>, 2U> kNames {
        {{"stdarg.h", "the directory holds a stdarg.h, as a compiler's private directory does, which that compiler "
                      "searches at its own place and not where -I puts it"},
         {"stdc-predef.h",
          "the directory holds a stdc-predef.h, which gcc reads before the program's first line and cerastes does not"}}};
    for (const std::string& d : user_dirs)
    {
        const std::string c {canonical_path(d)};
        if (c.empty() || drivers.count(directory_identity(d)) != 0U)
        {
            continue;
        }
        for (const auto& [name, reason] : kNames)
        {
            std::error_code ec;
            if (std::filesystem::exists(std::filesystem::path(c) / name, ec))
            {
                return "-I" + d + " is not supported: " + std::string(reason) + "; leave the -I out, or rename a " +
                       std::string(name) + " of your own (decision 0011, amendment of 2026-12-28)";
            }
        }
    }
    return std::nullopt;
}

std::optional<ReadingDifference> compare_user_first(const std::string& annotated, const std::string& erased,
                                                    const std::string& user_first, bool cplusplus,
                                                    const std::function<bool(const std::string&)>& own_file)
{
    Stream run; // the annotated reading, for its files
    Stream a;
    Stream b;
    for (const auto& [text, stream, which] :
         {std::tuple<const std::string*, Stream*, const char*> {&annotated, &run, "cerastes's reading"},
          std::tuple<const std::string*, Stream*, const char*> {&erased, &a, "another compiler's reading"},
          std::tuple<const std::string*, Stream*, const char*> {&user_first, &b,
                                                                "the reading with the -I directories first"}})
    {
        unsigned long line {0U};
        size_t file {0U};
        if (!tokenize(*text, cplusplus, *stream, line, file))
        {
            ReadingDifference d;
            d.file = stream->files[file].name;
            d.line = line;
            d.what = std::string(which) + " of the program cannot be split into tokens here";
            return d;
        }
    }
    // the whole sequences, with nothing taken away
    const std::vector<Token>& x {a.tokens};
    const std::vector<Token>& y {b.tokens};
    size_t i {0U};
    while (i < x.size() && i < y.size() && x[i].text == y[i].text && x[i].directive == y[i].directive)
    {
        ++i;
    }
    if (i == x.size() && i == y.size())
    {
        // the tokens agree; a file that the run did not open is still refused: no check of cerastes has read its text, and
        // what gcc or clang make of it need not be what the front end makes of it
        const std::optional<size_t> unread {unread_file(run, b)};
        if (!unread)
        {
            return std::nullopt;
        }
        ReadingDifference d;
        const std::vector<IncludeEntry> entries {include_entries(b)};
        const IncludeEntry* e {nullptr};
        for (const IncludeEntry& each : entries)
        {
            if (each.file == *unread)
            {
                e = &each;
                break;
            }
        }
        if (e != nullptr)
        {
            while (!(!b.files[e->includer].name.empty() && own_file(b.files[e->includer].name)) && e->parent != kNone)
            {
                e = &entries[e->parent];
            }
            d.file = b.files[e->includer].name;
            d.line = e->line;
        }
        d.what = "a compiler reads \"" + b.files[*unread].name + "\", whose text cerastes has not checked";
        return d;
    }
    const Token* const in_a {i < x.size() ? &x[i] : nullptr};
    const Token* const in_b {i < y.size() ? &y[i] : nullptr};
    // The first include, before the tokens part, at which the two readings took files of other contents: the cause to name.
    const std::vector<IncludeEntry> entries_a {include_entries(a)};
    const std::vector<IncludeEntry> entries_b {include_entries(b)};
    const IncludeEntry* cause_a {nullptr};
    const IncludeEntry* cause_b {nullptr};
    for (size_t k {0U};; ++k)
    {
        const IncludeEntry* const p {k < entries_a.size() && entries_a[k].tokens <= i ? &entries_a[k] : nullptr};
        const IncludeEntry* const q {k < entries_b.size() && entries_b[k].tokens <= i ? &entries_b[k] : nullptr};
        if (p == nullptr && q == nullptr)
        {
            break;
        }
        if (p != nullptr && q != nullptr && one_file(a.files[p->file].name, b.files[q->file].name))
        {
            continue;
        }
        cause_a = p;
        cause_b = q;
        break;
    }
    auto own = [&own_file](const Stream& s, size_t file)
    {
        return !s.files[file].name.empty() && own_file(s.files[file].name);
    };
    ReadingDifference d;
    // the report at the `#include` line of the program's own text that reached the entry `e`
    auto at_include = [&](const Stream& s, const std::vector<IncludeEntry>& entries, const IncludeEntry* e)
    {
        while (!own(s, e->includer) && e->parent != kNone)
        {
            e = &entries[e->parent];
        }
        d.file = s.files[e->includer].name;
        d.line = e->line;
    };
    const bool in_own_text {in_a != nullptr && in_b != nullptr && own(a, in_a->file) && own(b, in_b->file) &&
                            a.files[in_a->file].name == b.files[in_b->file].name};
    if (!in_own_text && cause_b != nullptr)
    {
        at_include(b, entries_b, cause_b);
    }
    else if (!in_own_text && cause_a != nullptr)
    {
        at_include(a, entries_a, cause_a);
    }
    else
    {
        const Stream& s {in_a != nullptr ? a : b};
        const std::vector<IncludeEntry>& entries {in_a != nullptr ? entries_a : entries_b};
        const Token& t {in_a != nullptr ? *in_a : *in_b};
        const IncludeEntry* reached {nullptr};
        for (const IncludeEntry& e : entries)
        {
            if (e.file == t.file && e.tokens <= i)
            {
                reached = &e;
            }
        }
        if (own(s, t.file) || reached == nullptr)
        {
            d = at_token(s, t, "");
        }
        else
        {
            at_include(s, entries, reached);
        }
    }
    if (cause_a != nullptr && cause_b != nullptr)
    {
        d.what = "cerastes reads \"" + a.files[cause_a->file].name + "\" where a compiler reads \"" +
                 b.files[cause_b->file].name + "\"";
    }
    else if (cause_b != nullptr)
    {
        d.what = "a compiler reads \"" + b.files[cause_b->file].name + "\", which cerastes does not read";
    }
    else if (cause_a != nullptr)
    {
        d.what = "cerastes reads \"" + a.files[cause_a->file].name + "\", which a compiler does not read";
    }
    else
    {
        d.what = "cerastes reads " + shown(x, i) + " here and a compiler reads " + shown(y, i);
    }
    d.literals = in_a != nullptr && in_b != nullptr && is_string_literal(*in_a) && is_string_literal(*in_b);
    return d;
}

// ---- another compiler's build, compared (decision 0083 item 10, question 2156) -------------------------

namespace {

// F: <cerastes.h>, at index 0, and the files of vlibc's shim directory.  A file of an output is one of them by its canonical
// path or by its bytes.
class HeaderFiles
{
public:
    HeaderFiles(const std::string& header, const std::string& shim)
    {
        add(header);
        std::vector<std::string> names;
        std::error_code ec;
        for (std::filesystem::directory_iterator it {shim, ec}, end; !ec && it != end; it.increment(ec))
        {
            names.push_back(it->path().string());
        }
        std::sort(names.begin(), names.end());
        for (const std::string& name : names)
        {
            add(name);
        }
        m_complete = !ec && !names.empty() && m_complete;
    }

    // False where <cerastes.h> or the shim directory could not be read: nothing can be compared then
    bool complete() const
    {
        return m_complete;
    }

    size_t size() const
    {
        return m_files.size();
    }

    // The index in F of the file that an output names `name`, or kNone
    size_t index(const std::string& name)
    {
        if (name.empty())
        {
            return kNone;
        }
        const auto known {m_asked.find(name)};
        if (known != m_asked.end())
        {
            return known->second;
        }
        size_t found {kNone};
        const std::string place {canonical_path(name)};
        for (size_t i {0U}; i < m_files.size() && found == kNone; ++i)
        {
            if (!place.empty() && place == m_files[i].place)
            {
                found = i;
            }
        }
        if (std::string bytes; found == kNone && read_file(name, bytes))
        {
            for (size_t i {0U}; i < m_files.size() && found == kNone; ++i)
            {
                if (bytes == m_files[i].bytes)
                {
                    found = i;
                }
            }
        }
        m_asked.emplace(name, found);
        return found;
    }

    // How a program includes the file `i` by its name
    std::string written(size_t i) const
    {
        const std::string name {std::filesystem::path(m_files[i].place).filename().string()};
        return i == 0U ? "<" + name + ">" : "<vlibc/" + name + ">";
    }

private:
    struct File
    {
        std::string place;
        std::string bytes;
    };

    void add(const std::string& name)
    {
        File f {canonical_path(name), ""};
        m_complete = !f.place.empty() && read_file(f.place, f.bytes) && m_complete;
        m_files.push_back(std::move(f));
    }

    std::vector<File> m_files;
    std::map<std::string, size_t> m_asked;
    bool m_complete {true};
};

// Numbers the tokens of `s` and marks those of cerastes's headers: a token whose own file is one of F, by F's index, and a
// token from a <stddef.h> that a file of F includes directly (with what that includes), by a number behind F's that `others`
// gives the token's file.
void mark_header_tokens(Stream& s, HeaderFiles& headers, std::map<std::string, size_t>& others)
{
    std::vector<size_t> in_f; // of each file of the stream, its index in F, or kNone
    std::vector<bool> stddef; // and whether it is a <stddef.h>
    for (const FileEntry& f : s.files)
    {
        in_f.push_back(headers.index(f.name));
        stddef.push_back(std::filesystem::path(f.name).filename() == "stddef.h");
    }
    std::vector<size_t> owner(s.files.size(), kNone); // of a file's tokens, where it stands below such a <stddef.h>
    std::vector<size_t> open;                         // the files that are open, the primary file first
    bool below {false};                               // such a <stddef.h> is among them
    size_t next {0U};                                 // the next marker
    for (size_t k {0U}; k < s.tokens.size(); ++k)
    {
        for (; next < s.markers.size() && s.markers[next].tokens <= k; ++next)
        {
            const size_t file {s.markers[next].file};
            size_t back {open.size()};
            while (back > 0U && open[back - 1U] != file)
            {
                --back;
            }
            if (back == 0U)
            {
                open.push_back(file);
            }
            else
            {
                open.resize(back);
            }
            below = false;
            for (size_t i {1U}; i < open.size(); ++i)
            {
                below = below || (stddef[open[i]] && in_f[open[i - 1U]] != kNone);
            }
        }
        Token& t {s.tokens[k]};
        t.index = k;
        t.owner = in_f[t.file];
        if (t.owner == kNone && below)
        {
            if (owner[t.file] == kNone)
            {
                const std::string& name {s.files[t.file].name};
                const std::string place {canonical_path(name)};
                owner[t.file] =
                    headers.size() + others.emplace(place.empty() ? name : place, others.size()).first->second;
            }
            t.owner = owner[t.file];
        }
    }
}

// `{` of `extern "C"` or `extern "C++"`
bool is_linkage_brace(const std::vector<Token>& t, size_t i)
{
    return is_token(t, i, "{") && i >= 2U && (is_token(t, i - 1U, "\"C\"") || is_token(t, i - 1U, "\"C++\"")) &&
           is_token(t, i - 2U, "extern");
}

// The brackets that are open at a token, a linkage specification's left out
struct Brackets
{
    struct Bracket
    {
        size_t at {0U};
        bool header {false}; // a token of cerastes's headers opened it
    };
    std::vector<Bracket> open;
    std::vector<bool> linkage; // of every open bracket: whether it is a linkage specification's

    void pass(const std::vector<Token>& t, size_t i)
    {
        if (opens(t, i))
        {
            linkage.push_back(is_linkage_brace(t, i));
            if (!linkage.back())
            {
                open.push_back({i, t[i].owner != kNone});
            }
        }
        else if (closes(t, i) && !linkage.empty())
        {
            if (!linkage.back() && !open.empty())
            {
                open.pop_back();
            }
            linkage.pop_back();
        }
    }
};

bool is_name(const std::vector<Token>& t, size_t i)
{
    return is_identifier(t, i) && t[i].text.find_first_of("\"'") == std::string_view::npos;
}

// The keywords and the reserved words of the front end that a declaration of cerastes's headers can hold
bool is_keyword(std::string_view word)
{
    static const std::set<std::string_view> words {"alignas",
                                                   "alignof",
                                                   "auto",
                                                   "bool",
                                                   "break",
                                                   "case",
                                                   "catch",
                                                   "char",
                                                   "class",
                                                   "concept",
                                                   "const",
                                                   "consteval",
                                                   "constexpr",
                                                   "constinit",
                                                   "continue",
                                                   "decltype",
                                                   "default",
                                                   "delete",
                                                   "do",
                                                   "double",
                                                   "else",
                                                   "enum",
                                                   "explicit",
                                                   "extern",
                                                   "false",
                                                   "float",
                                                   "for",
                                                   "friend",
                                                   "goto",
                                                   "if",
                                                   "inline",
                                                   "int",
                                                   "long",
                                                   "mutable",
                                                   "namespace",
                                                   "new",
                                                   "noexcept",
                                                   "nullptr",
                                                   "operator",
                                                   "private",
                                                   "protected",
                                                   "public",
                                                   "register",
                                                   "requires",
                                                   "restrict",
                                                   "return",
                                                   "short",
                                                   "signed",
                                                   "sizeof",
                                                   "static",
                                                   "static_assert",
                                                   "struct",
                                                   "switch",
                                                   "template",
                                                   "this",
                                                   "thread_local",
                                                   "throw",
                                                   "true",
                                                   "try",
                                                   "typedef",
                                                   "typeid",
                                                   "typename",
                                                   "typeof",
                                                   "union",
                                                   "unsigned",
                                                   "using",
                                                   "virtual",
                                                   "void",
                                                   "volatile",
                                                   "while",
                                                   "_Atomic",
                                                   "_Bool",
                                                   "_Noreturn",
                                                   "_Static_assert",
                                                   "__attribute__",
                                                   "__const",
                                                   "__extension__",
                                                   "__inline",
                                                   "__inline__",
                                                   "__restrict",
                                                   "__restrict__",
                                                   "__signed__",
                                                   "__thread",
                                                   "__typeof__",
                                                   "__volatile__"};
    return words.count(word) != 0U;
}

// A name that a file of F declares at `i`: at its outermost level every identifier that is no keyword, `(name)` and `(*name)`
// among them
bool header_declares(const std::vector<Token>& t, size_t i, const Brackets& b)
{
    if (!is_name(t, i) || is_keyword(t[i].text))
    {
        return false;
    }
    return b.open.empty() || (b.open.size() == 1U && is_token(t, b.open.front().at, "(") && is_token(t, i + 1U, ")") &&
                              (is_token(t, i - 1U, "(") || (is_token(t, i - 1U, "*") && is_token(t, i - 2U, "("))));
}

// A name that a system file declares at `i`
bool system_declares(const std::vector<Token>& t, size_t i, const Brackets& b)
{
    return b.open.empty() && (is_token(t, i + 1U, "(") || is_token(t, i + 1U, ";")) &&
           !(i > 0U && (is_token(t, i - 1U, "::") || is_token(t, i - 1U, ".") || is_token(t, i - 1U, "->")));
}

bool has_header_prefix(std::string_view name)
{
    return name.rfind("cerastes", 0U) == 0U || name.rfind("vlibc_", 0U) == 0U || name.rfind("__vlibc_", 0U) == 0U;
}

// The names of F's in an erased reading
struct HeaderNames
{
    std::map<std::string, size_t>
        names;                        // each with the first file of F (or of its <stddef.h>) that writes or declares it
    std::set<std::string> outermost;  // those that F declares at its outermost level, without cerastes's prefixes
    std::optional<size_t> unexpected; // a token of F that the rule cannot judge
};

HeaderNames header_names(const std::vector<Token>& t, SystemFiles& system)
{
    HeaderNames out;
    std::set<std::string> platform; // what a system file has declared so far
    Brackets b;
    for (size_t i {0U}; i < t.size(); ++i)
    {
        b.pass(t, i);
        if (!is_name(t, i))
        {
            continue;
        }
        const std::string name {t[i].text};
        if (t[i].owner == kNone)
        {
            if (system(t[i].file) && system_declares(t, i, b))
            {
                platform.insert(name);
            }
            continue;
        }
        if (b.open.empty() && (name == "operator" || name == "enum"))
        {
            out.unexpected = i;
        }
        if (has_header_prefix(name))
        {
            out.names.emplace(name, t[i].owner);
        }
        else if (header_declares(t, i, b))
        {
            out.outermost.insert(name);
            if (platform.count(name) == 0U)
            {
                out.names.emplace(name, t[i].owner);
            }
        }
    }
    return out;
}

// The index after the group of cerastes's attributes alone that opens at `i`, written as a list or with `using cerastes:`, or
// kNone.  Another compiler ignores such a group whole.
size_t cerastes_attributes_end(const std::vector<Token>& t, size_t i)
{
    if (!is_token(t, i, "[") || !is_token(t, i + 1U, "["))
    {
        return kNone;
    }
    const size_t end {group_end(t, i)};
    if (end == kNone)
    {
        return kNone;
    }
    if (is_token(t, i + 2U, "using"))
    {
        return is_token(t, i + 3U, "cerastes") && is_token(t, i + 4U, ":") ? end : kNone;
    }
    for (size_t k {i + 2U}; is_token(t, k, "cerastes") && is_token(t, k + 1U, "::") && is_identifier(t, k + 2U);)
    {
        k += 3U;
        if (is_token(t, k, "("))
        {
            k = group_end(t, k);
            if (k == kNone)
            {
                return kNone;
            }
        }
        if (is_token(t, k, "]") && k + 2U == end)
        {
            return end;
        }
        if (!is_token(t, k, ","))
        {
            break;
        }
        ++k;
    }
    return kNone;
}

// Where a report about the token `t` of `s` stands: at the token where its file is the program's own, else at the `#include`
// line of the program's own text that reached it
ReadingDifference own_place(const Stream& s, const Token& t, const std::function<bool(const std::string&)>& own_file,
                            std::string what)
{
    ReadingDifference d {at_token(s, t, std::move(what))};
    if (d.file.empty() || own_file(d.file))
    {
        return d;
    }
    const std::vector<IncludeEntry> entries {include_entries(s)};
    const IncludeEntry* reached {nullptr};
    for (const IncludeEntry& e : entries)
    {
        if (e.file == t.file && e.tokens <= t.index)
        {
            reached = &e;
        }
    }
    if (reached == nullptr)
    {
        return d;
    }
    while (!(!s.files[reached->includer].name.empty() && own_file(s.files[reached->includer].name)) &&
           reached->parent != kNone)
    {
        reached = &entries[reached->parent];
    }
    d.file = s.files[reached->includer].name;
    d.line = reached->line;
    d.token.clear();
    return d;
}

// Item 10 (4), "Place": the first token of cerastes's headers that stands inside a bracket of the program's, or behind a token
// of the program's that ends no declaration.  A `#` line and a `_Pragma` with its operand (which the output keeps as tokens, and
// libc++'s headers end with one) are looked past: the token before them is the one that must end a declaration.
std::optional<std::pair<size_t, std::string>> misplaced_header_token(const std::vector<Token>& t)
{
    Brackets b;
    size_t last {kNone}; // the last token that is none of the headers', of a `#` line or of a `_Pragma`
    size_t pragma {0U};  // the end of a `_Pragma` with its operand
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (t[i].owner != kNone)
        {
            for (const Brackets::Bracket& open : b.open)
            {
                if (!open.header)
                {
                    return std::make_pair(i, "inside the `" + std::string(t[open.at].text) + "` of line " +
                                                 std::to_string(t[open.at].line));
                }
            }
            if (last != kNone && !is_token(t, last, ";") && !is_token(t, last, "}") && !is_linkage_brace(t, last))
            {
                return std::make_pair(i, "behind the `" + std::string(t[last].text) + "` of line " +
                                             std::to_string(t[last].line) + ", which ends no declaration");
            }
        }
        b.pass(t, i);
        if (t[i].owner == kNone && is_token(t, i, "_Pragma") && is_token(t, i + 1U, "("))
        {
            if (const size_t end {group_end(t, i + 1U)}; end != kNone)
            {
                pragma = end;
            }
        }
        if (t[i].owner == kNone && !t[i].directive && i >= pragma)
        {
            last = i;
        }
    }
    return std::nullopt;
}

// The three streams of compare_build.  False (with `bad`) where one cannot be split.
bool split_build_readings(const std::array<const std::string*, 3U>& texts, bool cplusplus,
                          std::array<Stream, 3U>& streams, ReadingDifference& bad)
{
    constexpr std::array<const char*, 3U> kWhich {"cerastes's reading", "another compiler's reading",
                                                  "the reading without vlibc's shim directory"};
    for (size_t k {0U}; k < 3U; ++k)
    {
        unsigned long line {0U};
        size_t file {0U};
        if (!tokenize(*texts[k], cplusplus, streams[k], line, file))
        {
            bad.file = streams[k].files[file].name;
            bad.line = line;
            bad.what = std::string(kWhich[k]) + " of the program cannot be split into tokens here";
            return false;
        }
    }
    return true;
}

constexpr const char* kBuild {
    "another compiler's build reads the platform's header where cerastes reads vlibc's, and "};

} // namespace

std::optional<std::set<std::pair<std::string, unsigned long>>>
line_directives(const std::string& listing, const std::string& output, bool cplusplus,
                const std::function<bool(const std::string&)>& system_file)
{
    Stream s;
    unsigned long bad_line {0U};
    size_t bad_file {0U};
    if (!tokenize(output, cplusplus, s, bad_line, bad_file))
    {
        return std::nullopt;
    }
    std::set<std::pair<std::string, unsigned long>> found;
    for (const FileEntry& f : s.files)
    {
        if (f.name.find_first_of("\n\r") != std::string::npos)
        {
            found.emplace("", 0UL);
            return found;
        }
    }
    struct Open
    {
        std::string name;
        unsigned long lines {0U}; // how many of its lines are listed, read or skipped
    };
    std::vector<Open> open;
    for (size_t from {0U}; from < listing.size();)
    {
        const size_t end {listing.find('\n', from)};
        if (end == std::string::npos || end == from)
        {
            return std::nullopt;
        }
        const std::string_view line {std::string_view(listing).substr(from, end - from)};
        from = end + 1U;
        if (line[0U] == 'N' || line[0U] == 'S')
        {
            if (open.empty())
            {
                return std::nullopt;
            }
            ++open.back().lines;
        }
        else if (line[0U] == 'L')
        {
            const size_t first {line.find('"')};
            const size_t last {line.rfind('"')};
            if (line.rfind("L ", 0U) != 0U || first == std::string_view::npos || last <= first)
            {
                return std::nullopt;
            }
            const std::string name {line.substr(first + 1U, last - first - 1U)};
            const std::string_view kind {line.substr(last + 1U)};
            if (kind == " 1" || (kind.empty() && open.empty()))
            {
                open.push_back({name, 0U});
            }
            else if (kind == " 2" && open.size() > 1U)
            {
                open.pop_back();
            }
            else if (!kind.empty())
            {
                return std::nullopt;
            }
            else if (!system_file(open.back().name))
            {
                // the line stands before the directive's own
                found.emplace(open.back().name, open.back().lines + 1U);
            }
        }
        // the other lines: an expansion (`X`) and the diagnostics
    }
    // every file that was entered is left again
    if (open.size() != 1U)
    {
        return std::nullopt;
    }
    return found;
}

std::optional<bool> opens_shim_directory(const std::string& erased, bool cplusplus, const std::string& header,
                                         const std::string& shim)
{
    HeaderFiles headers {header, shim};
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!headers.complete() || !tokenize(erased, cplusplus, s, line, file))
    {
        return std::nullopt;
    }
    return std::any_of(s.files.begin(), s.files.end(),
                       [&headers](const FileEntry& f)
                       {
                           const size_t i {headers.index(f.name)};
                           return i != kNone && i != 0U;
                       });
}

std::optional<std::set<std::string>> header_outermost_names(const std::string& erased, bool cplusplus,
                                                            const std::string& header, const std::string& shim)
{
    HeaderFiles headers {header, shim};
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!headers.complete() || !tokenize(erased, cplusplus, s, line, file))
    {
        return std::nullopt;
    }
    std::map<std::string, size_t> others;
    mark_header_tokens(s, headers, others);
    for (FileEntry& f : s.files)
    {
        f.header = headers.index(f.name) == 0U;
    }
    const Erased kept {take_away(s, false, cplusplus)};
    const std::function<bool(const std::string&)> none {[](const std::string&)
                                                        {
                                                            return false;
                                                        }};
    SystemFiles system {s, none};
    const HeaderNames names {header_names(kept.tokens, system)};
    if (kept.bad || names.unexpected)
    {
        return std::nullopt;
    }
    return names.outermost;
}

std::optional<ReadingDifference> compare_build(const std::string& annotated, const std::string& erased,
                                               const std::string& build, bool cplusplus, const std::string& header,
                                               const std::string& shim,
                                               const std::function<bool(const std::string&)>& own_file,
                                               const std::function<bool(const std::string&)>& system_file,
                                               bool& inconsistent)
{
    inconsistent = false;
    HeaderFiles headers {header, shim};
    std::array<Stream, 3U> streams; // the annotated reading, for its files; E; B
    if (ReadingDifference bad; !split_build_readings({&annotated, &erased, &build}, cplusplus, streams, bad))
    {
        return bad;
    }
    Stream& run {streams[0U]};
    Stream& e {streams[1U]};
    Stream& b {streams[2U]};
    if (!headers.complete())
    {
        inconsistent = true;
        return std::nullopt;
    }
    std::map<std::string, size_t> others;
    for (Stream* s : {&e, &b})
    {
        mark_header_tokens(*s, headers, others);
        for (FileEntry& f : s->files)
        {
            f.header = headers.index(f.name) == 0U;
        }
    }
    const Erased kept_e {take_away(e, false, cplusplus)};
    if (kept_e.bad)
    {
        return own_place(e, *kept_e.bad, own_file, kept_e.why + " (another compiler's reading)");
    }
    const Erased kept_b {take_away(b, false, cplusplus)};
    if (kept_b.bad)
    {
        return own_place(b, *kept_b.bad, own_file, kBuild + kept_b.why);
    }
    const std::vector<Token>& x {kept_e.tokens};
    const std::vector<Token>& y {kept_b.tokens};

    // (1) Program: without the headers' tokens, the two are one sequence
    size_t i {0U};
    size_t j {0U};
    for (;;)
    {
        while (i < x.size() && x[i].owner != kNone)
        {
            ++i;
        }
        while (j < y.size() && y[j].owner != kNone)
        {
            ++j;
        }
        if (i >= x.size() || j >= y.size() || x[i].text != y[j].text || x[i].directive != y[j].directive)
        {
            break;
        }
        ++i;
        ++j;
    }
    if (i < x.size() || j < y.size())
    {
        const std::string what {std::string(kBuild) + "compiles another program: cerastes reads " + shown(x, i) +
                                " here and the build reads " + shown(y, j)};
        ReadingDifference d {i < x.size() ? own_place(e, x[i], own_file, what) : own_place(b, y[j], own_file, what)};
        d.literals = i < x.size() && j < y.size() && is_string_literal(x[i]) && is_string_literal(y[j]);
        return d;
    }

    // (2) Files: the build opens no file that the run did not open
    if (const std::optional<size_t> unread {unread_file(run, b)})
    {
        ReadingDifference d;
        const std::vector<IncludeEntry> entries {include_entries(b)};
        const IncludeEntry* reached {nullptr};
        for (const IncludeEntry& each : entries)
        {
            if (each.file == *unread)
            {
                reached = &each;
                break;
            }
        }
        if (reached != nullptr)
        {
            while (!(!b.files[reached->includer].name.empty() && own_file(b.files[reached->includer].name)) &&
                   reached->parent != kNone)
            {
                reached = &entries[reached->parent];
            }
            d.file = b.files[reached->includer].name;
            d.line = reached->line;
        }
        d.what = std::string(kBuild) + "reads \"" + b.files[*unread].name + "\", whose text cerastes has not checked";
        return d;
    }

    // (3) F's text: a file of F that the build reads has its text of the erased reading (and so has what a <stddef.h> of F
    // gives the build)
    std::map<size_t, std::vector<std::string_view>> in_e;
    std::map<size_t, std::vector<std::string_view>> in_b;
    for (const Token& t : x)
    {
        if (t.owner != kNone)
        {
            in_e[t.owner].push_back(t.text);
        }
    }
    for (const Token& t : y)
    {
        if (t.owner != kNone)
        {
            in_b[t.owner].push_back(t.text);
        }
    }
    for (const FileEntry& f : b.files)
    {
        if (const size_t k {headers.index(f.name)}; k != kNone)
        {
            in_b[k]; // a file that the build reads without a token of it
        }
    }
    for (const auto& [owner, tokens] : in_b)
    {
        if (tokens == in_e[owner])
        {
            continue;
        }
        // the report at the `#include` that reached the file first in the build
        ReadingDifference d;
        std::string file {"a <stddef.h> of cerastes's headers"};
        const std::vector<IncludeEntry> entries {include_entries(b)};
        for (const IncludeEntry& each : entries)
        {
            const size_t k {headers.index(b.files[each.file].name)};
            const bool its {owner < headers.size()
                                ? k == owner
                                : others.count(canonical_path(b.files[each.file].name)) != 0U &&
                                      headers.size() + others[canonical_path(b.files[each.file].name)] == owner};
            if (!its)
            {
                continue;
            }
            const IncludeEntry* reached {&each};
            while (!(!b.files[reached->includer].name.empty() && own_file(b.files[reached->includer].name)) &&
                   reached->parent != kNone)
            {
                reached = &entries[reached->parent];
            }
            d.file = b.files[reached->includer].name;
            d.line = reached->line;
            break;
        }
        if (owner < headers.size())
        {
            file = headers.written(owner);
        }
        d.what = std::string(kBuild) + "reads " + file +
                 " as another text than cerastes does: what the program defines above it changes it";
        return d;
    }

    // (4) Place
    for (const bool of_build : {false, true})
    {
        const std::vector<Token>& t {of_build ? y : x};
        if (const std::optional<std::pair<size_t, std::string>> at {misplaced_header_token(t)})
        {
            const Token& token {t[at->first]};
            const std::string file {token.owner < headers.size() ? headers.written(token.owner)
                                                                 : std::string("<stddef.h>")};
            return own_place(
                of_build ? b : e, token, own_file,
                std::string(of_build ? "another compiler's build" : "cerastes") + " reads the declarations of " + file +
                    " " + at->second +
                    ", so that they need not mean there what they mean at the top of a file: include it at "
                    "namespace scope, between two declarations");
        }
    }

    // (5) Names: the build has a declaration of each name of F's before the program or a system file uses it
    SystemFiles system_e {e, system_file};
    const HeaderNames names {header_names(x, system_e)};
    if (names.unexpected)
    {
        inconsistent = true;
        return std::nullopt;
    }
    SystemFiles system_b {b, system_file};
    std::set<std::string> declared; // by F or by a system file, so far in the build
    Brackets brackets;
    size_t group {0U}; // the end of a group of cerastes's attributes
    for (size_t k {0U}; k < y.size(); ++k)
    {
        brackets.pass(y, k);
        if (y[k].owner == kNone && k >= group)
        {
            if (const size_t end {cerastes_attributes_end(y, k)}; end != kNone)
            {
                group = end;
            }
        }
        if (k < group || !is_name(y, k))
        {
            continue;
        }
        const std::string name {y[k].text};
        const auto found {names.names.find(name)};
        if (found == names.names.end())
        {
            continue;
        }
        if (y[k].owner != kNone)
        {
            if (header_declares(y, k, brackets))
            {
                declared.insert(name);
            }
            continue;
        }
        if (declared.count(name) != 0U)
        {
            continue;
        }
        if (system_b(y[k].file) && system_declares(y, k, brackets))
        {
            declared.insert(name);
            continue;
        }
        const std::string file {found->second < headers.size() ? headers.written(found->second)
                                                               : std::string("<stddef.h>")};
        return own_place(
            b, y[k], own_file,
            "cerastes has the name \"" + name + "\" from " + file +
                " and another compiler's build has no declaration of it before this place: write `#include " + file +
                "` above it, or use another name");
    }
    return std::nullopt;
}

TwoReadings::~TwoReadings()
{
    stop();
}

void TwoReadings::stop()
{
    for (int k {0}; k < 4; ++k)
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
    return start(edg, {}, primary, cplusplus, header, why);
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

bool TwoReadings::start(const std::vector<std::string>& edg, const std::vector<std::string>& user_first,
                        const std::string& primary, bool cplusplus, const std::string& header, std::string& why)
{
    m_edg = edg;
    m_edg.insert(m_edg.end() - 1, "-E");
    m_user_first = user_first;
    if (!m_user_first.empty())
    {
        m_user_first.insert(m_user_first.end() - 1, "-E");
    }
    m_third.reset();
    m_build.reset();
    m_directives.clear();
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
    for (int k {0}; k < count(); ++k)
    {
        if (!spawn_one(k, why))
        {
            return false;
        }
    }
    return true;
}

// The reading `k`: 0 annotated, 1 erased, 2 erased with the user's directories first, 3 the build's (erased, without vlibc's
// shim directory)
bool TwoReadings::spawn_one(int k, std::string& why)
{
    const std::string self {own_executable()};
    if (self.empty())
    {
        why = "cannot find the running executable";
        return false;
    }
    Child& c {m_children[k]};
    // the third and the fourth reading are erased ones, of other command lines
    const char* reading {k == 0 ? kAnnotatedReading : kErasedReading};
    const std::string name {k == 2 ? "user_first" : (k == 3 ? "build" : reading)};
    c.out = m_dir + "/" + name + ".i";
    c.err = m_dir + "/" + name + ".err";
    std::snprintf(g_files[2 * k], sizeof g_files[0], "%s", c.out.c_str());
    std::snprintf(g_files[2 * k + 1], sizeof g_files[0], "%s", c.err.c_str());
    std::vector<std::string> args {self, kPreprocessCommand, reading};
    const std::vector<std::string>& words {k == 2 ? m_user_first : (k == 3 ? m_build_words : m_edg)};
    args.insert(args.end(), words.begin(), words.end());
    // Every reading is listed: the erased ones for their line directives (add_line_directives), and the annotated one with
    // them so that the readings are printed alike (with `--list` the front end writes a comment inside a `#` line as blanks).
    // The self-test hook `listing_failure`: the second run cannot open its listing.
    c.listing = m_dir + (m_fail_listing && k == 1 ? "/missing/" : "/") + name + ".lst";
    std::snprintf(g_files[8 + k], sizeof g_files[0], "%s", c.listing.c_str());
    // before the source file, which stays last
    args.insert(args.end() - 1, {"--list", c.listing});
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
    return true;
}

bool TwoReadings::wait(std::string& why)
{
    const auto deadline {std::chrono::steady_clock::now() + std::chrono::seconds(kTimeoutSeconds)};
    for (int k {0}; k < count(); ++k)
    {
        if (!wait_one(k, deadline, why))
        {
            return false;
        }
    }
    return true;
}

bool TwoReadings::wait_one(int k, std::chrono::steady_clock::time_point deadline, std::string& why)
{
    Child& c {m_children[k]};
    for (;;)
    {
        const pid_t w {::waitpid(c.pid, &c.status, WNOHANG)};
        if (w == c.pid)
        {
            c.pid = 0;
            g_pids[k] = 0;
            return true;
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

void TwoReadings::set_build_reading(const std::vector<std::string>& edg, const std::string& shim,
                                    std::function<bool(const std::string&)> system_file)
{
    m_build_words = edg;
    m_build_words.insert(m_build_words.end() - 1, "-E");
    m_shim = shim;
    m_system_file = std::move(system_file);
    m_build.reset();
}

ReadingsResult TwoReadings::build_reading(const std::string& annotated, const std::string& erased,
                                          const std::function<bool(const std::string&)>& own_file)
{
    auto tool_failure = [](const std::string& why)
    {
        return ReadingsResult {3, "cerastes: error: " + why + " (the program was not checked)\n"};
    };
    auto refusal = [this](const ReadingDifference& d)
    {
        return ReadingsResult {
            2, render(d, "verifier_header_name", filled(kHeaderNameMessage, {d.what}), m_primary, m_cplusplus)};
    };
    const std::optional<bool> opened {opens_shim_directory(erased, m_cplusplus, m_header, m_shim)};
    if (!opened)
    {
        return tool_failure("cannot read <cerastes.h>, vlibc's headers or the preprocessor's output");
    }
    if (!*opened)
    {
        return ReadingsResult {};
    }
    // As in finish(): a difference between two string literals is the clock's (`__TIME__`) until it stays.  The erased reading
    // runs again beside the build's then, so that both are of one second.
    std::string e {erased};
    for (int attempt {0};; ++attempt)
    {
        std::string why;
        const std::vector<int> runs {attempt == 0 ? std::vector<int> {3} : std::vector<int> {1, 3}};
        for (const int k : runs)
        {
            if (!spawn_one(k, why))
            {
                return tool_failure(why);
            }
        }
        const auto deadline {std::chrono::steady_clock::now() + std::chrono::seconds(kTimeoutSeconds)};
        for (const int k : runs)
        {
            if (!wait_one(k, deadline, why))
            {
                return tool_failure(why);
            }
        }
        if (attempt > 0)
        {
            const Child& c {m_children[1]};
            if (!WIFEXITED(c.status) || WEXITSTATUS(c.status) != 0 || !read_file(c.out, e))
            {
                return tool_failure("the preprocessor failed");
            }
        }
        const Child& c {m_children[3]};
        std::string out;
        std::string err;
        if (!read_file(c.out, out) || !read_file(c.err, err))
        {
            return tool_failure("cannot read the preprocessor's output");
        }
        if (!WIFEXITED(c.status))
        {
            return tool_failure("the preprocessor was killed by a signal");
        }
        if (const int status {WEXITSTATUS(c.status)}; status != 0)
        {
            const ReadingDifference failed {first_error(
                err,
                std::string(kBuild) +
                    "the front end does not accept the program as that build reads it: the reading without vlibc's "
                    "shim directory")};
            if (err.find("nternal error") != std::string::npos || (status != 2 && status != 4) || failed.file.empty())
            {
                return tool_failure("the preprocessor failed");
            }
            return refusal(failed);
        }
        if (!add_line_directives(3, out))
        {
            return tool_failure("cannot read the preprocessor's listing");
        }
        if (!m_directives.empty())
        {
            // the comparison goes by the names of the files, which such a directive changes; check_build_reading reports it
            return ReadingsResult {};
        }
        bool inconsistent {false};
        const std::optional<ReadingDifference> d {
            compare_build(annotated, e, out, m_cplusplus, m_header, m_shim, own_file, m_system_file, inconsistent)};
        if (inconsistent)
        {
            return ReadingsResult {3, "cerastes: internal error: a header of cerastes cannot be read, or declares an "
                                      "operator or an enumeration at its outermost level (record 0083 item 10)\n"};
        }
        if (d && d->literals && attempt < 2)
        {
            continue;
        }
        return d ? refusal(*d) : ReadingsResult {};
    }
}

bool TwoReadings::add_line_directives(int k, const std::string& output)
{
    std::string listing;
    if (!read_file(m_children[k].listing, listing))
    {
        return false;
    }
    // without a test of system files, every directive counts
    const std::function<bool(const std::string&)> none {[](const std::string&)
                                                        {
                                                            return false;
                                                        }};
    const auto found {line_directives(listing, output, m_cplusplus, m_system_file ? m_system_file : none)};
    if (!found)
    {
        return false;
    }
    m_directives.insert(found->begin(), found->end());
    return true;
}

ReadingsResult TwoReadings::check_build_reading() const
{
    if (!m_directives.empty())
    {
        std::string err;
        for (const auto& [file, line] : m_directives)
        {
            ReadingDifference d;
            d.file = file;
            d.line = line;
            err += render_error(d, "line_directive_in_verify", std::string(kLineMessage), m_cplusplus);
        }
        return ReadingsResult {2, err + summary(m_directives.size(), m_primary)};
    }
    if (m_build_words.empty())
    {
        return ReadingsResult {};
    }
    if (!m_build)
    {
        return ReadingsResult {3, "cerastes: error: the reading of the program as its build reads it was not compared "
                                  "(the program was not checked)\n"};
    }
    return *m_build;
}

ReadingsResult TwoReadings::finish(const std::function<bool(const std::string&)>& own_file)
{
    auto tool_failure = [](const std::string& why)
    {
        return ReadingsResult {3, "cerastes: error: " + why + " (the program was not checked)\n"};
    };
    // A difference between two string literals is run again: `__TIME__` and `__DATE__` follow the clock of each run.  Only runs
    // that read the same tokens pass.
    for (int attempt {0};; ++attempt)
    {
        std::string why;
        if (!wait(why))
        {
            return tool_failure(why);
        }
        std::string out[3];
        std::string err[3];
        bool internal {false};
        for (int k {0}; k < count(); ++k)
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
            internal = internal || err[k].find("nternal error") != std::string::npos;
        }
        if (WEXITSTATUS(m_children[0].status) != 0)
        {
            // the front end has just accepted this program
            return tool_failure("the preprocessor failed on the program as cerastes reads it");
        }
        // Where run `k` differs from the annotated one, or why it cannot be compared; `tool` where the tool failed
        bool tool {false};
        auto difference = [&](int k, const std::string& reading) -> std::optional<ReadingDifference>
        {
            if (const int status {WEXITSTATUS(m_children[k].status)}; status != 0)
            {
                ReadingDifference failed {first_error(err[k], reading)};
                // EDG's statuses for errors and catastrophic errors in the program.  An error of the program has a position;
                // an output that cannot be written (status 4 too) is the tool's failure.
                tool = internal || (status != 2 && status != 4) || failed.file.empty();
                return failed;
            }
            return k == 1 ? compare_readings(out[0], out[1], m_cplusplus, m_header)
                          : compare_user_first(out[0], out[1], out[2], m_cplusplus, own_file);
        };
        const std::optional<ReadingDifference> erased {difference(1, "another compiler's reading of the program")};
        std::optional<ReadingDifference> first;
        if (!tool && !erased && count() == 3)
        {
            first = difference(2, "with the -I directories first, as a compiler has them, the reading of the program");
        }
        if (tool)
        {
            return tool_failure("the preprocessor failed");
        }
        if (((erased && erased->literals) || (first && first->literals)) && attempt < 2)
        {
            stop();
            if (!spawn(why))
            {
                return tool_failure(why);
            }
            continue;
        }
        if (erased)
        {
            return ReadingsResult {2, render(*erased, "annotation_changes_program", filled(kMessage, {erased->what}),
                                             m_primary, m_cplusplus)};
        }
        if (count() == 3)
        {
            m_third = first
                          ? ReadingsResult {2, render(*first, "user_header_passed_by",
                                                      filled(kUserFirstMessage, {first->what}), m_primary, m_cplusplus)}
                          : ReadingsResult {};
        }
        for (int k {1}; k < count(); ++k)
        {
            if (WEXITSTATUS(m_children[k].status) == 0 && !add_line_directives(k, out[k]))
            {
                return tool_failure("cannot read the preprocessor's listing");
            }
        }
        if (!m_build_words.empty())
        {
            m_build = build_reading(out[0], out[1], own_file);
        }
        return ReadingsResult {};
    }
}

ReadingsResult TwoReadings::check_user_directories_first() const
{
    if (m_user_first.empty())
    {
        return ReadingsResult {};
    }
    if (!m_third)
    {
        return ReadingsResult {3, "cerastes: error: the reading with the -I directories first was not compared (the "
                                  "program was not checked)\n"};
    }
    return *m_third;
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
        err += render_error(d, d.ambiguous_text ? "ambiguous_source_text" : "unsupported_expression",
                            filled(d.ambiguous_text ? kAmbiguousMessage : kExpressionMessage, {d.what}), m_cplusplus);
    }
    return ReadingsResult {2, err + summary(found.size(), m_primary)};
}

std::vector<std::string> computed_noexcept_errors(const std::string& annotated,
                                                  const std::function<bool(const std::string&)>& system_file)
{
    std::vector<std::string> errors;
    for (const ReadingDifference& d : computed_noexcept_findings(annotated, system_file))
    {
        errors.push_back(render_error(d, "unsupported_expression", filled(kExpressionMessage, {d.what}), true));
    }
    return errors;
}

std::vector<ReadingDifference> empty_braces_findings(const std::string& annotated, const BracedNames& names,
                                                     const std::function<bool(const std::string&)>& system_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(annotated, true, s, line, file))
    {
        ReadingDifference d;
        d.file = s.files[file].name;
        d.line = line;
        d.what = "text that cannot be split into tokens";
        found.push_back(std::move(d));
        return found;
    }
    std::vector<Token> t;
    std::copy_if(s.tokens.begin(), s.tokens.end(), std::back_inserter(t),
                 [](const Token& k)
                 {
                     return !k.directive;
                 });
    SystemFiles in_system_file {s, system_file};
    const EmptyBraces braces {t, names};
    std::set<std::pair<std::string, unsigned long>> lines;
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (!braces.empty_braces(i) || (in_system_file(t[i].file) && in_system_file(t[i + 1U].file) &&
                                        (i == 0U || in_system_file(t[i - 1U].file))))
        {
            continue;
        }
        const std::optional<EmptyBraces::Refusal> r {braces.judge(i)};
        if (!r || !lines.emplace(s.files[t[r->at].file].name, t[r->at].line).second)
        {
            continue;
        }
        found.push_back(at_token(
            s, t[r->at],
            "an empty braced list behind " + r->what +
                (r->shared
                     ? ", a name that the program gives a variable or member and that a type has too, of the library or a computed "
                       "alias (rename it, or write its value behind `=`; record 0084)"
                     : " (of such a value the front end keeps the resulting type alone, not what named it, which GCC and Clang "
                       "may compute otherwise; write `T(0)` for a number, `T x{};` for an object; record 0084)")));
        found.back().column =
            column_before_braces(source_line(found.back().file, found.back().line), std::string(t[r->at].text));
    }
    return found;
}

ReadingsResult TwoReadings::check_empty_braces(const std::function<bool(const std::string&)>& system_file,
                                               const BracedNames* names) const
{
    if (names == nullptr)
    {
        return ReadingsResult {
            3, "cerastes: error: internal error: the names of the program are missing (the program was not checked)\n"};
    }
    const std::optional<std::string> annotated {output(false)};
    if (!annotated)
    {
        return ReadingsResult {
            3, "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n"};
    }
    const std::vector<ReadingDifference> found {empty_braces_findings(*annotated, *names, system_file)};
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

std::vector<std::string> optimized_call_errors(const std::vector<ReadingDifference>& found, bool cplusplus)
{
    std::vector<std::string> errors;
    for (const ReadingDifference& d : found)
    {
        errors.push_back(render_error(d, "config_macro_read", d.what, cplusplus));
    }
    return errors;
}

std::vector<ReadingDifference> written_list_findings(const std::string& annotated, const BracedNames& names,
                                                     const std::function<bool(const std::string&)>& system_file,
                                                     const std::function<bool(const std::string&)>& library_file)
{
    std::vector<ReadingDifference> found;
    Stream s;
    unsigned long line {0U};
    size_t file {0U};
    if (!tokenize(annotated, true, s, line, file))
    {
        ReadingDifference d;
        d.file = s.files[file].name;
        d.line = line;
        d.what = "text that cannot be split into tokens";
        found.push_back(std::move(d));
        return found;
    }
    std::vector<Token> t;
    std::copy_if(s.tokens.begin(), s.tokens.end(), std::back_inserter(t),
                 [](const Token& k)
                 {
                     return !k.directive;
                 });
    SystemFiles in_system_file {s, system_file};
    SystemFiles in_library_file {s, library_file};
    WrittenLists lists {t, names};
    lists.read_text(
        [&](size_t i)
        {
            return !in_library_file(t[i].file);
        },
        [&](size_t i)
        {
            return !in_system_file(t[i].file);
        });
    const std::vector<bool> asserted {lists.asserted()};
    std::set<std::pair<std::string, unsigned long>> lines;
    for (size_t i {0U}; i < t.size(); ++i)
    {
        if (asserted[i] || in_system_file(t[i].file))
        {
            continue;
        }
        const std::optional<WrittenLists::Refusal> r {lists.judge(i)};
        if (!r || !lines.emplace(s.files[t[r->at].file].name, t[r->at].line).second)
        {
            continue;
        }
        found.push_back(at_token(s, t[r->at], r->what));
        found.back().column =
            column_before_braces(source_line(found.back().file, found.back().line), std::string(t[r->at].text));
    }
    return found;
}

ReadingsResult TwoReadings::check_written_lists(const std::function<bool(const std::string&)>& system_file,
                                                const std::function<bool(const std::string&)>& library_file,
                                                const BracedNames* names) const
{
    if (names == nullptr)
    {
        return ReadingsResult {
            3, "cerastes: error: internal error: the names of the program are missing (the program was not checked)\n"};
    }
    const std::optional<std::string> annotated {output(false)};
    if (!annotated)
    {
        return ReadingsResult {
            3, "cerastes: error: cannot read the preprocessor's output (the program was not checked)\n"};
    }
    const std::vector<ReadingDifference> found {written_list_findings(*annotated, *names, system_file, library_file)};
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

std::vector<std::string> noreturn_errors(const std::string& erased,
                                         const std::function<bool(const std::string&)>& system_file,
                                         const NoreturnFacts& facts)
{
    std::vector<std::string> errors;
    for (const ReadingDifference& d : noreturn_findings(erased, system_file, facts))
    {
        errors.push_back(render_error(d, "unsupported_expression", filled(kExpressionMessage, {d.what}), true));
    }
    return errors;
}

namespace {

// A file as the file system knows it: files are compared by this, never by the spelling of their name
using FileIdentity = std::pair<std::uint64_t, std::uint64_t>;

std::optional<FileIdentity> identity_of(const std::string& name)
{
    struct stat info {};
    if (name.empty() || ::stat(name.c_str(), &info) != 0)
    {
        return std::nullopt;
    }
    return FileIdentity {static_cast<std::uint64_t>(info.st_dev), static_cast<std::uint64_t>(info.st_ino)};
}

std::optional<std::string> file_text(const std::string& name)
{
    std::ifstream in(name, std::ios::binary);
    if (!in)
    {
        return std::nullopt;
    }
    return std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

// One place where a name stands
struct NamePlace
{
    std::string file;
    unsigned long line {0U};
};

// The replacement list of a `-D` option, which the verify command line has checked: `-DNAME` or `-DNAME=LIST`
std::string replacement_of(const std::string& option)
{
    const size_t at {option.find('=')};
    return at == std::string::npos ? std::string("1") : option.substr(at + 1U);
}

constexpr const char kMeansTheSame[] {
    "a header means the same in every file only if nothing of this file comes before it; write it below the includes, "
    "or in a header"};

constexpr const char kOneLine[] {
    "this `#include` goes over lines in a way that is not supported: write it on one line"};

// The same for a `#define` whose name a protected file holds: below the includes a macro that the system headers read
// (`_GNU_SOURCE` and the like) would change nothing
constexpr const char kSystemName[] {
    "a header means the same in every file only if nothing of this file comes before it; if the system headers read this "
    "macro, define it in a header that every file includes first, and if not, define it below the includes"};

// What a report of the check of the includes says, in the order that decides which one a line keeps when several fall on it
enum class IncludeReport
{
    directive,
    live_text,
    header_end,
    reopened,
    builtin
};

// The check of the includes (record 0076 items 25 and 26)
class IncludesFirst
{
public:
    IncludesFirst(const IncludeFacts& facts, const std::string& primary, const std::vector<std::string>& macro_options,
                  bool cplusplus)
        : m_facts(facts), m_primary(primary), m_options(macro_options), m_cplusplus(cplusplus)
    {}

    ReadingsResult run(const std::optional<std::string>& annotated)
    {
        // a primary file that is opened again is refused for that alone: its markers name one file for both copies
        if (identify() && !judge_reopened() && prepare(annotated))
        {
            judge_directives();
            judge_live_text();
            judge_header_ends();
            judge_builtins();
        }
        if (!m_problem.empty())
        {
            return {3, "cerastes: error: internal error in the check of the includes: " + m_problem +
                           " (the program was not checked)\n"};
        }
        if (m_reports.empty())
        {
            return {};
        }
        std::string err;
        for (const auto& [line, kept] : m_reports)
        {
            ReadingDifference d;
            d.file = m_primary;
            d.line = line;
            err += render_error(d, "unsupported_annotation", kept.second, m_cplusplus);
        }
        return {2, err + summary(m_reports.size(), m_primary)};
    }

private:
    // The files, by identity
    bool identify()
    {
        const std::optional<FileIdentity> primary_id {identity_of(m_facts.primary)};
        if (!primary_id)
        {
            return fail("the primary file \"" + m_facts.primary + "\" cannot be found");
        }
        m_primary_id = *primary_id;
        for (const IncludeFile& f : m_facts.files)
        {
            const std::optional<FileIdentity> id {identity_of(f.name)};
            if (!id)
            {
                return fail("the file \"" + f.name + "\" cannot be found");
            }
            m_ids.push_back(*id);
            const auto [it, first] {m_user.try_emplace(*id, f.user)};
            if (!first && it->second != f.user)
            {
                return fail("the file \"" + f.name + "\" is read in two ways");
            }
        }
        return true;
    }

    // The directives of the primary file and the output, each read and checked against the records
    bool prepare(const std::optional<std::string>& annotated)
    {
        if (!annotated)
        {
            return fail("cannot read the preprocessor's output");
        }
        const std::optional<IncludeStream> stream {
            include_stream(*annotated, m_cplusplus,
                           [this](const std::string& name) -> std::optional<IncludeKind>
                           {
                               const std::optional<FileIdentity> id {identity_of(name)};
                               if (!id)
                               {
                                   return std::nullopt;
                               }
                               if (*id == m_primary_id)
                               {
                                   return IncludeKind::primary;
                               }
                               const auto it {m_user.find(*id)};
                               if (it == m_user.end())
                               {
                                   return std::nullopt;
                               }
                               return it->second ? IncludeKind::user_header : IncludeKind::protected_file;
                           })};
        if (!stream)
        {
            return fail("the preprocessor's output cannot be followed");
        }
        m_stream = *stream;
        // (a `#` inside a line leaves the markers unfollowed: the run is refused for it below)
        const bool followed {m_stream.hash_files.empty()};
        // the files that the output names and the files of the records are one set: they come from two runs of the front end
        std::set<FileIdentity> named;
        for (const std::string& name : m_stream.files)
        {
            named.insert(*identity_of(name));
        }
        std::set<FileIdentity> recorded(m_ids.begin(), m_ids.end());
        recorded.insert(m_primary_id);
        if (followed && named != recorded)
        {
            return fail("the preprocessor's output does not name the files that the front end opened");
        }
        if (!read_directives())
        {
            return false;
        }
        // the last include, as the records and as the output have it.  "Above" it is measured by the front end's line, the last
        // one of the directive (`m_cut`), never by where an entry of the scan begins
        unsigned long recorded_line {0U};
        for (const IncludeFile& f : m_facts.files)
        {
            if (f.user)
            {
                if (f.include_line == 0U)
                {
                    return fail("no line of the primary file brings in \"" + f.name + "\"");
                }
                recorded_line = std::max(recorded_line, f.include_line);
            }
        }
        // (the output names the line after the include's last one; the later of the two)
        m_cut =
            followed && m_stream.return_line != 0U ? std::max(recorded_line, m_stream.return_line - 1U) : recorded_line;
        if (!one_reading())
        {
            return false;
        }
        const PpDirective* last {include_at(recorded_line)};
        if (last == nullptr)
        {
            if (const PpDirective* d {include_before(recorded_line)}; d != nullptr)
            {
                report(d->line, IncludeReport::directive, kOneLine);
                return false;
            }
            return fail("line " + std::to_string(recorded_line) + " of the primary file, which brings in a header, " +
                        "holds no `#include` directive");
        }
        const PpDirective* returned {m_stream.return_line == 0U ? nullptr : include_at(m_stream.return_line - 1U)};
        if (followed && (returned == nullptr || returned->line != last->line))
        {
            return fail("the preprocessor's output returns from the last header at line " +
                        std::to_string(m_stream.return_line) + ", the front end's records at line " +
                        std::to_string(recorded_line));
        }
        m_last = last;
        // the scan's lines and the front end's are one count: the include line ends where the front end has it
        if (last->include_end_line != recorded_line)
        {
            report(last->line, IncludeReport::directive, kOneLine);
            return false;
        }
        // every macro definition and removal that the front end places above the last include is a line that the scan returned,
        // with that name and of that kind
        for (const IncludeMacroLine& m : m_facts.primary_macros)
        {
            if (m.line != 0U && m.line <= m_cut && !definition_at(m))
            {
                return fail("the scan of the primary file does not read the `#" +
                            std::string(m.undef ? "undef " : "define ") + m.name + "` of line " +
                            std::to_string(m.line) + " as the front end does");
            }
        }
        return true;
    }

    bool read_directives()
    {
        m_readings.clear();
        m_directives.clear();
        const std::optional<std::string> text {file_text(m_facts.primary)};
        std::string why;
        if (!text || !pp_directives(*text, m_cplusplus, m_readings, why) || m_readings.empty())
        {
            return fail("the directives of the primary file cannot be read: " + why);
        }
        m_directives = m_readings.front();
        return true;
    }

    static bool same_directive(const PpDirective& a, const PpDirective& b)
    {
        return std::tie(a.line, a.col, a.last_line, a.include_end_line, a.name_line, a.name, a.words, a.line_words) ==
               std::tie(b.line, b.col, b.last_line, b.include_end_line, b.name_line, b.name, b.words, b.line_words);
    }

    // Item 25, "One reading": every reading has the same directive lines up to the last include; else the first line that differs
    // is refused.  True where they agree
    bool one_reading()
    {
        unsigned long differs {0U};
        const auto up_to_cut = [this](const std::vector<PpDirective>& all, std::size_t k)
        {
            return k < all.size() && all[k].line <= m_cut;
        };
        for (const std::vector<PpDirective>& other : m_readings)
        {
            std::size_t k {0U};
            while (up_to_cut(m_directives, k) && up_to_cut(other, k) && same_directive(m_directives[k], other[k]))
            {
                ++k;
            }
            unsigned long at {up_to_cut(m_directives, k) ? m_directives[k].line : 0UL};
            if (up_to_cut(other, k))
            {
                at = at == 0U ? other[k].line : std::min(at, other[k].line);
            }
            if (at != 0U)
            {
                differs = differs == 0U ? at : std::min(differs, at);
            }
        }
        if (differs == 0U)
        {
            return true;
        }
        report(
            differs, IncludeReport::directive,
            "whether this line is a directive depends on how a literal above it is read (a `'` directly after a number "
            "and before `$` or a character outside ASCII): put a blank between the number and the quote");
        return false;
    }

    bool fail(const std::string& why)
    {
        if (m_problem.empty())
        {
            m_problem = why;
        }
        return false;
    }

    static bool is_include(const std::string& name)
    {
        return name == "include" || name == "include_next" || name == "import";
    }

    // The `#include` line of the primary file that line `line` belongs to (null: none): the narrowest reading of a directive, or
    // the comments behind the header name
    const PpDirective* include_at(unsigned long line) const
    {
        for (const PpDirective& d : m_directives)
        {
            if (is_include(d.name) && d.line <= line && line <= d.include_end_line)
            {
                return &d;
            }
        }
        return nullptr;
    }

    // The last include line at or before `line`: for the report of an include that cannot be placed exactly
    const PpDirective* include_before(unsigned long line) const
    {
        const PpDirective* found {nullptr};
        for (const PpDirective& d : m_directives)
        {
            if (is_include(d.name) && d.line <= line)
            {
                found = &d;
            }
        }
        return found;
    }

    // The line of the `#` of the `#include` that the front end's `line` names (0: none)
    unsigned long include_line_for(unsigned long line) const
    {
        const PpDirective* d {line == 0U ? nullptr : include_at(line)};
        if (d == nullptr && line != 0U)
        {
            d = include_before(line);
        }
        return d != nullptr ? d->line : 0U;
    }

    // Whether the scan has the `#define` or `#undef` that the front end records: the line, the kind and the name
    bool definition_at(const IncludeMacroLine& m) const
    {
        for (const PpDirective& d : m_directives)
        {
            if (d.name == (m.undef ? "undef" : "define") && !d.words.empty() && d.words.front() == m.name &&
                ((d.line <= m.line && m.line <= d.last_line) || d.name_line == m.line))
            {
                return true;
            }
        }
        return false;
    }

    // Whether the macro call `u` is one that a directive evaluates: on the lines of an `#if`, `#elif` or `#include`, by the
    // narrowest reading (the front end expands nothing on another directive).  Every directive that reads hold there must say so
    bool evaluated_by_directive(const IncludeRootUse& u) const
    {
        bool found {false};
        for (const PpDirective& d : m_directives)
        {
            if (u.line < d.line || u.line > d.last_line)
            {
                continue;
            }
            if ((d.name != "if" && d.name != "elif" && d.name != "include") || !u.end_in_primary ||
                u.end_line < d.line || u.end_line > d.last_line)
            {
                return false;
            }
            found = true;
        }
        return found;
    }

    std::string last_include() const
    {
        std::string s {"`#" + m_last->name};
        for (const std::string& w : m_last->words)
        {
            s += " " + w;
        }
        return s + "`";
    }

    std::string above() const
    {
        return "this stands above " + last_include() + " (line " + std::to_string(m_last->line) + ")";
    }

    // One report for each line: the first in the order of IncludeReport, and of those the first made
    void report(unsigned long line, IncludeReport kind, const std::string& what)
    {
        const auto [it, first] {m_reports.try_emplace(line, kind, what)};
        if (!first && kind < it->second.first)
        {
            it->second = {kind, what};
        }
    }

    // The `#include` line of the primary file that brings in the file record `k`
    unsigned long include_line_at(size_t k)
    {
        const unsigned long line {include_line_for(m_facts.files[k].include_line)};
        if (line == 0U)
        {
            fail("no `#include` line of the primary file for a file that was read");
        }
        return line;
    }

    // The `#include` line of the primary file that brings in the file of identity `id` (the last include where the file is the
    // primary one itself); 0: none
    unsigned long include_line_of(const FileIdentity& id)
    {
        unsigned long line {0U};
        for (size_t k {0U}; k < m_ids.size(); ++k)
        {
            if (m_ids[k] == id && m_facts.files[k].include_line != 0U)
            {
                const unsigned long at {include_line_for(m_facts.files[k].include_line)};
                line = at != 0U ? at : m_facts.files[k].include_line;
            }
        }
        if (line == 0U && id == m_primary_id)
        {
            line = m_last->line;
        }
        if (line == 0U)
        {
            fail("no `#include` line of the primary file for a file that was read");
        }
        return line;
    }

    // Item 25: the primary file is read once.  True when it was opened again (or that cannot be told)
    bool judge_reopened()
    {
        bool reopened {false};
        for (size_t k {0U}; k < m_ids.size(); ++k)
        {
            if (m_ids[k] != m_primary_id)
            {
                continue;
            }
            reopened = true;
            if (m_directives.empty() && !read_directives())
            {
                break;
            }
            const unsigned long line {include_line_for(m_facts.files[k].include_line)};
            if (line == 0U)
            {
                fail("no `#include` line of the primary file for the copy of itself that was read");
                break;
            }
            const std::string& by {m_facts.files[k].includer};
            const std::optional<FileIdentity> by_id {identity_of(by)};
            const std::string copy {"\"" + m_facts.files[k].name + "\""};
            const bool by_itself {by.empty() || (by_id && *by_id == m_primary_id)};
            report(line, IncludeReport::reopened,
                   (by_itself ? "this file includes itself (as " + copy + ")"
                              : "the header \"" + by + "\" includes this file (as " + copy + ")") +
                       ": that copy is read with what stands below the include, so it would not mean the same in every "
                       "file: put what both need into a header");
        }
        return reopened;
    }

    // Item 25: the directives of the primary file above the last include, and the directive that opens the last header
    void judge_directives()
    {
        if (m_last->name != "include")
        {
            report(m_last->line, IncludeReport::directive,
                   "the header here is brought in by `#" + m_last->name +
                       "`, which is not supported: bring it in with `#include`");
        }
        std::vector<const PpDirective*> defines;
        for (const PpDirective& d : m_directives)
        {
            if (d.line > m_cut)
            {
                break;
            }
            // the include itself
            if (&d == m_last)
            {
                continue;
            }
            static const std::set<std::string> accepted {"include",  "if",   "ifdef", "ifndef", "elif",    "elifdef",
                                                         "elifndef", "else", "endif", "error",  "warning", ""};
            if (accepted.count(d.name) != 0U)
            {
                continue;
            }
            // an accepted form reads the same from the lines of the narrowest reading alone
            if (d.name == "pragma" && d.words == d.line_words && pp_accepted_pragma(d.words) && !d.words.empty() &&
                (d.words.front() == "once" ||
                 (d.words.front() == "GCC" && d.words.size() > 1U && d.words[1U] == "diagnostic")))
            {
                continue;
            }
            if (d.name == "define" && !d.words.empty() && is_name(d.words.front()))
            {
                defines.push_back(&d);
                continue;
            }
            report(d.line, IncludeReport::directive, above() + ": " + kMeansTheSame);
        }
        if (!defines.empty())
        {
            judge_defines(defines);
        }
    }

    static bool is_name(const std::string& w)
    {
        return !w.empty() && is_id_start(w.front()) &&
               std::all_of(w.begin(), w.end(),
                           [](char c)
                           {
                               return is_id_start(c) || is_digit(c);
                           });
    }

    // Item 25 (i) and (ii): the name of each `#define` is in no other file of the run and expanded in none
    void judge_defines(const std::vector<const PpDirective*>& defines)
    {
        std::map<std::string, NamePlace> found;
        std::set<std::string> system_names; // those that a protected file holds
        std::set<std::string> wanted;
        for (const PpDirective* d : defines)
        {
            wanted.insert(d->words.front());
        }
        std::set<FileIdentity> read;
        for (size_t k {0U}; k < m_ids.size(); ++k)
        {
            if (m_ids[k] == m_primary_id || !read.insert(m_ids[k]).second)
            {
                continue;
            }
            const std::string& name {m_facts.files[k].name};
            const std::optional<std::string> text {file_text(name)};
            std::vector<PpIdentifier> ids;
            std::string why;
            if (!text)
            {
                fail("cannot read \"" + name + "\"");
                return;
            }
            // a protected file is read by no rule of a verified file: its every run of name characters counts
            if (!m_facts.files[k].user)
            {
                ids = pp_raw_scan(*text).runs;
            }
            else if (!pp_identifiers(*text, m_cplusplus, ids, why))
            {
                fail("cannot read \"" + name + "\": " + why);
                return;
            }
            for (const PpIdentifier& x : ids)
            {
                if (wanted.count(x.name) != 0U)
                {
                    found.try_emplace(x.name, NamePlace {name, x.line});
                    if (!m_facts.files[k].user)
                    {
                        system_names.insert(x.name);
                    }
                }
            }
        }
        for (const std::string& option : m_options)
        {
            for (const PpIdentifier& x : pp_raw_scan(replacement_of(option)).runs)
            {
                if (wanted.count(x.name) != 0U)
                {
                    found.try_emplace(x.name, NamePlace {"the command line's " + option, 0U});
                }
            }
        }
        for (const PpDirective* d : defines)
        {
            const std::string& name {d->words.front()};
            std::string why;
            if (const auto it {found.find(name)}; it != found.end())
            {
                why = "the name `" + name + "` is also in " +
                      (it->second.line == 0U ? it->second.file
                                             : "\"" + it->second.file + "\", line " + std::to_string(it->second.line));
            }
            else if (const auto at {m_facts.expanded_elsewhere.find(name)}; at != m_facts.expanded_elsewhere.end())
            {
                why = "the macro `" + name + "` is also expanded " +
                      (at->second.first.empty()
                           ? std::string("at a place that is not known")
                           : "in \"" + at->second.first + "\", line " + std::to_string(at->second.second));
            }
            if (!why.empty())
            {
                report(d->line, IncludeReport::directive,
                       above() + ", and " + why + ": " +
                           (system_names.count(name) != 0U ? kSystemName : kMeansTheSame));
            }
        }
    }

    // N1 and N2 (i): no live text of the primary file above the last include, one report at its first line
    void judge_live_text()
    {
        unsigned long first {m_stream.own_line};
        for (const IncludeRootUse& u : m_facts.primary_uses)
        {
            if (u.line > m_cut)
            {
                continue;
            }
            if (u.line != 0U && evaluated_by_directive(u))
            {
                continue;
            }
            const unsigned long line {u.line == 0U ? m_last->line : u.line};
            first = first == 0U ? line : std::min(first, line);
        }
        if (first != 0U)
        {
            m_live_text = true;
            report(first, IncludeReport::live_text, above() + ": " + kMeansTheSame);
        }
    }

    // Item 26: what a user header begins it ends.  Asked only where item 25 finds no live text of the primary file, which would
    // be what finishes it
    void judge_header_ends()
    {
        if (m_live_text)
        {
            return;
        }
        // a macro call or a `#` line that is cut is the cause where both show, so it is told first
        for (const size_t k : m_facts.unfinished)
        {
            report(include_line_at(k), IncludeReport::header_end,
                   header_open("a macro call that starts in \"" + m_facts.files[k].name +
                               "\" does not end there: write the whole call in that header"));
        }
        for (const std::string& name : m_stream.hash_files)
        {
            const std::optional<FileIdentity> id {identity_of(name)};
            report(include_line_of(*id), IncludeReport::header_end,
                   header_open("a macro call or a `#` line in \"" + name +
                               "\" is cut at the end of a file: write the whole of it in that header"));
        }
        if (m_stream.unfinished || m_stream.continued)
        {
            report(m_last->line, IncludeReport::header_end,
                   header_open("in \"" + m_stream.end_file + "\", line " + std::to_string(m_stream.end_line) + ", " +
                               m_stream.end_what +
                               (m_stream.unfinished ? ": finish it in that header"
                                                    : ": write a `;` after it in that header, or a declaration that "
                                                      "begins with a name")));
        }
    }

    static std::string header_open(const std::string& what)
    {
        return "the header brought in here does not end what it begins, so the text after the include can finish it: " +
               what;
    }

    // Item 25: `__BASE_FILE__` and `__INCLUDE_LEVEL__` name the including file
    void judge_builtins()
    {
        static const std::array<const char*, 2U> kBuiltins {"__BASE_FILE__", "__INCLUDE_LEVEL__"};
        auto say = [](const std::string& builtin, const std::string& where, const char* out_of)
        {
            const char* const what {builtin == "__BASE_FILE__" ? "which is the name of the file that is compiled"
                                                               : "which counts how deep the `#include`s are"};
            return "a header brought in here uses `" + builtin + "` " + where + ", " + what +
                   ", so it does not mean the same in every file: take it out of " + out_of;
        };
        std::set<FileIdentity> read;
        for (size_t k {0U}; k < m_ids.size(); ++k)
        {
            if (!m_facts.files[k].user || !read.insert(m_ids[k]).second)
            {
                continue;
            }
            const std::string& name {m_facts.files[k].name};
            const std::optional<std::string> text {file_text(name)};
            std::vector<PpIdentifier> ids;
            std::string why;
            if (!text || !pp_identifiers(*text, m_cplusplus, ids, why))
            {
                fail("cannot read \"" + name + "\"");
                return;
            }
            for (const PpIdentifier& x : ids)
            {
                for (const char* b : kBuiltins)
                {
                    if (x.name == b)
                    {
                        report(include_line_of(m_ids[k]), IncludeReport::builtin,
                               say(b, "(in \"" + name + "\", line " + std::to_string(x.line) + ")", "the header"));
                    }
                }
            }
        }
        for (const size_t k : m_facts.base_file_uses)
        {
            report(include_line_at(k), IncludeReport::builtin,
                   say("__BASE_FILE__", "(in \"" + m_facts.files[k].name + "\")", "the header"));
        }
        for (const std::string& option : m_options)
        {
            for (const PpIdentifier& x : pp_raw_scan(replacement_of(option)).runs)
            {
                for (const char* b : kBuiltins)
                {
                    if (x.name == b)
                    {
                        report(m_last->line, IncludeReport::builtin,
                               say(b, "(through the command line's " + option + ")", "the option"));
                    }
                }
            }
        }
    }

    const IncludeFacts& m_facts;
    const std::string& m_primary;
    const std::vector<std::string>& m_options;
    bool m_cplusplus {false};
    std::string m_problem;
    FileIdentity m_primary_id;
    std::vector<FileIdentity> m_ids; // of m_facts.files
    std::map<FileIdentity, bool> m_user;
    IncludeStream m_stream;
    std::vector<std::vector<PpDirective>> m_readings; // of the primary file, the front end's first
    std::vector<PpDirective> m_directives;            // the front end's
    const PpDirective* m_last {nullptr};
    unsigned long m_cut {0U}; // the last line of the last include, as the front end has it
    std::map<unsigned long, std::pair<IncludeReport, std::string>> m_reports;
    bool m_live_text {false}; // item 25 found live text of the primary file above the last include
};

} // namespace

ReadingsResult check_includes_first(const IncludeFacts& facts, const std::optional<std::string>& annotated,
                                    const std::string& primary, const std::vector<std::string>& macro_options,
                                    bool cplusplus)
{
    if (!facts.collected)
    {
        return {3,
                "cerastes: error: internal error in the check of the includes: the front end's records were not read "
                "(the program was not checked)\n"};
    }
    // a user header is a file other than the primary one: a run that opens none is not touched, whatever else it opens
    const std::optional<FileIdentity> primary_id {identity_of(facts.primary)};
    bool user_header {false};
    for (const IncludeFile& f : facts.files)
    {
        user_header = user_header || (f.user && (!primary_id || identity_of(f.name) != primary_id));
    }
    if (!user_header)
    {
        return {};
    }
    return IncludesFirst(facts, primary, macro_options, cplusplus).run(annotated);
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
