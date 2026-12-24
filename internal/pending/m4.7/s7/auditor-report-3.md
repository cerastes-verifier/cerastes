# Audit S2: snapshot 17eb796fb5 against its parent

## Verdict: do not land yet. Two blocking holes.
Each is a wrong program that s2 verifies and that clang and gcc contradict.
- **B1** goes through the fourth point: the encoder never reads the body of a `pure` or predicate function that no annotation applies. A call or a conversion of the internal function in that body is not seen.
- **B2**: a C `inline` function with external linkage is treated as a possible other definition when it receives the address, but not when it gives something back.

The base verifies every one of these programs that I ran there (B1a, B1d, B2 1 to 4, O1, O2), so the part opens nothing new. It leaves open what item 19 says is closed. Each root also has an older hole in item 8 (O1, O2).

I found no way out through the walk itself (`AddressFlow`). The older rules caught every 824 row I retried.

Paths: `$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Probes are in `$S/audit-s2/p/<name>/` (`this.*`, `other.*`, `out.s2.txt`, `out.base.txt`). Native results are in `$S/audit-s2/native.log`. Everything below was run by me unless marked [read] or [not run].

## Blocking

### B1. The fourth point does not see calls in a specification function's body
Places in `src/backend/encode.cpp`: `mark_all_calls_here` (about 20530), and the run loop's `is_spec_routine(r)` branch (about 49005: "its body is not encoded unless it is read").

The record says "Every call is in a body that the test reads". That is false for a `pure` or predicate function without a contract that no annotation applies. It is an ordinary external function for the compilers, and its body may call or convert `slot`. `slot` still gets `all_calls_here`.

`q8_pure_main/this.c`:
```c
#include <cerastes.h>
#include <stddef.h>
int *get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
static int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s;
    return &s;
}
[[cerastes::pure]] int *peek(void)
{
    return slot();
}
int main(void)
{
    int *p = slot();
    int *g = get();
    *p = 3;
    *g = 5;
    CERASTES_CHECK(*p == 3);
    return *p == 3 ? 0 : 1;
}
```
`other.c`:
```c
int *peek(void);
int *get(void) { return peek(); }
```
- cerastes s2: `verified (2 functions; ...)`, exit 0. The base says the same.
- gcc-16 and clang-21, at -O0 and at -O2: exit 1, so `*p` is 5.

| Variant | Form | s2 | Native, all four builds |
|---|---|---|---|
| B1a `q8_pure_main` | above | verified | exit 1 |
| B1b `q9_cpp_pure_main` | the same in C++ | verified | exit 1 |
| B1c `q10_macro_pure_main` | `CERASTES_PURE` plus an `extern` declaration | verified | exit 1 |
| B1d `q14_pure_converts` | `peek` returns `slot` as a function pointer (a conversion, not a call) | verified | exit 1 |
| B1e `q11_pred_main` | `[[cerastes::predicate]] bool peek(int **out)` | verified | exit 1 |
| control `q12_ctl_plain_main` | `peek` without the mark | error `check` at L22, right | exit 1 |

With an exported caller (`q1_pure_peek`) the cover applies and the check is an error, rightly. The hole needs a local that only `main` and the unread body reach.

**Fix, in my order of preference:**
1. Refuse any mention (call or name) of a function that is no specification function in the body of a `pure` or predicate function, whether it is read or not. This also closes O1.
2. Treat every routine mentioned in an unencoded body as converted, in `mark_all_calls_here` and in `escaped_functions`.
3. The advisor's fallback, dropping the point (`keeps_result` returns false). By the code [read] this closes B1 but not O1, and it brings back the flip of `owning_field_cover_static_leak.c`.

### B2. A C `inline` function with external linkage as the giver
Places in `src/vir/vir.cpp`: `static_leak_refused_on` returns None on `f.body != nullptr` and never reads `definition_runs`. In `encode.cpp`, `contract_only` (about 11567) does not hold for such a function, so (A) to (C) and 824's test never look at it either.

The advisor's F5 said to count it "as without a body". The code does that for arguments only.

`i1_inline_giver/this.c`:
```c
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
inline int *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
    int *p = (int *)calloc(1, sizeof(int));
    return p;
}
int *where(int **addr, int *seen)
    CERASTES_REQUIRES(cerastes_owns(*addr) && cerastes_owns(*seen))
    CERASTES_ENSURES(r, cerastes_owns(*addr) && cerastes_owns(*seen) && *seen == 3 && (r == NULL || cerastes_owns_block(r)))
{
    static int s;
    int *g = get();
    s = 3;
    if (g != NULL)
    {
        *g = 5;
        CERASTES_CHECK(s == 3);
    }
    *seen = s;
    *addr = &s;
    return g;
}
```
`other.c`:
```c
#include <stdio.h>
#include <stdlib.h>
int *where(int **addr, int *seen);
static int *kept;
int *get(void) { return kept ? kept : calloc(1, sizeof(int)); }
int main(void) { int seen = 0; free(where(&kept, &seen)); where(&kept, &seen); printf("s = %d (the check says 3)\n", seen); return seen != 3; }
```
- s2 and base: `verified (2 functions; ...)`, exit 0.
- gcc-16 -O0 and clang-21 -O0: `s = 5 (the check says 3)`, exit 1.
- Both at -O2: `s = 3`, exit 0, because the definition in this file is inlined.
- clang-21 `-O2 -fno-inline`: `s = 5`. gcc-16 `-O2 -fno-inline`: `s = 3`.

| # | Probe | Rule it passes | s2 | -O0, both compilers |
|---|---|---|---|---|
| 1 | `i1_inline_giver` | 828 case (2) | verified | s = 5 |
| 2 | `i2_inline_giver_handed` | 824, a handed-out local | verified | s = 5 |
| 3 | `i3_inline_tick_owning` | 828 case (1), P1 with an inline `tick` | verified | x = 3, the check says 5 |
| 4 | `i4_inline_main` | 828 case (2), a local only `main` reaches | verified | exit 1 |

At -O2 the binaries of 1, 2 and 4 agree with the check. For 3 the -O2 run does not reach the check, so it shows nothing.

**Fix, needs a decision (the owner's, since it refuses accepted programs):**
- (a) Refuse a C `inline` function that has a body and external linkage in a unit with a mutable `static` local. This closes B2 and O2 and changes no emitted Viper.
- (b) Count it as `contract_only` everywhere. This gives such functions the atoms and changes their Viper.
- (c) Only make the two refusal helpers read `definition_runs`. This closes 1, 3 and 4 only once the function also counts as a carrier where that is asked, and it leaves O2.

I recommend (a). A function whose external definition is in this file (`extern inline`, or a file-scope declaration without `inline`) could be exempt. My text search of tests and doc examples for lines that begin with `inline` found one C file, `string_src_inline_strlen.c`, already refused. A form such as `int inline f` would escape that search.

## Older holes with the same roots (item 8, not this part)
- **O1, `q5_escaped_by_pure`.** An internal `count()` with a `static` local is reached from `main` and from an unread `pure int peek(void)`. The other file's `tick()` calls `peek()`. `CHECK(n == 3)` verifies on base and s2; all four binaries exit 1. `escaped_functions` misses `count`.
- **O2, `a2_inline_tick`.** `inline void tick(void) {}` here; the other file's external `tick` calls the exported `count()` back. `CHECK(s == 3)` verifies on base and s2; both compilers at -O0 print `count() = 0`. No contract is broken: C leaves open which definition a call runs.

## Should fix: false refusals of programs that verified before
Each was verified by the base with Silicon and is refused by s2.
1. **A declaration that nobody calls refuses** (`o11_uncalled_decl`, `x2_uncalled_struct_param`, `x3_uncalled_block`). Any header that declares `struct node *make(void)` refuses every file with a leaked `static` local, even if it never calls `make`. It is also uneven: `x1_uncalled_int` (`int *get(void)`) is accepted. This is il-analyst-d's point 1. I would build his test "is the callee of some `Call`". A function that no body calls gives this file nothing.
2. **`int *p = c ? &a : &b;`** used in place (`o1_choose`). `walk` returns one source; it would need a set.
3. **`p - buf`** (`o14_index_diff_noloop`). His point 4. A difference carries no address, so one `case` is enough.
4. **By design, but name them on the page:**
   - `main` with a `static` buffer passed to a declared-only `fill(&line)` beside any function that returns a block (`o6_main_fills_buffer`). Here the message "without a permission" is also inexact, since `fill` borrows with `owns`.
   - An exported helper with a body that returns its parameter, `clear(&n);` (`o4_exported_helper_returns_param`).
   - A local array of pointers (`o3`), a structure by value to an own function (`o5`), an automatic structure that links to a `static` one (`o7`), and `h(&n)` through a function pointer (`o13`).

## Notes
- **"What stays open" lacks a form.** In `c1_callback`, the other file passes the kept address to a callback of this file, whose own body writes it. s2 verifies it and all four binaries exit 1. It is P3's direction, but the page's sentence speaks only of a function defined elsewhere that *writes*. Add "or passes its address to a function of this file".
- **C++ `inline`** (`w10_cpp_inline_strong`): the other file defines the same function without `inline`. s2 verifies it and -O0 gives 5. The other file breaks C++'s one-definition rule, so the ruling "C++ `inline` stays" holds. The record should name that trust.
- `c2_main_again` (the other file calls `main`) verifies and is wrong. It is already stated in record 0041 and at `verifying.adoc:1697`.

## Found sound
1. **The walk.** I read every `Expr` and `Stmt` kind against it; a kind it does not name lets the address out. 57 probes (`e01` to `e57`) covered `switch`, `goto`, `do`, comma, assignment values, `++`, copies, arrays of pointers, address-taken pointers, assigned parameters, block `static` pointers, recursion, overloads, default arguments and C++ initializers. None was accepted. Some fell to older rules; `e01_for_decl` stopped at a missing measure, so a `for` declaration was not tested.
2. **The fourth point, apart from B1.** Conversions in file-scope variables, structures, tables, block-scope `static` pointers, arguments and stores are all seen. No other second name got through: `asm` labels, `weak`, `gnu_inline`, `constructor`, `cleanup`, `#pragma clang attribute`, a system-header pragma, a line marker, C++ dynamic initializers.
3. **The vlibc mark.** `lib_trust` goes by configured directories, not a path substring [read]. A user's own contract on `strcpy` is refused. No vlibc header routine with a contract takes a pointer to a pointer, so none can store the address.
4. **824, Table S2 rows again.** `t1` to `t12`, `g1`, `g2` and `n1` tried weaker ties, swapped members and guard mismatches. Every unsound one is an error or refused. The two accepted (`t4_reads_member`, `t7_owning_member_guard`) can bring nothing back. `t8` (an owning global) had a syntax error, so that row was not retried.
5. **Outputs.** `live`, a member, a structure, a pointer cell, an `owning` result, function types and by-value members are all refused, with sensible messages and no internal error.
6. **Rules (A) to (C) and the messages.** I compared base and s2 without Silicon, text and `.vpr`, over 530 files with `static` declarations and 721 others. Only `static_local_ext_live_no_output.c` differs. Your message held no regeneration proof, so this is my own; it is not the whole corpus.
7. **The self-test.** Base: 5200 lowering and 1597 rejection cases. s2: 5205 and 1608. Both report 0 problems. The only differences are the 10 new files of `static_leak_ok_*`. `owning_cover_pick_leak` is byte-identical, so it still shows what it was written for.

## Not reached
- The five `static_leak_ok_*` cases under Silicon, and `lint_viper`.
- test-mutator-b's drafts.
- The full regeneration, and `tests/long` apart from its files with `static` declarations.
- Whether the snapshot behaves the same once question 832's commit is merged.

## Runs
55 probes under Silicon with s2, 23 with the base, and about 190 without Silicon (the hook), all through `memrun`, 5 provers at a time. The two differentials ran 6 and 8 jobs without Silicon. No run was killed for memory. No process of mine is left. I wrote only under `$S/audit-s2/` and my scratch directory, and changed no tracked file.

