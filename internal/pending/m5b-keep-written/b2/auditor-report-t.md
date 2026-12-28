# Audit T report: record 0084 C7 on S/frozen/dev2 (Fable, 2026-12-28, 09:25 to 10:13 New York)

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written, S = W/build/m5b-keep-written/b2, A = S/auditor-T (my scratch: probes, scripts, raw outputs `out-*.txt`).

## Verdict

**Not sound as built: four wrong programs verify on S/frozen/dev2.** Each is confirmed by a real prover run ("verified", exit 0) and by gcc 16 and clang 21 binaries at `-O0` and `-O2`.

- **B1** is in C7's own code: the pass meant for `cerastes_old` lets a program's own `const` object through the qualifier rule.
- **B2** contradicts a sentence of C7: a deduced local inside a statement expression under `sizeof` is judged by nobody.
- **B3 and B4** are type operands that C7 leaves alone and that the compilers size or align differently.

All four also verify on S/frozen/base, so none is new with the diff; C7 claims to close this class and does not. Everything else I attacked was refused; the gate's reach held in every place of your list that I tried.

I had no SendMessage tool, so the programs come here first.

## Blocking

Commands, for every item:
- `A/full.sh <file>`: `S/tools/memrun timeout 900 S/frozen/dev2/cerastes verify <file> --std=c23`, after `. S/dev/build/env-f.sh` with `CERASTES_FE` and `CERASTES_VERIFY` set to the frozen files. `BUILD=base` runs the base.
- `A/run.sh <file>`: the same with `--cerastes_verify_selftest=silicon_timeout`; "accepted by the hook" below means exit 3, "Silicon did not finish within 0 seconds".
- `A/native.sh <file>`: `gcc-16` and `clang-21`, `-std=c23 -O0|-O2 -w -I S/dev/include`, then the exit status.

File lines are S/dev/src/backend/encode.cpp (the build's source); a line of S/drafts/c7-audit-t.diff is the file line minus 28103.

### B1. `pass_specification_typeof` passes the program's own typeref (encode.cpp 28892 to 28912; the loop 28906 to 28910)

The qualifier finding is keyed by its typeref (28885, `gate_finding(t, at, kTyperefType)`), and the final loop (29466 to 29471) drops a keyed finding that is in `passed`. The pass inserts every typeref on the chain below the cast's pointee. `__typeof__(x)` points to `x`'s declared type, which is the program's own `__typeof__(*gp)`. One `cerastes_old` over an object of that type anywhere in the file removes the refusal for every object of the type.

`A/p3/d06.c`:

    #include <cerastes.h>
    const int *gp;
    typedef __typeof__(*gp) T;
    T gx = 5;
    int bump(void)
        CERASTES_REQUIRES(cerastes_owns(gx) && gx == 5)
        CERASTES_ENSURES(r, cerastes_owns(gx) && gx == cerastes_old(gx) + 1 && r == 6)
    {
      *(int *)&gx = gx + 1;
      return gx;
    }
    int main(void)
        CERASTES_ENSURES(r, r == 6)
    {
      return bump();
    }

- dev2: `verified (2 functions; ...)`, exit 0. Base: the same.
- Binaries (contract: 6): gcc 16 `-O0` 139 (SIGSEGV), `-O2` 139; clang 21 `-O0` 139, `-O2` 5.

Variants, all verified on dev2:

| File | Form | gcc `-O0` / `-O2` | clang `-O0` / `-O2` |
|---|---|---|---|
| `A/p2/d02.c` | local `T x = 5; set(&x); return x;`, `set(T *p)` writes `*(int *)p`, its `ensures` holds `cerastes_old(*p)` | 6 / 5 | 5 / 5 |
| `A/p3/d07.c` | `static T x` | 139 / 6 | 139 / 6 |
| `A/p17/d08.c` | `typedef __typeof__(*gp) *TP;`, a hand-written `*(TP)cerastes_old_(&gx0)` in an unrelated contract, then `__typeof__(*(TP)0) x = 5;` | 6 / 5 | 5 / 5 |

Controls that show the pass is the cause:
- `A/p3/d02n.c` (d02 without the `cerastes_old` conjunct): refused by C7 at the typedef.
- `A/p17/d08n.c` (d08 without the call): refused by C7.
- `A/p13/cw2.c` (d02 with `const int` written out): exit 1, "permission: calls `set`, which needs to own `x`, but `x` is a `const` object", on dev2 and base. So `const` is modelled, and the typeof hides it.

Also accepted by the hook: `A/p2/d04.c` (no typedef: a parameter `__typeof__(*gp) *p` and `cerastes_old(*p)`), `A/p2/d03.c` (hand-written `*(T *)cerastes_old_(&gx)`).

What a fix has to hold, from d08: "the first typeref only" is not enough. Pass a typeref only when it is itself a `__typeof__` of an expression whose operand is the very argument of that `cerastes_old_`, `cerastes_old_value_` or `cerastes_whole_` call, and follow no `.type` below it. d02, d03, d04 and d08 are then refused again, and `cerastes_old(*b)` over a `const int *b` stays accepted.

### B2. A deduced local in a statement expression under `sizeof` (C7 (ix); `gate_deduced` 28915 to 28971, the local branch 28958 to 28970; `agreed_statement_expression` 28386 to 28406)

C7 says a local's deduced type "is code that the encoder judges". Under `sizeof(({ ... }))` nothing is evaluated, `gate_deduced` asks a local only about enumerations, and (ix) asks only the last expression, where a variable's name is always accepted.

`A/p7/c02c.c`:

    #include <cerastes.h>
    int f(int a, int *p) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(({ __auto_type t = (1 ? (void *)((void)0, 0) : p); *t; })); }
    int main(void) CERASTES_ENSURES(r, r == 4) { int x = 0; return f(0, &x); }

