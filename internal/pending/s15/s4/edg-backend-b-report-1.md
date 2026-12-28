# edg-backend-b report 1: the escape walk through a read-only block (record 0041 item 3, 0078 item 11)

Outcome: fixed; both forms of audit-p/URGENT.md closed [R]. Viper of every base test unchanged (37,426 files, 0 differ); refusals: not run by me (the orchestrator's proof of p3). Tree built with the final words.
Changes (src/backend/encode.cpp; internal/encoding.md):
1. `spread_unknown_globals` skips only `make_unknown` for a read-only target and goes on through it.
2. `named_address_constant`: C++, a `p` of (a) with `name_linkage != nlk_internal` (not the word `extern`) inserts K's block in `exposed_read_only_`. A named scalar `K` has no block yet and no pointer cell: nothing to expose.
3. Refusal text of a `const` pointer that falls back: "(a pointer global variable whose initial value is not the address of a whole `const` object defined above it in this
   file, written as `K` or `&K`: M8, record 0078 item 11)" for a `const` non-volatile/atomic/restrict pointer; tag and line unchanged.
4. A designation whose `gp` became unknown in the function-pointer pass: "`gp == K` where the initial value of `gp` is not known (another file may change it before
   `main`, so it names nothing)" (`designations_`, checked after `resolve_fn_global_inits`; same tag, same line). `gp` unknown from the start keeps its old text.
5. Part S style: the `by_result` comment moved above its line.
6. Words only, after Audit P2: two comments moved or completed; text 3 says "defined above it".
[R] edg-backend/part-p.diff rewritten; it applies on top of part-s-fmt.diff + edg-backend-b/part-s-style.diff (chain reproduces the worktree byte for byte).
## The edges (C++) [R: edg-backend-b/edges.py, edges-fix.log, edges-p1.log, edges-extra.log]
Line numbers are of the tree before the words-only edits. Seeds: a global of unknown value (`read_global_init` :24693, `read_struct_global_init` :25629, `array_values_read` :25655) and an exposed read-only block
(:25635, :25661, :23678). Edges `addr_init_`: scalar :24637, struct array member :25429, struct leaf :25509, tree leaf (matrix of structures, deep members) :26001,
matrix :26162, array :26245, array of structures :51458. Walk `spread_unknown_globals`, run twice (:26273, :26291). Probe = `program_start` states no value for any named mutable object.
| carrier | edge | result on the fix (p1 = before) |
|---|---|---|
| mutable external global: scalar, member, array element, array of structures, matrix, member array, nested | :24637 :25509 :26245 :51458 :26162 :25429 :26001 | unknown (p1 the same) |
| external `const` structure / table / array of structures / matrix / member array / nested; `inline`, `inline constexpr` | seed :25635 :25661 + those edges | unknown (p1 the same) |
| `static` block of each of those six kinds behind an external `p` of (a) | seed :23678 | unknown (p1: WRONG, known) |
| the same behind an external `gp` of (b) | gp unknown, :24637, walk through the block | unknown (p1: WRONG) |
| the same behind `pp = &gp` (`gp` static) | :24637 twice | unknown (p1: WRONG) |
| two and three steps: ro -> pointer global -> object; gp -> ro -> gp -> ro -> gp -> object; a cycle; blocks holding a function pointer | walk + second pass | unknown (p1: WRONG) |
| `extern "C"`, in a namespace, declared `extern` then defined, `extern constexpr` | name_linkage | unknown |
| `static`/plain `const`, anonymous namespace, `static` locals (also in an external function): no outside name | none | known, as before |
Objects: a mutable scalar, structure, array, another pointer global, function-pointer cell (and `gp` itself: the cycle and `pp` rows).
Refused, so no edge: `gp` of pointer-to-row type (a matrix block), a `p` initialized from a `p`, `&p`, references, reference members, constructors, templates,
`auto &[a, b]` at file scope; a read-only block's address in a member or element (address_target); `K` declared after `p`.
Table: 185 ok, 17 refused, 0 wrong on the fix; the same table gives 90 WRONG on frozen/p1 (the detector sees the hole).
C [R]: q01, q03, q11, q04 in C give byte-identical Viper on p1 and on the fix, `g == 5` kept.
Silicon [R sil-urgent.log]: q01 q02 q03 q06 q11 q12 q13 fail `check` (exit 1, 2 to 4 s), as the controls q04 q05.
Proof [R]: `regen_vpr.py` from base-wt with the frozen fix binary (frozen/edg-b, taken before the last words-only edits): 18,688 files + 25 vlibc fixtures (tools/vl.sh),
`tools/cmpreg.py base/vpr`: 37,376 + 50 = 37,426 compared, differ 0 (`edg-backend-b/proof/`). The refusal comparison (rej.sh) I stopped at the orchestrator's word; its partial
output is deleted, no process is left. Tags and lines of refusals: by reading, changes 3 and 4 alter words only; NOT compared by a run.
Final build: the words-only edits of 6; format.sh --check clean, diff chain checked; text 3 and q11's row seen on that binary.
Tests (not mine): per Audit P2 the second pass (a block holding a function pointer) and "names nothing" have none; programs in audit-p2/t/.
Not mine, seen: audit note 2 (a function of this unit called before `main`) is older than the session and unchanged by this.
Counsel calls: none.
