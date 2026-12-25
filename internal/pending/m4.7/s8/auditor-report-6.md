# Re-read 841R (M4.7 session 8): report of the soundness-auditor (auditor-6, Opus)

**Verdict: not ready. B2, B3 and B5 are closed. B1 is not: an unnamed structure type that a `typedef __typeof__(...)` or a `using S = struct {...}` names is still taken as shared, and pairs of files that only include one header verify and are false natively. One cause, one fix.**
Read: `S/part-841-fix.patch` and the code around it in `S/q841-dev/src/backend/encode.cpp`. Binary: `S/frozen/q841c` (SHA256SUMS checked). Programs `S/audit-841r/p/<set>/<name>/{h.h,a.*,b.*}`, front-end outputs `r/<set>`, Silicon outputs `f/<k>`.
Everything is [R] (run or read by me) unless marked [I]. "False" = the caller's `check` is false in the linked binary at -O0 and -O2, in both link orders. For every pair listed under "Blocking" as verified, Silicon printed `verified` for both files.

## Blocking

**R1. The front end gives an unnamed type a name that the compilers do not give it, and the new rule trusts the name.** `name_has_external_linkage` (encode.cpp:11071) asks for `sc.name != nullptr` and an external `name_linkage`. EDG sets both from any typedef or alias that reaches the unnamed type first (decls.c, `decl_typedef`: "GNU compilers also allow this to happen through a typeof construct"; `alias_declaration` calls the same function). g++ 16 and clang++ 21 do not follow it for `typeof`, and g++ 16 does not for an alias. Nothing is written above the `#include`.

