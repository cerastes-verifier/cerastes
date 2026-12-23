# Audit R (M4.7 session 5): Part R, object 199278fb (frozen/p1), against m1 (e3bf91d9)

S = `$W/build/m4.7/s5`, A = `S/audit-r`. Probes `A/p/<name>.c|.cpp`, outputs `A/out/<name>.<tag>.{nv,sil,vpr}` (tag p1, m1 or cpp).
Commands: `A/nv.sh <file> [--std=c++20]` (the no-Silicon hook, keeps the Viper), `A/sil.sh <file>` (Silicon through memrun, timeout 300).
[R] = read or run by me this session, [I] = inferred. 357 probe programs, 140 Silicon runs, 3 at a time at most. Audit time 14:31Z to 15:10Z.

## Verdict

**No blocking finding. No wrong program verified** in any probe, on p1 or on m1 [R]. Four should-fix, six notes.
The coordinator's question on the `const`-dropping `return` (749): **a missing refusal, older than Part R (m1 has it); I could not make a wrong program verify through it** (S1).

Blocking list: empty.

## Should fix

**S1. A `return` that drops `const` inside a chain that leads to a function pointer is accepted in C (p1 and m1).** [R]
- `static unop **launder(unop *const *pp) { return pp; }` (`K **const *` as `K ***`): accepted, the front end's warning #120 only (`cq6`, both binaries).
- `static unop *launder(const struct s *ps) { return &ps->cb; }` (`K *const *` as `K **`): accepted (`cq4b`, both binaries).
- The integer analogue `static int **launder(int *const *pp) { return pp; }` is refused at the `return` on both: "a conversion to or from a pointer type" (`cq2int`, `cq1int`).
- Cause [R: read]: `peel_fn_casts` (p1-wt `src/backend/encode.cpp:27148`) reads through a compiler-generated cast when the two function-pointer depths agree, qualifiers not compared; `pointer_conversion` never sees the node.
- Can a wrong program verify? Not in what I built. Which `const` objects can be reached: only a `const` local or parameter of type `unop *const` whose address is taken (`cq11`, `cq12`, `cq25` accepted); a `const` global or `static` of that type, a `const` member and a `const` structure are refused at their declaration (`cq20`, `cq21`, `cq10`, `cq23`), and a `const` table's address cannot be returned (`cq30` to `cq33`). To write the local through the laundered pointer its owner needs the cell's full permission and the fact that the result is that cell. Each route ends at a refusal or an error:
  - `ensures(r, r == pp)`: "a contract comparing pointers whose pointees differ in qualifiers" (`cq7`);
  - `owns(*pp)` in a callee: "`cerastes_owns` of a `const` place" (`cq8`);
  - liveness only, compared in code (`if (w == &cp) *w = &c2;`): `pointer-comparison` at the comparison and `lifetime` at the scope's end (`cq15`, exit 1);
  - `reads(*pp)` in, `reads(*r)` out: `permission` at the write, `lifetime` at the scope's end (`cq16`, exit 1);
  - `reads(*pp)` back by name plus `live(r)`: `permission` in the callee (`cq17`, exit 1); no contract: three `lifetime` / `pointer-comparison` errors (`cq14`, exit 1, the same on m1).
  - Not tried: a route through a contract type's parameter; C++ (there the conversion is the front end's error, [I] from edg-backend-b's report).
- So: a refusal that records 0028 item 1 and 0040 item 2 promise is missing for these chains; the permission rows and two contract fences keep the `const` object unwritten. The front end itself seems to fold a read of the `const` local ([I]: in `cq13` the line `cp == &c1` is refused as "an expression the compiler folded to a constant"), so the refusal must be there before any of the fences is loosened. 6b's commit is the right place; pin both forms above in C.

**S2. An automatic array of structures whose structure has a table member, with an initializer, is refused, and the text names another form.** [R]
- `struct tab { unop t[2]; }; struct tab a[2] = {{{inc, NULL}}, {{NULL, NULL}}};`: "a constant that is not an integer or a bool" (`u5k`, `n7k`). All null, or with a variable: "a function pointer, or a pointer to one, where this version takes none: specification functions, predicates and ghost code take none, M8" (`n5k`, `n6k`).
- Both models verify the same shape: enumerations `u5e`, object pointers `u5p` (exit 0). Record item 10 and R1 open what both models accept.
- Accepted siblings (exit 0): the structure alone (`u5k3`), an array of structures with a scalar callback (`u5k2`), a structure with a matrix (`n1k`), nested structures (`n2k`, `n3k`), the static form (`s8`), no initializer plus stores (`s7`).
- Cause [I]: `init_cell_value` (p1-wt `encode.cpp:39178`) has no function-pointer branch (`array_element_value` at :4635 and `init_element_value` at :40196 have one). Fail closed. Either open it or refuse it with a text that names the form, with a pin.

