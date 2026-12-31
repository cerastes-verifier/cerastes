// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The identifiers of a source text, found the way the preprocessor reads it (decision 0074 item 18, the preprocessor channel):
// the preprocessing tokens of the text outside comments, string literals and header names, a line splice removed first.  A raw
// string literal (C++: delimiter and content) and the content of a character literal are read as identifiers all the same: a failed
// or unchecked `##` makes the front end lex the joined text again, and the quote that opened the literal then opens another token
// (the digit separator of a pp-number: Audit G6; an ordinary string literal too, when the left operand ends in an unterminated
// literal or a stray quote: Audit G7, round 7, which is why the reader also reports the unterminated literals and the
// `## p ##` sites).  No EDG headers: the back end calls it on the files the front end read and on the text of a macro.
//
// Two jobs, two functions.  `pp_identifiers` answers which identifiers a text holds (the union of its readings).  `pp_ambiguities`
// answers whether the front end, GCC and Clang read the text alike at all (decision 0074 item 18, question 679): where they do not,
// cerastes could verify another program than the one that is built, and the back end refuses it (`ambiguous_source_text`).
#pragma once

#include <optional>
#include <set>
#include <string>
#include <vector>

namespace cerastes {

struct PpIdentifier
{
    std::string
        name; // as the preprocessor spells it: a universal character name that designates an ASCII character is that character
    unsigned long line;     // 1-based, in the file as written (a splice does not renumber)
    unsigned long col;      // 1-based, of the identifier's first character
    bool attribute {false}; // it stands between a `[[` and its `]]`, in every reading
};

// The `defined`s of one list: an `#if` or `#elif` line, or the replacement list of a macro (decision 0011 item 4 (h)).  A `(`
// opened after nothing, an operator, `(` or `defined` groups; after anything else (a name, `)`, a number) it can be a macro
// call's, whose argument GCC and Clang expand before `defined` is read, and the front end does not.
struct PpDefined
{
    bool defined {false}; // the list holds a `defined`
    // one of them stands inside a parenthesis that can be a call's, or is followed by something else than a name, `(name)` or the
    // end of the list
    bool refused {false};
    bool balanced {true};                 // every parenthesis of the list is closed in it, and opened in it
    std::vector<std::string> in_argument; // the names that stand inside a parenthesis that can be a call's
    bool in_call {false};                 // the text ends inside a parenthesis that can be a call's
};

// The `defined`s of `text` from `from` to the end of its line (a comment over lines does not end it)
PpDefined pp_defined_uses(const std::string& text, size_t from, bool cplusplus);

// A name followed by `(`, one number of ASCII letters and digits and `)` (decision 0011 item 4 (f))
struct PpNumbered
{
    std::string name;
    std::string number; // as written
};

// A use `M(n)` of a macro's replacement list (decision 0011 item 4): `M`, the number as written, and the number's place
struct PpNumberUse
{
    std::string name;
    std::string number;
    unsigned long line;
    unsigned long col;
};

// An `#if` or `#elif` line of a text (decision 0011 item 4, question 683), a skipped group included
struct PpCondition
{
    unsigned long line {0U};            // of the directive's name
    std::vector<std::string> names;     // the identifiers on the line: the roots of the macros that the line reaches
    std::vector<std::string> constants; // the constants of `PpHazards::constants` that the line writes
    // The names that the paste rule follows (decision 0011 item 4 (f)): those followed by `(`, one plain number and `)` are in
    // `numbered`, every other one in `bare`; the operand of a `defined` that only `defined` and its operands stand before on the
    // line is in neither (it is not expanded)
    std::vector<std::string> bare;
    std::vector<PpNumbered> numbered;
    // for a computed include: the whole operand is one identifier (decision 0011 item 4 (g))
    bool one_name {false};
    PpDefined defined; // of a condition's line (decision 0011 item 4 (h))
    // a condition's line holds a string literal (decision 0011 item 4 (j))
    bool string_literal {false};
};

// A `#pragma` line of a text, a skipped group and a macro's argument included (decision 0017, the amendment "a closed list of
// accepted pragmas").  A directive that goes over lines (a comment, a splice) is one entry.
struct PpPragma
{
    unsigned long line {0U};      // of the `#` (or `%:`)
    unsigned long last_line {0U}; // of the directive's last character
    unsigned long col {0U};       // of the `#`
    // The preprocessing tokens after `pragma`, splices and comments gone: a literal with its prefix is one, `GCC` is as
    // written (no word of an accepted form is expanded)
    std::vector<std::string> words;
    std::string text; // the words, a blank where the text had blanks or comments between
};

// Whether the line is on the closed list: `once`; `push_macro("NAME")` or `pop_macro("NAME")`; `GCC diagnostic` with `push`,
// `pop`, or `ignored`, `warning` or `error` and one ordinary string literal; and nothing after.  Also true for `GCC
// system_header` with nothing after, which is not on the list: it has refusals of its own (pp_scan.cpp).
bool pp_accepted_pragma(const std::vector<std::string>& words);

// A directive line of a text (record 0076 item 25, S18): every logical line whose first token is `#` or `%:`, a skipped group and a
// macro's argument included.  The readings of a text can differ in what a directive line is: `pp_directives` keeps them apart.
struct PpDirective
{
    unsigned long line {0U}; // of the `#` (or `%:`)
    // The narrowest reading (after S18's Audit H): `line` and the lines that a backslash right before the newline joins to it,
    // decided on the raw text, no literal and no comment read.  A block comment that goes over lines ends it
    unsigned long last_line {0U};
    // Of an include line with a `<...>` or `"..."` header name and nothing but comments behind it: the line on which they end (a
    // header name has no escapes and no literal stands before it); else `last_line`.  Not an exemption: only to find the line
    unsigned long include_end_line {0U};
    unsigned long name_line {0U}; // of the macro's name of a `#define` or `#undef` (only comments can stand before it)
    unsigned long col {0U};       // of the `#`
    std::string
        name; // the token after the `#`, a universal character name read as the preprocessor spells it; "" for the null directive
    // The preprocessing tokens after the name, splices and comments gone; a header name `<...>` of an `#include` line is one, and the
    // macro name of a `#define` or `#undef` is read as `name` is
    std::vector<std::string> words;
    // The same words, read from the lines of the narrowest reading alone
    std::vector<std::string> line_words;
};

struct PpHazards
{
    std::vector<PpPragma> pragmas; // every `#pragma` line, sorted by line
    std::vector<PpIdentifier> empty_middle;
    std::vector<PpIdentifier> unterminated;
    // Every `#embed` directive (name "#embed", at the directive's name) and every `__has_embed`, `__has_include` and `__has_include_next`
    // token (named as written), wherever the text writes it, a skipped group included (record 0075 item 10 (h), question 642): the bytes
    // of a file of the translation environment, or a condition on which files exist there.
    std::vector<PpIdentifier> embeds;
    // The identifier that comes immediately after the directive name of a `#define` or an `#undef` (blanks and comments between are
    // skipped; any other token in between, or no identifier, leaves none): the macro name that the directive writes (decision 0011 item 4,
    // "No configuration macro read in a verified file": writing a macro is not reading it).  Such an identifier is also in `out`.  The two
    // readings of an unterminated literal (below) are intersected here: a position is an operand only when both readings say so.
    std::vector<PpIdentifier> macro_operands;
    // The identifier that a presence test names (record 0011 (6)): the operand of `defined` in an `#if` or `#elif` line, and the first
    // identifier of an `#ifdef`, `#ifndef`, `#elifdef` or `#elifndef` line.  Its value is not read there.  Intersected over the
    // readings.  Such an identifier is also in `out`.
    std::vector<PpIdentifier> presence_operands;
    // Decision 0011 item 4, "No text that the front end's preprocessor evaluates otherwise than the compilers" (question 683):
    // the variadic parameter (`__VA_ARGS__` or `args` of `args...`) that the GNU comma form `, ## ` comes before, at its own place;
    std::vector<PpIdentifier> comma_pastes;
    // a `#pragma push_macro` or `pop_macro` that `( "NAME" )` does not follow (one unprefixed string literal of identifier
    // characters, then the end of the line), at the pragma's word;
    std::vector<PpIdentifier> pragma_arguments;
    // every `u`, `U` or `u8` character constant, every integer constant above 2^64 - 1 and every one above 2^63 - 1 that is
    // decimal without a `u`, or has another suffix than `u` and `l` (name: the token);
    std::vector<PpIdentifier> constants;
    // of a macro's replacement list (`macro_params` given), every use `M(n)`, `n` one number, that every expansion of the list
    // reads as that use: `M` is no parameter of the list, no `##` stands before `M` or after the `)`, and every parenthesis open
    // around the use groups (none was opened right after a name or a `)`, the test of (h)).  (d) judges such a number of a system
    // list by what `M` is, and (f) accepts a paste only where every occurrence of its macro's name is such a use.  A use that not
    // every reading of the text sees is left out;
    std::vector<PpNumberUse> number_calls;
    // the `#if` and `#elif` lines, sorted by line, one entry for each;
    std::vector<PpCondition> conditions;
    // the `#include`, `#include_next`, `#import` and `#embed` lines whose first token is neither `<` nor a `"` literal (a computed
    // include), with the identifiers on them;
    std::vector<PpCondition> computed_includes;
    // every `x ## y` of a replacement list whose left operand `x` is no parameter (the GNU comma form `, ##` apart), at the
    // right operand;
    std::vector<PpIdentifier> text_pastes;
    // every `x ## y` of a replacement list whose two operands are parameters of the list (`__VA_ARGS__` and `__VA_OPT__(..)`
    // included), at the right operand: the program's arguments decide what such a paste forms (`__CONCAT`).
    std::vector<PpIdentifier> parameter_pastes;
    // every name that a `#define` gives a macro or one of its parameters and that holds a character outside ASCII (decision 0011
    // item 4 (i)), at its place; `name` is the macro's name as written;
    std::vector<PpIdentifier> non_ascii_names;
    // every string literal, at its quote or prefix (name: `R"` for a raw string's prefix before a quote, else `"`; decision 0011
    // item 4 (j)).
    std::vector<PpIdentifier> strings;
    // every directive line of one reading, in the order of the text (record 0076 item 25, S18); `pp_identifiers` leaves it empty
    std::vector<PpDirective> directives;
};

// Appends every identifier of `text` to `out`, in order.  `cplusplus`: raw string literals are read (C has none).  False when the
// text could not be read exactly (an unterminated raw string literal): `why` says what; `out` then holds what was found before.
// A pp-number is no identifier, but the front end lexes the text of an invalid `##` again (#1665), so every maximal run of identifier
// characters inside one is reported: a run that starts with a letter or `_` (`_Pragma` in `1e+_Pragma`) in `out`, with its own
// position, and a run that starts with a digit (`1e` there, `202002L`) in `numbers`, when given, which a paste can join to an
// identifier or another run (so do the encoding prefixes of the literals, `L`, `u8`, `R`).  `unchecked_pastes`, when given, receives the
// place of every `__VA_OPT__`, `__VA_ARGS__` or named variadic parameter (`args...`, declared on the same logical line, or
// `variadic_param`: the one of the macro whose replacement list this text is) whose previous token is `##` or `%:%:`, other than the
// GNU form `, ## __VA_ARGS__`: the front end does not check that such a paste forms one token (no #1665).
// `hazards`, when given, receives the places of the two things round 7 refuses (record 0074 item 18, "The unchecked paste"):
//  * `empty_middle`: in a function-like macro's replacement list (the text of a `#define` line, or `macro_params` given: the text is
//    one macro's replacement list and `macro_params` are its parameter names, `__VA_ARGS__` included when it is variadic), a parameter
//    `p` between two pastes, `## p ##` (or `%:%:`), unless both outer operands are identifiers written in the list (not parameters,
//    `__VA_ARGS__`, `__VA_OPT__`, stringized parameters, numbers, literals or punctuators).  The front end checks a paste only after
//    a non-empty operand (macro.c `prev_sect_len != 0`), so with `p` empty the paste onto the right operand is not checked and the
//    joined text is lexed again; two identifiers join into one identifier, which nothing re-splits.  The name is the parameter's, the
//    position its own.  A chain `a ## p ## q ## c` is read middle by middle (`p` has the parameter `q` on its right, `q` the parameter
//    `p` on its left).  A `#define` parameter list the reader cannot read makes every identifier a parameter.
//  * `unterminated`: an unterminated character or string literal (any encoding prefix), at the start of its token (name: its text).
//  * `embeds`: the `#embed` directives and the `__has_embed`, `__has_include` and `__has_include_next` tokens (M4.6 Audit C1, B2; question 642).
//  * `macro_operands`: the macro name that a `#define` or `#undef` writes (M4.6 session 10, question 667).
//  * `presence_operands`: the name that a presence test tests (record 0011 (6)).
//  * `comma_pastes`, `pragma_arguments`, `constants`, `conditions`, `computed_includes`, `text_pastes`, `parameter_pastes`,
//    `non_ascii_names`, `strings`: decision 0011 item 4 (M4.6 session 11, question 683).
bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers = nullptr, std::vector<PpIdentifier>* unchecked_pastes = nullptr,
                    const std::string& variadic_param = std::string(), PpHazards* hazards = nullptr,
                    const std::set<std::string>* macro_params = nullptr);

