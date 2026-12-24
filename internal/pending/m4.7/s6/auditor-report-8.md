# Re-read S3 (questions 823 and 827, `refs/tmp/m4.7-s6-c823` = 61a513a264): PASS

**Verdict: PASS, no blocking item.** I went through `output_listed` as it stands. For every (output, local) pair it accepts, each address in the local that a defined program can hold as the output's type makes the emitted cover true. I found no pair for which it does not. There is one should-fix item, a page sentence that claims more than the code gives.

- **Binaries:** `frozen/s4` (sha afd7f756…), 03:56Z to 04:07Z.
- **Marks:** [R] = run or read by me; [I] = inferred.
- **Report file:** none written; my role bars writing in the tree, so this text is the whole report.
- **Probes:** `/tmp/claude-1000/s/623121422651/scratchpad/s3/`: `acc/`, `rej/` and `d/` hold the programs, `sil/` and `dsil/` the prover logs, `gen.py` and `gen2.py` the generators. Copy them if you want them.

## The accepted pairs, class by class
Code: `$S/s4-wt/src/vir/vir.cpp:4093-4160`; the cover is `cov_of`, `src/vir/lower.cpp:12783`. The atom must be `owns`, `reads` or `live`, and its operand must be the `Result` node itself. That excludes any member step, load or cast, and the pointee may not be an array. VIR scalars are `bool`, integers (characters, enumerations, function pointers and `__int128` included) and pointers.

| Local | Output | Emitted cover [R] | Why it is complete [I] |
|---|---|---|---|
| scalar `T` | `T *`, `owns`/`reads` | `loc(GB_s, 0) == res` | an object of type `T` fits in `s` only at offset 0 |
| structure with one scalar leaf, any nesting | its own type, `owns`/`reads` | `loc(GB_s, 0) == res` | the same |
| either of the two | its own type, `live` | `lvloc(block_of(&s)) == lvloc(block_of(res))` | the same address, compared by block |
| structure whose leaves all have type `T`, no array | `T *`, `owns`/`reads` | `res == leaf_0 \|\| … \|\| res == leaf_n`, one term per leaf, nested ones included | one type, size equals alignment, no padding, so every aligned address is a leaf |

- **No fact excludes a listed address [R].** I read the unconditional facts beside the cover (`offset_of(res) < len(block_of(res))`, `len(member(res, 0)) == 1`, value ranges). They hold for each listed address.
- **What would break the layout argument is refused [R]:** `_Alignas`, `aligned`, `may_alias`, `packed`, `#pragma pack`, bit-fields, anonymous members, unions, `_BitInt`, `double`, `_Atomic`, `volatile`, thread-local, empty members.
- **Types that VIR reads as one** (`long`/`long long`, `char`/`signed char`) have one size, so the argument holds for them [I; `long`/`long long` cover read].

**Prover runs [R]:** 52 programs over these classes, each with a `check` that is false if the result is the local.
- They cover 7 scalar types with 3 atom kinds, one-leaf structures at nesting depths 0 and 2, all 7 leaves of a three-level structure, two pointer leaves, three `fnptr_ext` forms, and two C++20 `extern "C"` forms.
- All 52 report `check`; none verifies.

**Combinations, also reported as they should be [R]:**
- `get` called inside the owner of the local
- `get` with an owned parameter
- one local under two types (`int *` and `struct one *`)
- a leaf handed out and the whole structure returned
- two `static` locals
- a dispatcher with an implementer beside `fnptr_ext`
- `owns(*r) && live(r)`, and `f ? owns(*r) : reads(*r)`
- `const int *` with `reads`

**Two outputs in one contract [R]:**
- `owns(r->a) && owns(r->b)` is refused by item 19.
- `owns(*r) && owns(r->k)` is refused as overlapping places (decision 0043 item 9).

**Array locals [R].** `static int s[2]`, `static struct one s[2]` and an array member, each handed out by element, are not refused by (C). They fail in the owner instead (`permission: returns *r without holding it`), so they fail closed.