**S3. Initialization markers on a table are accepted; part-r R10 says refused; no test pins either.** [R]
- `[[cerastes::uninit]] unop t[2];` verifies (`e17`); `[[cerastes::ref_to_uninit]] unop *t` with `owns_range(t, 2)` is accepted (`e18`); `[[cerastes::owning]] unop *tab` as a member verifies (`e19`). The enumeration and the object-pointer arrays accept the same (`e15`, `e16`), so record item 10's two-model rule is met and R10's line is not.
- Sound in the probes: an element the callee did not write is `uninitialized` at the caller's read (`e21`, as the integer twin `e21int`; `e23` through a structure; `e22` without the marker fails at the call). `owning(n)` is refused (`e20`).
- No file under `part-r-tests/` holds a marker. Decide the rule, then a must-verify and a must-fail.

**S4. Rules that hold in the object and have no pre-registered test** (invariant 2; each probe below is a ready program). [R]
- Recursion through a result: `t5`, `t5b` (refused).
- Recursion through a contract type whose parameter reaches a table through a structure: `t9`, `t9b` (refused). The pre-registered `fnptr_tab_reject_grant_type` rests on the refused `K **` parameter of a function type (edg-backend-b's decision 1), so it does not reach the walk.
- A declared-only function whose contract names a global table, a global structure with a table, a global matrix, a global array of structures: `t4`, `t4b`, `g16` to `g19` (refused); the whole member-array atom `t10`, a nested member `g14`, an element atom `g8`, `g15`, a structure by value `t12`, a guarded atom `g13`, a loaded pointee `g12` (all refused); the twin that grants only an integer member verifies (`g1`).
- The callee read against an argument's call: `pick(1)(g)`, `t[g](setg())`, `gt[0](clear())` are `unsequenced` errors (`r4`, `r4b`, `r4d`, `r4e`). The pre-registered `fnptr_tab_unsequenced` is a rejection of `t[i++](i)`, another rule.
- A function converted only by an automatic table, a compound literal or a `return` in a function nobody calls is escaped (`s1`, `s2`, `s3`, `s7`: the declared-only function carries the `static` local's atom; `w6` fails `null-dereference`, its twin `w6t` verifies).
- A C++ `constexpr` table (the folded path in C++): `c1`, `c2`, `c3`, `c5`, `c7`, `c14` fail at their rows; `c4`, `c8`, `c9`, `c13` refused.
- The handed-out structure with a table against an output of another K with other parameters (`h2`) and through a load (`h5`): refused by (C).
- K through `typeof`, C23 `auto`, a typedef of the array, a block-scope `extern`: `k13`, `k13b`, `k13c`, `e3`, `e4`, `k10`, `k15`.

## Notes

- N1. Texts [R]: a K mismatch on a row argument prints an empty type, "a value that is not  where one is expected" (`d14`; `reach_text` at `encode.cpp:27355` follows pointers only). `mk(0).tab[1](1)` reports "calls `the called pointer`" (`e9`).
- N2. A designator compared in the contract of a declared-only function that nobody calls is no conversion site: the contract is not read, and the function is not escaped (`s4` verifies, exit 0) [R]. Sound for a `static` function: no code of this file gives its address away [I]. An exported one is escaped by item 8 (b).
- N3. For the lint (not in this object). Every shape of a line that mentions a `v_fn_` cell, over the 202 Viper files my probes emitted, is in `A/out/shapes.txt` (214 shapes, read by pattern; the first 120, from 64 files, line by line) [R]. Value facts found: `== <number>` in `program_start` and in a read-only group's rows (`requires`, `ensures`, `invariant`); `== 0` under a quantifier in `program_start` (a zero rest) and in the trusted `zero_arr_fn_*`; a loop frame `== old[..](..)`; the user's comparisons. No ordering over a `v_fn_` cell's value (the only `<`, `>` beside one compare `perm(..)`), no `inhale`, no `assume`. Mutants I would ask for: a number that no branch of that K's dispatcher has; a per-index row on a block without `cerastes:read-only-global`; `== 1` in `zero_arr_fn_*`; a value conjunct in `alloc_arr_fn_*` or `alloc_arr_row_fn_*`.
- N4. `h8` (an output of a function type with another result type beside a handed-out structure): accepted by rule (C) as the record states; it fails at the `check` anyway.
- N5. A plain `static` table handed out: my program `h9` ends exit 1 with one `permission` error. The exit 3 that the two reports describe was not reproduced with this text (my `ensures` also has `r != NULL`); their program was not rerun.
- N6. `check.cpp` alone: I read `FnRules` (p1-wt `src/vir/check.cpp:1308` to 2060) and the generic element rule at :9974 ("the address of an element does not have a pointer to the array's element type"). The self-test has rejection cases for an initial value of another type, a `return` of another type and the quantifier's body; none for a decayed table typed with another K. **Not determined** whether every omission of the encoder is caught; a VIR mutation run would settle it.

## What held, by point [R unless marked]

1. Values: after a call that owns the range (`v1`, `v1b`, `v2`, `v3`), after loops (`v4` alias, `v5` member, `v6` matrix), in another function (`v7`), per-index rows of two tables of one shape (`v9`, `v9b`), through a dispatcher and a contract type (`v12`, `v12d`), vacuity in holders (`v12b`, `v12c`, `v13`, `v14`), contracts that read a table (`v20` to `v25`), C++ unknown globals (`x1`), `static` tables over a foreign call (`w2` to `w5`), a loop that calls through a type owning the table (`w1`, `w1b`): every wrong twin fails at its row; `v23` and `w6t` verify. Rerun as C++: `v9`, `v9b`, `v12`, `v12b`, `v13`, `v14`, `w1`.
2. Folded constants: `f2a` to `f2p` in C and C++, `c1` to `c15`, `e26` to `e29` (an incomplete type first). A constant subscript out of range is the front end's error #175 in every position I tried; in C++ a discarded `(void)table[3]` keeps its bounds row (`f2n`). No read past the end vanished.
3. K: 37 C probes `k*`, 17 `d*`, 22 C++ `kc*`: each mismatch refused (`unsupported_expression`, `annotation_mismatch`, `forall_argument_mismatch`, or decision 0040's initializer text; `k4`, `k5`, `k13d`, `d13` by an older rule on a row pointer or `[static N]`, before K is compared); the accepted ones fail `function-type` (`k13c`, `kc3`, `kc9c`, `kc18`, `kc25`, `kc26`, `kc28`).
4. Conversion sites: 25 storage and spelling forms `es1` to `es25` each put the function in the type's dispatcher; numbers agree with the branches (`v14`, `v12`, `s5`, `f2c`).
5. Termination: `function_pointer_recursion` in `t1` to `t13`, `t15` to `t19`, `u1` to `u4`, `g6`, `g8`, `g10`, `g12` to `g19`; `t14`, `g2`, `g11` are refused by an older rule on the atom before the walk; `g1` verifies. Nothing found that Part R opens for a file alone.
6. Quantifiers: body forms `q20` to `q29`, `q30` to `q35`, vacuity `q1`, `q2c`, invariants `q2`, `q2b`, `q18`, `q18b`, a direct call `q10`, `q40`, `q41`.
7. Results: 17 spellings `rs1` to `rs17` (C, and the accepted ones in C++ by the dispatcher's branches), a header's contract (`r2`, `r2b`), sequencing (`r4*`).
8. Handed-out: `h1` to `h9`.
9. Emitted text: N3.
10. Regressions: 652 existing tests outside the six globs of edg-backend-b (every 9th of `tests/memory`, every 25th of `scalar` and `annotations`), both binaries without Silicon: diagnostics and Viper identical (the one difference is the worktree's path in a message). `A/reg/result.txt`.

## Claims of the reports: reproduced or not

- Reproduced: nothing past the end folds, and the in-range trees other than a literal subscript are refused (`f2d` to `f2l`); K elements draw no range row (N3); the integer path of the `const`-dropping `return` is closed (S1); the static-table hand-out fails closed (N5, another exit status).
- Not reproduced (not run): "2720 of 2720 regenerated files identical"; the VIR self-test (5112 / 1530); the 45 Silicon cases of il-analyst-b; the 218 + 217 pre-registered runs; `format.sh`.

## Not reached

The lint and `lint_mutate`; the VIR self-test and a mutation of `check.cpp`; `internal/il-inventory.md` and `internal/encoding.md` as changed in the object (only the fold facts were re-derived); the pages; the pre-registered tests (by instruction); question 749's forms beyond S1; contract types with strings beside tables; timing of large tables; clang and gcc native runs.
Processes: none left. No file written outside `A/`, `S/auditor-r-state.md` and this report.
