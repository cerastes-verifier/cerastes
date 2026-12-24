# il-analyst-c report 1: question 823 (the whole-object case of (C) asks for one address)

## Outcome
Done. No STOP: no existing test, self-test case or doc example changes its outcome, except the two that this commit owns. h1, h1b, h1k, n08, n25 are refused. Patch: `build/m4.7/s6/part-s823.patch` (against c821, sha256 ee06174d...; src/vir/{vir.cpp,vir.h,check.cpp}, src/backend/encode.cpp, src/viper/selftest_cases80.inc, internal/encoding.md). $W not edited.

## Apply to W
[R: `patch -p1 --dry-run`] All hunks apply to today's W (encode.cpp and check.cpp with offsets) except `internal/encoding.md`: the bullet before mine was edited in W, so the context fails. Use `il-analyst-c/part-s823-encoding-U0.patch` for that file (dry run: applies).

## Code [R]
- `vir.cpp`: new `has_one_address` (positive: Bool/Int/Ptr, or a structure whose `struct_object_leaves` is one scalar leaf, no array). `output_listed`, `Cover::Same`/`Live`: `s.type == t && has_one_address(s.type)`. `cov_of`, `static_handed_out`, (A), (B) untouched.
- Messages: new `static_output_address_unlisted(f, s)` (vir.h), asked first in `refuse_handed_out_static`: (iii) "...gives `owns` of type `T`: what it hands back may be another address inside the local, taken through a `void *`, which no condition of this version says (... item 19)". True when the cover lists the atom's type (the local's own, or a scalar leaf's) and the atom is not listed. (i) item 8 and (ii) item 19 are unchanged. A loaded atom and `live` of a leaf's type stay (i).
- `check.cpp` message now says "an address inside the local" (keeps "no cover lists"). Comments and the encoding.md bullet.

## Self-test cases (selftest_cases80.inc, helper `sel_whole_listed`)
- lc: `fnptr_decl_handed_whole_scalar`, `_whole_one_leaf`, `_whole_one_leaf_nested` (each: the result may be `s`, the `check` fails).
- rc: `fnptr_rej_decl_unclear_whole_two_leaves`, `_two_leaves_live`, `_member_place`, `_fn_type`.
- Counts against c821: lowering 5174 -> 5177, rejection 1583 -> 1587 (`VIR_CASES_MIN` and the rejection pin in check.sh are not mine: +3 and +4).

## Evidence [R]
- Build ok; self-test 5177 / 1587, 0 problems. The 3 lc cases run by Silicon (memrun, 2 at a time): one error each, `assert` at L81, L80, L80, as their `expect:` lines say.
- Mutant (`has_one_address` removed): exactly the 4 new rc cases fail.
- Differential (`il-analyst-c/proof823.sh`): frozen/s2 over s2-wt against D's build.
  - Self-test: only the 3 new lc pairs are new; all other files identical.
  - Regeneration of EVERY file (not only those with a `static`): 30652 common files identical, 0 differ. Only missing: `static_local_ext_same_type_struct.c` and `negative/..._struct_value.c`, c23 and c++20 (`cmp823.out`).
  - `rejections.py`: record identical. Raw texts, 5830 runs: all exit 2 as before, 10 differ (`txt823.out`), wording only (item 8 -> (iii) item 19), same line and category: `leaf_nested_mixed`, `leaf_other_leaf_void`, `leaf_pointer_int`, `reject_enum_member`, `reject_leaf_and_array`, two modes each.
- Probes through the encoder, no Silicon (`il-analyst-c/probe/`): h1, h1b, h1k, n08, n25, n03 (`live`) refused with (iii); n07 (by-value result member) with (i); one leaf, nested one leaf, `int`, `int *`, enum accepted; two leaves, nested + one, `int a[1]` refused. n40 is still refused (point 2).

## The premise (size = alignment of every supported scalar)
- [R] Holds on x86-64 Linux: `_Static_assert(sizeof(T) == _Alignof(T))` passes for `_Bool`, the char types, `short` to `long long` and unsigned, `__int128` both, `wchar_t`, `char16_t`, `char32_t`, enums (default, `: unsigned char`, `: long long`), `void *`, `int *`, `int **`, a function pointer (`probe/sa.c`; control `ctl.c` fails).
- [R] No accepted program changes an alignment: `aligned` (typedef, member, struct), `_Alignas` (member, `static` local), C++ `alignas` are `unsupported_attribute`; `_BitInt(24)` is `unsupported_type` (`probe/al1..al7`). Packed layouts: refused in `struct_info` (encode.cpp ~47450, ~47565; read, not run).
- [I] arm64 macOS: not run; LP64 gives the same.
- Where read: no code of rule (C) reads a size or an alignment. The encoder reads `a_type.size` for an integer's width (encode.cpp ~6346) and `alignment` for packing. The refusal does not depend on the premise; only the record's argument that nothing narrower closes the hole does.
- **Wording in record item 19** ("a second leaf always lies at an offset that is aligned for the structure's first"): for `struct { char c; char d; int k; }` the second leaf `d` is at offset 1, not aligned for the structure (align 4); `k` at 4 is [R: `probe/off.c`]. It is true of the first leaf's type only. Suggested: "some later leaf always lies at an offset aligned for the structure".

## For others
- test-mutator: `static_local_ext_same_type_struct.c` and `negative/..._struct_value.c` are now rejected at L21 `cerastes-unsupported_declaration` in c23 and c++20 [R]. A one-member `struct point` gives the accepted form (my probe `acc_one`).
- Optional: the `Pins:` lines of `reject_enum_member` and `reject_leaf_and_array` cite item 8; their message now cites item 19.
- `memory.adoc` ("Two types are accepted: the local's own") is now false for a structure with two members or more (advisor Q1's sentence).

## Not done
No `run_tests.py`, no lint of the tree (only `lint_viper.py` on the 3 new files: clean), no doc change. Point 2 not started.
