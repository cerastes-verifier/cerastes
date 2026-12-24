# T-A: attribute positions, attribute-declaration prefixes, the carrier for A2 (edg-fork-a, fork tip 088182e8b1)

Probes: `$S/a/probes/` (k_ block, b_ file scope, c_/ck_ C23, m_ class/namespace/old-style, n_ `;`-less); tool `$S/tools/pr.sh`
with `-DINCLUDE_EDG_TEST_ATTRIBUTES=1 --clang_version=210108` (CM=1 for C++). C23 rows re-run with `--c23` explicit (the first C run used the default C mode by a `pr.sh` rule). Attribute used: `[[edg::r_ghost(int g = 1)]]`.
Parent binaries kept in `$S/a/base-bin`.

## (b) What can stand before the `;` of a spec-only attribute-declaration today, and the A1 verdict

| Prefix or neighbour | file/namespace/linkage-block scope | block scope (ghost statement) | native binding (macro reads nothing: `;` for the raw/block form, the anchor for the lemma) | A1 |
|---|---|---|---|---|
| another standard attribute, before, after, or in the same `[[ ]]` list (`[[maybe_unused]]`, `[[gnu::unused]]`, `[[noreturn]]`, `[[nosuch::a]]`, `[[assume(e)]]`, `[[likely]]`, `[[fallthrough]]`) | accepted, silently (namespace warning at most) | accepted; dropped (not attached to the next statement: `-d-trace_attributes`) | to `;` | error |
| GNU `__attribute__((...))` before or after (`constructor`, `unused`, `nomerge`) | accepted | accepted | to `;` | error |
| `alignas(16)` / `_Alignas(16)` (C23) before or after | accepted | accepted in C++; refused #1835 in C23 (a block `alignas` is a declaration there) | to `;` (clang rejects `alignas` on an empty statement: fail safe) | error |
| `__extension__` | accepted (C++ and C23) | refused #1835 in C++; accepted in C23 | `__extension__;` | error (file/namespace; block already refused) |
| `extern "C"` without braces | accepted (C++) | n/a | `extern "C" ;` | error |
| `extern "C" { }` braces | accepted | n/a | same tokens in both readings | accept (-ok) |
| registered attribute not spec-only (`[[edg::r_fn]]`, `[[edg::r_stmt(...)]]`) | error #1866 (accounting) | error #1866 | to `;` | one error (the new one; account the rest) |
| empty `[[]]` / trailing `,` (an `ak_empty_attr` entry) and `[[using edg: ...]]` (an `ak_attr_using_prefix` entry) | accepted | accepted | nothing | **accept**: no attribute (pinned as -ok) |
| storage class, type keywords, `_Noreturn`, `typedef`, `friend`, `*`, `::`, `static_assert`, `using`, `asm`, `namespace`, `template`, `template<>`, `export` | error already | error already | - | unchanged |
| label `L:` / `case 1:` before | n/a (error) | accepted | `L: ;` = `L:` before the next statement | accept (-ok): the label is its own statement, attributes before it bind to the label; attributes after the colon are prefixes and are errors |
| dependent statement (`if`/`else`/`for` body) | n/a | #3643 already | - | unchanged |
| for/if/switch/range-for init, `for` condition | n/a | refused #1835 / #2847 / #64 already | - | unchanged |
| pragma / `_Pragma` before (`unroll`, `STDC FP_CONTRACT`) | accepted (`#161`) | accepted | same tokens in both readings (binds to the `;`) | accept |
| class scope (`struct S { [[ghost]]; };`, C23) | error already (#2274 / #79) | n/a | - | unchanged |
| no `;` (before a declaration, `}`, EOF, `else`, a label) | errors already (#1835, #169, #1866, #127) | errors | - | unchanged |
| Microsoft `[...]` block, `__declspec` | microsoft mode only (`--c23 __declspec` is a syntax error) | same | - | refuse `ms_attributes` too (not probed in microsoft mode) |

A1 code (no question): in `spec_only_attribute_stands_alone` (decls.c) and `spec_only_null_statement` (statements.c): after the spec-only
attribute(s) are extracted, any remaining attribute other than `ak_empty_attr`/`ak_attr_using_prefix`, any Microsoft block, `__extension__`
(`dps->marked_as_gnu_extension`) or an unbraced linkage specification (`dps->is_linkage_spec_decl`) is one new error at that prefix; the
remaining registered ones are accounted (no second error); the code is still queued (its own errors stay).

## (a) Attribute positions: where the front end drops them (source side)

The IL column is the il-analyst's (`$S/ila/table-TA-il.md`). Source side: an attribute reaches an IL entry only through
`attach_attributes`/`attach_type_attributes`/`make_typeref_with_attributes` with a non-NULL entity. It is dropped (nothing kept) at:
`attach_attributes(…, entity=NULL)`; the attribute-declaration path (`check_special_declaration_form`, cpp11 empty declaration,
`attach_decl_attributes` with no symbol; `diagnose_unattached_attributes` at decls.c 13643, 17635; class_decl.c 27996); `disallow_attributes`
(decls.c ×10: `static_assert`, `template`, `namespace`, `using`, `module`, `import`, `export`; templates.c ×5); `scan_and_discard_attributes`
(declarator.c 6456); the unbraced linkage-spec path (decls.c 21745 `prefix_attributes = NULL`); expr.c `alignas` on type-ids
(30554, 30574); `scan_attribute` returning NULL (Microsoft `__declspec`, closed namespace); `spec_only_null_statement`'s leftovers;
and many `= NULL` sites on the parse state (decls.c 16342, declarator.c 361/7910/8549, decl_spec.c 11405, statements.c ×9).
That is about thirty sites, several reached by more than one syntax: **enumerating drop sites is not a sound carrier**.

## (c) The carrier for A2

**Recommendation: an event of Part P's interface, raised at scan time for every attribute that is not registered**, not only the dropped
ones. All source-written attributes are built in two places (`scan_attribute`: standard, GNU, `__declspec`, `__builtin_has_attribute`;
`scan_alignas_construct`), plus the Microsoft `[...]` blocks (ms_attrib.c; microsoft mode). Event: position, family, namespace or NULL,
name, (the macro chain, if P gives one). Rescans give duplicates at the same position (the reader dedupes). Since it is raised where the
tokens become an attribute, no drop site, template, suppressed scan or `#pragma` can hide one; the embedding program applies its allow-list
(the one it already applies to IL attributes) to events in the program's own files.
- Consequence to accept: the pin move's reader also refuses a non-allow-listed attribute that the IL keeps on an entity cerastes never
  walks (an unused declaration), which today passes. Stricter only; flips listed by the pin move.
- **Rejected: a diagnostic of its own number raised by `--diag_error`.** Measured: `#pragma diag_suppress 2803` in the source silences
  `--diag_error=2803` (`ps.cpp`: rc 0), and so does `--no_warnings`; `#pragma GCC diagnostic ignored` does not (unrecognized pragma).
  The program under verification could write the suppression, so the diagnostic can be lost.
- Not an event: an attribute of a module file (`make_module_attribute`), pragma-made and compiler-made attributes (never source-written
  in an attribute syntax). A precompiled header skips the scan: Part P's concern (cerastes uses none).
- **Fit with T-P as written** (`$S/p/table-TP.md` §0): a new enumerator `ppek_unregistered_attribute` in `a_preprocessing_event_kind`, a
  field `a_const_char *name` (`namespace::name` or `name`) in `a_preprocessing_event`, `position` = the attribute's, `n_invocations` 0,
  `record_preprocessing_event` made extern; the request, the list, the PCH saving and `--list_preprocessing_events` are shared. Events
  exist only when requested, so stock behaviour is unchanged. P's commits must be on the branch before A2's (question 2).
- Alternative if P's interface does not land: a callback of A2's own, same raise sites, about 30 lines plus a test listing.

## The IL column (merged from the il-analyst, `$S/ila/table-TA-il.md`: every position, the full matrix; pin 76cfd06573, cerastes's configuration)

**Coverage check of the recommended raise sites** (mine): a temporary trace at the two places (`scan_attribute`, `scan_alignas_construct`;
reverted, never committed) in the stock build at the fork tip, clang 21 emulation (`$S/a/scan_cov.py`, output `scan_cov.txt`): all 3049
accepted attribute cases of the il-analyst's probes, the dropped and the held-but-unchecked ones included, pass through them; none is
accepted without it. So one event there reaches every row below.

### Fixed-text rows (OpenMP forms with meaning; `[[using ...]]`)

| position | source | C | C++ | front-end diagnostics (C++) |
|---|---|---|---|---|
| OMP.file-threadprivate | `int g; [[omp::directive(threadprivate(g))]];` | D | D | 2803 |
| OMP.file-declare-target | `int g; [[omp::directive(declare target)]];` | D | D | 2803 |
| OMP.block-barrier | `void f(void) { [[omp::directive(barrier)]]; }` | H | H | 2803 |
| OMP.block-parallel-next | `int g; void f(void) { [[omp::directive(parallel)]] g++; }` | H | H | 2803 |
| OMP.for | `int g; void f(void) { [[omp::sequence(omp::directive(parallel), omp::directive(for))]] for (int i = 0; i < 2; ++i) g++; }` | H | H | 2803 |
| OMP.using-prefix | `int g; [[using omp: directive(threadprivate(g))]];` | - | D | 2803 |
| GNU.using-prefix-decl | `[[using gnu: constructor]] void f(void) {}` | - | H |  |

### Dropped positions: accepted, not in the IL, Viper written (the rows that matter)

Diagnostics are today's front-end numbers for the hostile forms (2803 unrecognized namespace, 1835/1866/2470 does not apply, 169 expected a declaration; all warnings; `none` = nothing but unrelated warnings). cerastes verify suppresses #2803, so no dropped attribute reaches the user.

| position | lang | dropped forms | diagnostics today, per form |
|---|---|---|---|
| AD.file | C | omp ctor unk gctor gunk al | omp: 169,2803; ctor: 169; unk: 169,2803; gctor: 169; gunk: 169; al: 169 |
| AD.file | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.namespace | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.unnamed-ns | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.linkage-block | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.linkage-nobrace | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| AD.class | C, C++ | omp ctor unk gctor gunk al | omp: 2274,2803; ctor: 2274; unk: 2274,2803; gctor: 2274; gunk: 2274; al: 2274 |
| AD.block | C | al | al: 169 |
| AD.block-end | C | al | al: 169 |
| AD.__extension__ | C | omp ctor unk gctor gunk al | omp: 169,2803; ctor: 169; unk: 169,2803; gctor: 169; gunk: 169; al: 169 |
| AD.__extension__ | C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| D.static_assert-before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| D.static_assert-block | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| T.alias-type-id-ptr | C++ | al | al: 1866 |
| U.using-enum | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: none; unk: 2803; gctor: none; gunk: none; al: none |
| L.before | C++ | omp ctor unk gctor gunk al | omp: 1865,2803; ctor: 1865; unk: 1865,2803; gctor: 1865; gunk: 1865; al: 1865 |
| L.block-before | C++ | omp ctor unk gctor gunk al | omp: 1865,2803; ctor: 1865; unk: 1865,2803; gctor: 1865; gunk: 1865; al: 1865 |
| C.before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.after-close | C | omp ctor unk al | omp: 2803; ctor: 1866; unk: 2803; al: 1866 |
| C.after-close | C++ | omp ctor unk al | omp: 2803; ctor: 1866; unk: 2803; al: 2470 |
| C.forward-before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.forward-after | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| C.forward-after | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 2470 |
| C.no-declarator-var | C, C++ | omp ctor unk gctor gunk al | omp: 2803,64; ctor: 1866,64; unk: 2803,64; gctor: 1866,64; gunk: 64; al: 1866,64 |
| E.before | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| E.after-close | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 1866 |
| E.after-close | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1866; unk: 2803; gctor: 1866; gunk: none; al: 2470 |
| E.base | C | al | al: 1866 |
| E.base | C++ | al | al: 2470 |
| F.trailing | C++ | al | al: 2470 |
| F.trailing-ptr | C++ | al | al: 1866 |
| F.trailing-def | C++ | al | al: 2470 |
| P.void | C, C++ | omp ctor unk gctor gunk | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none |
| P.void-after | C | omp ctor unk gctor gunk | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none |
| P.void-after | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.sizeof | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.sizeof | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.sizeof-before | C | gctor gunk al | gctor: 1835; gunk: none; al: 1866 |
| X.sizeof-before | C++ | gctor gunk | gctor: 1835; gunk: none |
| X.sizeof-ptr | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.sizeof-array | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.alignof | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.alignof | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.cast | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.cast | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.cast-ptr | C, C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 1866 |
| X.static_cast | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.functional-cast-decltype | C++ | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: 2470 |
| X.compound-literal | C | omp ctor unk gctor gunk al | omp: 2803; ctor: 1835; unk: 2803; gctor: 1835; gunk: none; al: none |
| X.compound-literal-before | C | gctor gunk al | gctor: 1835; gunk: none; al: none |
| S.null | C | al | al: 169 |
| S.decl-after-type | C, C++ | omp unk gunk | omp: 2803; unk: 2803; gunk: none |
| OMP.file-threadprivate | C | fixed | fixed: 169,2803 |
| OMP.file-threadprivate | C++ | fixed | fixed: 2803 |
| OMP.file-declare-target | C | fixed | fixed: 169,2803 |
| OMP.file-declare-target | C++ | fixed | fixed: 2803 |
| OMP.using-prefix | C++ | fixed | fixed: 2803 |

### Latent: dropped, but cerastes refuses the construct today (d)

- AD.union (C, C++): omp ctor unk gctor gunk al
- AD.switch-before-case (C): al
- AD.class-template (C++): omp ctor unk gctor gunk al
- M.conversion (C++): ctor gctor al
- M.friend-class (C++): omp ctor unk gctor gunk al
- TP.param-nontype-before (C++): omp ctor unk gctor gunk al
- TP.param-nontype-after (C++): omp unk gunk
- TP.inst-after (C++): omp ctor unk al
- TP.deduction-before (C++): omp ctor unk gctor gunk al
- TP.deduction-after (C++): al
- TP.template-arg (C++): al
- X.new (C++): omp ctor unk gctor gunk al
- X.new-paren (C++): omp ctor unk gctor gunk al
- X.new-array (C++): omp ctor unk gctor gunk al
- X.new-ptr (C++): omp ctor unk gctor gunk al
- X.generic (C): omp ctor unk gctor gunk al
- X.offsetof (C, C++): omp ctor unk gctor gunk al
- X.catch-type (C++): omp ctor unk gctor gunk al
- LM.after-trailing (C++): al
- S.local-struct (C, C++): omp ctor unk gctor gunk al
- S.stmt-expr (C): al
- I.for-init-after-type (C, C++): omp unk gunk
- I.for-null-init (C++): omp unk gunk
- SB.after-auto (C++): omp unk
- SB.after-ref (C++): omp unk

### Held in the IL, not checked by cerastes (G with omp/ctor/unk/gctor/gunk/al)

- U.using-decl-before (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- U.using-decl-after (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- U.using-directive (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- N.after-keyword (C++): omp ctor unk gctor gunk; entry `namespace.source_corresp.attributes`
- N.after-name (C++): gctor gunk; entry `namespace.source_corresp.attributes`
- N.anonymous (C++): omp ctor unk gctor gunk; entry `namespace.source_corresp.attributes`
- S.local-using (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`
- S.local-using-dir (C++): omp ctor unk gctor gunk; entry `using-decl.attributes`

### Native compilers on the dropped (D) rows (clang-21 / g++-16, gcc-16)

- `[[gnu::constructor]]` / `__attribute__((constructor))`: acts on no D row (no global_ctors / .init_array entry; it warns or rejects). The ctor forms act natively only on rows that are H.
- omp acts on: OMP.file-threadprivate (both compilers make `g` thread_local; my automatic gcc check missed `.tbss`, checked by hand, `nat/d.c`, `nat/c.cpp`), OMP.using-prefix (same directive, C++), D.static_assert-block C++ (clang++ outlines a parallel region around the `static_assert` only: no change in behaviour). OMP.file-declare-target: warns/rejects, no host effect. A sequential host program behaves the same in all of these.
- **alignas / aligned in type-ids** (D for al, and for gnu spellings in X.*): g++-16 applies what EDG drops. `using T = int * alignas(16);` gives `alignof(T)` 16 in g++ (warning only; clang rejects), EDG 8, and `cerastes verify` writes `assert 8 == 8` for `CERASTES_CHECK(alignof(T) == alignof(int *))` (`al/b.cpp`, `al/b.vpr`, `al/nb.cpp`). `alignof(int alignas(16))` in C++: g++ 16, EDG 4 (`al/a.vpr` holds `assert 4 == 4`; clang rejects). `alignof(int * __attribute__((aligned(16))))` in C: gcc 16, clang 8, EDG 8.

### Beside the question: attributes EDG applies to a type with no attribute entry (not dropped, but cerastes never sees them)

`sizeof(int __attribute__((mode(__QI__))))`: EDG 1, gcc 1, **clang-21 4**. `alignof(int __attribute__((aligned(16))))`: EDG 16, gcc 16, **clang-21 4** (C and C++). Viper is written with EDG's value (`al/k*.vpr`). The same `mode` / `vector_size` / `aligned` on a block-scope declarator: `cleanup`, `aligned` are held and refused; `mode` changes the type with no entry (compilers agree there); `vector_size` is refused as `unsupported_type`.
