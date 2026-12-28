# edg-backend-4, report 1: the fix round of Part H2 after Audit H2, 2026-12-27

S = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s1`. [R] = read or run this session; [I] = inferred. Counsel calls: none.

## Outcome

B1, B2 and the texts are built and frozen (`S/frozen/h2b`, H1b + H2). **S1 is not accepted** in h2b, because the condition of item 3 is not met (below); it is built, tested and frozen apart (`S/frozen/h2b-s1`, patch `S/edg-backend-4/s1-accept.patch`, not applied). Proofs: only the 8 runs listed below.

- `S/edg-backend-4/h2-final.patch`: all of Part H2 against `refs/tmp/s18-s1-h1b` (`encode.cpp`, `diagnostics.{h,cpp}`, `encoding.md`, `il-inventory.md`). [R] `git apply --check` passes on the session's worktree as it was at the end of my run.
- `S/edg-backend-4/h2-round.patch`: this round only, against `refs/tmp/s18-s1-h2a` (the two documents against h2a plus h1b.patch's doc hunks).
- `diagnostics.{h,cpp}`: one new function, `report_text_at` (a tag without its template). No other `il_query` change.
- `frozen/h1c` exists now (not mine): h2b is H1b + H2, not H1c.

## Decision for you: S1

The briefing says: accept only if the atom's encoding of a pointer cell reads nothing of the pointee's layout. **It reads something** [R: emitted Viper of the same program with three definitions of `struct s`, `S/edg-backend-4/cellvpr/`]. The cell's value carries WF_S of its pointee: `len(member(v, k)) == N` for every member block, nested ones too, and `v != loc(member(v, 0), 0)`. Written by `wf_expr` (`src/vir/lower.cpp:12543`), which calls `struct_lens` (`lower.cpp:4306`), record 0043 item 8.

The same facts come with forms that are accepted today [R]: a parameter `struct s *p` that a header's contract only compares with null (`cellvpr/param-nest`), and `cerastes_owns(*n)` over a header structure that has a `struct s *payload` (`cellvpr/cell2-nest`, accepted by h2). So refusing the cell atoms closes nothing that the parameter leaves open. [I] They are facts about member blocks that the file holds no permission for and cannot name; I see no way to a false proof from them, and record item 27 as it now reads says "accepted". **I recommend applying `s1-accept.patch`.** If instead the facts are a cross-file problem, then the parameter case is one too, and that is a finding of its own.

With the patch [R]: `outp`, `cell`, `cellarr`, `gcell`, `td5` accepted; Silicon verifies `outp`, `gcell`, `cellarr`, `td5`; `cell` gives `lifetime: uses p` at L3, the same on `frozen/h1b` (an older pointer-comparison rule). `drafts.py`: 97 of 97 (without it 89: the 8 others are `member_cell` and `out_pointer` of test-mutator-2 and their `_wrong` twins, which S1 decides).

## What is built

**B1.** `signatures`: every type a header's text reaches, and every declaration type of a function (or contract type) that carries an annotation of cerastes in a user header. A function type whose parameter or result holds a completed class by value is refused at the class's definition. Probes: all `byval*` pairs, `mm4`, `mm5`, `fpmem`, `fpparam` refused; `byval3` (the contract is the `.c` file's own), `byval9`, `byval10` accepted. **Wider than need:** `struct ops { struct s (*make)(int); };` in a header with a contract that only compares the pointer to it is refused too (`more/opaqmember`): the walk goes through members whatever the atoms cover.

**B2.** `completed_signature`: a header declaration and a primary one of the same function, level by level (`completes`); refused at the primary declaration. A parameter's own bound is left out (`behind`): without that, a header's `int (*m)[3]` against a definition's `int m[][3]` was refused (found and fixed in this round; `third2/mat1` to `mat3` accepted). `row1`, `row8`, `row9`, `rows3`, `rows4`, `rowr` refused; `rowfix`, `rowmac` accepted. Refused whether or not the contract uses the parameter (without the completion the version refuses such a row already). Variables are unchanged (`completed_array`); a global pointer to a row is refused by older rules (`row10`, `rows`). The result path has no reachable test: a function returning a pointer to a row is refused by older rules.

**Texts.** No template, no record number; they begin with what is wrong. A header's macro used in the `.c` file (`OWNS_ALL`, `BYTES`, `LEN`) is named with its header, and the way out. The unread-expression report too.

## What each changed reader accepts, by name

- `signatures`: goes through `tk_pointer`, `tk_array`, `tk_ptr_to_member`, the members and bases of a `class`, `struct` or `union` that is not completed, and the result and parameters of a `tk_routine`. Every other kind is a leaf (unknown kinds are `held`'s, which refuses). A list, not a recursion: no depth limit.
- `header_annotation`: any registered cerastes attribute on a declaration or on its parameters whose `position.seq` is a user header's or 0. So a header's macro written on the `.c` file's own function is that file's contract (`more/macfn` accepted), and a header `owning` marker counts (`more/markown` refused).
- `behind`: `tk_pointer` (pointee), `tk_array` (element), `tk_routine` (itself), else nothing.
- `completes`: `tk_pointer`, `tk_array`, `tk_routine` (result, parameters through `behind`); a constant bound is not `is_vla`, not `is_variable_size_array`, not template dependent, and a count or `bound_is_zero`; past depth 64 it says completed.
- `header_macro`: the message only.
- `s1-accept` only. The place, behind `reference_to` and a generated `lvalue_adjust` (C++'s spelling): `enk_variable` (no parameter, no `owning`), `dot_field` / `points_to_field` (member not `owning`), `indirect` / `ref_indirect` / `subscript` over a plain base. A plain base: `param_ref`, a variable or member without `owning`, `array_to_pointer` / `indirect` / `subscript` over one, `&` of a subscript or indirection over one. A cast, arithmetic, a call: refused. Atoms: `owns`, `reads`, `owns_range`, `reads_range` only; `owns_block`, `zeroed`, vlibc's block over `struct s **v` stay refused (not in item 3's list).

## A third thing a second declaration can change [R: `S/edg-backend-4/third/`, `third2/`, `more/`; hook only]

| Change in the `.c` file | Two meanings for a header's contract? |
|---|---|
| top-level `const` / `volatile` on a parameter of the definition | accepted; no: the contract reads the entry value |
| qualifiers behind a pointer | no: front end #147 |
| `restrict` | no: a definition with it is refused (0064 item 19), a bodiless one too |
| `[static N]` on a definition | refused (0059) |
| `[static 5]` on a bodiless redeclaration | accepted (h2 and h2b): the contract is unchanged, but the file's callers are not checked against the 5. Older than this row; unchecked UB, not a header's meaning |
| the parameter's own bound | refused already (`array_parameter_mismatch`) |
| a typedef again with another bound | no: #256 |
| `[]` completed to `[n]` (variable length) | refused (variable length rows, M8) |
| **`_Noreturn` added to a function that a header contracts without `ensures`** | **accepted (`third/noret`; no Silicon run). Yes, in a sense:** that file's callers take "never returns", the file with the definition proves a function that returns. It is the file's own declaration (0015 item 4, 0011 item 6). With an `ensures` it is refused (`ensures_on_noreturn`); `[[noreturn]]` must be on the first declaration (#1846). **Your call:** name it in item 29's trusted list, or refuse a `noreturn` that only the primary file adds to a function a user header declares |
| `__attribute__((const))`, `((nonnull))` | refused (0011 item 7) |
| an `owning` marker that differs | refused (`annotation_mismatch`) |
| a contract list that differs | #3607; one added where the header has none is the file's own |
| a default argument (C++) | accepted; no: the header's text is read before it |
| exception specification | no: #536 |
| C `inline` with external linkage | refused |

`__attribute__((aligned))` on a variable: not established (my probe was refused for another reason).

## Checks [R]

- `probes.sh` over all 193 files of `auditor-h2/p/`, h2b against h2: every pair the audit refuses is refused; `outpriv` accepted; `outp`, `cell`, `gcell` as under S1. The `stdc` cases still print item 27's error instead of the pragma's (S2: the record's sentence, not the code).
- `drafts.py` 89 of 97 (above). H1's drafts (`test-mutator/drafts/tests/annotations`, 137 runs): the same output as `frozen/h1b` except `own_text_struct.c`, where item 27 now speaks before item 25, same tag and line (record item 28's order); the 11 mismatches against the drafts' headers are the same on h1b.
- `corpus.py` (278 runs): as the predecessor's: 2 flips (question 1730's `contract_incomplete_in_header.c` and twin), `system_route_rejected.c` without a baseline text (same as `frozen/base` but for the tree's path).
- `cerastes --selftest`: 1446 passed. `format.sh --check`: 177 files conform. Build without warnings.
- Silicon: `outpriv`, `rowfix` verified on h2b; `outp`, `gcell`, `cellarr`, `td5` on h2b-s1; `cell` as above (also on h1b).
- **Not run:** regeneration, `run_tests.py`, `check.sh`, `run_contracts.py`, the self-test files, lint, cost measurements, mutants.

No process of mine is left. State: `S/edg-backend-4-state.md`.
