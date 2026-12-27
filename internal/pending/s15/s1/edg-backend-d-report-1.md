# edg-backend-d, report 1 (S15 session 1): l3's proof stands; the audit's N1 fixed; N2 does not reproduce

All [R] unless marked.

## 1. Proof over l3: `$S/proof-l3.md`
No existing program is hit: self-test base files byte-identical (10,734); `unfreeze.py` explains all 40 changed files of the same 24 programs, 0 not explained; the rejection corpus differs by the seven approved flips and new tests only; the 24 changed programs give their `expect:` results with the frozen l3. 2 of 16670 files were not written: `const_obj_local_jumps.c` as of the snapshot (`get` inside a `check`, since corrected); it and the three other tests edited after the snapshot regenerate 8 of 8.

## 2. N2 (const structure with an array of function pointers): not so, no code change
A function pointer's VIR type is `Kind::Int` (`IntType::is_fn`), so `const_struct_reason`'s `lf.element.is_int()` takes it. Probes `edg-backend-d/probe/n2.c` (`verified`, c23 and c++20: a `const struct` with `unop f[2]`, call through `c.f[1](1)`, the mutable contrast) and `n2b.c` (nested struct, `typedef`'d array, by-value parameter; verifies but for an `overflow` of my own sum). The Viper freezes them by `fz_arr_fn_1_int_x20_x28int_x29`; `lint_viper.py` (the tree's) clean on three of the files. So `frozen_type` and the freeze take the cell type. I added one sentence to the comment.

## 3. N1 (`const struct S m = m;`): fixed, `src/backend/encode.cpp`, in the tree and in `build/cerastes`
New `initialized_from_itself(var, out)`, called first in `place_freeze`: a statement of the initialization that names the local other than as the object written gives today's `unsupported_declaration`, "a local variable used in its own initializer". It names a subset of what `frozen_rules` already refused as internal, so it refuses no program that passed before [I, from the two conditions]. Probes `probe/n1/`: self copy, by-value call, `{m.x}`, nested `{{t.s.x}}`, `const struct T t = t;`, a second declarator: all the new text in both modes (C++ by-value call and `g(&m)` keep their earlier 0044 text); no "internal:" left. A mutable `struct S m = m;` is as before (`uninitialized`).
The 152 files of the `const_obj_*` tests and the `const_objects.c` example still all write (`regen-n1`). `format.sh --check`: 166 files conform. The tree's `lower.cpp` was already being changed by il-analyst-d when I built.

## 4. Owed at l4
`unfreeze.py` has not learnt il-analyst-d's new row: his report 2 was not there at 17:53Z. What the tree's `lower.cpp` showed then (not final): the guard `written_not_frozen` is gone and a `reads` entry amount becomes `ite(cond && write / 2 < held, write / 2, held)`. I do it with the l4 proof.

No counsel call. No commit. No process of mine left (the watchdog is a predecessor's). `partc-wt`, `frozen/partc` kept for Part C.
