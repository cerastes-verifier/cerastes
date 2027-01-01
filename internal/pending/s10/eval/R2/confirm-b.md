# Confirmation R2b: F-R2-03, 04, 05, 06 (auditor, share confirmR2b)

## First step (written before any `*.cause.md` was opened)

All eleven programs reproduced as claimed in both modes (`repro/out`-style case directories under `repro/`). Clauses are from memory,
with my confidence; paragraph numbers can be one off.

**F-R2-03: UNSOUND in C23 (W3), new. In C++20 no undefined behaviour: a breach of cerastes's own `lifetime` rule.**
- `.c`, C23: wrong in EVERY order. `free(p)` is sequenced before `q` (comma), `q` before the comparison (the operands' value computations
  precede the operator's). So the `==` uses the pointer value after the object ended, whenever `p` was loaded (C23 6.2.4p2, "used in an
  evaluation after"; J.2). Sure.
- `.store.c`, C23: free first, then the load of `p`: undefined, sure. Load first: the store still follows the value of the left operand,
  so follows the free, and it uses the value (6.5.17.1p3 with 6.2.4p2): nearly sure. So every order.
- `.leaf.c`, C23: undefined in ONE allowed order (free first; 6.7.11, the list is indeterminately sequenced): sure. In the other order the copy of a
  structure with a dead leaf is no use (6.2.6.1p6).
- C++20: `.c` and `.store.c` are implementation-defined, not undefined ([basic.stc.general]/4, [conv.lval]/3.3). `.leaf.c` is RIGHT there: braces are
  ordered left to right ([dcl.init.list]/4), `p` is stored before the free, and the prvalue is not copied. The claim's "both modes" is wrong for `.leaf.c`.
- Kept Viper: `f_free__2(v_p__2)` and then `v_r__3 := (v_p__2 == v_q__1)`, with a liveness row for `q` and none for `p`.
- Independent, static: gcc 16 `-Wuse-after-free=3`: "pointer 'p' used after 'free'" on `.c` and `.store.c` (not on `.leaf.c`).
- No W1 (below).

**F-R2-04: UNSOUND (W3), new.** `.c` in both modes, `.assign.c` in C23 only.
- `*(p + x++)`: the value of `x++` precedes its side effect and nothing orders that side effect with the read through the sum: undefined in C
  (6.5.1p2, 6.5.3.5) and in C++17/20 ([intro.execution]/10, [expr.post.incr]/1). Sure.
- `*(p + (x = 0))`: C orders the store only after the operands' values (6.5.17.1p3), so undefined: sure. C++ orders it before the value of the assignment
  ([expr.ass]/1), so right there.
- With a CALL in place of `x++` the read is ordered after it, so that form is right in both.

**F-R2-05: UNSOUND in C23 (W3), new.** The list's expressions are indeterminately sequenced (6.7.11, "Initialization"; C11 to C23 alike): sure. `a[1] == 1` is
proved and false in the allowed order that reads `x` first. C++20 orders braces: right there. The `VERIFIED + WITNESS` that the bench prints for
`.more.c` is none (the C++ reading of the array literal, as the claim says).

**F-R2-06: NOT A FINDING under 3.1; a missing row against records 0032 item 6 and 0044 item 5.**
- No order has undefined behaviour in `main`: passing a structure with a dead leaf is no use of the leaf (6.2.6.1p6); C++20 makes no copy.
- No contract is broken and no annotation is false. A callee that uses the leaf must ask `cerastes_live(w.p)`, and that IS checked
  (`w6/use_live.c`: `permission`). The scalar form is reported (`w6/scalar.c`: `unsequenced`).
- No body can keep `getw`'s contract (`w6/body_nolive.c`: `lifetime`). Add the `cerastes_live(gp)` it needs and the whole program, bodies
  included, verifies (`w6/body_live.c`) and is wrong by the clause when `free` runs first: that is bug 0005, not a new cause.

**W3 to W1: no, for all three.** What I tried:
- Order, 14 forms (`nat/seq.c`): gcc 16, Apple clang 21 (C and C++, -O0 to -O3), containers gcc:15 and clang:22 (the same), and, beyond the two
  named images but local and under the same flags with `--pull never`, gcc 5, 6, 7, 8, 12 and clang 7, 14 (-O0, -O2): every one stores
  `x++` at once and evaluates a list left to right.
- 03 with `<` and `-` in place of `==`, which AddressSanitizer sees (`invalid-pointer-pair`): cerastes reports all of them (`w1/lt_add.c`, `w1/sub_add.c`, `w1/lt_comma.c`,
  `w3b/addr_lt.c`, `w3b/load_lt.c`, `w3b/mem_*.c`), since the operand formed after the free has a row of its own.
- 03 with a block that reuses the address (`w2/reuse.c`): `r == 0` is not proved. Any dereference or store after the free is `permission` (`w1/`).
- 05 with designators out of order (the compilers go by index) and with aggregate elements: refused.

**Known?** None of 03, 04, 05 is in bug 0005, the handoff's section 5, `m8.md` or the pages. Records 0047 item 9, 0039 item 3 and 0028 item 13 promise the opposite.

# Second step (after opening the cause files)

Paths below are under `build/s10/confirm/R2b/`; the bench output of each is in the `out/` beside it. Lint is clean on every verified program named here.

## NEW FINDING: a structure copy whose index hides an effect in a compound literal. W1, C23 AND C++20
`copy3/copy_inc10.cpp` (valid C++20, one allowed order, no undefined behaviour before the division):

    d[S{x++}.v] = s[x];            // s = {{10}, {11}}, x == 0
    CERASTES_CHECK(d[0].a == 11);  // proved; C++17 and later evaluate the right side first: 10
    return 5 / (10 - d[0].a) + 5;  // division by zero

`verified`, status 0. g++ 16 and Apple clang 21, -O0 and -O2: UBSan "division by zero", and the contract builds report the check itself. All 4 of 4.

| Program | cerastes | Runs |
|---|---|---|
| `copy3/copy_inc10.cpp` | c++20 verified | wrong in 4/4 C++ builds |
| `copy3/copy_inc10.c` (`d[(int){x++}] = s[x]`) | both verified | wrong in 4/4 C++ builds and in gcc's C builds |
| `wit/copy_div.c`, `wit/copy_oob.c` (`d[(int){bump(&x)}] = s[x]`) | both verified | C: clang 21 and clang 22 (-O0, -O2) division by zero / index out of bounds; gcc clean. C++20 right |
| `r5/copy_uaf.c` (`d[(int){(free(p), 1)}] = s[*p]`) | both verified | C: clang 21 and 22, AddressSanitizer heap-use-after-free (SIGSEGV at -O0 without a sanitizer); gcc clean. C++20 right |
| `copy2/init_member.c` (array members, through a pointer) | both verified | C: clang, division by zero |
| twins `wit/copy_div.plain.c`, `copy2/copy_inc.plain.c`, `copy/twin_plain.c` (effect written plainly) | refused `unsequenced_calls` | |
| twins `wit/copy_div.before.c`, `copy3/copy_inc10.seq.c` (effect in a statement before) | error | |
| `wit/scalar_div.c` (scalars, not structures) | `unsequenced` | |

Cause: `copy_struct`, `src/backend/encode.cpp:57325-57326`, decides with `first_effect` alone whether a side has an effect. `first_effect` (60701) stops at any node
that is no operation, so at a compound literal or `S{..}` (`enk_temp_init`). The refusal at 57366 is skipped and `stable` (57374) writes the indices as separate
statements (`copy_index`, 57417), so lowering has no pair to compare. An address-taken index is read source first; a plain local is left in place (`fixed`, 57383) and
read after the other side's write, which is destination first: the order that C++ forbids. Same blind function as F-R2-05, another rule, both languages.
Not on record: 0063 item 12 closed the WRITE half of this hole for lists only. No test in `tests/` has this refusal on a structure copy, by my grep for an
effect inside a subscript.

## Causes and reach

**F-R2-05: cause right, at the lines named.** This cause has a W1, through the copy rule above; the lists themselves stay W3.
| Form, C23 | Verdict |
|---|---|
| array, structure, designated structure, nested structure, array of structures, matrix, array literal, two hidden calls (`r5/`) | verified and wrong (W3) |
| `t = (struct T){H, x}`, `f((struct T){H, x})`, `return (struct T){H, x}` | reported, `unsequenced` |
| `(int){bump(&x)}` directly as an element | refused, `unsequenced_calls` |
| C++20 braces | verified and right |
Other users of `first_effect`: 45688 and 57630 (an address lowered once per member) are saved by the "reachable twice" backstop or another refusal (`dbl/`); `assert` and
`CERASTES_CHECK` refuse a hidden `++` (`wit/`); the count of an allocation (51182) already passes `with_calls` and is right. Not run: the three-dimensional list (6804).
Fix: let the effect test enter literals, calls included, at 6406, 6615, 6804, 6929, 46070, 58311, 57325, 57326, 57630, 45688.

**F-R2-03: cause right. F-R2-04: cause right. They are NOT one cause**, though both pass through `lower.cpp:21138`.
- 04: the answer "ordered" is false. The exception at 21106 covers two writes only; it has to cover a write under a READ (same walk for calls, `,`, `&&`, `||`, `?:`).
- 03: the answer is true (the use does follow the free), and the liveness row stands too early. The exception for 04 would not touch it, since the free is a call
  (`b.write && !b.call`). It needs the use registered at the operand's own place, as 26126 does for an argument.

| 03, effect = `free` or a callee that takes the block | Verdict |
|---|---|
| `==`, `!=`, either side, NULL, in a condition, `kill(p)`; stores `pa[..] = p` (statement or nested), `wa[..].p = p`, `(free(p), h)->p = p` | verified and wrong: C23 undefined, C++20 implementation-defined |
| a literal's leaf: assigned, an argument, `{.p = p, .k = kill(p)}` | verified and wrong in C23 (one allowed order); C++20 refuses |
| `<`, `-`, `&p[..]`, `&s->a[..]`, a loaded pointer | reported (the other operand's row) |
| `*`, `[]`, a store through `p` | reported, `permission` |
| a direct argument; a copied structure's leaf | reported |
| right twins with another block freed (`ok_eq`, `ok_store`, `ok_agg`) | verified |
| `!`, a cast | not run: one operand, so nothing beside it can free |

| 04 | Verdict |
|---|---|
| `*(p + x++)`, `p[x++]`, `*(p + (x-- - 1))`, `(ps + s.v++)->v`, `a[a[0]++]`, `b[a[0]++]` | verified and wrong, C23 and C++20 |
| `*(p + (x = 0))`, `*(p + (x += 1) - 1)`, `*(p + (*q = 0))` | verified and wrong in C23 only |
| `*(p + x++) = 7`, `*(p + x++) += 7`, `(*pg)((g = dbl, 3))` | reported, `unsequenced` |
| `ps[s.v++]` copied as a structure | refused |
| right: effect is a call, `(x++, 0)`, `bump(p + x++)`, `l.v[l.n++]` | verified |
`a[a[0]++]` is the natural form; neither gcc 16 nor clang 21 warns about it with `-Wall -Wextra`.

**F-R2-06: cause right** (`struct_ptr_uses`, 26777, registers no `lv` access). Still no finding; to be closed with bug 0005's fix.

## Not done, and deviations
- No base build was named for this round; everything ran on the frozen target only, so "does the base verify it too" is open for the new finding.
- The second step took about 70 small programs, not 40.
- Containers beyond the two named (gcc 5, 6, 7, 8, 12; clang 7, 14), local images, `--network none --pull never`.
- One of my own background calls hangs on an idle `sed -n 1,40p` (pid 44800, group 44792). `stopours.sh` refuses it because its group is a session shell. I left it.
- Clause numbers are from memory.
