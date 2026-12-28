# Audit P2 (soundness-auditor, Opus; S15 session 4): the fix of Audit P's B1 and B2, snapshot p3 = e036c6264a against p1

Marks: [R] run or read by me this session, [I] inferred. Paths under `S = build/s15/s4`; `src/` lines are those of `p3-wt`. 06:55Z to 07:07Z, 2026-12-28.

## Verdict: PASS. I found no C++ program that still verifies a start value which another file's initialization can have changed (trust (a) set aside).
B1 and B2 are closed. No blocking finding. No `URGENT.md`. Two should-fix, both about tests and the proof on record, none about the code's soundness.

## Blocking
None.

## Should fix
1. **The second pass has no test (invariant 2).** [R] No file of the live tree's `tests/memory{,/negative}/const_ptr_init_*` holds a function pointer (`grep -l "void (\*"`: none), and no test
   or self-test has the new refusal's text ("... names nothing"). So these two are unpinned: the walk through a block read in `resolve_fn_global_inits` (`src/backend/encode.cpp:26278`), and
   the new refusal of a designation (`:61594`). Ready programs: `audit-p2/t/x7_w.cpp` (fails `check`) with `x7_ok.cpp` (verifies); `audit-p2/t/2x03_des_contract_second_pass.cpp` (refused) with
   `x5_ok.cpp` (verifies). The first-pass forms do have tests in the live tree (`const_ptr_init_escape_*`, read, not run by me).
2. **`edg-backend-b-report-1.md` states no whole-tree comparison:** lines 3 and 36 are the unfilled words `PROOF_LINE` and `PROOF_DETAIL` [R]. "Nothing else changes" therefore rests on the
   orchestrator's p3 proof, which was still running when I stopped. My own part of it is under question 3.

## Notes
1. The new text for a `const` pointer that falls back is untrue where `K` is defined after `p` (`audit-p/t/f09b_k_after_p.c`: "whose initial value is not the address of a whole `const` object of
   this file", and it is). Tag and line are right. It changes the text of 21 of Audit P's 268 C programs, and of none of the 103 repository tests I compared [R].
2. The comment of `designated_block` now stands above `designation_operand` (`:29837`); the comment of `exposed_read_only_` (`:592`) says "structures" and it holds arrays and the blocks of (a) too.
3. A bodiless function's contract with `gp == &ch` over an unknown `gp` is accepted while nothing calls it (`2x06`), and refused once called (`x2`) [R]. It is not used for a proof in between.

## The five questions
**1. Carriers.** [R] About 150 probes (`probe.py`, `round2.py`; logs beside them), each encoded with p3 and read for `g`'s row in `program_start`.
- *An edge, `g` unknown:* `extern "C"`, also inside an unnamed namespace (g++ and clang++ make that name external, and so does EDG), a `const` made external by an earlier `extern`, a table declared
  unsized first, a qualified definition of a namespace member, an inline namespace, a using-declaration, `constinit`, `extern constexpr`, a typedef'd or `decltype` `const` pointer, an unnamed or
  unnamed-namespace type, `reinterpret_cast<const H *const>`, `const_cast` and C casts, parenthesized and braced initializers, a `const int *` cell, the context member of a function-pointer table
  (direct and behind `p`), nested structures, arrays of pointers as members, designated initializers, a mutable array of pointers or structures behind a pointer, blocks read early by `static_assert`.
- *Refused:* every reference (to an object, a pointer, a cell; `constexpr`; a member), unions, `void *` members, member pointers, static data members (all forms), templates and `extern template`,
  lambdas, structured bindings, constructors, default member initializers, base classes, `constexpr` functions, dynamic initializers, compound literals, integers that hold an address, inside
  addresses, pointers to arrays and rows, `K`'s address in a member or an element, `&p`, `p2 = p`, aliases, `thread_local`, `mutable` and `const` members, block-scope `extern`, a header included below
  file content, `system_header`, linemarkers, `-isystem`.
- *Known, rightly:* `static` inside `extern "C"`; `const H *const p = &ch;` followed by `extern const H *const p;` (g++ 16 and clang++ 21: a local symbol); a `static` local's block.
- **Independent check** (`fuzz.py`): random programs over mutable, read-only and function-pointer blocks, `gp`, `p`, chains and six linkage forms, against my own reachability model.
  p3: 700 of 700 agree in both directions (every reachable object unknown, every other one known). p1: 76 of the first 200 state a reachable value, so the check sees the hole.
  The model's linkage agrees with `nm` of g++ and of clang++ on 120 of 120 programs.
**2. Order.** [R, read] Every `addr_init_` entry of a file-scope object is written in one of the two passes, each followed by the walk; `exposed_read_only_` is filled while the variables are read
(p of (a)) or in those passes. Early reads happen before the first walk. What is made later (a `static` local's initializer, `:26454`; a `const_cell`) is a source no other file can name, or a scalar.
**3. The other direction.** The base refused every read-only target (`base-wt` `address_target`), so the changed branch of the walk was unreachable for an accepted program [R, read].
103 repository tests (const pointers, address initializers): Viper equal on base, p1 and p3. C: 268 of Audit P's programs, no Viper differs from p1 [R]. The fuzz shows no object lost.
**4. The designation.** [R, read] A target is lost only in `make_unknown`, and nothing calls it on a file-scope object after `resolve_fn_global_inits`; the only reader of the target before that is
`designated_block`, whose one user records it. Bodies and loop clauses are read later and see no target (`2x04`, `x1`: refused). Holders are computed on the finished VIR (`held_blocks`,
`src/vir/vir.cpp:6251`); the encoder's two calls of `read_only_in_expr` do not look through pointers. So no holder comes from an old target. `x4`, `x6_w`: such a `gp` gives `check` and `permission`.
**5. `name_linkage != nlk_internal`.** Right for `const`, `constexpr`, `extern`, earlier declarations, unnamed namespaces and `extern "C"` (above, with `nm`). A `static` local is excluded by
`!local`, C by `!c_mode`, as record 0041 item 3 has it.

## Silicon runs with p3 [R, `sil.log`; 2 at a time through memrun]
Fail `check`, exit 1: q01, q02, q03, q06, q11, q12, q13 (Audit P's seven), the control q04, and my t08, 2q04, x4, x6_w, x7_w, x8_w. Verify, exit 0: f03ok, n05_des_ok, q01 and q11 in C, c06, d05,
x5_ok, x7_ok, x8_ok. Native: x8 with a second unit returns 94 (g++, clang++, `-O0`, `-O2`), so its failure is right.
The diff adds no `inhale`, `assume` or axiom [R].

## Not reached
The whole-tree Viper and refusal comparison (the orchestrator's); the new tests' own runs; the vlibc fixtures; the C fuzz; `x3.cpp` (my program has a wrong name for the result: not run).