- dev2: verified, exit 0. Base: verified. `A/p7/c02d.c` (C23 `auto` in place of `__auto_type`): verified on dev2.
- Binaries (contract: 4): 1 in all four. The front end has `int *`, the compilers `void *`, and `sizeof(void)` is 1.

Controls:
- The same declaration in evaluated code, dead code included (`A/p9/w02.c`, `w03.c`): refused, "a null pointer that the front end computed".
- The other four spellings in the same place (`A/p7/c02e.c`, `c02f.c`, `c02g.c`, `A/p/c02.c`): refused, because the front end types them `void *` there, as the record says.
- `A/p11/se3.c`: `void *v` and `_Atomic int w` declared inside such a statement expression are accepted by the hook. No reader judges declarations there; that is the root, and this spelling is the one instance I found with a different size.

Fix directions: (ix) refuses a block that declares a variable of deduced type, or `gate_deduced` asks the list of every deduced variable whose declaration is not evaluated. The record's sentence needs the same exception.

### B3. `__alignof__` of a function type (the type branch of `gate_node`, 29202 to 29211)

C7 refuses `_Alignof` of an expression and says "of a type it stays". Table A7 already has `__alignof__(f)`: 1 in the front end and gcc, 4 in clang. The type form is the same number.

`A/p6/q01.c`:

    #include <cerastes.h>
    int f(void) CERASTES_ENSURES(r, r == 1) { return (int)__alignof__(int(void)); }
    int main(void) CERASTES_ENSURES(r, r == 1) { return f(); }

- dev2: verified, exit 0. Base: verified.
- Binaries (contract: 1): gcc 16 1 / 1; clang 21 4 / 4.
- Also accepted by the hook: `A/p6/q04.c` (`typedef int F(void); __alignof__(F)`), `A/p6/q05.c` (`__alignof__(__typeof__(g))`); both binaries differ the same way.
- Fails closed: the spelling `_Alignof(int(void))` is a front-end error (#2961). In C++ clang++ rejects `__alignof__(int())`, and g++ agrees with the front end.

### B4. `sizeof` and `_Alignof` of an `_Atomic` structure type (same branch)

C7's "never" list names `_Atomic` only "outside what ... a written type ... hides", and `agreed_node_type` (28140) is asked of expression nodes only. Clang pads an atomic of size 3 to 4 and aligns it to 4; gcc does neither; the front end follows clang.

`A/p10/at1b.c`:

    #include <cerastes.h>
    struct S3 { char a[3]; };
    int f(void) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(_Atomic(struct S3)); }
    int main(void) { return f(); }

