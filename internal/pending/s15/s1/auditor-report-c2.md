VERDICT: no wrong program verifies because of Commit 2. Nothing blocking. Two should-fix items, both missing tests (invariant 2); four notes. No `URGENT.md`: there was nothing for it.

Audit C2 (Opus), S15 session 1, 2026-12-25, 20:49Z to 21:02Z. Binary `frozen/c1/cerastes` through `tools/memrun`, at most 6 at a time, c23 and c++20 (exceptions named). Probes `audit-c2/p/`, logs and Viper `audit-c2/out/`, summaries `part1.txt`, `part23.txt`, `part4.txt`, `part5.txt`, `part6.txt`, `flips.txt`, `interplay.txt`, `own_block_site.txt`, `merged-twins.txt`.
[R] = output I produced or code I read in this audit; [I] = inferred. Lines: `c1-wt/src/backend/encode.cpp`.

## Should fix (tests only)
S1. [R] Item 3 newly accepts a cast that drops `const` as the argument of a `pure` function, of a quantifier, of a predicate instance, of a getter and of a lemma's contract, and no `const_conv_*` test holds any of them (grep for PURE, forall, PREDICATE, LEMMA: none). At the merge `a01.c`, `a14p.c` and `d01.c` are refused (`a14p.c` at its `owns_range` atom); at c1 they verify.
  Ready pairs: `a01`/`a02` (pure in a `check`), `a14p`/`a14c` (quantifier in an `ensures`), `d01`/`d02` (instance and getter); `d07` is a must-fail for a lemma.
S2. [R] The guard `cx_.byte_defn == nullptr` (29019, 29120) has no test that reaches it. `string_src_memcpy_drop_const.c` is refused earlier, by the parameter's own conversion (28906 on). A second step (`char* s = (char*)src;` after `const char* src = (const char*)__src;`) is in no fixture.
  By reading it falls to "a conversion to or from a pointer type" [I]. Were the guard lost, the write would still need `write` over a read share [I]. To settle: `p/b02.c` and `p/b03.c`, put in `tests/vlibc/negative/`.

## Notes
N1. [R] `a09d.c` (bodiless, `owns(*p) && reads(*q)` with `ensures(p == q)`, then `check(0 == 1)`) and `a24.c` (bodiless, `reads(*p)` with `ensures(getm((int *)p) == 9)` over a 5) verify in both modes. Each contract contradicts itself. Their `int *` twins verify at the merge too (`a09n.c`, `a24n.c`, run with `frozen/merged`): Audit C's N1, not new. Through a `pure` function the same equality is refused (`a07`, `a09`).
N2. [R] A frozen array and a loop that holds a predicate instance cannot be in one function (`c16`, `c17`: "in a function with the cell variable"). So a `return` out of such a loop with an inserted `unfold` never meets a frozen exit. Fail closed.
N3. [R] Six of the seven flips only declare or ask; the behaviour is in their twins. The twins are not vacuous: each fails at its registered line.
N4. [R] `forall_argument_type_ok` still refuses C's implicit drop (`a17`: `forall_argument_mismatch`), while the written cast is accepted. Fail closed, as the site map says.

## 1. `pure`, quantifiers, predicates, lemmas
- [R] Fail at their own row: a false value through a dropping cast (`a02`, `a18.cpp`), a stale value after a write through the mutable alias (`a03`), a false `ensures` (`a04`), a frozen object handed to `owns` (`a05`), an invariant broken through the alias (`a06`, `a15`), a false pointer equality (`a10`), a drop inside a `pure` body (`a11`), quantifiers (`a14`, `a14c`, `a16`, `a16b`), a literal (`a20`), `requires` and `ensures` of a `pure` function across `const` (`a21`, `a22`), both views and then a write (`a23`), a getter (`d02`), a fold after a cut link (`d09`), lemmas (`d07`, `d08`).
- [R] Refused: a `pure` function that returns a pointer (`a12`, `a12c`), `owns` in one (`a13`), a trusted equality through one (`a07` to `a09`), a static `const` array as an argument (`a19`), a cast in `fold`/`unfold` (`d03`, `d04`), a predicate over `const struct cell *` (`d05`), the implicit drop (`a17`, `e04`).
- [R] Verify, rightly: `a01`, `a14p`, `d01`, `e05`.
- Proved nothing (my form is refused for another reason): `d06`, `e03`, `e06`.

## 2. Byte ranges
- [R] A user's bodiless function over `void *` is refused by type (`b10` to `b13`); a contract on a user's `memcpy` is refused as the library's (`e07`, `e08`). So no user contract reaches a byte shape.
- [R] The shape reader asks for the same atom kind and size in `requires` and `ensures`, `must_init` on exactly the owned parameters, and a result equal to an owned one (37376 to 37663). `must_init` over `const` stays refused in `read_marker`. A contract cannot give more than it asks. By reading.
- [R] `memcpy` into a frozen array: `permission` (`b15`). From one, through a cast: verifies (`b16`), its wrong twin fails (`b17`). `char *` result equated with a `const` source, then written: `permission` (`b14`).
- [R] Existing fixtures at c1, c23: `string_src.c` verifies; `_memcpy_drop_const`, `_memcpy_return_const`, `_memcpy_twice` are refused; `_memcpy_first_byte`, `_forms_const_conversion` fail at the invariant.
- NOT RUN: `b01` to `b05`. The option reads only the compiled-in `c1-wt/tests/vlibc/negative`, where I may not write. `b01` is the existing `_memcpy_drop_const`; the others rest on reading.

## 3. An inserted `unfold` beside frozen objects
- [R] Order in `out/c01.c.c23.vpr`, the same at both returns: the frozen exits (array, scalar, parameter copy: 177 to 187, 238 to 248), then `unfold` (190, 251), then `goto l_end`.
- [R] A write before a return is `permission`: scalar `c02`, array `c03`, parameter copy `c04`, a local frozen after an earlier return `c09`, structure `c19`, structure parameter `c20`. A dropped list: `leak` (`c05`). A share kept by a callee: `lifetime` for scalar, array and parameter copy (`c06`, `c12`, `c13`). A freed node: `lifetime` (`c07`). A false check: `c11`.
- [R] Verify, rightly: `c01`, `c10`, `c18`, `c21` (the callee gives the share back).
- [R] edg-backend-e's 8 interplay programs: 4 verify, 4 wrong ones fail, both modes. All 39 `own_block_site_*` (c23 only): each as its header says, tag and line.
- Proved nothing (loop form refused): `c08`, `c14`, `c15`.

## 4. The seven flips
[R] Each of the seven is a correct program and verifies in its modes: `str_owns_atom`, `struct_member_atom`, `owning_result`, `owning_field`, `owning_global`, `owning_static_local`, `owns_range_pointer.cpp`. The first body asks and gives nothing back, which is no leak for storage it does not free; the result is null; the two variables hold null and are never given a block; the field is never used; `first` reads an element it owns. The seven `_wrong` twins, `owning_leak` and `owning_field_leak` fail with the tag and line of their headers.

## Also
[R] No `inhale` and no `assume` in any of the 189 Viper files in `out/`. No process of mine is left. Not looked at: `seq_class.cpp`, the long tier, `run_contracts.py`, `--strict-init`/`--strict-owner` variants.
