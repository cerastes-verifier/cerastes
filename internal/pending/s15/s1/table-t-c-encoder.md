# Table T-C (encoder): every read of a type's `const` in src/backend/ (il-analyst-v-b, 2026-12-25)

Lines are `src/backend/encode.cpp` at HEAD before Commit 1's encoder edits (snapshot `il-analyst-v-b/encode_snapshot.cpp`, taken 15:35Z); names are stable.
`F` = function. After = what Part C does. "rests on permission" = every write the form allows later meets a row asking `write`, which no const object holds after Commit 1.
No Part C site lies in S14's functions (clause reader `annotation_statement` 41464-42060, `settle_predicate_loops`, the `while`/`for` cases of `statement_by_kind`, `encode_body`, `settle_kept_loops`, `Encoder::run`). [R]

## A. Sites Part C changes

| # | F (line) | Decides today | After (exact condition) | Why safe |
|---|---|---|---|---|
| C1 | new helper | - | `static bool pointees_differ_only_in_const(a_type_ptr a, a_type_ptr b)`: false if either is null or `skip_typerefs(x)->kind == tk_array`; `((q(a) ^ q(b)) & ~TQ_CONST) == 0` (q = `f_get_type_qualifiers(x, TRUE)`) and `f_identical_types(a, b, ITF_IGNORE_TOP_LEVEL_QUALIFIERS)`. True for one type. The array test is needed: `const row *` with `typedef int row[3]` has q = TQ_CONST on the typeref (types.c 4412-4433: top_level TRUE stops at the array, after the typerefs) | positive identification |
| C2 | `pointer_conversion` (28893-28920) | accept iff identical but top quals and `(fq & ~tq) == 0`; in a contract iff also `tq == fq` | `lifted = (row or cx_.byte_defn != nullptr) ? 0 : TQ_CONST`; accept iff identical && `(fq & ~tq & ~lifted) == 0`; in a contract iff also `((tq ^ fq) & ~lifted) == 0`. `row` = `skip_typerefs(tp)->kind == tk_array`. With lifted = 0 it is today byte for byte. Reword the contract text (28905: only volatile etc. reaches it) | rests on permission |
| C3 | `fn_pointer_conversion` (28986-29020) | only `compiler_generated`, equal depth: same quals accepted; `const` added accepted in code, refused in contract; `const` dropped refused (two texts) | equal depth and (compiler_generated, or written with `(tq ^ fq) == TQ_CONST` and C1): accept iff identical && `((tq ^ fq) & ~TQ_CONST) == 0`, code and contract. The 29006 and 29012 rejections become dead: remove. A written same-type cast stays refused (today's). `K ***`/below-top and `void *` keep the generic text | rests on permission; function type is compared by f_identical_types |
| C4 | `pointee_qualifiers_differ` (23271), used by `comparison` (23455) and `pointer_difference` (3317) | refuse a contract comparison/difference when any level's quals differ | at the first level compare `(qx ^ qy) & ~TQ_CONST` (row pointee: full set), deeper levels the full set; reword both texts ("qualified differently below the pointee, or by volatile") | equality only designates; a write needs `write` (0037 item 12 rows stand: T-C check.cpp) |
| C5 | `range_pointee_ok` (25008); callers `element_atom` via `offset_base_form` (24596 `pointee_const`), `spec_range_atom` (25129 `is_const`) | `owns` of a const pointee refused | delete the test; the two `is_const` computations and the parameter become dead: remove | owns asks `write` at the call |
| C6 | `spec_atom` member (24804-24835; set `const_member_owns_reported_`) and place (24871-24882) | `owns(p->x)` / `owns(*p)` through `const T *` refused | delete both | same |
| C7 | `spec_string_atom` (25455-25463) | `owns_string` over `const char *` refused | delete | same (a literal holds `write/(L+1)`) |
| C8 | `spec_block_atom` (39101), `invariant_block_atom` (39193) | `pointee_qualified` (const or volatile) refused | volatile only: new `pointee_volatile`; reword | owns_block asks write and the token |
| C9 | `read_marker` (7798-7814) | `owning`, `must_init`, `ref_to_uninit` param over const refused (`not_invalidating` accepted already) | condition `kind != not_invalidating && kind != owning && const` | owning asks write at the hand-over |
| C10 | `apply_function_markers` (8620) | `owning` or `ref_to_uninit` result over const/volatile refused | loop over {owning, uninit}: refuse `owning` on volatile, `ref_to_uninit` on const or volatile (stays: `reject_ref_to_uninit_const_result.c`); reword the owning text | an owned block is write + token |
| C11 | `read_variable_markers` (32301) | `owning` variable over const/volatile refused | volatile only; reword | same |
| C12 | `struct_info` member (50991) | `owning` member over const/volatile refused (51041 `ref_to_uninit` member: STAYS) | volatile only; reword | same |
| C13 | `allocation_view` (38676) | typed view cast to `const`/volatile pointee refused | volatile only; reword | heap block has no declared type (1507); write is the token holder's |
| C14 | `heap_call` (38903), free | `free` of a const/volatile pointee refused | volatile only; reword. Also covers C's implicit `free(cp)` (compiler-generated `void *` cast, IL probe conv.c line 13) | free demands write + token: no const object has a token |
| C15 | `literal_node_of` (5453-5512) | peels generated casts, decay, `&`, `+`, `[]`; a written cast is no site | also a WRITTEN cast that is const-only (C16) | the literal holds `write/(L+1)` |
| C16 | new `is_const_only_pointer_cast(n)` | - | `n` is `enk_operation`/`eok_cast`, one operand, both types pointers (no reference), C1 of the two pointees | never peels void, unsigned char, volatile, row, below-top, `eok_ref_cast` |
| C17 | `ro_site_key` (5562-5576) | peels `lvalue_adjust`, generated casts, folded address constant | in the loop also step through C16 (written); raise the guard 4 -> 8. IL: `(int *)K`, `(char *)"abc"`, `const_cast` are `ck_address` constants whose `expr` is a written `eok_cast` over the decay | rests on permission (`write/2`); unregistered stays refused |

Do NOT change `is_array_decay_constant` (21127), `is_string_literal_argument` (25803), `peel_generated_conversions`, `peel_place`, `heap_peel`, `peel_one_generated_cast`: global initializers and range/string atoms keep their "cast pointer" refusals (spec_range_atom 25071, spec_string_atom 25432).

## B. Sites that stay byte for byte (and why)

| F (line) | Reads | Why it stays |
|---|---|---|
| `signature_vtype` (723) | const struct by value | Part L (params). The same test also refuses a `const struct S` RESULT (probe s06): Part L must keep that or pin it |
| `vtype_object` / global readers (844, 881) | const fn pointer, const struct of static storage | sessions 2 |
| `const_array_gate` (950), `array_vtype` (1042), size operand (1445), `global_array_vtype` (1487) | const array objects | session 3 |
| seq-type detection (6134), `seq_vtype` (6173), `vtype` (6327-6456), `row_pointer_vtype` (773, 794) | volatile/atomic/restrict, or the header's seq type | no const decision |
| main parameters (6754-6798) | top const allowed | unchanged |
| `var_quals` (7282, 10344) | the definition's param quals | Part L |
| `judge_signature` (12858) | predicate param points to const | predicates: not lifted (text is accurate) |
| `read_nested_instance` (13358) | link pointee quals == nested predicate param's | compares IL types, no conversion; const link stays refused (fail closed) |
| `predicate_takes` (14009) | identical but top quals | a written `(struct node *)cp` now reaches it with the cast's type: the instance needs write (fold) |
| `address_argument_candidate` (14954) | const pointer local excluded | fail closed |
| quantifier/pure function params (15269) | const struct by value | Part L side |
| `application` (16253-16262) | only-adding cast is peeled, else the cast is read | after C2 the read cast is the identity |
| forall arguments (27785) with `forall_argument_type_ok` (27216) | only-adding | C's implicit const drop into a quantified function stays `forall_argument_mismatch` (fail closed; report, M8) |
| `encode_named_variable` (19505), `is_const_object` / `is_const_array_object` (19362) | object const | Part L / unchanged |
| `address_target` (19925) | global initializer: only-adding | unchanged: not a conversion of item 3; a const object there is refused earlier |
| `address_of` (34060), `address_target` (19848) | `&K` of a const scalar | G1 |
| `spec_atom` read-only block (24750) | atom on a `const` array | stays (1509); TEXT says "S15": reword to M8 |
| `byte_argument` (25375) | `const char *` for `void *` | pointee differs (void/char): stays |
| `byte_cast_operand` (27258), `byte_void_pointer` (37183), byte shape (37441) | contract cast quals == the void param's | unchanged |
| `pointer_conversion` byte branches (28765-28835, 28800) | byte-range definition: `void *` param converted once, const kept | unchanged; C2 keeps other conversions refused inside `cx_.byte_defn` |
| `pointer_conversion` below-pointee (28924-28940) | adds a qualifier below | unchanged (1508) |
| `fn_type_of` (29913) | `K const *` levels | G1 |
| `same_cell_quals` / `peel_fn_casts` (30198-30227) | peels only same-quals casts | unchanged: the rest reaches C3 |
| `array_literal_decay` (33231), `literal_address` (33424) | const compound literal | stays (1509) |
| `literal_decay` (5785) | char or const char | already accepts both |
| `pointee_qualified` (38160) | const or volatile | keep for 12858, ref_to_uninit (8620, 51041); add `pointee_volatile` for the rest |
| ghost local (40238), `lemma_vtype` (40486) | the variable's own quals | unchanged |
| `declaration()` (42325-42493), 44752, 48165 | const local/param objects | Part L (edg-backend) |
| `struct_info` (50940, 51071) | const member | Part M |
| `seq_class.cpp` 169, 260 | copy-constructor `const cls &`; `seq<const T>` | unrelated |

The driver has no const-dependent decision (`verify_main.cpp` suppresses front-end #546 only). [R]

## The advisor's open question
What a byte-range definition's body holds for a `const void *` parameter: what its contract's atom says. vlibc's header gives `reads_range` for every `const void *` (`include/vlibc/string.h` 80, 86): a read share. Today `owns_range((const char *)p, n)` is refused by C5's test, so it is never `write`; after C5 a contract (vlibc's header, or a user's bodiless one) may say `owns_range` over a `const void *`, and then a caller must hand over `write`, which no const object gives. Inside the body the launder `(char *)s` stays refused by C2's `byte_defn` guard. [R code, I lowering]
