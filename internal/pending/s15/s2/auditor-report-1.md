# Audit G1: NO WRONG PROGRAM VERIFIES (226 probe files, none blocking). Two should-fix.

Snapshot 700c512348 against 9e83b3fe0d, binary `frozen/g1a`. [R] = I ran or read it in this audit; [I] = inferred. Probes `audit-g1/p/`, outputs `audit-g1/out/` (g1a) and
`audit-g1/outbase/` (frozen base). C probes ran in c23 and c++20 unless a line says otherwise.

## Blocking
None.

## Should fix
1. **A CORRECT program with a pointer that may be one of TWO `const` scalars ends in exit 3 (tool failure).** Fail closed. [R]
   - `p/e01_twoptr.c`: a loop with the invariant `p == k || p == l`, then `return *p`; `p/e15_maxloop.c`: the same with a read in the body; `p/e16_result_nonmain.c`: outside `main`, the result
     of a function that ensures `r == a || r == b`. Text: "Silicon reported assert.failed ... insufficient.permission, not a failed assertion" at `assert v_p.d_int`.
   - The base verifies the same shapes over `const` arrays (`b04`, `b24`) and over mutable globals (`b23`, `b25`), and the loop over locals (`b05`).
   - Cause [R for the loop]: Silicon finds the cell only after a case split. Locals get `if (v_p == v_x) { }`; a scalar block gets none, and an array needs none (quantified chunk).
     With the two splits `if (v_p == loc(GB_K, 0)) { }`, `if (v_p == loc(GB_L, 0)) { }` added by hand before the read, `e01_split.vpr` verifies (5.7 s).
   - Where [read, fix not built]: `src/vir/lower.cpp:25569` (`result_splits`: globals are candidates only in the entry function; a holder's scalar blocks are not) and the loop's splits (about :32818).
     `main` is fine for a result (`e13`). If it is not built now: a listed limit, and a pin.
2. **Four new refusal tests do not pin the rule they name.** `tests/memory/negative/const_stat_scalar_reject_{bodyless,lemma,main_contract,quantifier}.c` are refused because a `pure` function's or
   a quantifier's pointer argument is "the address of a cell". For bodyless and lemma, the base gives that text for a MUTABLE `static int K` too (`b20`, `b21`) [R]. `_old`, `_owns_atom` and `_reads_atom`
   get the general place texts. So the changed text of `contract_names_no_read_only` ("a read of a `const` object in ...") has no end-to-end test among `const_stat_*`.
   It is reachable with a NAMED `const` function pointer: a contract without a body (`p/f03_bodyless.c`), a function type's (`p/f04_fntype.c`), `main`'s (`p/s22_mainc.c`), under `old` (`p/s21_old.c`);
   each is refused by the read-only rule [R]. Add those four, or reword the "Pins:" lines.

## Notes
3. Exit 3 that `const` arrays give on the base too (not new, fail closed) [R]: `&K` lent through a pointer local to a callee that holds K (`v02`, `v03`; base `b02`); `reads(*c)` written in a loop with `c == &K`
   (`l04`; `b07`); `owns(*p)` in a loop that moves `p` onto K (`e10`; `b15`); a range place, a `reads` parameter and two blocks in one loop (`e04`, a correct program; `b11`).
4. `*&hook` of a `const` function pointer in a contract of the file itself is accepted in C and refused in C++ (`y05`); a header's is refused in both (`p07`). Sound: it reads the block. The page should not say that
   every `*&K` in a contract is refused.
5. `spec_atom`'s new wording ("of the `const` object") was not reached by `owns(h)`, `reads(h)` or `owns(K)`: the general text comes first (`y01`, `y02`).

## The orchestrator's three points
(a) **`facts_` of `__wf` is true** [read]: a block's cell is never written, so its two ghosts agree; the row stands only behind `key_is_global(kr)`, `path.empty()` and `read_only` on that id, and global keys are
    `kGlobalKeyBase + id`, apart from parameters, the result and derived keys. Runs beside `owns(m)` and `owns(*q)`: `x01_wf.cpp`, `x03`; each wrong clause fails.
(b) **The disjunct `true`: no non-holder reached it.** No body, function type and `main` are refused in the encoder (`f03`, `f04`, `s22`), and `ro_use_ok` refuses the first and last again; a lemma with a
    function pointer is refused by its type (`y03`). In the code a non-holder gets `internal_error` as well as the disjunct. A `noreturn` function with a body is a holder [I for its contract; its body: `r02`].
(c) **The initializer checked twice: harmless.** A failing one is reported (`v06`, `v20`, `v22`, `v23`, `v26`, `v27`).

## Attacked and held [R]
- **`write`:** `program_start` gives `write / 2` for int, bool, char, enum, long long, function pointer and the liveness (`m01.vpr`). Stores through a local, a parameter, `const_cast`, `K **`, a callback, a returned
  or stored pointer, in loops; `free`; `owning`, `must_init`, `ref_to_uninit` (also `--strict-init`, `--strict-owner`): all refused or `permission` / `invalid-free`.
- **Counts:** 2 and 3 blocks beside an array, a literal, a mutable global, frozen locals; `reads`, `owns` and range parameters that may equal K; nested loops, early `return`, `break`: every reached `check(false)` fails.
- **Values:** bool, char, enum, limits, tentative definitions, `constexpr`, `inline`, shadowed names, null and folded function pointers. Weak, `extern` without a definition, a common symbol, `_Thread_local`
  (function pointer), `volatile`, `_Atomic`, an asm label: refused.
- **Holders:** a chain, recursion, two callers, callbacks and tables, `noreturn`, a callee that keeps its share. **Private names:** `&K` and `*&K` in a header's contract are refused.
- **`&K` with no block made:** `address_of` is the one maker, and every place I tried where no site registers `&K` was refused: 52 programs (`q01` to `q52`; those accepted are the listed places), static initializers, `case`, `static_assert`, a `pure` function's default argument, `pure` before and after.

## Proofs, rerun with g1a [R]
- Viper of the base's tests: 34516 files (34478, and the 38 vlibc fixture files from g1a's checkout), **0 differ**. Self-test: 0 of the base's files differ, 74 new; 5534 / 1743 cases, 0 problems.
- Refusals: all 6483 runs, the 293 front-end runs included (edg-backend had not compared those): **8 differ**, the two approved flips and the two pins of question 1526, both modes.
- New `const_stat_*` tests as they stood at 13:49 to 13:56 EST, both modes: each gives the tag and line its header says (item 2 is about the reason).
- The diff adds no `inhale`, `assume` or axiom; `k.trusted` occurs in self-test cases only.

## Not reached
The lint (GL's round); `native-ok`; `viper_mutate.py`; lambdas and templates (refused before the question arises); linking two files with different values of a header's constant: a header contract over a macro
that the including file defines verifies on the base already (`b22`), so that channel is not new.