// The directive lines of `text` (`PpHazards::directives`) as each reading of the reader above has them, the front end's first.
// False when the text could not be read exactly (`why` says what).
bool pp_directives(const std::string& text, bool cplusplus, std::vector<std::vector<PpDirective>>& readings,
                   std::string& why);

// The names of a directive that stand only as an operand of `defined`, `#ifdef`, `#ifndef` or their kin, in either reading of
// its words (record 0011 (6)): none of them is expanded there, so that a condition that names one does not reach its
// replacement list.  A name that also stands elsewhere on the line is none.
std::set<std::string> pp_unexpanded_names(const PpDirective& d);

// The raw bytes of a text, line splices joined, read by no tokenizer (decision 0011 item 4 (b), Audit A2's B1): `paste` when the two characters
// `##` or the four `%:%:` occur anywhere (comments, string and character literals and skipped groups included), and every maximal run of
// identifier characters (letters, digits, `_`, `$`, bytes from 0x80) with its place.  The paste gate and the reach of the formed-name route
// rest on these, not on the reader, so that a quote the reader pairs differently from the front end cannot hide a `##` or a name.
struct PpRawScan
{
    bool paste {false};
    std::vector<PpIdentifier> runs;
};

PpRawScan pp_raw_scan(const std::string& text);

