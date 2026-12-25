# edg-backend-d report 1: question 841, the audit's fixes (M4.7 session 8)

**Outcome:** B1, B2, B3, B5 and should-fix 3 and 5 are built. Nothing existing changes (no STOP). Every audit pair that both files still verify is one of "Not to build" or a control, except one, which needs your word: `s1/xl_inline_constexpr` (decision below).
`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s8`. [R] = run or read this session.

## Patches [R]
- `S/part-841.patch`: whole (edg-backend-c's and mine), against `refs/tmp/m4.7-s8-fq3`: `src/backend/encode.cpp`, `internal/encoding.md`, `internal/il-inventory.md`. `git apply --check` passes on the worktree's current tree. (His earlier patch is kept in `S/edg-backend-d/part-841.edg-backend-c.patch`.)
- `S/part-841-fix.patch`: mine alone (on top of his).
- Formatted with `scripts/format.sh`; built in `S/q841-dev` with no warnings. Frozen: `S/frozen/q841c`.

## What was built [R, `encode.cpp`]
1. **B1** (`linkage_is_external`, `type_has_external_linkage`, `name_has_external_linkage`): C linkage, or C++ linkage and a type shown external: scalars, pointers, references, arrays, pointers to members and function types of such; a class or enumeration with a name, external linkage, not local, all scopes the file, a named namespace or such a class; template arguments such types or integer constants. Any other node: not external.
   - `nm` on g++ 16 and clang 21 (`S/edg-backend-d/nm/`): a variable is local (`b`) with both for an unnamed struct, a type of an unnamed namespace, and pointers, arrays, member pointers, template instances of them. A member or a base of such a type does NOT make a named class local (both `B`), so members are not walked. `extern "C"` is one symbol. An unnamed enumeration: g++ `B`, clang `b` (refused). A local type of an `inline` function: both global, refused anyway (fail closed).
   - The front end calls an enumeration of an unnamed namespace, and a class nested in an unnamed one, external: the scope walk catches both.
2. **B2, B3:** a `pure` function or predicate that a contract names, in turn, has its body walked where the body stands outside the primary file; a predicate or a getter over an instance only for a C++ `inline` root. A body other than `return E;` is refused. A default argument a call takes (`generated_default_arg`) declared in the primary file, called from outside it, is refused.
3. **B5:** the count of `owning(N)` on a parameter, from every declaration's parameters. No other attribute of a declaration carries an expression that is read (a count on a member or a function is refused already; the other markers take none).
4. Should-fix 3: a `const` integer array's message now advises an element read or a named constant for the length. Should-fix 5: the comment is back above `encode_contract`. Also: a lambda met by the walk is refused (the reader refuses it already).

## Proof on q841c [R, `S/q841c/steps.txt` ALL]
- Viper and maps: identical to `S/q841b/vpr` (32462 files) and to `S/q3/vpr` on all 32166 common files (only `.regen.lock`, `MANIFEST`); 16230 of 16230 regenerated. The 296 files only in this run are of tests `q3`'s checkout did not have.
- Self-test output identical to `S/q3/st`.
- Rejection record identical to `S/edg-backend-c/rej-base` (8613 lines); 6157 texts identical with the command line dropped.
- The regeneration covers the 13 surveyed tests.
- test-mutator's drafts as they stood at the end (`S/test-mutator/Q841`, 46 files, Silicon, each mode): 85 of 85 expectations met (native-ok lines not run).
- Not run: `run_tests.py`, the lints, `check.sh`, native builds of the drafts.

## The audit's pairs [R; per pair `S/edg-backend-d/audit-table.txt`, 226 program sets]
135 refused by 841 in at least one file; 51 refused for another reason; 5 have a file that fails to verify; 35 verify in every file.

| finding | refused | still verified |
|---|---|---|
| B1 | u_inline, u_two, u_array, u_ns, u_member, unnamed_struct_bump, anon_type_bump/arr/ptr/enum, unnamed_enum_var, anon_type_cb (both files) | none (u_typedef, anon_extern_c, unnamed_ns_member verify and do not link: checked natively) |
| B2 | inl_pred, inl_pred_param, inl_getter (both) | none |
| B3 | sf_callee, sf_callee_above, sf_extern_linkage, sf_const, sf_constint, sf_forall, sf_default_arg (both) | s5/cfg_spec (`N` from an include that differs per file: Not to build) |
| B4 | - | hc_enum, hc_static_const, hc_struct_bound, s5/hc_two, s5/hc_szof; includes: inc_const, inc_const2 |
| B5 | own_range (both), own_range_const (b; a as before `annotation_mismatch`), own_enum, own_param_Nrev | s5/own_range_macroarg (macro) |
| B6 | - | using_var, nsalias_var, usingdir_var, s3/using_fn, ukx_inline, ukx_extern, ukx_usingdir |
| B7, macros, types | - | m_paste, m_h_calls_c, m_h_calls_c_fn2, m_redef, sf_macro, inl_level; sf_type, fnty_differs |
| trusted `.c` contracts, controls | - | d_static_macro, d_macro_decl_init, ok_own_state; ok_constant_way, ok_spec_hdr, ok_way_param, ok_way_fn2 |

Nothing of B4, B6 or B7 falls out at no cost.

## Attack: ordinary headers [R, `S/edg-backend-d/attack/`, Silicon]
12 programs (C and C++: a list with predicates and `static inline` helpers; a pure function over the header's constants; `inline` C++ over template-free classes, with and without a predicate or getter; named and inline namespaces; typedef'd structs; default arguments in the header; a quantifier; `owning(N)` with the header's count; a function type): all verify, none refused. (First drafts of some failed on my own mistakes, none with an 841 message.)

## Decision for you
**`s1/xl_inline_constexpr` still verifies and is false natively.** `a.cpp`: `inline constexpr int N = 1;`, `b.cpp`: `... = 2;`, both above a header whose contract says `r == N`. It breaks the one-definition rule [I], so C++ calls it ill-formed, but no diagnostic is required and it links. The cause: a variable of external linkage returns before the named-constant test (the audit's note under B6). Record 0076 item 8 says a constant whose declaration stands in the primary file is refused, without saying "internal".
- Recommended (no code): the sentence says "a constant of internal linkage"; an external one that differs breaks the one-definition rule, which is trusted, as for `inline` functions.
- Or code: refuse an external-linkage constant named outside the primary file when EVERY declaration of it is in the primary file. Not "swap the two tests": that would refuse the ordinary `extern const int N;` in a header with the definition in the `.c` [I, from `declared_in_primary` over any declaration]. Neither form closes `ukx_*`.

## The re-read's R1 and should-fix 2 (built after the report above; `S/frozen/q841d`) [R]
- **R1:** an unnamed class or enumeration (`originally_unnamed`) passes only where a `trk_none` typeref of the same name, in the type's own scope, has that class or enumeration as its immediate type (`named_by_its_typedef`). An alias (`trk_is_alias`) and a `typedef` of `__typeof__` (a `trk_is_typeof_*` entry between) do not pass; a redeclared typedef adds no entry.
- **`nm` against the front end** (`S/edg-backend-d/r1/`, `r2/`, `r1.sh`): every shape that g++ or clang keeps per file is refused (alias, inline alias, alias then redeclared typedef, seven `typeof` shapes, an enum by `typeof`, pointer and function type of an alias, `remove_const_t`); plain typedef, two names, `using` of the typedef, `using namespace`, inline namespace, `extern "C++"`, enum typedefs, an alias of a typedef stay accepted. One shape is refused though both compilers share it: `using E = enum { e0 };` (fail closed). No other way found in which the front end gives a name or a linkage the compilers do not; templates and closures are refused for other reasons.
- **Should-fix 2:** the function's message now reads "declare it without `static`, with a contract, and define it in one file". I also reworded the type's message ("give the type a name of its own in the header, `struct S { ... };`, outside an unnamed namespace"), since the old one told an alias's writer to name a named type.
- **Docs:** the sentences in `encoding.md` and `il-inventory.md` are corrected; "Not compared" states the principle as you wrote it, with the shared C/C++ header and `__INCLUDE_LEVEL__` among the shapes.
- **The re-read's pairs** (696 sources, q841c against q841d, front end): the only changes are accepted -> refused by 841, on the R1 programs (k8_ufn, n3_*, t1_using*, u_*, y2, y5, y7, z1, z2*, z4, z6).
- **Still accepted:** the 12 ordinary headers verify (Silicon); `typedef struct { ... } T;` accepted. Drafts as they stand (51 files): 92 of 92.
- **Proof on q841d** (`steps.txt` ALL): Viper and maps identical to q841c (32462) and to q3 on common files; self-test identical; rejection record and 6157 texts identical to `rej-base`. Nothing existing changes.
- **Patches regenerated:** `S/part-841.patch` (applies to the worktree; `cmp`-identical to the `S/part-841-final.patch` I found there) and `S/part-841-fix.patch`. No processes of mine are left.
