# IL evidence for S15 Parts S and P (il-analyst-v, briefing 1; 2026-12-28 UTC)

`D = build/s15/s4/il-analyst-v`. Probes `D/probes/`, outputs `D/out/`. Binaries: copies of `build/cerastes` and `build/cerastes-fe` of
`BUILD-READY` 04:39:04Z (HEAD 5ce420dd50, EDG 27b2162025). `D/fe.sh` = `scripts/cerastes-fe.sh` over the copy; `D/v.sh` = the copy with
`--cerastes_verify_selftest=silicon_timeout` (no proof: "Silicon did not finish" = accepted up to Viper). `D/ilsum.py`, `D/roots.py` = summaries of
`--il_display`. [R] = output of this session; [I] = inferred.

il_def.h: `a_constant` 4803 (`expr` 4839, `local_expr_ref` 5062), address-constant `offset` 5283, `a_subobject_path` 4668,
`abk_variable` 3694, `a_variable.address_taken` 11472.

## P1. Initializers of pointers of static storage (`probes/pa.c` C23, `probes/pa.cpp` C++20; `out/pa_c.il`, `pa_cpp.il`, `ilsum.py`) [R]
Every one below is `init_kind = initk_static` with a `ck_address` / `abk_variable` constant (none dynamic). `expr` = the written tree.

| pa.c line | initializer | offset, subobject_path | `expr` (C; C++ where it differs) |
|---|---|---|---|
| 6 | `&K` (scalar) | 0, none | `address_of(var K)` |
| 7 | `A` (array) | 0, none, implicit_cast | `!array_to_pointer(var A)` |
| 8 | `&A[0]` | 0, **path** | `address_of(subscript(const{A}, 0))`; C++ `subscript(!array_to_pointer(var A), ..)` |
| 9 | `&A[2]` | 8, path | as above |
| 10 | `A + 1` | 4, path | `padd(const{A}, 1)` |
| 11 | `&T` (struct) | 0, none | `address_of(var T)` |
| 12 | `&T.x` | 0, path | `address_of(dot_field(var T, x))` |
| 13 | `&A` (`int (*)[4]`) | 0, none | `address_of(var A)` |
| 14, 15 | `(int *)&K`, `(int *)A` | 0, none | `cast(address_of ..)`, `cast(!array_to_pointer ..)` |
| 16 | `(const void *)A` | 0, none | `cast(!array_to_pointer)` |
| 17 | `(const int *)&K` | 0, none | `cast(address_of)` |
| 18 | `(const int *)(unsigned long)&K` | 0, none | `cast(cast(const{&K, expr address_of}))` |
| 19 | `sizeof(int)==4 ? &K : A` | 0, **folded to K** | `question(const{1 expr eq(sizeof..)}, const{&K}, const{A})`; C++ third arm unfolded `!array_to_pointer(var A)` |
| 20 | `(&K)` | 0, none | `address_of(var K)` |
| 21 | `&*A` | 0, none | `const{A, expr array_to_pointer}` (nested constant) |
| 26 | `cp_scalar` (a `const` pointer) | 0, none | `var cp_scalar` |
| 27 | `cp_decay + 0` | 0, path | `padd(const{A, expr var cp_decay}, 0)` |
| 25 | `&cp_scalar` (pointer to pointer) | 0, none | `address_of(var cp_scalar)` |

- `address_taken` of K, A, T is TRUE from the static initializers alone (`out/pa_c.il`, table T-A of session 1 holds on the pin); of `cp_scalar`
  TRUE (line 25), of `cp_decay` FALSE.
- C++: a namespace-scope `const`/`constexpr` pointer is `sc_static` (`extern const ..` `sc_unspecified`); `constexpr const int *cx = &CK` as `&K`.
- `static` locals (`probes/pu.c`, `pu.cpp` `g`): entry in `local_static_variable_inits` with `initk_static` and the same constants (C and C++).
  A C++ one seen in the variable record is `initk_function_local`.

## P2. Uses of a `const` pointer (`probes/pu.c`, `pu.cpp`, `pd.c`) [R]
- **The front end folds a use of `p` (`const T *const p = K`) to the constant `&K` / `K` with `expr = var p`**, in code (`*p` = `indirect(const{&K,
  expr var p})`, `l = p` = `dik_constant` with that constant, `q[1]` = `subscript(const{A, expr var q}, 1)`, `q2 = q` likewise) and in contracts
  (walker: `const &K`, `const A`). C and C++.
- **A comparison folds whole:** `p == &K` in a C contract is `const 1` with `expr = eq(const{&K, expr var p}, const{&K, expr address_of K})`
  (`out/pu_c.il`); C++ leaves it unfolded in a contract and folds `p == q` to `const 0` in code.
- **C++ folds through p to the value:** `*p`, `*cp` (constexpr), `*scp` become `const 7` with `expr = indirect(const{&K, expr var p})`, in code and in
  a contract (`out/pu_cpp.il` L384, L388, L399; walker L10).
- A mutable global's use (`gp`, a static local `sp`) is `var gp`: a load.

## P3. Designations `gp == K` (`probes/pd.c`, `pd.cpp`; `out/pd_*.walk`) [R]
In a contract: `gs == &K` stays `eq(var gs, address_of(var K))`; `gp == A` is either `eq(var gp, array_to_pointer(var A))` (C ensures, C++) or
`const A` with that `expr` (C requires); `gp == &A[0]` is `const A` with `expr = address_of(subscript(..))` in C, unfolded in C++; `gt == &T` is
`const &T` (C) / `address_of(var T)` (C++). In code: `eq(var gp, const{A, expr array_to_pointer(var A)})`, `eq(var gs, const{&K, expr address_of})`.

