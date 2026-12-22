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

#include <set>
#include <string>
#include <vector>

namespace cerastes {

struct PpIdentifier
{
    std::string
        name; // as the preprocessor spells it: a universal character name that designates an ASCII character is that character
    unsigned long line; // 1-based, in the file as written (a splice does not renumber)
    unsigned long col;  // 1-based, of the identifier's first character
};

struct PpHazards
{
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
bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers = nullptr, std::vector<PpIdentifier>* unchecked_pastes = nullptr,
                    const std::string& variadic_param = std::string(), PpHazards* hazards = nullptr,
                    const std::set<std::string>* macro_params = nullptr);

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

} // namespace cerastes
