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
bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers = nullptr, std::vector<PpIdentifier>* unchecked_pastes = nullptr,
                    const std::string& variadic_param = std::string(), PpHazards* hazards = nullptr,
                    const std::set<std::string>* macro_params = nullptr);

} // namespace cerastes