// The raw reading of a system file (decision 0011 item 4, question 1714, Audit F2's B1), beside `pp_identifiers`, which reads a
// file exactly only where a null character and `__has_include` are refused elsewhere, as they are in a verified file only.  A
// superset on purpose: over the text with line splices joined, at any position, comments and literals not skipped, every `#` or
// `%:` followed by blanks, null characters or `/*...*/` comments and then `if`, `elif` or `define`.
struct PpRawLines
{
    // of each `if` and `elif`: `line`, `names`, `constants`, `bare` and `numbered`, from the rest of the line, extended past the
    // `*/` of every `/*` that stands on it; every run of identifier characters is a name (no `defined` operand is left out),
    // every number and every `u`, `U` or `u8` before a `'` is judged for `constants`
    std::vector<PpCondition> conditions;
    // the line of each of these conditions whose text holds a raw string's prefix (`R`, `LR`, `uR`, `UR`, `u8R`) directly
    // before a `"`: in C++ a raw string carries the condition over the line's end, which this reading does not follow
    std::vector<unsigned long> raw_strings;
    // of each `define`: the macro's name, where it or a parameter of it holds a character outside ASCII or a universal
    // character name (item 4 (i)), at that place
    std::vector<PpIdentifier> non_ascii_names;
};

PpRawLines pp_raw_lines(const std::string& text);