*(a) `typeof`: false with g++ and clang++.*
```
// h.h
struct { int x; } slot;
void other(void);
typedef __typeof__(slot) slot_t;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == 1);
// a.cpp:  #include "h.h"   void bump(void) { slot.x = 1; }
// b.cpp:  #include "h.h"   int main(void) { slot.x = 0; bump(); CERASTES_CHECK(slot.x == 1); return 0; }
```
a.cpp: `verified (1 function; ...)`, b.cpp: `verified (1 function; ...)`; all eight binaries print 0. This is Audit 841's first B1 program with one line added.
- Verified and false: `z/z2_after` (above), `z2_proto_self` (`inline` variable), `z2_proto_typeof`, `z1_ptr_typeof`, `z1_ptr_typeof_plain` (`typedef struct {...} *P; typedef __typeof__(*(P)0) S; S slot;`), `z6_arr_decl`; `n/n3_post` (the typedef in each `.cpp`, below the include); `n/n3_localtypedef` (the typedef inside a function's body).
- `z/z4_enum` (unnamed enumeration): verified; false with clang++ only.
- `typedef decltype(slot) S;` is refused, as it should be (`z2_proto_decltype`).

*(b) Alias declaration: false with g++; clang++ shares the object (true, or no link).*
```
using S = struct { int x; };
inline S slot;               // the same contract, a.cpp and b.cpp
```
`nm` on `S slot;`: g++ `b slot`, clang++ `B slot`.
- Verified and false with g++: `t/t1_using`, `t1_using_plain`; `u/u_ns`, `u_retypedef`, `u_externc`, `p_using` (pointer to it); `y/y7_using_ns_reexport`; `y/y5_enum_noenum` (`using E = enum : int { };`); `k/k8_ufn`, a function (`inline int tag(S *)`, contract `h->cb == tag`).

*Evidence in the IL:* `--il_display` of `t1_using_plain` and `n3_post` shows the class with name `S` / `slot_t`, `name_linkage: C++`, `originally_unnamed: TRUE`; in `s7/unnamed_struct_bump` it has no name.
*Fix [I]:* a class or enumeration with `originally_unnamed` passes only if a typedef entry of that name, in the same scope, is an ordinary one (`trk_none`, not `trk_is_alias`) and its immediate type is the class itself (not a `trk_is_typeof_*` entry). `typedef struct {...} T;` then stays accepted. The same sentences need correcting in `internal/encoding.md` ("its own or a typedef's for linkage") and `il-inventory.md` ("Linkage of types"). Must-fail tests: `typeof`, alias, and a function with such a parameter.

## Should fix
1. **The statement of what is still trusted misses two shapes in which no file writes anything above the include** (record 0076 item 8; `encoding.md` "Not compared"; page draft `pages_841.py`, "because of what the file writes above the `#include`"). Both files verify and the binaries of both compilers print 0:
   - a header shared by a C and a C++ file: `extern "C" int width(void) ENSURES(r, r == (int)sizeof('a'));` (`x/m1_mixed`, a.c C23, b.cpp C++20);
   - `enum { N = __INCLUDE_LEVEL__ };`, or `#if __INCLUDE_LEVEL__ > 1`, when one file reaches the header through another header (`x/l1_level`, `x/l8_ifbase`, C23).
   Say "because of what stands above the `#include`, the language or the options that the file is compiled with, or how the header is reached".
2. **Message for a `static` function:** "declare it without `static` and define it in one file" is refused in the calling file when the function has no contract (`n/n2_inc_nocontract`, b.cpp: `call_without_contract`). With a contract both files verify (`o/w2_inl_pred`). The page draft says so; the message does not.

## Notes
- Message for a `const` array: its first advice, an element read `table[i]`, is refused in a file that only declares the function (`o/w6_length`, b: "a read of a `const` array in the contract of a function with no body", M8). The second, a named constant for the length, verifies in both files (`q/w6_length`).
- Message for a type of an unnamed namespace: "give the type a name in the header" is said of a type that has one; "move it out of the unnamed namespace" would fit.
- `linkage_is_external` looks at the type of a variable or function, not at the entity's own scopes or template arguments. Harmless today: static data members, friends and templates are refused for other reasons (`s/sm_anon`, `w7_friend`, `w2_tmpl`). M5 and M7 must extend it: `s/sm_anon` is false natively with both compilers.
- g++ 16 stops with a segmentation fault on a member `int (*cb)(T *)` with `T` in an unnamed namespace (`t/t10_member_cb`), so that pair was judged with clang++ only (true).

## What holds
1. **The audit's pairs, run again (43 program sets, `p/re`).** B1: the 12 pairs are refused in both files at `slot` / `tag`. B2: `inl_pred`, `inl_pred_param`, `inl_getter`, both files, at `inc` in the predicate's or getter's body. B3: `sf_callee`, `sf_callee_above`, `sf_extern_linkage` (`ok2`), `sf_const`, `sf_constint`, `sf_forall` (`N`), `sf_default_arg` (`ok`), both files; `cfg_spec` still verifies as stated (an include that differs). B5: `own_range`, `own_enum`, `own_param_Nrev` both files at `N` (C23; C++20 refuses the count itself); `own_range_const` b.c at `N`, a.c as `annotation_mismatch`.
2. **Other header-only shapes, none accepted wrongly:** nested, inline and reopened unnamed namespaces; `inline static`, `constinit static`, `static auto` (C23) and `auto static`; `extern "C"` in and around an unnamed namespace, and with an unnamed type (one symbol, or no link); `typedef const struct`, a typedef only of a pointer to the unnamed type, `std::remove_pointer_t` and `remove_const_t` of one; a typedef of an unnamed-namespace type. Refused for other reasons: `internal_linkage`, `weak`, visibility, `aligned`, `#pragma clang attribute`; unions, structured bindings, references, `thread_local`; `const` pointers, tables and `uintptr_t` constants that hold an address; dynamic initialization; `__BASE_FILE__`, `__TIME__`, `__COUNTER__`; templates, `constexpr` functions, C `inline`; a predicate instance or a function pointer parameter in a function type's contract; `owning` on a function type.
3. **The walk:** a chain of 60 pure functions is followed to its last name (`k5_deep`: no depth limit, a queue); mutual recursion is refused by an older rule; a declared-only `pure` function is refused; each function is entered once per kind of root, so a getter skipped for one contract is entered again for an `inline` one (code; `g1_getter_first` b.cpp refused at `inc`, but I did not establish which contract was walked first); each name is judged at its own position; a user's `mine::owns` is not mistaken for cerastes's (`k7_named_owns`).
4. **Over-refusal: none found.** No 841 message on ordinary headers: named, nested, reopened and inline namespaces, scoped enumerations, typedef'd structures, 13 kinds of `inline` variable (`o1_ns`, both files verified); constants and pure functions (`o2_consts`, both); standard headers in C and C++ (`o4_std`, `o4_std_c`, both); header lemmas (`n1_lemma`, both); a list with predicate, getter and helpers in C and C++ (`o3_*`: a verified; my b.* fails on my own missing fold). The implementer's 12 attack programs: all verified again.
5. **Ways out that verify in both files:** a named struct or enumeration, an external function with a contract, a default argument in the header, a specification function and its constant in the header, the header's own count for `owning(N)`.
6. No inhale, assume or axiom is added; the diff emits no Viper [read].

## Not done
The implementer's identity comparisons (Viper, self-test, rejection record) were not repeated; test-mutator's drafts were read as a list only, and none covers R1; `run_tests.py`, the lints and `check.sh` were not run. `z2_proto_self_plain` was run in the front end and natively only.

## Runs
134 full runs (14 of them stopped in the front end), five at a time through `memrun`, none killed; 754 front-end outputs with the no-Silicon hook. 02:53 to 03:08 UTC. No process left; nothing written outside `S/audit-841r/`.