- dev2: verified, exit 0. Base: verified. Binaries (contract: 4): gcc 16 3 / 3; clang 21 4 / 4.
- `A/p10/at2b.c` (`_Alignof(_Atomic(struct S3))`, `r == 4`): verified on dev2; gcc 1 / 1, clang 4 / 4.
- `A/p10/at1.c` (`r == 3`) fails with a postcondition error on dev2 and base, which shows the front end holds 4.
- `A/p10/at6.c` (through a typedef): accepted by the hook; gcc 3, clang 4.
- Refused already: an `_Atomic` member, a pointer to one, an array of them (`at4.c`, `at7.c`, `A/p17/at8.c`).
- No difference found for sizes that are a power of two (`A/p17/at9.c`, `at10.c`).

Fix direction for B3 and B4: ask the "never" kinds of a type operand too (a function type under `__alignof__`, `_Atomic` at the top or in an element), beside what record 0063 item 14's reader already refuses there (`_BitInt`, vectors).

## Should fix

1. **Which front end is in dev2 is not determined.** `S/frozen/dev2/README` says "front end kw2-snap-1 = ac0827d3f8"; your briefing says kw2-snap-2 or later. In the fork, kw2-snap-1 is ac0827d3f8 and kw2-snap-2 is ea51e10d27. The build's log, or a rebuild on ea51e10d27 with `BUILD=<name> A/run.sh A/p*/*`, settles it. Nothing above leans on the fork's flag.
2. **A hand-written `cerastes_old_(...)` cast in a contract is accepted** (d03, d08). If record 0074 means the macros to be the only writers, the pass should demand the macro's shape. This is part of B1's fix.
3. **Record text, C7:** "a local's is code that the encoder judges" is false under an unevaluated statement expression; "of a type it stays" and "a written type hides" need the two exceptions of B3 and B4.
4. **Must-fail tests:** `S/drafts/c7/tests` has 14 negative files (I listed them, did not read them). By name and a text search, none covers the four forms above. Each fix needs its twin: d02 against d02n and cw2; c02c against w02; q01; at1b.
5. **The frozen diff holds only `src/backend/encode.cpp`**, so invariant 2 could not be checked on the diff itself. It adds no Viper text, hence no inhale, assume or axiom.

## Notes

**Reproduced by me:**
- The hashes of `cerastes` and `cerastes-fe` in dev2 match SHA256SUMS (I did not hash the self-test binary).
- `S/drafts/c7-audit-t.diff` is byte-identical to `S/frozen/dev2/c7.diff`; `S/drafts/c7.diff` has moved on.
- Question 2026's operand is refused on dev2 (`A/p/c01.c`) and accepted on base by the hook (no prover run of mine for it on base).
- `decltype(__extension__ x)` is accepted on base by the hook (`A/p4/x01.cpp`) and refused on dev2 as a local, a parameter, a member, an alias, a trailing return, a local typedef, a default argument, a contract, a `decltype(auto)` return, through `->`, and in a named, an unnamed and a nested namespace and `extern "C"`.
- The qualifier rule refuses the eight placements I tried, a typedef'd `const`, a member of a `const` structure and `*(const int *)a`. `(k)` and a plain name keep `const`, as in both compilers.
- The `u8` rule refuses every hiding I tried: concatenation in either order, a user macro for the prefix, the literal or the whole operand, `##`, a line splice inside the prefix, a cast operand.
- A deduced fixed enumerator is refused for `auto`, `__auto_type` and `static`.

