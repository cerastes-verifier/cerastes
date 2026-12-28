# T-V, third pass: record 0084's C1 and C3 over every verified and `error` run, on kw-snap-4 (il-analyst-4)

**Build** [run]: `cerastes-fe` from the fork snapshot `kw-snap-4` = 5c4f87e028 (0035, the field e22b6a13d3, the event
010f341882, 0044; **not 0036 to 0039, not 0045**) and W's `src` at 365e4e492e:
`S/il-analyst-4/s4/out/cerastes-fe` (`il-analyst-4/build.sh`). **Runs:** the same 17,344 (path, mode, options) as tv2,
no front-end failure. Rows: `S/il-analyst-4/tv3all.tsv`, summary `tv3.sum.txt`. Tool: `il-analyst-4/tools/tv2.py`
(tv2's clauses, plus: a D check over every definition-constant node of the whole IL, and a count of `eok_parens` nodes).

## Result
| expected | result |
|---|---|
| nothing fails in the gate | nothing but the 3 files of tv2 (`memory/const_array_global_chars.c` and 2 negatives, `"\xe9z"`: the tool's artefact) |
| no computed value holds a field | none: 1,925,618 value-1, 2,213 value-2, 469 value-3; every verdict that is not `ok` read, below |
| none holds both an expression (or reference) and a field (M4) | 0 |
| D: no `enk_constant` node names an enumerator's definition where the text holds more than the name | 0 outside macro positions; 13 distinct nodes in a macro position, each the name itself passed to a macro (`_ISwbit (__ISwupper)` in `<bits/wctype-wchar.h>`, 12; `TWICE(three)` in `tests/scalar/array_bound_accepted_forms.cpp:13`, 1): the range there is the parameter's place in the macro body |
| no `eok_parens` node (item 5) | 0 in all 17,344 runs |

## Differences from tv2 (kw-snap-3)
Gate totals equal in every clause ((a) 59,311, (b) 192,130, (c) 466, (d) 699, (e) 8,644 + 92 + 379, (f) 84,
(g) 90 + 2; array types (i) 676 + 18, (ii) 2,677 + 150, (iv) 274, (v) 79).
Outside the gate, the only changes are of the shared-string fix [run, per-run counts compared]:
- value-1 constants +12 and accepted string texts +12, one in each of 12 runs that include library headers: a literal whose
  text a message or an attribute string also holds keeps its field now (tv2's finding 4: closed);
- message strings of `static_assert` outside the gate 478 -> 492 (172 files), one or two more in 14 runs (unshared).
  The address targets (35), the folded-list elements under an (a) aggregate (24 in 11 files; half B's
  `unfold_aggregate`) and the attribute arguments (2) are as before.

## The exceptions of the text check, all read (as tv2, no new kind)
stringized text (`assert(0)`'s condition; `STR(CERASTES_CHECK(1))`); 6 constants at byte columns after characters
outside ASCII (`postcheck.py`: the literal is there); 41 sub-aggregates with elided braces; 3 `__short()` value
initializations (value 2); 4 value-3 constants through a macro parameter (`Letter::x`); 836 shared constants without a
position, every value written as a literal in the file or in libc++ (none "NOWHERE").

## Template arguments (C3)
`ta.py` over the same 527 C++ runs [run: `il-analyst-4/ta.tsv`, 527 `RUN` lines, no `TA` line, no failure]: no verified
or `error` run names a type with a constant template argument or an array bound inside a type argument.

## Final tip 59dcfb6e98 (il-analyst-5)

The IL of every run but 10 is kw-snap-4's (`ti.md`, "Final tip"), so the tables above hold for them. **None of the 10 is in
tv3's set** (all are expected-rejection tests; the gate is over verified and `error` runs), so the gate's counts do not
change. `tv2.py` over the 10 nevertheless [run: `il-analyst-5/tv.diff.tsv`]: no `M4` row, no failure, no `ARR` row, no `BAD-*`
text verdict; the `C1` rows are computed element constants with no `origin` (under (a)). **No computed value holds a field.**

Probes for what the suite does not have (the fork's new tests and `probe/lop2.cpp`) [run: `tv.probe.tsv`, `orig.py`]:
- literal operator template with a class-type parameter (`"lop_templ"_t`, `"ab"_t`): the only new mark is on the string
  that the token wrote; the class value made from it and its members hold none. `tv2.py` flags `"ab"_t` as
  `BAD-notliteral`: its literal reader does not take a ud-suffix (the text is that token);
- `__builtin_memcmp` (`memcmp.cpp`): the values -1, 0, 1 are computed and hold no field;
- `pop_macro` (`popm.c`): no gate row and no text row.