## S1. The contract of a `strchr`-style function (`probes/st.c`, `st2.cpp`; `out/st_c.walk`) [R]
`ensures`: `land(call cerastes_string(param s), lor(eq(binder r, const 0), land(land(land(le(s, cast r), le(cast r, padd(s, call cerastes_strlen(s)))),
call cerastes_string(binder r)), le(call cerastes_strlen(binder r), call cerastes_strlen(s)))))`.
- `r` is `char *` and `s` `const char *`: `s <= r` and `r <= s + n` convert `r` with a compiler-generated `eok_cast` to `const char *` (identity
  since Part C).
- C: `cerastes_string(binder r)` takes `r` as `char *` (variadic). C++: `cerastes::string(cast(binder r))`: the operand is under one generated cast
  (`peel_one_generated_cast` in `spec_string_atom` already peels it); `cerastes_strlen(r)` takes the binder directly. `r == NULL` / `== nullptr`:
  `eq(binder r, const 0 of char *)`.

## S2. Callers (`probes/st.c` lines 20-28, `st2.cpp`; `out/st_c.il`) [R]
| source | IL |
|---|---|
| `char *p = find(s, c);` | `stmk_decl` + `stmk_init`, `dik_expression` `call(find, s, c)` |
| `const char *cp = find(s, c);` | the call under one compiler-generated cast |
| `char *p{find(s, c)}`, `auto q = find(..)` (C++) | as the first |
| `char *q; q = find(s, c);` | `stmk_expr assign(q, call)`, the declaration has no initializer |
| `if ((t = find(s, c)) != NULL)` | `ne(assign(t, call), 0)` |
| `find2(find2(w, c), c)` | the inner call is an argument of the outer |

## Today's behaviour (`D/v.sh`; probes `h1`..`h22`, `st.c`, `tail_direct.c`, `s2.c`, `s3.c`) [R]
| program | today |
|---|---|
| `const int *gp = A;` / `static const int *s = A;` (local) | `unsupported_expression` "the address of the `const` array `A` as the initial value .." |
| `gp = &K;`, `gt = &T;` | `unsupported_expression` "the address of a `const` object (.. S15 ..)" |
| `const int *const p = A;` / `= &K;` | `unsupported_type` ".. (a pointer global variable)" |
| `static const int *const s = A;` (local) | `unsupported_declaration` "a `static const` .. local variable that is not an array .." |
| `a == A` contract (`a` a parameter); `gp == g` contract with a mutable array `g` | "an array used as a pointer in a contract .." |
| `a == &A[0]`, `&A[1]` contract | "the address of the `const` array `A` outside a read, a call argument or .." |
| `a == &K` contract or code; `a == &T` contract | refused (`const` object / structure address texts) |
| `if (a == A)` code | refused (array's `K == p` text) |
| `gp == g` (mutable array) in code; `gs == &g` (mutable scalar) in a contract; `a == l`, `l = A` in code | accepted |
| `cerastes_string(r)` on a result | `cerastes-string` "of a pointer to something other than \"char\" .." (the non-`Formal` branch) |
| `cerastes_strlen(r)` | `cerastes-string` "of something other than a parameter whose string atom .." |
| `strlen(p)`, `p` a result local | "the pointer \"p\" has no declared root" |
| `strlen(find(s, c))`, `find2(find2(w,c),c)` | "a call's result .." |

## The code paths today (base `5ce420dd50`) [R]
- **String atom in a contract:** `spec_string_atom` `encode.cpp` 31432 (operand must be `enk_param_ref`, then a `Formal`), `spec_strlen` 31511,
  `finish_strings` 31613, `settle_string_params` 31770. `check.cpp`: `string_atom_rules` 13023 (parameter only, one atom per parameter, unguarded),
  `string_call_rules` 14333, `passes_strings` 2760 (dispatcher).
- **A string argument's root:** `string_shape` 31850 (own param, array, range param, literal, tied local); a local is tied in `initializer`
  (`str_roots`, 49654); any other argument, a call's result among them, is "a loaded or computed pointer, a call's result, ...".
- **The ghost:** `lower.cpp`: the formal `sl_<p>__<k>` (`ghost_len_name`, 100; `StrLen` 20850); at a call a fresh temporary per call
  (23582), assigned in `str_block` (21836-22060) from the root: `OwnParam` = `offset_of(p) + sl_p - offset_of(t)` over the **entry** formals; the
  other roots from the current heap (`str_fz_*`) or the literal. Nothing is cached, so nothing is renewed after a write (no `st_*` name exists).
- **Pointer globals:** `read_global_init` 24155 (`Init::Addr`, `target`, `addr_init_` at 24168), `resolve_global_inits` 25785,
  `spread_unknown_globals` 25826 (targets of unknown globals become unknown), `program_start_method` `lower.cpp` 2113 (`Addr` row 2302:
  `value == loc(GB_target(), 0)`, the target mutable or not).
- **Holder rule:** a function that names `gp` holds **nothing** of a mutable target: `held_blocks` (`vir.cpp` 6203) collects only literals and
  `GlobalAddr` of read-only globals in the body and the contract, closed over calls; a mutable target needs the contract's own atom.
- **Refusals for Part P:** `encode_named_variable` 23334 ("a pointer global variable"), `address_target` 23867 (read-only scalar/structure 23921,
  array 23927), `check.cpp` `read_only_rules` 14166-14185 and `ro_target` 14136 (no initial address of a read-only block), `ro_k1_scalar` 13725
  (a data pointer is no block), `lower.cpp` `is_known_leaf` 15735 (leaves).