**Earlier holes [R].** `h1b`, `b3`, `b4`, `b5`, `b7`, `b8`, `b9`, `b13` and `c2` are all refused now. The control `b6` is still accepted by the encoder.

## Blocking
None.

## Should fix
1. **`doc/modules/ROOT/pages/verifying.adoc:1718-1720` claims more than the code gives.** It says that a `static` local "whose address this file hands out" is rejected unless cerastes can list every address. The code does this only where the address is handed out **with a permission**.
   - `d/d04_noperm_hand.c`: `struct pair *where(void)` with only `ensures(r, r != NULL)` has `static struct pair s; struct pair *g = get(); s.a = 3; g->a = 5; CERASTES_CHECK(s.a == 3); return &s;`.
   - [R] cerastes: `verified`, rc 0. With `x/other.c`, whose `get` returns the pointer it kept from an earlier `where()`, gcc-16 and clang-21 print `s.a = 5`, with no diagnostic under `-Wall -Wextra`.
   - It is not a regression: the Viper is identical on `frozen/base` [R].
   - I do not count it as a fourth hole. Record item 8 decides it: beside a local nobody hands out, the caller "may conclude that `r` is not that local". The other `get` promises a permission it was never given.
   - Proposed wording: "A `static` local that this file hands out with a permission (`cerastes_owns(*r)`, `cerastes_reads(*r)`, `cerastes_live(r)`) is not left to that trust …", plus one sentence that an address returned without a permission still is.
   - If the owner wants that program refused too, it is a new question about "handed out", not about this diff.

## Notes
1. **One message is untrue for a one-element array.** For `struct arr { int v[1]; }` beside `struct arr *` it says "may be another address inside the local" (`src/backend/encode.cpp:20588`), but there is no other address. The refusal itself is fail-closed.
2. **`memory.adoc:1779` reads as if `live` were accepted for the leaf type.** `cerastes_live(r)` on an `int *` beside a one-`int` or two-`int` structure is refused [R]. This is an over-refusal the page does not mention.
3. **The array-pointee test in `on_the_result_itself` has no test that kills it.** il-analyst-d says so (I did not rerun his mutants). I confirmed that a pointer-to-array result is refused earlier, as `unsupported_type`, so it is only a backstop.
4. **`check.cpp` recomputes the refusal through the same helper.** An error in `output_listed` would therefore pass both. This is the existing design.

## Nothing accepted before is lost [R]
`s4/steps.txt` ends with ALL.
- **Viper:** 15460 files on both sides. `s4/vpr` and `s3/vpr` differ only in `MANIFEST` and `.regen.lock`.
- **Self-test files:** no difference. The log says 5179 lowering and 1593 rejection cases, 0 problems, which equals both pins in `check.sh`.
- **Rejections:** 14 lines are new (the seven `member_place` tests in two modes) and 2 are gone (the dropped `same_type_later_member_place.c`). Every new line is at the line its `expect:` names.
- **Rejection texts:** 5864 common files, 0 differ after path normalisation.
- **Invariants:** the diff adds no inhale, assume or axiom and leaves `lower.cpp` alone. No `expect:` line changes; the four edited tests change only their `Pins:` line.

## Messages and pages
- The wordings I read across the refused probes are true, apart from note 1.
- `verifying.adoc` names question 824's gap with its way out. Apart from should-fix 1, I found no other claim in the two changed passages that goes beyond the code.

## Not done
- **Tests:** I did not run the new tests through `run_tests.py`. For the refused ones I compared the rejection record. For the verified ones I rely on the Viper being identical to `s3`, plus `run-s3.log` (60 passed, 0 failed), which I read only.
- **Other checks:** no mutants, no lints, no `check.sh`.
- **arm64:** size equals alignment is not checked there.

**Runs:** 67 prover runs through `memrun`, at most 3 at a time. No process of mine is left. One of my commands contained a `cd /`, against your rule; it was my own shell only, and nothing was written from there.

