# test-mutator-b report 1 (M4.7 session 3): step 1, the tests of question 736

## Outcome
21 files written in the tree. `--check-headers` 21/21, and the whole tree 11433/11433 [R]. **No verifier (Silicon) run: every
verdict below except the rejections is still unchecked** (step 2).

No-Silicon hook [R] (binary sha256 33ef09a6 was replaced mid-run and discarded; the runs that count used the copy taken
after the last build, plus `frozen/head/cerastes`):
- the 15 reject runs: the new binary gives exactly one `cerastes-unsupported_declaration` at the expected line; HEAD
  accepts all 15 as far as Viper (exit 3), so each rejection is this rule's;
- the positives and `_checked` twins: Viper and `.map` byte-identical on HEAD and new (24 compared, plus the `one_tag`
  pair after its rewrite). That is expected: the rule changes refusals only, so these pin the new test's conjuncts
  against over-refusal and mutants, not against HEAD.
- gcc-16 and clang-21 `-Wall -Wextra -Werror -U__CERASTES__`: all files compile in their modes.

## Files (tests/memory/, all `static_local_ext_*tagless*`)
Refused (`negative/static_local_ext_reject_tagless_*`): `direct.c` (the finding), `member.c`, `element.c`, `loaded.c`
(`owns(**r)`), `unsigned.c`, `nested.c` (member types compared recursively), `extern_c.cpp`, `namespaces.cpp`
(two `struct P`, C++ linkage), `cycle.cpp` (two `struct P { P* next; int v; }`: the pairs-already-met path).

Must verify, each with `negative/<same name>_checked.c` (`error check`):
| `static_local_ext_tagless_*` | conjunct it holds | the twin's wrong check |
|---|---|---|
| `other_name` | member name | `a->w == 0` (claims the result is `s`) |
| `other_width` | member type | `a->v == 0` |
| `other_count` | number of members | `a->v == 0` |
| `one_tag` (c23, `c-only`) | tagged against untagged | `s`'s value known across `get` |
| `two_tags` | both tagged, tags differ | `a->v == 0` |
| `not_handed_out` | nobody hands `s` out | `a->v == 0` |

Beyond the briefing's list: `nested`, `cycle`, `other_count`, `two_tags` (one per conjunct of `same_struct_for_output`).

## One thing that differs from the obvious form [R: src/vir/vir.cpp, same_struct_for_output]
`one_tag` names the untagged structure `P` by typedef beside `struct P`. With two different names the tag comparison
alone separates them, so dropping `a.untagged != b.untagged` would survive; with one name only that conjunct does.
C++ makes that pair ill-formed, hence c23 only.

## For the orchestrator
- A nested unnamed struct member (`typedef struct { struct { int v; } in; } A;`) is refused in C++ for another reason
  (M7, "a struct defined inside a class"), so `nested.c` names the inner types at file scope. Nothing to decide.
- Step 2 is about 22 Silicon runs (positives and twins) and 15 rejections.

Generator (rewrites the 21 files): `build/m4.7/s3/test-mutator-b/gen.py`; hook script and outputs beside it. No process left.