// Whether the `#if` or `#elif` lines of `text` may write a constant of `PpHazards::constants` or name a macro of `names`
// (decision 0011 item 4, question 1714), or a `#define` of it may give a name of `PpHazards::non_ascii_names` (1715): a test over the bytes, line splices joined, comments and literals included, that may say
// yes where the reader finds nothing and never says no where it or `pp_raw_lines` finds one, so that a system file it says no
// for needs neither reading.  Yes for: a null character; a raw string's prefix before a `"`; a run of identifier characters that is in `names` or holds a byte from 0x80; `u`, `U` or `u8` before a `'`; a `\u`,
// `\U` or `\N{` (a universal character name can spell a name); and 18 or more characters of a number (the shortest such constant is
// `0x8000000000000000`), digit separators not counted.
bool pp_may_hold_constant(const std::string& text, const std::set<std::string, std::less<>>& names);

// Decision 0074 item 18, "The rule for them" (M4.6 session 11): a place that the front end, GCC 16 and Clang 21 do not all read
// alike, or where that is not known.  `--std=c23` and `--std=c++20`; GNU C modes, trigraphs and the older standards are outside it.
struct PpAmbiguity
{
    unsigned long line {0U}; // 1-based, in the file as written
    std::string cause;       // a noun phrase with its remedy, for the diagnostic
    // Rules (1) and (4): the back end reports them only for a file whose identifiers it read (no `preprocessor_scan_incomplete`
    // and no unterminated literal, each a refusal of its own), so that a program refused for those keeps exactly its errors.
    bool only_if_read {false};
};