**Reach of the gate.** The 2026 operand, or the qualifier probe, was refused in each of these: a global and a `static` local initializer, a file-scope array bound, a structure member bound, a typedef, a `case` label, dead code, a contract, a loop invariant, `decreases`, `check`, a ghost declaration, a `pure` body, a predicate body, a compound literal's own structure, a cast's array bound inside a `__typeof__` operand at file scope, a designated initializer's value, a second declaration of an array and of a function, and a variable and a structure first declared in a system header (`A/p7/v01.c` to `v03.c`). Other records refuse local structures and enumerations, array designators, `alignas`, the attributes `mode`, `packed` and `aligned`, statements before the first `case`, templates, references, range `for`, structured bindings and member initializers.

**Three-way comparisons.** One `static_assert` a line, in gcc 16, clang 21 and the front end; the front end does report a failing one (`A/p12/m07.c`, line 21). All three agree on everything but B3:
- promotions and `?:` over enumerations with a narrow fixed type, `_Bool` and `char`; every character-literal prefix with its sign (`A/p2/m01.c`, `A/p6/m05.c`);
- about 60 macros and types of the C library, and 25 library structures with packed or bit-field layout (`A/p5/m02.c`, `A/p12/m07.c`);
- C++ overload picks over null pointer constants, `__null`, literals and enumerations (`A/p8/m06.cpp`);
- enumerator types inside their own definition, trigraphs (`A/p14/m08.cpp`).

**Other observations:**
- `__datasizeof` equals clang's on a POD and a non-POD; g++ has no such operator, so no gcc binary exists.
- `__auto_type t = <bit-field>` under `sizeof` is accepted by the hook, and both compilers reject the program (`A/p7/b01.c`): nothing runs.
- The `restrict` twin of B1 is closed by another refusal (`A/p17/d09.c`).
- By reading only: a typeref whose operand is not found is refused; `gate_finding` always falls back to a verified position; nothing but the qualifier finding is keyed, so `passed` has no second door.

**Housekeeping.**
- Command output was lost to the `/tmp` quota from 09:25 to about 09:31; I wrote every output under A from the start and read it back with the file reader. Nothing of mine went to `/tmp`; I deleted nothing.
- 22 prover runs, at most four at once, all through `S/tools/memrun`; load average was 55 to 95 throughout.
- A holds 5.3 MB, and no process of mine is left.
- I wrote nothing outside A.

**Over-refusals an ordinary user meets (fail closed).** In C, `__typeof__(*p)`, `__typeof__(s.m)` and `__typeof__(a[i])` over anything `const`, which is the usual body of `min`, `max` and `container_of` macros. `typeof_unqual` of an expression. Every `_Alignof(x)` and `alignof(x)` of an object. A `?:` whose arms are `void *` and `int *`, or a null written as `0L`, `(void *)0L` or `(int *)0` against another pointer type. Any operator over an enumeration under `__typeof__` or `auto`. `sizeof(u8"a"[0])`. Any call under `sizeof` outside a bound. A nested `sizeof(bad)` in a call argument that has no say in the type. In C++, `decltype` over anything that names the library (the `declval` idiom), and `__extension__` under `decltype` when a system macro wrote it.

## Not reached

- The fork's `is_written_type` (Audit F1's) beyond "a type operand is accepted".
- Your two known items (`__underlying_type` over a library enumeration, `decltype(__real__ x)`), and libc++ against libstdc++.
- The 57,000-operand table, the 56 alerts and `check.py`: not rerun.
- Counsel's list of falling tests; the contents of the draft tests; any test suite.
- C4's calls in a bound (Commit 3 is not in this build).
- `cerastes_seq_*` and `cerastes_unfolding` (viii): read, not attacked.
- More than a handful of null-arm spellings beyond the analyst's 72.
- GNU `a ?: b` and nested `?:`: by reading only.
- `-std=gnu*`, other targets.
- Attributes on the allow-list that change what a compiler may assume (`nonnull` and its kin): record 0011's, and I did not find the list in the time.

