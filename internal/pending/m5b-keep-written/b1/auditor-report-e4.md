# Re-read E4 (Opus): the walk into a const object's written list and the merge with S15, half B of M5b "keep what was written", session b1

S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1. Line numbers are those of `S/merge/src/backend/encode.cpp` as built into kwm-m4.

## Verdict

**Not sound as it stands: one blocking hole (B1).** An index that is an enumerator of a C++ library header is accepted without its check. The verdict then rests on libc++'s number, while g++ 16 and clang++ 21 read libstdc++'s.
- The hole is in two readers: the new walk (`path_index`, 55510) and S15's `folded_const_path` (index step near 4359).
- Every kind of read through a `const` table is affected: nulls, copied structures, integers and `bool`.
- Four programs verify with the prover on the final build, kwm-m4. Both binaries return 0 where the contract says 1.

**I found nothing else unsound in the parts I attacked:**
- where the walk lands;
- the `elements` flag;
- S15's gate in the merge;
- the last gate's place;
- the count through `__typeof__` and `decltype`.

The two diffs contain no `inhale`, `assume` or `axiom`, and neither do the lines the merge adds to `encode.cpp`.

## Blocking

### B1. A system file's enumerator as an index

a2.cpp:
```cpp
#include <cerastes.h>
#include <regex>
int g = 0;
constexpr int* q[3] = {&g, nullptr, &g};
int f() CERASTES_ENSURES(r, r == 1) { int* p = q[std::regex_constants::error_collate]; if (p == nullptr) { return 1; } return 0; }
int main() { return f(); }
```
`error_collate` is 1 in libc++ and 0 in libstdc++.

In the table, `EC` is that enumerator, `S` is `{int n; int m;}` and `P` is `{int* a; int* b; int n;}`. The element at index 1 holds 1 or null. All contracts are `r == 1`.

| Program | Read | kwm-m3 | kwm-m4 | g++-16, clang++-21 |
|---|---|---|---|---|
| a2.cpp | `int* p = q[EC]` | not run | **verified** | 0, 0 |
| k01.cpp | `T[EC].b`, a null | **verified** | accepted (hook) | 0, 0 |
| k02.cpp | `return T[EC].n` | **verified** | **verified** | 0, 0 |
| k03.cpp | `P t = b.it[EC]`, a copy | **verified** | **verified** | 0, 0 |
| k12.cpp | `q[EC] == nullptr` | **verified** | accepted (hook) | 0, 0 |
| o07.cpp | `b.a[EC]`, a null member element | **verified** | accepted (hook) | 0, 0 |
| o09.cpp | `constexpr int x = T[EC].n` | **verified** | accepted (hook) | 0, 0 |
| o13.cpp | `constexpr int x = m[0][EC]` (`int m[2][3]`) | **verified** | **verified** | 0, 0 |

"Verified" is with the prover; "hook" is the no-prover hook. a2.cpp was also verified on kwm-m2.

- **Also accepted (hook), binaries 0:** `P t = T[EC]`, `if (q[EC])`, `EC[q]`, `q[(EC)]`, a `using` of the name, a local table, and a `constexpr bool` from a `bool` table.
- **Cause.** `path_index` ends in `meets_c1(k)`, and `folded_const_path` asks `kept_constant`. Clause (f) of C1 accepts any enumerator as named. The refusal of a system file's enumerator (record 0018) sits elsewhere: in `constant_value`, `enumerator_literal` and `written_zero`. Neither reader goes through them.
- **Who has it.**
  - S15 alone (kwm-s15) accepts a2, k01, k02, k03, o09 and o13.
  - Commit 2 alone (kwm-c2) refuses a2, k01, k02 and k03, because it refuses their tables. The merge therefore brings the hole into this branch.
- **Fix direction.** In both readers, refuse an index whose enumeration is not declared in a verified file, as `written_zero` does. Putting the test into `named_enumerator` might close both, but I did not check what else that would refuse.
- **Tests.** It needs a must-fail for each reader: a null or a copy for the walk, and `m[0][EC]` for the other.
- **Already refused.** `q[(int)EC]`; a `const` or `constexpr` variable initialized from `EC`; an enumerator of the program defined by `EC`, by `sizeof(std::string) - 23`, or by a library trait. Each is refused at its own declaration or at the read.

## Should fix (both fail closed)

1. **The walk has no test of its own (invariant 2).** At 17:59, `S/merge/tests` held no file beyond the two parents'. It needs a must-verify and a must-fail with a wrong element's value, besides B1's two.
2. **Copies of a partly written object are refused**, with "a constant that the front end computed without keeping what was written".
   - Example: `P t = T[2].in` where the list stops at `T[1]`, or `T.it[1]` where `it` is left out. The cause is `left_out` in `copied_object_list`.
   - Reading an element's address, as in `int* p = T[0].u` where that is `&g`, is refused too.
   - Both are ordinary code, so they deserve a row or a line on the page.

