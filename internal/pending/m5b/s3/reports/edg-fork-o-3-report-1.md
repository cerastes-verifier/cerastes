# edg-fork-o-3 report 1 (the fixes after the re-read)

**Outcome.** The four items are built and committed on `m5b-o3` (from `6cf63d29dd`, tip `088471cc57`, worktree clean, not
pushed, no trailer). No existing test's output changes [R]. One new hole found, **not fixed, needs your decision**: an
attribute on an elaborated type specifier in spec-only code or in a contract changes the layout of a real class, silently
(below). It exists on `tip2-bin` too [R].

## Commits
| commit | what | tests (parent -> new) [R] |
|---|---|---|
| `66716eed88` | finding 1: a using-declaration of a set with a spec-only function names no hidden friend | `GH-spec-only-using-friend` 8 (7 fail on tip2, all pass), `-ok` 5 (4 fail on tip2, all pass) |
| `6a5b659f4f` | finding 3: no friend function declaration in a class of spec-only code (9 lines, `class_decl.c`) | `GH-spec-only-friend` 5 (5 fail, pass), `-ok` 1 |
| `9b12fd6a67` | finding 2: no generic lambda in spec-only code proper (6 lines, `expr.c`); no existing `-ok` test expects one | `GH-spec-only-generic-lambda` 6 (6 fail, pass), `-ok` 1 |
| `088471cc57` | finding 4: `ext_intf.rst`, pending notes 27 to 29, the comment of finding 5 and two more in `attribute.c` | text only |

## Finding 1, what differs from the briefing's list
- Of t01b, t01c, t19, t20, t21 only **t01b and t21 are errors** now. t01c, t19 and t20 have a function `M::h(double)`
  beside the ghost, so the call selects it: accepted, and the value is the erased program's (and clang's, g++'s). They
  are in `-ok` or covered there. [R: `o3/cmp.py` on `q/`]
- Chain through a third namespace, inline namespace, block scope, `using ::k` at global scope, requires, SFINAE: the
  name error [R: the test's cases 3 to 8].
- **t22** ({ghost, friend, real}): on tip2 the ghost program gave 1 (as EDG's erased program); now it gives 2. clang++-21
  and g++ give 2 for the erased program; EDG's erased program still gives 1 (the upstream EDG bug of t18; not run on
  upstream main). So here ghost and EDG-erased differ, on purpose: ghost equals what another compiler compiles.
- The skip is `symbol_is_invisible_friend` (moved to `overload.h`), not "not visible to normal lookup": that also covers
  later-declared functions in late-scanned templates, and skipping those could leave the set empty.
- Lookup: with a ghost alone plus a tag, a name scan still finds only the ghost, so ADL cannot add a real function and
  escape the error [R: `o3/pr/adl1..3.cpp`, errors].

## Differentials [R]
- `o3/rnd.py` (the re-read's generator; prints the classes), seeds 1, 2, 3, 201, 202, 203, 1,000 each: **0 silent
  differences** except "ghost equals clang, EDG's erased differs" (1 to 4 per seed, the bug above). Ghost-only errors
  (about 10 per seed, `"h" is ambiguous`) are the same on tip2: false refusals, listed before.
- The re-read's 150 saved programs: tip2 48 DIFF, now 0.
- `o2/diff.py`, new seeds 771 and 772, 1,000 each: 0 DIFF, 0 crashes.
- `q/` probes still silent: t22 (above), y03 and z04 (listed). Its "other errors" (s10, t14, t15, t17) are as on tip2.

## Checks
- `m/ghdiff.py` tip2-bin against the new build, `cpfe` and `cpfe-cp` (259 files, 1,638 cases): only the new tests
  differ; the "not met" lines equal those of tip2's own run [R: `o3/ghdiff-*.txt`].
- The 6 new test files in the verifier's mode forced, `cpfe`: 0 FAIL. Their `-ok` files with `cpfe-cp` and code
  generation, not forced: 0 FAIL. Forced with `cpfe-cp`: **not run** (it rejects `--no_defer_parse_function_templates`).
- `GH-spec-only-empty-decl-c` fails its 3 cases under `sft2.py`/`ghdiff.py` on tip2 and now alike.
- **Not run:** `edgy` and recordings, `DO_IL_LOWERING` lines, non-`GH` tests, a documentation build, cerastes, an audit.

## NEW, open: attributes on an elaborated type specifier (your decision)
```
struct Y;
[[edg::r_ghost(void l(int q) { struct __attribute__((packed)) Y *p; })]];
struct Y { char c; int v; };          // sizeof(Y) is 5 with the ghost, 8 without it
```
No diagnostic, every mode [R: `o3/pr/el1..5.cpp`, `el10`]. Same through `sizeof(struct ... Y *)` in a ghost initializer,
a ghost function's parameter type, **a contract's argument** (`r_pre`), `::Y`, `aligned(64)`, and a friend class
declaration with the attribute (`fc3.cpp`). Only while the class is declared and not defined (after the definition the
attribute is ignored [R: `en2`]). `alignas` and `[[gnu::packed]]` are already errors there [R: `el8`, `el9`].
The front end does the same in ordinary code; clang does not [R: `el7`]. So it is EDG's behaviour reaching real code from
spec-only code, the same class as findings 2 to 4. Whether cerastes refuses it today: not checked.
**What I would do** [I, not built]: where `decl_spec.c` applies a tag's attributes (near 3768 and 6579) to a class or enum
already declared, the form error when `in_spec_only_code()` (covers attribute arguments); about 15 lines and one test.
Until then it is listed in `ext_intf.rst` (third bullet of "not refused").

## Files (under `build/m5b/s3`)
`edg-fork-o-3-state.md`, `o3/upstream-section.md`, `o3/{cmp,rnd,files}.py`, `o3/pr/`, `o3/bin-final`. Past 300k tokens:
no (not measured exactly; near 250k [I]). Processes: none running.
