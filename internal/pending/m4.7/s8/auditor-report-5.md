# Audit 841 (M4.7 session 8): report of the soundness-auditor (auditor-5, Opus)

**Verdict: not ready as it stands. The reported programs are refused and nothing existing changes, but pairs of files still verify and are false natively in seven ways that the record does not state. Two of them (B1, B2) need nothing but a shared C++ header.**
Audited: `f7765c18` (`refs/tmp/m4.7-s8-c841`), binary `S/frozen/q841b` (SHA256SUMS checked). Programs `S/audit-841/p/s<k>/<name>/{h.h,a.*,b.*}`, front-end outputs `r/s<k>`, Silicon outputs `f/s<k>`.
Everything is [R] (run by me) unless marked [I]. "false" = the caller's `check` is false in the linked binary for gcc-16 and clang-21, -O0 and -O2, both link orders, unless said otherwise. In every pair listed under "Blocking" both files print `verified`.

## Blocking

**B1. C++, header only: an object that EDG calls external and both compilers make local to each file.** `linkage_is_external` (encode.cpp, first test of `contract_variable`) reads EDG's `name_linkage`; for a variable whose type is unnamed, or comes from an unnamed namespace, g++ and clang++ give each file its own object, and the link succeeds.
```
// h.h                                                     a.cpp: void bump(void) { slot.x = slot.x + 1; }
struct { int x; } slot;                                    b.cpp: slot.x = 0; bump(); CERASTES_CHECK(slot.x == 1);
void bump(void) REQUIRES(cerastes_owns(slot) && slot.x < 100)
                ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);
```
- false: `s7/unnamed_struct_bump`, `s8/u_inline` (`inline struct { int x; } slot;`), `u_two`, `u_array`, `u_ns` (in a named namespace), `u_member`; `s6/anon_type_bump`, `anon_type_arr`, `anon_type_ptr`, `anon_type_enum` (`namespace { struct T {...}; } T slot;`).
- clang only (g++ does not link): `s6/unnamed_enum_var`; `s7/anon_type_cb`, the same for a function whose parameter has such a type (`h->cb == tag`).
- Control: `typedef struct {...} S; S slot;` (`u_typedef`) verifies and does not link, as it should.
- Fix [I]: count linkage as external only where the variable's type, or the function's signature, is built from scalars and named types that themselves have external linkage; else treat the name as internal.

**B2. C++, header only: an `inline` function whose contract reaches the header's `static` function through a predicate or a getter.** The walk does not enter specification functions. The record leaves that to M6 because a contract without a body refuses an instance, but an `inline` function has its body in both files.
`static inline int inc(int); PREDICATE armed(h) { owns_block(h) && h->cb == inc }; inline struct holder *create() ENSURES(r, armed(r)) {...}`
- `s2/inl_pred`, `s4/inl_getter`: false at -O0 with a.cpp linked first, gcc and clang; true in the other order and at -O2 (inlined).
- The body names an internal function, so the program breaks C++'s one-definition rule [I]; so does the pinned `static_header_inline_function.cpp`, which the rule refuses.

**B3. A specification function of the header whose callee or constant is each file's own.** `contract_function` looks only at where the named function's body stands.
- `PURE static bool ok2(int x); PURE static bool ok(int x) { return ok2(x); }` in the header, contract `ok(r)`, `ok2` defined in each `.c` (`== 1` / `== 2`): `s1/sf_callee` (C23, C++20), `sf_callee_above`, `sf_extern_linkage`: false.
- `ok(x) { return x == N; }` with `enum { N = 1 }` / `{ N = 2 }`, or `static const int N`, above the include: `sf_const` (C23, C++20), `sf_constint`, `s5/cfg_spec` (N from a config header per file), `sf_forall` (through `cerastes_forall`): false.
- A default argument that each `.cpp` adds (`ok(int x, int n = 1)` / `= 2`): `sf_default_arg`: false.
- Fix [I]: apply the same tests to the body of every specification function that the contract reaches, transitively (constants, callees, `p->cb == f` names). This closes B2 as well.

**B4. A constant of the header whose value comes from the file, and a constant from an include that differs per file.** `contract_constant` does not read a named constant's initializer, and a named constant is only compared with the primary file.
- `static const int M = N;`, `enum { M = N };`, two hops, `sizeof(buf)` of each file's `static` in the initializer: `s1/hc_static_const` (C23, C++20), `hc_enum`, `s5/hc_two`, `hc_szof`: false.
- The header's `struct t { char c[N]; };` with `sizeof(struct t)`: `s1/hc_struct_bound` (C23, C++20): false. The type is the header's, so the record's sentence about "a type that each file declares" does not cover it.
- `#include "n_a.h"` / `"n_b.h"` above the header, each with its own `N`: `s2/inc_const`, `inc_const2`, `s4/ukx_usingdir` (C++): false. The record states this for a specification function's body only.

**B5. `owning(n)` on a parameter is not walked** (`contracts_in` keeps `requires`, `ensures`, `decreases`). Header `void put(int *p CERASTES_OWNING_N(N));`, `N` an enumerator above each include (2 in a.c, 1 in b.c); a.c writes `p[1]`, b.c passes `int t[2] = {5, 5}` and checks `t[1] == 5`: `s5/own_range` (C23): false, with no undefined behaviour. C++20 refuses an enumerator as the count.