// The places of a file's text, sorted by line, one for each line:
//  (1) a line's end read in two ways: after the splices are removed the text is read five times (the front end in live text and in a
//      skipped group, GCC, Clang in live text and in a skipped group), which differ in three things only: a `'` after a number (a
//      digit separator, or in the front end's skipped groups the start of a character literal), which `<...>` and `"..."` of an
//      `#include` line are header names (GCC reads every string and character literal of such a line without escapes), and whether
//      the rest of a `#warning`, `#error` or `#pragma mark` line is raw text.  At each newline, and at the end of the text, a
//      reading is in code, a block comment or a raw string literal (with its delimiter); the first where the five differ is
//      reported.
//  (2) the floor, which rests on none of that: on an `#include`, `#include_next`, `#import`, `#embed`, `#warning`, `#error` or
//      `#pragma mark` line, live or skipped, a `/*` that no `*/` after it on the line closes; on the first four, a backslash after
//      the directive's name.
//  (3) a carriage return that no newline follows, and a null character.
//  (4) where a token starts is read in two ways: (a) outside comments, literals and header names, a universal character name (a
//      backslash and `u`, `U` or `N`), a byte that is no UTF-8 character, and a character outside ASCII that is not one of the
//      letters all three compilers read as part of a name (`name_letter`, pp_scan.cpp); (b) in C++, a raw string's prefix right
//      after the closing quote of a literal or at the end of a number; (c) in C++, a raw string's prefix whose quote no delimiter
//      of at most 16 allowed characters and no `(` follow; (d) a `+` or `-` after an `e`, `E`, `p` or `P` that comes right after a
//      digit separator.
//  (4') in C++, any other name right after the closing quote of a string or character literal (line splices removed), but one that
//      begins with one `_` and no second (question 2029 of internal/questions.md).  GCC 16 ends the literal there where the name is
//      a macro's at that moment (`"%"PRId64`, `"k"__sep`, `'c'EMPTY`), the front end reads one literal with a suffix, and Clang
//      refuses the text or reads what the front end does.  Whether the name is a macro is not asked: a paste or a later `#define`
//      can make it one.  Not asked in the front end's skipped groups and on `#error`, `#warning` and `#pragma` lines: a
//      `#pragma` line may be left out only because `pp_accepted_pragma` accepts no line with a word behind a literal, so that a
//      wider list there needs this rule.
//  (4'') in C++, a raw string literal that goes over a line's end (a newline, with or without a backslash before it) on the line
//      of a directive: the front end keeps the newline as the two characters `\n` and drops the backslash and newline, so that
//      a macro holds another literal there (`#define M R"(a` over two lines is one byte longer).  Outside a directive, and as a
//      macro's argument, all three read one literal.  Not asked on `#warning` and `#error` lines, whose text is no value.
//  (4''') in C++, a raw string literal that holds a backslash, one blank or more (space, tab, form feed, vertical tab) and a
//      line's end, wherever it stands: GCC 16 takes them for a splice and writes one space in their place when it takes the
//      splice back, Clang 21 and the front end keep them.
//  (4a'') a byte that is no UTF-8 character in a string or character literal, in C and in C++: the front end converts it where the
//      literal has a prefix or is joined to one that does (`u8"" "\xC0\xAF"`), GCC and Clang keep the bytes.  Refused in every
//      literal, with the same exemptions as (4').
//  (5) a `#` that only the front end takes for one that starts a directive: the first token of its line after a block comment or
//      raw string literal that began on an earlier line, with a token before it.
//  (6) a directive that one compiler does not have: in C++, `#elifdef` and `#elifndef` (G++ 16 passes over them in a skipped group
//      in C++20); a GCC assertion (`#cpu(x86_64)`), whose `#` can be a `#` (or `%:`) token on an `#if` or `#elif` line after its
//      name or in the replacement list of an object-like macro, or be formed by a paste: one in such a list with a `%` on its left
//      or a `:` on its right, and anywhere a `%` that no operand follows (a paste's operand, `CAT(%, :)`).
//  (7) a raw string literal (C++) whose first closing sequence in the text with the line splices removed is not the first one in
//      the text as written.  GCC and Clang end it at the second; the front end's reading is the first (it ends the literal at a
//      `)delimiter` and quote that a splice before the quote divides); any divided closing sequence is refused.  (4) (c) includes a
//      delimiter of other than the basic characters and a splice between the quote and the `(`.
//  (8) on an `#include`, `#include_next`, `#import` or `#embed` line, a `<` that is not the first token after the directive's
//      name (Clang reads a header name there).
// The floor (2) also reads a line that is inside a block comment or a raw string literal (a listed limit: it refuses more).
// Not covered, because `cerastes verify` refuses the line itself: a header name on a live `#pragma GCC dependency` or `#pragma
// clang dependency` line, which Clang reads (the front end rejects both as unrecognized pragmas, its errors #1675 and #161).
std::vector<PpAmbiguity> pp_ambiguities(const std::string& text, bool cplusplus);

