# edg-backend report 2: Part S built (encoder), checked against item 12 as clarified in record 0078 [R]
Outcome: compiles (-Werror); all 14 reject drafts refused `cerastes-string` at their expect lines; every positive/must-fail draft gives Viper through the hook (both modes for positives). No Silicon run. Diff: S/edg-backend/part-s.diff (41 hunks, step-3 texts included; Part P is part-p.diff).
Hunks: Ctx (`result_strings`, `result_rests`, `str_result_{locals,assigned,why}`); `result_string_param/_call/_in`, `unbound_*`, `bare_clause`, `clause_chain`, `lower/upper_bound_param`, `place_result_rests`, `is_result_binder`, `result_string_atom`, `finish_result_strings`; `spec_string_atom`, `spec_strlen` (result, tied local), `finish_strings` (one call), `clause_bool` (keeps the Bool tree of a clause with the atom), `string_shape` (tie), `settle_string_params`, `initializer`, `note_local_write` (and the value assignment passes its value).
Accepted by the reader (positive): the atom in an `ensures` chain or in the chain right of `r == NULL ||`, behind `s <= r`/`s < r` and `r <= s + cerastes_strlen(s)`/`<` (or exchanged) for one `s` with a string atom in `requires` and unguarded `ensures`; `cerastes_strlen(r)` behind it as an operand of a comparison or arithmetic. Tie: the initializer is a direct `Call` (a const conversion leaves no node) of a function whose `ensures` holds the atom; keyed on the atom (`find` without it and `malloc` are unchanged [R: base comparison of Viper]).
Item 12's refusals with the form: assigned local, result with no local, `(p = find(..)) != NULL`, `?:` arm, `cerastes_strlen` of a tied local [R: probes t/s1..s7]. A call through a pointer: a function with a result atom cannot be converted to a type that lacks string atoms (record 0076 item 5 refuses), a type with them gives no tie; text added only for a dispatcher that passes strings.
Wider than check.cpp: no [R: check.cpp `result_string_rules` read; the encoder refuses two ordered parameters even if one has no atom, and a `StrRest` in a `?:` arm].
Base comparison (frozen sp1, before the last text changes): 18,688 Viper + 25 vlibc fixtures byte identical; rejection texts compared again with report 3 (first 1,950 of 7,054: 8 differ, all step 3's).
Step 3 (tags and lines unchanged; old text named S15; what is true: the form is not built, home M8 unless said):
| site | new text (short) |
|---|---|
| address of a const object (`kConstAddressText`, also `named_`) | "at a place record 0078 item 4 does not accept (M8)" |
| `const` struct by value | accepted only as a parameter of an ordinary function: M8 |
| `const` fn pointer of static storage | a form item 4 does not read: M8 |
| `const` row parameter / compound literal / typedef or row at another site | M8, items 7 (row parameters ARE built: only unbuilt forms) |
| gate: typedef / unreadable element / matrix / struct array / pointer array / bool-enum-other / no initializer | "a form this version does not build ... (M8, record 0078 item 7)"; no initializer: "in C one of internal linkage holds zeros; otherwise write its braced list or string" (typedefs, matrices, struct, pointer, bool and enum arrays ARE built) |
| `const` object not readable as array; struct with array member (two texts) | M8 |
| temporary or constant address; pointer to `const` fn pointer; compound literal address; element of an unaccepted array of structures; `&K` of an array | M8 |
| `static const` local not an array | "of a form this version does not build (M8, item 4)" |
| `const` global array under a quantifier/`pure` argument in a contract | "a `const` array as such an argument: M8, record 0082 item 1" (was M4.5e1e2) |
| unchanged, still S15 | `const` member, `const` array member (Part M, session 5) |
`settle`/`?:` wording and `string` texts are new; `str_reject_atom_result.c` keeps tag and line (its text is now the form to write).
Counsel calls: none.
