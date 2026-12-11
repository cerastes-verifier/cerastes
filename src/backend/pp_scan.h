// Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
// The identifiers of a source text, found the way the preprocessor reads it (decision 0074 item 18, the preprocessor channel):
// the preprocessing tokens of the text outside comments, string literals and header names, a line splice removed first.  A raw
// string literal (C++: delimiter and content) and the content of a character literal are read as identifiers all the same: a failed
// or unchecked `##` makes the front end lex the joined text again, and the quote that opened the literal then opens another token
// (an ordinary string, or the digit separator of a pp-number: Audits G5 and G6).  No EDG headers: the back end calls it on the files
// the front end read and on the text of a macro.
#pragma once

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

// Appends every identifier of `text` to `out`, in order.  `cplusplus`: raw string literals are read (C has none).  False when the
// text could not be read exactly (an unterminated raw string literal): `why` says what; `out` then holds what was found before.
// A pp-number is no identifier, but the front end lexes the text of an invalid `##` again (#1665), so every maximal run of identifier
// characters inside one is reported: a run that starts with a letter or `_` (`_Pragma` in `1e+_Pragma`) in `out`, with its own
// position, and a run that starts with a digit (`1e` there, `202002L`) in `numbers`, when given, which a paste can join to an
// identifier or another run (so do the encoding prefixes of the literals, `L`, `u8`, `R`).  `unchecked_pastes`, when given, receives the
// place of every `__VA_OPT__`, `__VA_ARGS__` or named variadic parameter (`args...`, declared on the same logical line, or
// `variadic_param`: the one of the macro whose replacement list this text is) whose previous token is `##` or `%:%:`, other than the
// GNU form `, ## __VA_ARGS__`: the front end does not check that such a paste forms one token (no #1665).
bool pp_identifiers(const std::string& text, bool cplusplus, std::vector<PpIdentifier>& out, std::string& why,
                    std::vector<PpIdentifier>* numbers = nullptr, std::vector<PpIdentifier>* unchecked_pastes = nullptr,
                    const std::string& variadic_param = std::string());

} // namespace cerastes