## The questions

1. **Where the walk lands: no wrong element found.**
   - *Refused at the declaration, before the walk matters:* array designators, ranges, elided braces, `.in.a =`, base classes, default member initializers, unions, `mutable` and `volatile` members, and static data members.
   - *A computed null anywhere in a list* fails the run at the object's own declaration. I tried globals, locals, `static` locals, dead code and 1,500 elements. A mis-landed null read therefore had no way through in any form I tried.
   - *A copy* is compared with the front end's folded values, and a difference is an internal error.
   - *Values:* 12 random reads (7 copies, 5 nulls) verify with the compilers' values, and one changed value fails.
2. **The index:** only B1.
3. **The object.**
   - Weak objects are refused; shadowing resolves correctly; a `constexpr` table in a `switch` is right.
   - An overflowing leaf (`1 << 31`) in an unread `static const` table is still reported.
   - My loop program stopped at a missing measure, so it shows nothing. Another file's object and jumping past a declaration were not run.
4. **The merge.**
   - All 16 of S15's marker sites are present, each ahead of our note.
   - The only new loops over a list are `pointer_cells_only`, which classifies, and the walk itself.
   - `check_vouched_constants` is the last call in `Encoder::run`.
5. **S15's must-fail tests** (11 files under `tests/memory/negative/`).
   - The `null_*` files are refused by S15's gate, with the computed-null text.
   - The `pick_*` files are refused with the computed-address text, except `pick_callback`, which the callback initializer check refuses.
   - I compared the lines by eye on kwm-m3, not with the runner.

## Your two later messages

- **The `elements` flag (kwm-m4): I found no wrong caller.**
  - It is passed through every recursive call. The gate's three kinds of call pass false: `computed_null`, the integer-zero conversion, and `fn_read_source`'s two.
  - The form with elements still judges the element's own constant, so a caller that took the default would accept more forms but skip no judge.
  - `{&g, q[1]}` is refused in a `const` array, a member array and a local. It is accepted in a plain structure, a mutable array and a mutable global, where the walk judges it.
- **The count through `__typeof__` and `decltype` (kwm-m3, the same programs on kwm-m4): no hole.**
  - *Compiler-made strings* are refused at the `const` array's own declaration: `__FILE__`, `__DATE__`, `__VERSION__`, `__BASE_FILE__`, `XS(NULL)`, `PRId64`. `__func__` and `__PRETTY_FUNCTION__` are refused where used.
  - *Lists:* any array designator and an empty list are refused.
  - *Escapes, trigraphs, UCNs, splices, braces:* on every accepted one, a `static_assert` shows that the front end's count equals gcc's and clang's.
- **The `sizeof` operand road (kwm-m4):** eight forms are refused by the last gate, among them `sizeof(__typeof__(XS(NULL)))` and a typedef of it.

## Older than this merge

The same enumerator hole is in `main` in two more readers. `constexpr int x = b.a[EC]` over a `const` structure's member array verifies on `frozen/base`; the reader is `folded_const_member_element` (4177), whose index also has no `kept_constant`. A null read from a callback table, `F* p = T[EC]`, verifies on `frozen/base` too. The binaries return 0 for both. `constexpr int x = c[EC]` over a plain `const int` array is accepted there under the hook. One shared index function would close all of them.

## Reproduced, and not

- **Reproduced.** kwm-m3's checksums match. The source I read for kwm-m4 still equals `S/merge` at the end. All my probes but k16.cpp (refused on kwm-m3) were rerun on kwm-m4 with the hook, and only the expected ones are accepted.
- **Not run.** The regeneration, `run_tests.py`, the self-tests, and `S/edg-backend-M/probes`.
- **Not determined.**
  - A larger landing check (61 random reads in one file) hit its 280-second limit with no verdict; the 12 above are a subset of it.
  - Which of the two readers k02.cpp takes: by reading, `folded_const_path`. A fix in one alone should be tested with all eight programs.
  - Anonymous structures and unnamed bit-fields: my programs for them were refused for a union in the same file. By reading, `plain_structure` refuses both.

Programs are under `/tmp/claude-1000/s/676674575445/scratchpad/e4/`: `a2.cpp`, then `v/` (k*), `y/` (o*, x*), `f/` (the flag), `t/`, `u/`, `x/` (counts), `s/` (`sizeof`), `z/walk4.cpp` (landing). The scratchpad may be cleared. I wrote nothing in the worktree.