// The same for the text of a macro that no verified file holds, "NAME(parameters) replacement-list" (the IL's text after `define`,
// which holds no comment and no newline): rules (4) and (6) and a carriage return, one place at most.  A macro of a verified file
// needs no call: the file's scan reads it in its own spelling.  `command_line`: the macro is the command line's, where the front end
// reads the bytes one at a time, so no character outside ASCII and no universal character name may stand outside a literal; else the
// IL's text writes a letter outside ASCII as a universal character name, which is judged by the letter it names.  An object-like
// macro of the command line may hold no single `#` token (rule (6); a system file's macros are not read for that).
std::vector<PpAmbiguity> pp_macro_ambiguities(const std::string& text, bool cplusplus, bool command_line,
                                              bool object_like);

// Decision 0011 item 4 (question 683), over the replacement list of a macro as the IL holds it, blanks around it removed: whether
// it is exactly one string literal without a prefix (g); exactly one identifier (g); in parentheses as a whole, the first `(`
// closed by the last character, so that no token after a use of the macro can be taken for an argument of its expansion (f).
bool pp_plain_string(const std::string& list);
bool pp_one_identifier(const std::string& list);
bool pp_parenthesized(const std::string& list);

// Decision 0011 item 4 (f), the other shape of a system constant: an object-like macro whose list is one use of a known constant
// macro (Apple's `UINTMAX_MAX`, `UINTMAX_C(18446744073709551615)`).  Where the three below all hold, the name leaves exactly one
// integer constant on the line, `nS`, in parentheses or not, which (d) accepts; nothing after it can become an argument and no
// name is formed.
// Whether a replacement list is exactly `M(n)`: an identifier of ASCII characters, `(`, one integer constant without a suffix,
// and `)` as the last character; gives `M` and `n`.
bool pp_number_call(const std::string& list, std::string& name, std::string& number);
// Whether a function-like macro is a constant macro: its definition, the IL's text after `define`, has exactly one named
// parameter `p` and is not variadic, and its replacement list is exactly `p ## S` or `(p ## S)` with `S` an integer suffix of the
// letters `u` and `l`; gives `S`.
bool pp_suffix_paste(const std::string& definition, const std::string& list, std::string& suffix);
// Whether `number`, an integer constant without a suffix, followed by the integer suffix `suffix` is a constant that (d) does not
// refuse; false for any other texts.
bool pp_constant_passes(const std::string& number, const std::string& suffix);

