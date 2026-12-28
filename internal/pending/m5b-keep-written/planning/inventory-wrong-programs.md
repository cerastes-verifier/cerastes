**Inventory of wrongly verified or accepted programs**

I ran nothing. The verified/accepted status and native results come from the reports; I checked files and tests by reading. Commit 3 was not yet committed in the m5b worktree (HEAD is `5408be799f`, with tests staged or intent-to-add).

**Findings that affect the plan**
- **62 programs in Table 1, and 45 have no test of their own.**
- **33 of them have no test of the same mechanism at all.** These are the 12 dropped-no-call programs and the 21 text-test programs. The existing `reject_constant_dropped_*` tests omit the second operand, so they are refused by the call mark and miss this hole.
- **The 21 text-test programs belong to question 1616 too.** Each is `SZ` + `MIX`, a dropped constant whose own evaluation made no call. R6 ran the old pin only on `a01`, `e05` and `x01` (all verified there). That the other 18 are verified by today's build is my inference, because the text rule has been taken out.
- **No Table 1 file is missing.**

**Path prefixes**
- `W` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b`
- `B` = `W/build/m5b/p1`
- `I` = `B/auditor-i`, `K` = `B/auditor-k/p`, `N` = `B/auditor-n/p`, `R` = `B/auditor-r6/p`, `J` = `B/edg-backend-j`
- `P` = `W/internal/pending/m5b/p1/probes` (staged in git, so it survives a `build` cleanup)
- `TN` = `W/tests/scalar/negative`

**Macros used in the quoted lines**
- `FD` = `(int)std::string_view("").find('a') * 0`
- `DIFF` = `(int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0` (front end 2, native 1)
- `MIX` = `0 * (int)sizeof(std::string_view("").find('a'))`
- `SZ` = `(int)sizeof(char[DIFF])`. In `d14`, `g15`, `d15`, `d13` and `d01` it also includes `+ MIX`.
- `CE` = `__builtin_is_constant_evaluated()`
- `big` = `constexpr char big[300000]{}`
- `PB[x]` = `(void)sizeof(((int (*)[x])0)[0][0]);`

**Existing tests and their `expect:` lines** (all under `TN`)

| Key | File | `expect:` lines |
|---|---|---|
| T1 | `reject_array_bound_statement_expression_wrong.cpp` | `rejected cerastes-unsupported_expression @ L11`; `frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L11` |
| T2 | `reject_array_bound_if_consteval_wrong.cpp` | `rejected cerastes-unsupported_expression @ L11`; `frontend-warning if_consteval_nonstandard @ L11`; `frontend-warning if_consteval_in_nonconstexpr_function @ L11` |
| T3 | `reject_array_bound_typeof_variable_wrong.cpp` | `rejected cerastes-unsupported_expression @ L10`; `frontend-warning is_constant_evaluated_in_nonconstexpr_context @ L10` |
| T4 | `reject_array_bound_initializer_wrong.cpp` | as T1 (L11) |
| T5 | `reject_array_bound_library_past_the_limit_wrong.cpp` | `rejected cerastes-unsupported_expression @ L15`; `frontend-warning is_constant_evaluated_in_constant_expression @ L15` |
| T6 | `reject_array_bound_cast_typeof_wrong.cpp` | the same two lines as T5, at L14 |
| T7 | `reject_array_bound_alias_wrong.cpp` | as T6 |
| T8 | `reject_array_bound_assignment_wrong.cpp` | as T6 |
| T9 | `reject_array_bound_constant_p_wrong.cpp` | `rejected cerastes-unsupported_expression @ L13` |
| T10 | `reject_statement_expression_argument_order_wrong.cpp` | `rejected cerastes-unsupported_expression @ L14` |
| T11 | `reject_statement_expression_no_semicolon_wrong.cpp` | `rejected cerastes-unsupported_expression @ L13`, `@ L21` |
| T12 | `reject_constant_dropped_bound_wrong.cpp` | `rejected cerastes-unsupported_expression @ L22, L35, L48, L60, L72, L83` |
| T13 | `reject_constant_dropped_sizeof_wrong.cpp` | `rejected cerastes-unsupported_expression @ L12` |
| T14 | `reject_library_class_sizeof_wrong.cpp` | `rejected cerastes-unsupported_expression @ L15, L24, L34` |

## Table 1: verified (V) or accepted (A) wrongly

The contract is `n == 1` with `r == 1` unless the row says otherwise. "g++" and "clang" are g++ 16 and clang 21.

### Audit I (report 11, finding 1): 14 rows, all MODE, all V, clang returns 1 in each

| Name | File | Essential line | Native | Test |
|---|---|---|---|---|
| x9 | `I/x/x9.cpp` (also `P/x9.cpp`) | `PB[({int q=3; if(!CE) n++; for(i<10){} q;})]` | g++ 2 | T1 |
| w1 | `I/w/w1.cpp` | same with `i<300000` | g++ 2 | NONE (sibling T1) |
| w2 | `I/w/w2.cpp` | `({… if consteval {q=3;} else {n++;} for(i<300000){} q;})` | g++ 2 | T2 |
| w3 | `I/w/w3.cpp` | `__typeof__(…[({… if(!CE) n++; …})]…) v = 0;` | g++ 2 | T3 |
| x7 | `I/x/x7.cpp` | `int a[2] = {n, (int)sizeof(…[({… if(!CE) n++; …})]…)};` | g++ 2 | T4 |
| w8 | `I/w/w8.cpp` | `({… if(!CE){__builtin_trap();} …})` | g++ SIGILL | NONE (sibling T1) |
| b5 | `I/b/b5.cpp` | `…[CE ? std::accumulate(big,big+300000,3) : n++]…` | g++ 2 | T5 |
| b4 | `I/b/b4.cpp` | `…[(int)std::string_view(big,300000).find((char)1)==-1 && std::is_constant_evaluated() ? 3 : n++]…` | g++ 2 | NONE (sibling T5) |
| d4 | `I/d/d4.cpp` | `return static_cast<__typeof__(…[std::is_constant_evaluated() ? std::accumulate(…,1) : n++]…)>(n);` | g++ 2 | T6 |
| v9 | `I/v/v9.cpp` | `using T = __typeof__(…[std::is_constant_evaluated() ? std::accumulate(…) : (n=2)]…); T v = n;` | g++ 2 | T7 |
| v8 | `I/v/v8.cpp` | `PB[std::is_constant_evaluated() ? std::accumulate(…) : (n=2)]` | g++ 2 | T8 |
| f03 | `I/f/f03.cpp` | `…[std::is_constant_evaluated() ? std::accumulate(…) : *(volatile int*)nullptr]…` | g++ SIGSEGV | NONE (sibling T5) |
| d3 | `I/d/d3.cpp` | `…[__builtin_constant_p(n) ? n++ : std::accumulate(…)]…` (`char (*)`) | g++ 1 at -O0, 2 at -O2 | T9 |
| w4 | `I/w/w4.cpp` | `({… if(__builtin_constant_p(n)) n++; for(i<300000){} q;})` | listed under the same heading | NONE (sibling T9) |

`I/y/y1.cpp` is verified, but both compilers return 1, so it is not wrong and is left out.

### edg-backend-J: 3 rows, all ORDER, all V

| Name | File | Essential line | Native | Test |
|---|---|---|---|---|
| max | `J/u5/max.cpp` (also `P/order_max.cpp`) | `PB[({int i=0; for(k<10){} std::max(++i*10,++i)==10 ? 3 : n++;}) + FD]` | g++ 2, clang 1 | T10 |
| clamp | `J/u5/clamp.cpp` | same with `std::clamp(++i*10, ++i, ++i*100)==10` | "do the same" | NONE (sibling T10) |
| mid | `J/u5/mid.cpp` | same with `std::midpoint(++i*10, ++i*2)==7` | "do the same" | NONE (sibling T10) |

`J/u7/lam.cpp` is refused by rule 1608, and `J/u6/*` did not differ, so neither is listed. `J/u5` also holds `min`, `gcd`, `sub`, `shl`, `pair`, `mkpair` and `mktuple`, which the report does not name as wrong.

### Audit K (report 12): 8 rows

| Finding | Name | File | Essential line | Class, V/A | Native | Test |
|---|---|---|---|---|---|---|
| 1 | a1 | `K/a1.cpp` (also `P/a1.cpp`) | `PB[(({ if(int i=1){ while(std::max(++i*10,++i)==20 ? false : (n++,false)){} } }),3) + FD]` | ORDER, V | g++ 2, clang 1 | T11 (L13) |
| 1 | z9 | `K/z9.cpp` | same with `switch(int i=1) case 1: while(…)` | ORDER, V | same | T11 (L21) |
| 1 | z6 | `K/z6.cpp` | `int a[(({ if(…){while(std::max(…)…){}} }),3) + FD] = {}; a[0]=1;` | ORDER, A | same | NONE (sibling T11) |
| 2 | z21 | `K/z21.cpp` (also `P/z21.cpp`) | `int a[std::string_view("c").compare("a") + (int)std::string_view("abc").find('c')] = {}; a[3]=1;` | LIBVALUE, V | array of 3, stack overflow | T12 (`in_bound_write`, L35) |
| 2 | z14 | `K/z14.cpp` | `int a[compare + 2 + FD] = {}; a[3]=1;` | LIBVALUE, "gives the same" (V/A not stated) | overflow (UBSan, ASan) | NONE (sibling T12) |
| 2 | z18 | `K/z18.cpp` | `(void)sizeof(char[(std::string_view("a").compare("c") < -1 ? 3 : n++) + FD]);` | LIBVALUE, V | clang 2; g++ 2 at -O2 | T13 |
| 2 | c2s | `K/c2s.cpp` | `…[(std::string("").capacity()==22 ? 3 : n++) + std::accumulate(…,0)*0 + FD]…` | LIBVALUE, V | libstdc++ capacity is 15 | NONE (sibling T12) |
| 2 | z5 | `K/z5.cpp` | `int a[std::string("").capacity() + FD] = {}; a[20]=1;` | LIBVALUE, V | overflow | NONE (sibling T12) |

These are accepted but give no wrong binary, so they are not counted. `K/x12.cpp` is a dropped bound whose value is right. `K/z16.cpp` (with `z17` and `z23`) is `int a[INT_MIN % -1 + 3]`, which g++ will not compile. `K/z3.cpp` is in Table 2.

### Audit N (report 14): 15 rows, all V

| Finding | Name | File | Essential line (contract) | Class | Native | Test |
|---|---|---|---|---|---|---|
| 1 | c09 | `N/c09.cpp` (also `P/c09.cpp`, `P/open-1616/c09.cpp`) | `constexpr int x = SZ + MIX; return x;` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | d14 | `N/d14.cpp` (also `P/open-1616/`) | `constexpr int x = SZ; int b[x]={}; b[1]=7;` (`r==7`) | DROPPED-NO-CALL | stack overflow | NONE |
| 1 | g15 | `N/g15.cpp` | `constexpr int x = SZ; return 10/(x-1);` (`r==10`) | DROPPED-NO-CALL | division by zero | NONE |
| 1 | d15 | `N/d15.cpp` | `switch(n+1){case x: return 2; default: return 0;}` (`x`=`SZ`, `r==2`) | DROPPED-NO-CALL | label is 1 | NONE |
| 1 | b03 | `N/b03.cpp` (also `P/open-1616/`) | `constexpr int a[1] = {SZ + MIX}; return a[0];` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | d13 | `N/d13.cpp` | `static constexpr int a[2] = {SZ, 0};` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | c22 | `N/c22.cpp` | `constexpr unsigned long a[1] = {sizeof(char[DIFF]) + MIX};` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | c08 | `N/c08.cpp` | `constexpr S s{{SZ + MIX}}; return s.a[0];` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | m06 | `N/m06.cpp` | `constexpr S s{SZ + MIX, 5}; S t = s; return t.x;` (`r==2`) | DROPPED-NO-CALL | 1 | NONE |
| 1 | f05 | `N/f05.cpp` (also `P/f05.cpp`, `P/open-1616/`) | `constexpr int x = (int)noexcept(std::string_view("").find('a')) + 0*(int)sizeof(int);` (`r==0`) | DROPPED-NO-CALL | 1 with libstdc++, 0 with clang and libc++ | NONE |
| 1 | k02 | `N/k02.cpp` | same `x`; `return 10/(1-x);` (`r==10`) | DROPPED-NO-CALL | division by zero | NONE |
| 1 | u01 | `N/u01.cpp` (also `P/open-1616/`) | `constexpr int x = (int)sizeof(std::conditional_t<CMP==2,long,int>) + 0*(int)sizeof(…find('a'));` (`r==8`; `CMP` is the bare `compare`) | DROPPED-NO-CALL | 4 | NONE |
| 2 | k01 | `N/k01.cpp` (also `P/k01.cpp`) | `char a[32]={}; a[sizeof(std::string)]=7; return a[24];` (`r==7`) | LIBSIZE | 0, ASan overflow | T14 (L15) |
| 2 | b15 | `N/b15.cpp` | `return (int)sizeof(std::string);` (`r==24`) | LIBSIZE | 32 | T14 (L24) |
| 2 | u09 | `N/u09.cpp` | `int* p = &b[(int)sizeof(std::string)/8]; *p=7; return b[3];` (`r==7`) | LIBSIZE | differs | NONE (sibling T14) |

The report also names `c23` (`(signed char)200`), `c20` (`INT_MIN % -1`) and `f10` (`std::is_same_v`) as accepted. They get past another rule, but the report shows no wrong binary, so they are not counted. `d01` and `d02` are refused.

### Re-read R6 (report 15): 22 rows, no test except s40

All rows except `s40` are class TEXT-TEST and in the 1616 class. Each value is a constant made of the literals shown plus `(SZ - 2) + MIX * …`. The native result is 0 where R6 gives one.

| Finding | Name | File | Essential line (contract) | V/A | Verified by the old pin? |
|---|---|---|---|---|---|
| 1 | a01 | `R/a01.cpp` | `constexpr int x = ONE + (SZ-2) + MIX*ONE;` | V (t5, t4) | yes |
| 1 | a02 | `R/a02.cpp` | `constexpr int a[1] = {ONE + (SZ-2) + MIX*ONE};` | A | not run |
| 1 | a07 | `R/a07.cpp` | `ZERO + (SZ-2) + MIX*ZERO` (`r==0`) | A | not run |
| 1 | a11 | `R/a11.cpp` | `ZI + …`, `ZI` is `int()` (`r==0`) | A | not run |
| 1 | a12 | `R/a12.cpp` | `ZB + …`, `ZB` is `int{}` (`r==0`) | A | not run |
| 1 | a20 | `R/a20.cpp` | `x = TWO*(SZ-1) + MIX*TWO; return 10/x==5 ? 2 : 0;` (division by zero) | V | not run |
| 1 | b02 | `R/b02.cpp` | `x = TWO+(SZ-2)+MIX*TWO; int b[x]={}; b[1]=7;` (`r==7`, overflow) | A | not run |
| 1 | b03 | `R/b03.cpp` | `#define F(a) a+(SZ-2)+MIX*a`; `x = F(2); int b[x]; b[1]=7;` (`r==7`, overflow) | V | not run |
| 1 | b12 | `R/b12.cpp` | `INT8_MAX + (SZ-2) + MIX*INT8_MAX` (`r==127`) | V | not run |
| 1 | b15 | `R/b15.cpp` | `constexpr bool x = T1 != N2 && T1;`, `N2` is a `noexcept(…find('a'))` | V | not run |
| 1 | e05 | `R/e05.cpp` | `F(a)` as in b03, `G(b) F(b)`; `x = G(1);` | V (w2) | yes |
| 1 | e01 | `R/e01.cpp` | `C(x) x`, `A(x) C(x)+(SZ-2)+MIX*C(x)`; `A(1)` | A by w2, V by w1 | not run |
| 1 | e04 | `R/e04.cpp` | `#define W F(1)`; `x = W;` | A by w2, V by w1 | not run |
| 1 | e09 | `R/e09.cpp` | `B(y) A(y)+(SZ-2)+MIX*A(y)`; `B(1)` | A | not run |
| 1 | e12 | `R/e12.cpp` | `CALL(f,v) f(v)`; `CALL(F, 1)` | A by w2, V by w1 | not run |
| 1 | e13 | `R/e13.cpp` | `CALL(F, ONE)` | A | not run |
| 1 | e14 | `R/e14.cpp` | `APPLY(f) f(1)`; `APPLY(F)` | A by w2, V by w1 | not run |
| 1 | e15 | `R/e15.cpp` | `APPLY(f) f(ONE)` | A | not run |
| 1 | e17 | `R/e17.cpp` | `A(x) T(T(x)+(SZ-2)+MIX*T(x))`; `A(1)` | A | not run |
| 1 | x01 | `R/x01.cpp` + `R/one.inc` | `x = #include "one.inc" + (SZ-2) + MIX * #include "one.inc";` | V | yes |
| 1 | x03 | `R/x03.cpp` + `R/one.inc` | same as an element of `constexpr int a[2]` | A | not run |
| 5 | s40 | `R/s40.cpp` | `a[sizeof(std::string&)]=7; return a[24];` (`r==7`), class LIBSIZE | V | not run; test is T14 (L34) |

### Kept probes outside the five reports (not counted)

| Probe | Existing test |
|---|---|
| `P/g_arr_cmp.cpp` | `TN/reject_constant_global_element_wrong.cpp` |
| `P/dropped_case.cpp` | `TN/reject_constant_dropped_case_wrong.cpp` |
| `P/x9_find.cpp` | `TN/reject_mode_query_dropped_bound_wrong.cpp` |
| `P/u05.cpp` (Audit B, lambda) | not checked |

## Table 2: ordinary programs refused (candidates to accept again)

The must-verify tests named here are in `W/tests/scalar/`.

| Source | Name | File | Essential line | Must-verify test |
|---|---|---|---|---|
| K note 5 | j32 | `B/auditor-k/o/j32.cpp` (also `o2.cpp`, b29) | `int b[sizeof(f(1)) / sizeof(int)]` | NONE |
| K note 5 | j29 | `B/auditor-k/o/j29.cpp` | `int b[sizeof(P {}) / 4]` | NONE |
| K note 5 | j31 | `B/auditor-k/o/j31.cpp` | `int b[sizeof(P().x) + 1u]` | NONE |
| K finding 2 | z3 | `K/z3.cpp` | `int a[std::string_view("abc").find('c') + 1]; a[2]=1;` | NONE |
| J "newly refuses" | bound_new_in_sizeof | `J/o3/bound_new_in_sizeof.cpp` | `int a[sizeof(new int)];` | NONE. `TN/reject_array_bound_kinds.cpp` expects it to be **rejected** |
| I finding 1, fix | b7 | `I/b/b7.cpp` | `…[std::accumulate(big,big+300000,3)]…` | NONE |
| I finding 1, fix | d6 | `I/d/d6.cpp` | `…[({ int q=3; q; })]…` | NONE. `reject_array_bound_kinds.cpp` expects rejection (C form accepted in `statement_expression_c.c`) |
| N over-refusal | o20 | `N/o20.cpp` | `for` loop with no measure (the auditor's probe mistake) | NONE, not a regression |
| N over-refusal | q02 | `N/q02.c` | `struct P p = {.x=1, .y={[1]=5}};` (older rule on array designators) | NONE |
| R6 finding 2 | h_condition_variable | `R/h_condition_variable.cpp` | `#include <condition_variable>`, return `n` | `constant_written_library_header.cpp` |
| R6 finding 2 | h_filesystem | `R/h_filesystem.cpp` | `#include <filesystem>` | NONE (sibling: the header test above) |
| R6 finding 3 | q015 | `R/q015.cpp` | `P p = {\n 1,\n {}};` | `constant_written_through_macros.cpp` (`over_two_lines`) |
| R6 finding 3 | o003 | `R/o003.cpp` | `int a[3] = {\n1,\n{},\n3\n};` | NONE (sibling q015) |
| R6 finding 3 | q009 | `R/q009.cpp` | `T t = {.p = {.x = 1},\n .z = {}};` | NONE (sibling) |
| R6 finding 3 | q013 | `R/q013.cpp` | `return {\n 1,\n {}\n };` | NONE (sibling) |
| R6 finding 3 | q014 | `R/q014.cpp` | `g({\n 1,\n {}});` | NONE (sibling) |
| R6 finding 3 | q018 | `R/q018.cpp` | file-scope `constexpr int g[3] = {\n1,\n{},\n6\n};` | NONE (sibling) |
| R6 finding 3 | q068 | `R/q068.cpp` | `S{\n .a = {},\n .d = 4\n }` | NONE (sibling) |
| R6 finding 3 | o045 | `R/o045.cpp` | `int x = {\n };` | NONE (sibling) |
| R6 finding 3 | q000 | `R/q000.cpp` | `int x = {\n };` | NONE (sibling) |
| R6 finding 3 | q001 | `R/q001.cpp` | `int x{\n };` | NONE (sibling) |
| R6 finding 4 | q064 | `R/q064.cpp` | `#define E_CASE(x) case E::x` | `constant_written_through_macros.cpp` (`LETTER_CASE`) |
| R6 finding 4 | q90 | `R/q90.cpp` | `#define INIT {}`; `int x = INIT;` | `constant_written_through_macros.cpp` (`EMPTY_BRACES`) |
| R6 finding 4 | q023 | `R/q023.cpp` | `T t = {{1,2}, EMPTY};` | NONE (sibling) |
| R6 finding 4 | q042 | `R/q042.cpp` | `int x = JOIN(1, 0);` (`a##b`) | NONE |
| R6 finding 4 | q043 | `R/q043.cpp` | `constexpr int x = JOIN(1, 0);` | NONE |
| R6 finding 4 | q045 | `R/q045.cpp` | `case JOIN(1, 0):` | NONE |
| R6 finding 4 | q046 | `R/q046.cpp` | `{JOIN(1,0), JOIN(2,u)}` | NONE |
| R6 finding 4 | q049 | `R/q049.cpp` | `constexpr int y = 1\<newline>0;` (splice inside a number) | NONE |
| R6 note 7 | s28 | `R/s28.cpp` | `sizeof(std::tm)` | `constant_written_through_macros.cpp`, `constant_written_sizeof_tm.c` |
| R6 note 7 | s29 | `R/s29.cpp` | `sizeof(std::div_t)` | NONE (sibling tm) |
| R6 note 7 | s30 | `R/s30.cpp` | `sizeof(struct timespec)` | NONE (sibling tm) |
| R6 note 8 | z12 | `R/z12.cpp` | a literal past column 65535 | NONE |

- **The R6 finding 3, 4 and note 8 refusals** came from the text rule, which has been removed. I infer they are accepted now, so they matter as guards if a source-text rule comes back.
- **`z3` was accepted, not refused,** when Audit K ran it. It has a dropped call, so I infer rule 1614 now refuses it.
- **`R/s41.cpp`** (`std::filesystem::perm_options`, a library-dependent size) was not run and is not listed.

## Counts

| Class | Rows in Table 1 | Without a test of their own |
|---|---|---|
| MODE | 14 | 5 (w1, w8, b4, f03, w4) |
| ORDER | 6 | 3 (clamp, mid, z6) |
| LIBVALUE | 5 | 3 (z14, c2s, z5) |
| DROPPED-NO-CALL (1616) | 12 | 12 |
| TEXT-TEST (also 1616) | 21 | 21 |
| LIBSIZE | 4 | 1 (u09) |
| **Total** | **62** | **45** |

There are no RUNTIME-BOUND or OTHER rows: 1607's programs come from Audit B, which is not one of the five reports. No file is missing in either table.

## Directories to copy

| Directory | Size | Holds |
|---|---|---|
| `B/auditor-i` without `bin/` | 1.2M (41M with `bin`) | Audit I rows, b7, d6 |
| `B/auditor-k/p` | 624K | Audit K rows, z3 |
| `B/auditor-k/o` | 320K | j29, j31, j32 (not under `p/`) |
| `B/auditor-n/p` | 1.5M | Audit N rows, o20, q02 |
| `B/auditor-r6/p` | 2.0M | R6 rows, including `one.inc`, which `x01` and `x03` need |
| `B/edg-backend-j/u5` | 44K | max, clamp, mid |
| `B/edg-backend-j/o3` | 124K | bound_new_in_sizeof |
| `P` (already staged in git) | 116K | the kept copies |

Do not copy the whole of `B/edg-backend-j`; it is 1.2G, mostly binaries and build output.