# il-analyst-d report 1: question 827 (only the result itself is listed), 03:57Z

## Outcome
Done, no STOP. An output at a member place or with an array pointee now refuses the handed-out local; b3, b4, b5, b7, b13, c2, p01, p02, p03d, p03h, b12 (and b8, b9) are refused; b6 and w1 are as they were. No accepted program of the suite changes its Viper.
One departure from the briefing: the message for a member place is the FIRST wording ("that may be the local or a part of it"), not the third. See "Message".

Patches (all paths under build/m4.7/s6):
- `part-s823b.patch`: the whole diff of D against its base 34aafc47aa (823 + 827), src and internal/encoding.md. [R dry run on W] src applies with offsets; the encoding.md hunk fails: use `il-analyst-d/part-s823b-encoding-U0.patch` (applies).
- `part-s827-on-c823.patch`: 827 alone over e54fb5f203 (refs/tmp/m4.7-s6-c823). [R dry run] applies.

## Code [R]
- `src/vir/vir.cpp`: new `on_the_result_itself(atom)` (:4110): kind is Owns, Reads or Live; `atom.a->kind == Expr::Kind::Result` (that one test is "root is the result, no member step, no load"); pointee not an array, tested before `atom_pointee`. `output_listed` asks it first, for both cases. `static_handed_out`, `implicit_cover`, the lowering: unchanged.
- `static_output_address_unlisted` returns false unless `on_the_result_itself`.
- `src/backend/encode.cpp`: comment; the first wording cites item 19 where the atom is at a member place (member step, no load). Other item numbers unchanged.
- `vir.h` comments; `internal/encoding.md` bullet ("with one type every address is a leaf the cover lists" now said for the result itself only).
- `selftest_cases80.inc`: +3 rc: `fnptr_rej_decl_unclear_leaf_member_place`, `_leaf_member_array`, `_leaf_member_fn_type`. 823's `_whole_member_place` stays.

## Message
The third wording says "what it hands back may be ANOTHER address inside the local". For a member place beside a local with one address (p02: `static int s`, `owns(r->in)`; also p01, p03d, p03h, c2) there is no other address: the only one is the local's own. So it is not true there, and I did not use it. The first wording, "gives `owns` of type `int` that may be the local or a part of it, which no condition of this version says (... item 19)", is true in every case. Where no part of the local has the type, the second wording stands, as before.
Only committed text that changes: `negative/static_local_ext_same_type_later_member_place.c` (823's), third -> first, same category and line.
To have the third wording instead: drop the early return in `static_output_address_unlisted` and the item-19 lines in encode.cpp.

## The whole list: no address is left out [R where marked, else I]
Listed now: owns/reads/live on `r` itself, T = pointee of r, no array.
1. T = type of s, s has one address. An object of type T is as large as s, so inside s it can start at offset 0 only; no alignment premise is needed. An interior pointer value or one past the end holds no T object, so an atom on it is a broken contract ([R] the emitted ensures requires `offset_of(res) < len(block_of(res))`, il-analyst-d/probe/live1.c.vpr). `live` is wider still: its cover compares blocks, `lvloc(block_of(GB_s)) == lvloc(block_of(res))` ([R] same file, f_get).
2. T = the type of every scalar leaf, none in an array. With one leaf type, nested or not, the leaves lie at i * sizeof(T) and there is no padding ([R] probe/layout.c: asserts for bool, the char types, short to long long, __int128 both, two enums, void *, int **, a function pointer; gcc, clang, gcc-16, clang-21; control fails). Since alignof(T) == sizeof(T), the aligned offsets are exactly the leaves' addresses. Offset 0 as a T * is the first leaf's address, the same value. One past the end holds no object. What would break the layout (bit-field, union, base, empty member, attribute, packing) is refused ([R] audit probes p10 to p11, p15, p16 refused in this run; attributes: il-analyst-c's al1 to al7).
The scalars VIR has are Bool, Int (integers, characters, enumerations, function pointers, __int128) and Ptr. So: no, there is none.
Premises: the other function meets its contract and has defined behaviour; sizeof == alignof on the targets (x86-64 checked; arm64 [I]).

## Proofs [R]
- On D (c821 base): self-test 5177 lowering / 1590 rejection (was 5177 / 1587), 0 problems.
- s3 was built from a newer base (Parts A, T), so I also built e54fb5f203 + 827 in `il-analyst-d/c827` (a `git archive` export, no worktree):
  - self-test 5179 / 1593 (s3: 5179 / 1590); all 10358 files identical to `s3/st`;
  - full regeneration, EVERY file (not only those with a `static`): 15460 .vpr + maps identical to `s3/vpr`, 0 missing;
  - `rejections.py`: record identical to `s3/rejections.txt`; raw texts: 5866 files, 2 differ (the one test above, two modes), header line set aside.
- Audit probes, s3 binary against c827, encoder only (`il-analyst-d/pr.py`): accepted -> refused: b3, b4, b5, b7, b8, b9, b11, b12 (c23), b13, c2, c3 (c23), p01, p02, p03d, p03f, p03h. b11, c3, p03f are member-place programs of the same kind. b7/b12/c3 in c++20 were refused before and after (struct inside a class). Every accepted one that stays has identical Viper (b6, w1, p05, p07, p08, p09, p13, p14, p17, p18, p20).
- b6 and w1 through Silicon (memrun, 2): b6 `check` may not hold at :21; w1 verified.
- Mutants (self-test): Result-kind test dropped: `_member_place` and `_fn_type` fail (the array test still refuses `_member_array`); both dropped: all 3 fail; array test alone dropped: nothing fails. It cannot: a pointer-to-array result is refused by the encoder ([R] probe/parr2.c, unsupported_type) and by check.cpp (decision 0064 item 13). It is a backstop.
- `format.sh --check`: conforms. Not run: run_tests.py, the lints, check.sh.

## For others
- check.sh's rejection pin: +3 for this (orchestrator's file).
- test-mutator: must-fail tests for b4 (leaf member place), b3 (array member), b5 (function type), and p01 or p02 (whole type at a member place) are not written (not my files).
- Binaries for a re-read: `il-analyst-d/c827/build/{cerastes,cerastes-fe,cerastes-vir-selftest}` (its include/ is compiled in: keep the directory). D (`s3-dev`) holds 823 + 827, built.
- No process of mine is running.