// Decision 0011 item 4 (j): whether a condition that reaches a macro's list with these string literals (`PpHazards::strings`) is
// refused: a list of the program holding any, a system one (a system file's or the front end's) holding a raw string's prefix
bool pp_refused_condition_strings(const std::vector<PpIdentifier>& strings, bool system);

// Whether every byte of `text` from 0x80 belongs to a UTF-8 character (no overlong form, surrogate or value past U+10FFFF)
bool pp_valid_utf8(const std::string& text);

// Whether the constant of `PpHazards::constants` is an integer above 2^64 - 1 (decision 0011 item 4)
bool pp_above_u64(const std::string& constant);

// Decision 0011 item 4 (question 683), the GNU comma form: whether a written call `NAME(arguments)` of a macro with `named` named
// parameters before its variadic one is one where the front end, GCC and Clang delete the comma alike.  `invocation` is the text of
// the file from the name to the closing parenthesis, as written.  True only when the variadic argument is omitted with every named
// parameter given, or holds at least one token as written; false for any text that is not read for certain.
bool pp_comma_use_alike(const std::string& invocation, const std::string& name, unsigned named, bool cplusplus);

// Whether the token is an identifier
bool pp_is_name(const std::string& token);

// A preprocessing token of a text, as far as the checks of a called name and of a macro that only conditions see read it (decision
// 0011 (6)): an identifier and `(` are told apart, every other token is "".
struct PpTextToken
{
    size_t offset {0U};    // of its first character in the text as written
    std::string text;      // an identifier as written (splices removed) or "("; else ""
    size_t directive {0U}; // 0: in no directive line; else the number of the line's directive, from 1
};

struct PpTextTokens
{
    std::vector<PpTextToken> tokens; // in the order of the text, a skipped group included; comments are none
    struct Directive
    {
        std::string name;    // the token after the `#`: `define`, `if`
        std::string defines; // of a `#define` or `#undef` line, the macro's name; else ""
    };
    std::vector<Directive> directives; // directive n is at n - 1
};

// Nothing where the text cannot be split: a comment or a raw string literal (C++) that nothing closes.  An unterminated string or
// character literal runs to the end of its line, as the front end reads it.
std::optional<PpTextTokens> pp_text_tokens(const std::string& text, bool cplusplus);

} // namespace cerastes