**B6. C++: a `using`-declaration, `using namespace` or namespace alias above the include chooses an external object per file.**
- `namespace A { int slot; } using A::slot;` / `B`: `s2/using_var`, `nsalias_var`, `usingdir_var`, `s3/using_fn` (a function): false.
- The external-linkage return also stands before the named-constant test, so `namespace A { inline constexpr int N = 1; } using A::N;` / `B` passes: `s4/ukx_inline`, `ukx_extern`: false. Swapping the two tests closes these two [I].

**B7. A header's macro that writes the contract, with the name supplied by the file.** Header: `#define DECL(p) int *where(void) CERASTES_ENSURES(r, r == &p##_slot)`; each `.c`: `static int my_slot; DECL(my);`. The pasted token carries the argument's origin; the advisor's rule 2 expected a pasted token to count as outside.
- `s3/m_paste` (C23, C++20); `m_h_calls_c` (header `r == &NAME`, each `.c` `#define NAME slot`), `m_h_calls_c_fn2`: false.
- This borders on the accepted `static_header_own_macro_argument`. A line that separates them [I]: the declaration that carries the contract (the function's own name) must be written in the primary file by both positions too.

**How to weigh them [I].** B1 and B2 are the rule's own subject. B3 to B6 need something different in front of the include; the page's last sentence warns of that in general, but the record says "in two more ways" and these are others. If B3 to B7 are not built, the record, `encoding.md` ("Not compared") and the page must name them, and the page may not say without condition that a pure function in the header is accepted because it stands for its value.

## Should fix
1. **The lists of what is still trusted are incomplete**: record 0076 item 8 ("two more ways"), `internal/encoding.md` "Not compared". Beside the above: a macro that each file defines (in `encoding.md`, not in the record; the implementer says so too), and a callback type whose contract each `.c` writes above the include (`s2/fnty_differs`: false), a case of the type gap worth naming.
2. **Page, the way out for a function**: "Give a function external linkage and define it in one file" is refused in the calling file when the function has no contract (`call_without_contract`, `s4/ok_way_fn`); with one, both files verify (`s6/ok_way_fn2`). Say that it needs a contract.
3. **Message for a header's `const` array outside an element read**: `sizeof(table) / sizeof(table[0])` in a `.c`'s contract is refused (fail closed), and the text advises passing the address of a variable (`s8/msg_len`). It is no help there.
4. **Tests missing for branches that exist**: a must-fail for the element read of a file's own `K` (`s8/elem_above`, a.c: refused as it should be) and for an enumerator used only in an array bound. Each way closed above needs its must-fail.
5. **Comment**: the two lines "The contract of routine `r`, or (`r` null) ..." that describe `encode_contract` now stand above the new block, about 560 lines away from it.

## Notes
- `r == __INCLUDE_LEVEL__` verifies in two files that include the header at different depths (`s5/inl_level`: false). `__COUNTER__` and `sizeof(__BASE_FILE__)` are refused.
- Not determined: `CERASTES_OWNING_N(N)` with `static const int N`, written alike in the header and the definition, is refused as "another count" (`s4/own_const`). Fail closed; I did not run it on `cq3`, which would show whether it is older.

## Sound: tried and refused, or right
- **The earlier programs**: `g`, `h`, `t_b`, `ctr`, `pick`: every file refused at the right name; `multi`: a accepted, b refused; C23 and C++20.
- **Token positions**: header macros nested, through `ID(ID(x))`, `__VA_ARGS__`, `__VA_OPT__`, a paste with an empty operand, a name completed by a paste (`slo##t`), a `.c` macro around a header macro, `[[cerastes::ensures]]`, an X-macro, an include in the middle of the declaration or of the clause.
- **Declarations**: tentative, `extern` after `static`, a header macro that writes the declaration, `using` of an unnamed namespace's variable, `extern "C" { static ... }`, `cerastes::owns` / `cerastes::old`.
- **Folded constants**: 10 forms over an enumerator (C, C++) and a C++ `const`, 7 forms over `sizeof(buf)`, 9 over the size or type of a scalar or member, and implicit conversions of the result and of an argument: none lost the name (one form, `!N == 1`, is refused for another reason).
- **Refused for other reasons**: string and compound literals, `__func__`, a `const` character array, a pure function over a callback without an instance, a `pure` function without a body, a function declared through a contract type, `constexpr` functions, variable templates, class members, `#pragma pack` structures, `#pragma GCC system_header`.
- **Not refused for the wrong reason**: the 13 surveyed tests and the 5 new positives: messages, exit status and Viper the same as `cq3`, both modes (front end only). `.c`-written contracts over own state verify. The ways out for a variable (its address), a constant and a specification function verify in both files.
- **No inhale, assume or axiom**: the diff emits no Viper. I compared the regenerated Viper of `q841b` with `basereg` and with `S/q3`: of the common files only `MANIFEST` and `.regen.lock` differ. The self-test output equals `S/q3/st`.
- `reported_count()` counts refusals only, so the deferred walk is not skipped in a run that verifies.

## Not done
Lemmas with external linkage; `cerastes_unfolding` written directly in an `inline` function's contract; `_Pragma` between header and contract (my probe used a pragma that the front end refuses); the implementer's rejection texts (not compared again); `run_tests.py`, the lints and `check.sh` (not run).

## Runs
125 Silicon outputs, five at a time through `memrun`, none killed; 717 front-end outputs with the no-Silicon hook, besides the survey and the earlier programs; 226 program sets. 02:04 to 02:20 UTC. No process left; nothing written outside `S/audit-841/`.
