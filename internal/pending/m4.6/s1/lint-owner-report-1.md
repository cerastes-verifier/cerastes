# lint-owner report 1 (M4.6 session 1, Step 0): what record 0075 item 18 changes in the lint

Written 2026-12-15 ~22:40 UTC. Read-only: no file of `scripts/` was edited, no `java` started, no test suite run beyond
`test_lint_viper.py GlobalsTests MemoryModelTests SequenceTests` (123 tests OK, 2.5 s, [R]). Claims: [R] read in code or
output I produced (file:line, or the probe in `build/m4.6/s1/lint-owner/`), [I] inferred. Probes ran the text rules only
(`lv.TOKEN_CHECK = False`: `build/tools/viper-tokens.jar` exists but `third_party/silicon` is not there yet), on
`build/m4.6/s1/s61/emit/rng_schar.vpr` and `up.vpr` (the il-analyst's character fixtures) edited in memory; helper
`build/m4.6/s1/lint-owner/h.py`, probes `p1.py` to `p8.py`.

## 0. Outcome (read this first)

1. **Part A needs no lint change** [R]: the two S61 character fixtures (`rng_schar.vpr`, a `signed char` range atom and
   loop; `up.vpr`, `alloc_arr_schar`, per-element stores, a `pure` function over `char`) lint clean under every text rule.
   `VIEW_INT_RANGES` already holds `schar` and `uchar` (`lint_viper.py:4390`), `leaf_value` checks a listed `v_schar`
   against `-128..127` (`:1484`). Part A's proofs are the two commands of §1; I expect 0 refused [I], to be measured.
2. **`exists` is refused today only by the token table** [R]: `scripts/viper_tokens/allowed.txt` has no `kw exists`, and
   `token_check.check_records` on a leaf `kw exists` answers "the keyword `exists` is not in the allow-list". **No text
   rule of `lint_viper.py` refuses it**: `assert exists k: Int :: true`, `requires exists k: Int :: false` on a method with
   a body, `ensures exists ...` on a bodied method, all lint clean at text level (probes `p2.py`, `p8.py`). So adding
   `kw exists` to `allowed.txt` alone would admit `exists` in every position the text rules do not look at. Item 18's
   "the only place an `exists` is admitted" therefore needs **a new text rule (G): the word `exists` stands on no line
   outside the fixed block's lines** (the block is blanked, so the rule is "any `exists` left in the code view is
   refused"), beside the table entry. Tokenization agrees with Silicon's by 0067 item 17 (c), so a word pattern is sound.
3. **A second fixed block does not fit `masked_source` as it is** [R]: `seq_block` returns one `(first, last)` mask and
   `masked_source` blanks that one range (`:16888`, `:16930`; three call sites `:17948`, `:17976`, `:18060`). `str_fz` needs
   the same mechanism for a list of blocks (§4, B1).
4. **New finding: `application.precondition` is not a map id today** [R] (`MAP_ERROR_IDS` drops it, `:375-378`;
   `test_lint_viper.py:424-431` pins that; `:629-633` pins that a `requires` line never has it). The plan's item 6 (iii)
   ("the buffer passed as a string is not shown to hold a terminator", category `out-of-bounds`, at the call) and S2a+'s
   own twin ("Precondition of function fz might not hold") are exactly that Silicon error, found at the line that applies
   `str_fz`. The driver already reads the text (`src/driver/silicon_output.cpp:24`, `scripts/run_tests.py:1002`). So item 18
   hides **one more admission**: the id on exactly the line that binds the ghost length (rule B4). The orchestrator and the
   il-analyst must say where the encoder puts that entry; if it is on an `assert` row instead, B4 changes shape.
5. **A plan gap: Part H needs lint work and the plan assigns the lint-owner to B, C and M only** [R]. The counted-block
   view pin refuses a character element on purpose (`ARRAY_VIEW_SUFFIXES = short ushort int uint long ulong`, `:4768`,
   refusal `:4856`, pinned by `test_lint_viper.py:21029-21038` "a character type is M4.6's"), and it reads `malloc` and
   `free` only (`array_view_candidate`, `:4794`): a **counted `calloc` view with the zero line has no rule at all**
   (item 16). Part H (session 5) must change `array_view_problem`, `ARRAY_VIEW_TYPE_NAMES` (`:4772`) and those tests.
   Please assign it (the session-5 lint-owner) or tell me to leave it to the test-mutator.
6. **A correction to the machine-share text** [R]: the lint does not start "ONE JVM". `token_check.check_files` shards the
   files over `jobs` JVMs, `jobs = $CERASTES_JOBS or os.cpu_count()` (`scripts/viper_tokens/token_check.py:386-388`,
   `SHARD_MIN = 200`), so a directory of 10,000 files starts up to 16. **Every lint command in this session must be run
   with `CERASTES_JOBS=1`** (my share is 1); `internal/handoff.md:85` and the briefings say "one JVM" and are wrong for
   a directory. (Cost: `check.sh` says about one minute at 8 jobs, so about eight minutes at 1 [I].)
7. **Two questions for record 0075** (§6, Q1 and Q2): the string block's text depends on the element's cell field
   (`v_schar` or `v_uchar`), so "one fixed `str_fz` block" is two blocks or `unsigned char` strings are refused; and the
   declaration form of `LIT_<k>`.

## 1. The two lint commands ("both lint commands 0 refused")

`scripts/check.sh` runs exactly two (`:101-103`, `:122`), and `test_viper_tokens.py:122-129` pins their text:

```
python3 scripts/lint_viper.py                          # build/vpr: what run_tests.py kept
python3 scripts/lint_viper.py build/vir-selftest/*.vpr # the VIR self-test's output
```

A proof of a part points both at private directories (as M4.5f3 did, e.g. `build/m4.5f3/s3/g1/run2/vpr` and
`.../selftest/*.vpr`; lint-owner-report-2 of that session, quoted in `internal/pending/m4.5f3/s3/reports/`). Part A's:

```
python3 scripts/regen_vpr.py --out build/m4.6/s1/<x>/vpr -j <n>           # edg-backend; writes <x>/vpr/MANIFEST
mkdir -p build/m4.6/s1/<x>/selftest && build/cerastes-vir-selftest build/m4.6/s1/<x>/selftest
CERASTES_JOBS=1 python3 scripts/lint_viper.py build/m4.6/s1/<x>/vpr
CERASTES_JOBS=1 python3 scripts/lint_viper.py build/m4.6/s1/<x>/selftest/*.vpr
CERASTES_TOKEN_CORPUS=build/m4.6/s1/<x>/vpr:build/m4.6/s1/<x>/selftest CERASTES_JOBS=1 \
    python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table   # check.sh's "token table" step
```

The directory form needs the MANIFEST that `regen_vpr.py` writes (`lint_directory`, `:18582`). Pass/fail is the last line
`lint_viper: N files clean` (exit 0) or `N problems in M files` (exit 1) [R]. The corpus test fails for a token the
table lacks and for a table entry the corpus never uses (`test_viper_tokens.py:579-591`): **`kw exists` must enter in the
same commit as the first regenerated program that prints `str_fz`** (Commit 2), never before. The briefing's other
commands (`lint_viper.py <dir>` over the baseline `build/m4.6/s1/base`) are the same tool.

## 2. Every lint case and rule item 18 changes

Columns: where, what it asserts today [R], what item 18 makes it assert. "keeps" = verdict unchanged, listed because it is
the guard of a new rule.

### 2.1 `exists`

| where | today | after item 18 |
|---|---|---|
| `scripts/viper_tokens/allowed.txt` (42 `kw`, 32 `sym`; no `exists`) | `exists` is a keyword leaf outside the table: refused everywhere, by the token check only | `kw exists` is entry 43. Text rule B2 confines it. |
| `test_viper_tokens.py:549-554` | pins the counts `(42, 32)` | `(43, 32)`; the never-allowed list (`:556-561`) does not name `exists`: keep it off the list, add a test that the entry's removal refuses the block (as `SequenceTokenTests.refused_without`, `:617-640`) |
| `test_viper_tokens.py:579-591` (corpus) | a table entry nothing uses fails | `exists` is used only once a regenerated program prints the block |
| `lint_viper.py` text rules | none refuses `exists`; four spots refuse it only on their own line kind: `PRED_BINDER_RE` (`:5093`, a binder on a line that names a predicate), `:5884`, `PF_FORBIDDEN` value rule (`:8199`), `OFFSET_K_FORBIDDEN_RE` (`:11841`) | B2: refused on every line outside the blanked block; these four keep their own messages |
| `test_lint_viper.py:22208` | `exists` row on a predicate line refused "a `let` or a quantifier on a line that names a predicate" | keeps |
| `test_lint_viper.py:2340` | a mutant `forall` to `exists` of the axiom `loc_nonnull` is refused (axiom text) | keeps |
| `wildcard` (`:2647`, refusal `:2730-2733`; `GhostAmountTests.test_wildcard_is_refused`, `:2784`) | `wildcard` is refused anywhere but 0061's marked row, `pf_`/`pg_` getter lines (`pg_wildcard_rows`, `:8463`), form Min | `str_fz`'s three `requires`/`ensures` use `wildcard` and `exists`: they are inside the blanked block, so no rule change (and no new `wildcard` admission); the test keeps |

### 2.2 The prelude block and a second one

| where | today | after |
|---|---|---|
| `SQ_PRELUDE_TEXT`, `SQ_PRELUDE_LINES` (`:16832`, `:16873`) | the eight `sq_` functions, byte for byte (no comment, no blank line, one trailing-space-free line each) | unchanged; the model for `STR_FZ_*` |
| `seq_block` (`:16888`) | the declarations from the FIRST `sq_` one on must equal the text; a copy, a variant, a `sq_` method/predicate/field/domain/axiom outside, an application with no block: refused; the range is blanked "even when refused" | generalize to a list of fixed blocks (B1); the `sq_` behaviour byte-identical |
| `masked_source` (`:16930`; callers `:17948`, `:17976`, `:18060`) | returns `(src, decls, problems, has_block)` for ONE mask | returns every block's mask; callers read `has_block` per block (`seq_lines` rule at `:18064` uses the sequence block only) |
| `SequenceTests` (`test_lint_viper.py:27923-28150`) | the battery: first difference per line (`:28013`), token edits (`:28033`), added clauses/second copy/ninth function (`:28062`), exemption (`:28082`), map entry on the block (`:28088`), position does not matter (`:28095`), names outside (`:28103`), in a domain (`:28131`), no block (`:28137`) | keeps; `StringFzTests` copies its structure (§4) |
| `lint_inert_functions` (`:15504`), `lint_prelude_closure` (`:15545`), `lint_prelude_decreases` (`:15582`) | a top-level function that is no prelude function applies only prelude functions; the prelude has no cycle; an empty `decreases` on a prelude function only beside a `pf_`/`pg_` | blind to the block (blanked), so unchanged. NOTE `str_fz` is recursive and has a measure `decreases hi - i`: only blanking keeps these rules and the "no `decreases` without a map entry" rule quiet |
| probe `p2.py`: `str_fz` pasted at the end of a file without blanking | 11 problems (`function str_fz` "neither a prelude function nor pf_", `wildcard`, two `forall` outside the shapes, no map entry for 5 lines) | 0 once the block equals its fixed text |

### 2.3 `program_start`, `GB_`, the facts row, the entry (all in `_lint_globals_rows`, `:2364-2631`)

| where | today | after |
|---|---|---|
| `GB_DECL_RE` (`:1317`), `lint_globals` loop `:2371-2384`; tests `:3284-3299` | `unique` only as `unique function GB_<name>(): Block` inside `domain Block`, once; a `GB_` function that is not unique refused | keeps. `unique function LIT_<k>` stays refused (test `:3289` pattern): distinctness of literals is exactly what item 8 must not say |
| `:2385-2390` `if not gbs` + `test_lint_viper.py:3432` | a `program_start` in a program with no `unique function GB_...` is refused; with no `GB_` the globals rules return `(False, None)`, so no facts rule at all | **changes**: a program with literal blocks (item 8) or an entry with parameters (item 17) has a `program_start` and no `GB_`; "has globals" becomes "has `GB_`, `LIT_` or an entry with parameters". The test keeps its verdict only for a file with none of the three |
| `want_head = "method program_start()"` (`:2397`), `:2399-2401`; test `:3422-3430` ("`returns (r: Int)`" refused, extra `requires`, a body) | the head is exactly that text; the tag; clauses are `ensures` rows and a final `decreases _`; bodyless | a head with the entry's two formals when (and only when) the entry has parameters (item 17); the rest keeps; "a head that has parameters but whose entry has none" is refused |
| the row grammar `:2536-2541` (`acc(loc(GB_g(),0).v_T)&&acc(...d_T)&&...d_T&&<value>&&acc(lvloc(GB_g()).lv)`), `array_global_group` `:1647`ff (every `acc(...)` carries NO amount: `mv` is `acc\(<cell>.v_t\)`) | **an amount on a `program_start` row is refused by construction** (positive identification: `acc(x)` is the only shape) | read-only `GB_` (item 11) rows at exactly `write / 2` on value, flag and liveness; literal-block rows at `write / (L + 1)`: new row grammars (C2, C3) |
| `leaf_value` (`:1475`) / array group value rows (`:1715-1760`) | listed values `loc(GB, i).v_t == c`, in order from 0, each in the type's range (`schar -128..127`, `uchar 0..255`, `:1484`), then a zero rest or an unknown range; a global is held once (`:2446-2547` "a second row for g") | the read-only group reuses the listing grammar; the second-row guard stays: two `write / 2` groups of one global would add to `write` and let `main` write |
| `global_facts_atoms` (`:1433`), `facts_atoms` compare (`:2559-2566`), every method's first `requires` (`:2637-2643`); `test_the_facts_row_is_pinned` `:3407` (and `:3763`), `:3443-3473` | the first `ensures` of `program_start` and the first `requires` of every other method (exempt: the entry and its `__wf`, `alloc_`, `zero_arr_`, pinned copies) are exactly `len(GB_x()) == N && lvloc(GB_x()) == loc(GB_x(), -2)` per global (+ struct facts), as a set | the facts of each `LIT_<k>` join the set, derived by the lint from the rows it reads (not from a table): `facts_atoms` stays a function of the rows. Views (`:4484`, `:4818`) take the same list already, so a counted `malloc`/`free` in a literal program needs no new view rule [R: `test_lint_viper.py:21192-21203`, `:21264-21271`] |
| `program_start()` first statement `first_statement(...) == ("program_start()", n)` (`:2615`); tests `:3475-3512` (first statement, called once, a call of the entry refused, the entry takes no `requires`) | the call text is exactly `program_start()` | with parameters: exactly `program_start(<the entry's 1st formal>, <its 2nd>)`, nothing else. This is G: a call with another Ref (a local the program already owns) would inhale `write / 2` of cells it holds and make everything after it vacuous. "The entry takes no `requires`" (`:2626`, test `:3496`) keeps: it is item 17's "a `requires` on `main` stays refused" |
| owning-global tags (`:4169`ff) | `// cerastes:owning-global` only inside `program_start` | keeps (a read-only global is never owning) |

### 2.4 `domain Block`, `LIT_<k>`

[R, probe `p3.py`] `lint_domain` pins the domain's name, its tag and the **four axioms by exact text** (`:826-872`) but **not
its function list**: `function LIT_0(): Block`, `function LIT_0(): Ref` and even `function junk(a: Int): Int` inside the
domain lint clean; `unique function LIT_0(): Block` is refused ("`unique`: admitted only as `unique function GB_...`"); a
top-level bodyless `function LIT_0(): Ref` is refused ("functions need bodies", `:18131`). So a `LIT_<k>` as an
uninterpreted, non-`unique` domain function **needs no admission**: it is sound (no axiom mentions it, the four are exact),
and it is what item 8 wants (no distinctness). Positive identification still asks for a rule (C1). The form is not fixed by
the plan (Q2).

### 2.5 Formals, `requires`/`ensures` rows, calls

| where | today [R] | after |
|---|---|---|
| a ghost formal `sl_<p>: Int` | **an ordinary `Int` formal**; nothing refuses an extra formal (`p4.py`/`p5.py`: `sl_s__0` added to `f_cnt__0` and to its `__wf`: 0 problems) | stays an ordinary formal; rule B6 ties its presence to an atom group |
| `lint_wf_formals` (`:8405`) | each formal of `<f>__wf` is a formal or result of `<f>` (name and type) or a ghost `hv_...` | `sl_<p>` is a formal of the base, so it is admitted unchanged |
| the atom's range rows with count `(sl + 1)` (`p4.py`) | the five range rows (value perm, flag perm, flag, range under flag, liveness) and the shape lines lint clean with count `(sl_s__0 + 1)` and with `sl_s__0` | unchanged (Part A/B need none) |
| the bound row `(0 <= sl) && ((sl + 1) <= 18446744073709551615)` and the terminator row `loc(block_of(p), offset_of(p) + sl).v_schar == 0` as `requires` (`p5.py`) | lint clean (a pure `requires` is not read) | B5 pins them in the atom group |
| the nonzero-below row `requires forall k: Int :: { loc(block_of(p), k) } ((offset_of(p) <= k) && (k < (offset_of(p) + sl))) ==> (loc(block_of(p), k).v_schar != 0)` (`p5.py`), in `ensures` too | **refused**: "`forall` outside the shapes of decision 0059 ... the consequent is not `acc(F.f)`, the flag, the type's range or a flag implication" (`lint_quantified_rows`, `:14863`) | a new quantified row shape (B5): the first admission of a value row. Today no value row of a range is admitted except a user `cerastes_forall` (a `pf_`/`hva_` application) |
| `__wf` requires over an `Int` ghost (`p7.py`, `p8.py`) | lint clean, including `requires false` (`p8.py`); this is the listed admission of `SequenceTests.test_listed_admission_an_integer_requires_false_of_a_definition_check` (`:28636`) | unchanged; **not** item 18's to close |
| `CallStatement` (`:657`), the call group: `t__5 := 4` then `assert` rows over `t__5` then `t__7 := f_count__0(t__4, t__5, t__6)` (`up.vpr`:196ff) | `p6.py`: `t__5 := str_fz(block_of(t__4), offset_of(t__4), offset_of(t__4) + 4) - offset_of(t__4)` lints clean, **even with no `str_fz` declared** (the binding's value is unread); the rows after it are read against `t__5` as a name | see §3: the value is not trusted by anything (the callee's `requires` are exhaled at the call), so rule B3 is G only for where `str_fz` may appear, R for the shape of the value |
| map ids (`:375-378`, `:434-441`, `:627`); `test_lint_viper.py:424-431`, `:629-633` | `application.precondition` is an unknown id; a `requires`/`call` line cannot have it | B4: admitted on one line kind. `:424-431` becomes "not an id of any line but B4's"; `:629-633` keeps |

### 2.6 The counted block of characters (Part H, not B or C)

`ARRAY_VIEW_SUFFIXES` (`:4768`), `array_view_problem` refusal (`:4856`), `ARRAY_VIEW_TYPE_NAMES` (`:4772`: `schar` and
`uchar` have no entry, and none for plain `char`), `array_view_candidate` (`:4794`, `malloc`/`free` only),
`test_lint_viper.py:21029-21038` (`for suffix ...: ... else: self.refused(text, "is not one of the standard integer types")`
= the flip of Part H), `:21040-21045` and `:21308` (`int` block named `char`: stays refused), `heap_views/` fixtures
(`calloc_int.vpr` is the one-cell calloc; there is no counted calloc fixture). Part H adds `schar`/`uchar` to the suffixes,
the C spellings (`char`, `signed char`; `unsigned char`) to the type names of the whole-block `free` view tag
(`WHOLE_BLOCK_FREE_TAIL_RE`, `:4771`), and a counted `calloc` view (flags and one zero row). `vlibc_malloc` stays "not
built" (`:4809`); a Part H test through `<vlibc/stdlib.h>` would hit that.

## 3. What the encoder's choices can and cannot break (the soundness argument the rules rest on)

[I, from the Viper semantics, checked against the rules above] Only **assumed** positions matter to the lint: `program_start`'s
`ensures`, the `ensures` of a bodyless trusted method, the `requires` of a method with a body (assumed inside, but checked at
every call by Silicon), an `f__wf` method's `requires`, the Block axioms, `inhale`/`assume`. Everything that is `assert`ed,
`exhale`d, a loop `invariant`, a function's verified `ensures` or a `requires` of a callee that Silicon exhales at the call
is checked by Silicon whatever the lint says.

- **The ghost length a caller passes is not trusted.** The callee's `requires` (bound row, terminator row, nonzero-below
  row, range rows) are exhaled at the call. A wrong `str_fz` argument can only make a correct program fail to verify
  (completeness), never verify a wrong one. So the shape of `t__k := str_fz(...) - A` is an **R** rule; what is **G** is
  that `str_fz` stands nowhere it could be assumed (a bodyless method's `ensures`, `program_start`, an `__wf` `requires`).
- **`str_fz` itself is verified text** (a Silicon function: its `ensures` are proved from the body, its `requires` are
  the caller's burden), so the block's exact text is G only as "this one verified text is the one every program has";
  a changed `ensures` that Silicon would still prove is harmless, a changed text that is not verified is Silicon's error.
  The lint pins it byte for byte anyway (as `sq_`): one text, compared with the S61 fixtures and a regeneration.
- **`exists`** carries no more risk than `false` does today (`requires false` in an `__wf` lints clean, `p8.py`), but it hides
  a false claim from every rule that greps for `forall`, so it is confined (B2).
- **What is really G** in item 18, because it is assumed by every function: `program_start`'s rows (the shares `write / (L + 1)`
  and `write / 2`, the bytes, the entry's `argv` rows), the facts row, and the single call that grants them. If a literal's
  denominator were smaller than `L + 1`, two overlapping literal blocks could sum to `write` on one cell and the program
  could write a string literal; if a row were `write` it would grant a full share. The lint cannot see C (it cannot know a
  literal's bytes); it can see that the rows are the encoder's one shape, that the amounts are exactly those, and that the
  facts equal what the rows imply.

## 4. Must keep failing, and what the new rules add

Today's cases that **must keep failing** after item 18 (each already has or gets a test):
- an `exists` anywhere but the fixed block: assert, requires, ensures (bodied and bodyless), invariant, a body statement,
  `program_start`, an `__wf` method, a predicate/getter, a domain axiom, a second function (B2; `p8.py` shows today's
  text rules would let each through once the table admits the word);
- a second `str_fz`, a `str_fz` differing by one character, a method/predicate/field/domain/axiom named `str_fz`, an
  application with no block (the `seq_block` battery, B1);
- `unique function LIT_<k>`, `unique` of anything but `GB_` (`:3284-3292`);
- a `program_start` row with a bare `acc(...)` for a literal block, or at any amount but `write / (L + 1)`; a row at `write`
  for a global the file marks read-only (see Q3); a second row for one global (`:2446`ff);
- a call of the entry, a second `program_start()` call, `program_start` not the entry's first statement, an entry with a
  `requires` (`:3475-3512`), and (new) `program_start` applied to anything but the entry's own formals;
- a ghost formal the encoder never writes: **no rule refuses it today** (an extra `Int` formal is clean, §2.5). Hand-written
  Viper with a stray `sl_x` formal and no atom is harmless in itself (a caller must pass a value and the callee's `requires`
  are exhaled), but the `str_fz`-less, atom-less `sl_` formal is exactly "a ghost the encoder never writes": B6 refuses an
  `sl_<p>` formal with no complete atom group over `<p>` (and an atom group with no formal).

## 5. Plan of rules, Parts B and C (and M), each with its mutation battery

All are positive identification, default deny. G = assumed positions or trust points (never marked or relaxed), R = row
shape (gates today; 0067 item 14's freeze is parked, `check.sh` gates on both). Batteries are `test_lint_viper.py` classes
unless the row says `lint_mutate`. Every battery also carries the clean program, the one-character edits of each clause of
its text, and "the same text with the map entry moved onto it" where a map is involved.

**Part B (session 2)**

- **B1 (G) the `str_fz` block.** `STR_FZ_TEXT`/`STR_FZ_LINES` (the text record 0075 item 7 gives and `prelude.cpp` prints: head,
  three `requires`, three `ensures`, `decreases hi - i`, `{`, body, `}`; no comment, no blank line, no trailing space), a list
  of fixed blocks in `masked_source`/`seq_block` (new `prelude_blocks`), per block: found by its first declaration, window
  equals text, masks blank to every other rule, names `str_fz*` declared only by the block and only applied elsewhere, the
  blocks do not overlap, a block's text differing by one character is refused whole. Battery: `StringFzTests` = the
  `SequenceTests` classes `:28013-28150` re-aimed (delete/duplicate/swap/comment/trailing space on each line; token edits of
  each clause: `i < hi` to `i <= hi`, `wildcard` to `write`, `exists` to `forall`, `!=` to `==`, `result < hi` to `<=`,
  `{ loc(B, k) }` trigger dropped, `decreases` dropped or changed, the body's `i + 1` to `i`; added `requires false`,
  `ensures false`, an `inhale` with and without a tag, an `axiom`, a trusted tag, a second copy, a ninth function, a block
  split by another function, the name of a `pf_` shape, the block in a domain, the block with a map entry on it, the block's
  position (start, middle, end of the file), the block beside the `sq_` block in both orders). Also the constant against the
  S61 (a) fixtures and every `str_*.vpr` of a regeneration (the `SequenceTests` `:27995` comparison).
- **B2 (G) `exists` confinement** + `kw exists`. Text rule: `(?<![\w$'])exists(?![\w$'])` in the code view of any unblanked line
  is refused ("only the fixed `str_fz` block may use it, record 0075 item 18"); also in a `forall` that is on a `//` comment
  line? (no: comments are not code). Token table: `allowed.txt` +1, `test_viper_tokens.py` counts, a removal test
  (`refused_without("kw", STR_FILE, "exists")`), the corpus entry lands with Commit 2. Battery: `exists` in each of the 14
  positions of §4 (one parametrized test over a clean fixture, text rules only, plus one run of the whole lint with the
  real table for the block's own text), `exists` glued to a number or a name (`0exists`, `existsx`, `x.exists`: the first is
  the token check's `(c)`, the others are identifiers and stay clean), `exists` in a comment (clean), in a `let` body.
- **B3 (G where, R what) `str_fz` applications.** G: an application `str_fz(` is the right-hand side of one assignment to a
  Viper local, in a method with a body, three arguments, on a line of its own (positive: `^\s*<local> := str_fz\(...\) - ...$`),
  never in a clause, `assert`, `invariant`, `decreases`, `pf_`/`pg_` body, `__wf`, `program_start`, a domain, an argument of
  a method call, nor with a name `str_fz` that is not applied. R: the arguments are `block_of(<R>)`, `<A>`, `<E>` and the
  subtracted term is the same `<A>` (`A` is `offset_of(R)` or `offset_of(R) + <literal|name>`, `E` a pure integer term over
  names, literals, `offset_of`, `len`, `+`, `-`). Battery (`lint_mutate` class `strfz-*` for the R half): the application in
  each forbidden position; 2 and 4 arguments; the subtrahend changed or dropped; a different `R` in arguments 1 and 2;
  `E` with a heap read (`.v_schar`); the assignment to a field or a formal; two applications on one line; nested
  `str_fz(str_fz(...))`.
- **B4 (G, map) the id `application.precondition`.** Admitted only on a line that is an accepted B3 assignment, with the
  category `out-of-bounds`, the text the plan gives and no other id on that line besides what that line kind allows; refused
  on every other line (a `requires`, `call`, `assert`, the block). `MAP_ERROR_IDS` keeps it out for the generic check and a
  rule of its own admits the line kind. `test_lint_viper.py:424-431` is rewritten (the id is unknown to `parse_map` unless the
  line is B3's); `:629-633` keeps. Battery: the id on each other line kind; the wrong category; a second entry; the id on
  a line with no application; the id on the block's lines (blank to the map rule already: "entry for a blank line").
  **Depends on where the il-analyst puts the entry (Q4).**
- **B5 (G for bodyless, R for bodied) the string atom group.** For each pointer formal `P` with an `sl_<P-name>` formal,
  the clause group is exactly: the shape/well-formedness rows the range atom has today, the bound row `(0 <= SL) && ((SL + 1) <= 18446744073709551615)`,
  the five range rows over `[offset_of(P), offset_of(P) + (SL + 1))` (read amount: the method's `Perm` formal; owned: none), the terminator
  row `loc(block_of(P), offset_of(P) + SL).T == 0`, the nonzero-below row (the new quantified shape: one binder, trigger
  `loc(block_of(P), k)`, antecedent `offset_of(P) <= k && k < offset_of(P) + SL`, consequent `loc(block_of(P), k).T != 0`) with
  the same `P`, `SL`, `T`; `ensures`: the read atom gives back the range rows and the liveness (item 5: no value rows),
  the owned atom restates both value rows for the same `SL`. Exact order/grammar fixed from S61 (a) and the il-analyst's
  `lower.cpp`; not guessable before. Battery (`lint_mutate`, `--scope contracts`; new classes `string-*`): each row dropped,
  doubled, or given another base/trigger/bound (`k < SL` to `k <= SL`, `+ 1` dropped from the range count, `SL` replaced by a
  different formal); the nonzero row as `== 0`; the terminator at `SL + 1`; the owned atom's `ensures` with one value row
  or with `SL + 1`; the read atom's `ensures` with a value row (it must not restate: weaker is the design, a stated row is
  refused as unread); the bound row with `<=` for `<` or `SIZE_MAX` for `SIZE_MAX - 1`. G half: the same mutants on a
  **bodyless** `trusted-contract` method must all be refused (they are assumptions); on a bodied method a refusal is the R
  policy.
- **B6 (R/G) the ghost formal.** `sl_<ident>: Int`, one per string atom, `<ident>` the pointer formal's name; a formal
  `sl_*` with no complete atom group, an atom group with no formal, two formals for one pointer, `sl_` of a non-`Ref`
  formal, an `sl_` formal of another type, an `sl_` local/result. At a call, argument position of an `sl_` formal is a
  `t__k` local bound by the B3 assignment or by `sl_<q>`, `sl_<q> - <int|name>`, `<int literal>` (item 6 (i), (ii)): R.
  Battery: each of those hand-written.
- **B7 (R) call-site rows of item 6 (ii)**: `assert 0 <= i && i <= sl_p` is a plain `assert` (never assumed): no rule.
  Recorded so nobody builds one.

**Part C (session 4)**

- **C1 (G/R) `LIT_<k>`.** Domain functions `LIT_<k>` with `k = 0, 1, ...` consecutive from 0, each once, as the form Q2
  fixes (my proposal: `function LIT_<k>(): Ref`, no `unique`); no other declaration (method, field, predicate, top-level
  function, `var`, label) of a `LIT_` name; the count `L` is the number of them. Battery: `unique`, a gap, a duplicate, a
  wrong result type, a formal, a top-level declaration, `LIT_` as a method/field/var, `LIT_` applied but never declared.
- **C2 (G) `program_start`'s literal rows.** For each `LIT_<k>` in order, one group, no more: the permission of every cell
  `loc(block_of(LIT_k()), offset_of(LIT_k()) + j)` for `j` in `0..n_k` (value and flag) and of the liveness cell at
  **exactly** `write / (L + 1)` with `L + 1` the literal digit count read from the declarations; the flags `true`; the value
  rows: the `n_k + 1` listed bytes, each in the element type's range, the last 0, in index order from 0 (the array
  group's listing grammar, `:1715-1760`); nothing else names `LIT_<k>` in `program_start`; the facts of the block join
  `facts_atoms`. Battery (`lint_mutate` class `lit-*` plus unit tests): the denominator `L`, `L + 2`, `2`, none (`write`),
  `wildcard`; one cell's amount changed; the flag row dropped or at `write`; the liveness row at `write`; a listed byte
  out of range; the last byte not 0; one byte missing; a second group; a group for an undeclared `LIT_`; a distinctness
  fact (`LIT_0() != LIT_1()`); a relation to a `GB_`; a fact with a smaller `len`; `L` changed by adding a `LIT_` and no
  row; the facts row without a literal's atoms.
- **C3 (G) read-only `GB_` rows** (item 11 (b)). A group with the array grammar whose permission rows (value, flag,
  liveness) are exactly `write / 2`, listing every element; a global never has both an ordinary and a read-only row; the
  `unique` declaration is the ordinary one. Whether the lint can tell read-only from writable without a mark: Q3.
  Battery: `write`, `write / 3`, `3 * write / 4`, `perm`-based, a value row dropped, a flag row at `write`, two groups, a
  read-only group beside an ordinary row of the same global.
- **C4 (R + G tie) the implicit read atom in contracts**: a method's `requires`/`ensures` rows over a read-only block use the
  method's `Perm` formal (the existing amount family) and its value rows equal `program_start`'s bytes (G where bodyless,
  because a bodyless trusted `ensures` would assume them); mismatched byte, wrong block, amount `write`, value rows
  that name a different `LIT_`.
- **C5 (R) the read-only cells in bodies** (`lint_body_global_cells` `:16410`, `lint_body_index_rows`): subscripted reads of
  a literal with the bound row (item 10), a store to a read-only block is not an emitted shape (the write path asserts
  `perm == write`, which fails: Silicon's error, so the lint refuses nothing and needs nothing).

**Part M (session 6)**

- **M1 (G) `program_start(<argc>, <argv>)`**: head with exactly two formals of types `Int`, `Ref` (names fixed by the
  encoder), the entry's own head the same, `program_start` applied to exactly the entry's two formals in order; rows after the
  globals' and the literal rows: `0 <= argc`, WF of `argv`, `len(block_of(argv)) == argc + 1` (or the form 0075 gives), a read
  share at exactly `write / 2` of `argv[0 .. argc]` (value, flag, liveness), `argv[argc] == null`, each `argv[i]` below `argc`
  a well-formed non-null pointer (the existing `wf` text of `leaf_value`'s pointer case, quantified); and **no row about what
  `argv[i]` points to**. Battery: arguments swapped, a local or a literal passed, the entry with a third parameter, a
  `program_start()` with no parameters in an entry with two, the share `write`, the count `argc` for `argc + 1`, the null
  row dropped or on `argv[argc + 1]`, a row about `block_of(argv[0])`, `argc` bounded above (`argc <= 3`: an assumption the
  runtime does not give), an `argc > 0`.

## 6. Questions and deviations for the orchestrator (what I would do in each case)

- **Q1 (record 0075 item 7).** The text of `str_fz` mentions the cell field (`v_schar` in the S61 emission, `v_char` in the
  spike). `char`/`signed char` share `v_schar`, `unsigned char` has `v_uchar`; item 3 accepts all three types. Either two
  fixed blocks (two texts, two names, `StringFzTests` doubled) or `unsigned char` strings are refused (M8). I would build
  the list-of-blocks mechanism for N blocks and pin whatever the record says; the lint is not the place to decide.
- **Q2 (item 8).** The declaration form of `LIT_<k>` (a `Ref` domain function, or a `Block` plus an offset). Today any
  non-`unique` domain function is admitted without a rule (§2.4); I would pin `function LIT_<k>(): Ref`.
- **Q3 (item 11).** How the lint tells a read-only `GB_` group from a writable one: by the amount alone (`write / 2` means
  read-only, any other amount but `write` is refused) or by a tag line in `program_start` as the owning globals have
  (`// cerastes:read-only-global GB_c`, pinned positionally, `:4169`ff). The lint cannot see C's `const`; the amount alone
  cannot catch an encoder that writes a `const` global at `write` (that is the must-fail twin's job: a write to a `const`
  array must fail `permission`). I would take the tag: it makes the other rows "writable, so full" a positive statement.
  The il-analyst writes it.
- **Q4 (item 6 (iii)).** On which line does the il-analyst's encoder put the entry whose id is `application.precondition`?
  The lint (B4) must name the line kind. A hand-written `str_fz` call directly in an `assert` would be a second kind.
- **D1 (plan gap).** Part H needs lint changes (§0.5, §2.6); the plan does not assign them. I would take them in session 5.
- **D2 (correction).** The lint's JVM count (§0.6): run with `CERASTES_JOBS=1`; the handoff's sentence should say so.
- **D3 (note, no action).** Listed admissions that item 18's Audit BL may meet: an `__wf` `requires false` and any
  `requires` of an `Int` ghost in `__wf` lint clean (`p7.py`, `p8.py`; `SequenceTests` `:28636`); a domain function list is
  unpinned (`p3.py`). Neither is item 18's to close; `internal/notes/s9.md` is where they live.

## 7. What I ran and what is left

- Ran: the three test classes above (123 OK); the probes `p1.py` to `p8.py` (in-memory edits of the two S61 fixtures; no
  file of the repository touched); `tc.check_records` on a synthetic `kw exists` leaf (refused by the table).
- Not run: the token check on real files (no `third_party/silicon`, so no `java` started), `test_lint_mutate.py`,
  `test_viper_tokens.py`, the full `test_lint_viper.py` (about 12 minutes), any lint over a regeneration (none exists yet).
- Files changed: none in the repository. Scratch: `build/m4.6/s1/lint-owner/` (`defs.txt` = every `def`/`class` of
  `lint_viper.py` with its line; `test-classes.txt` = the 186 test classes with lines; `h.py`, `p1.py` to `p8.py`).
  State: `build/m4.6/s1/lint-owner-state.md`. Processes: none running.
- Next (when told): Part A's two lint commands over the regeneration and the self-test output, and the token corpus test, with
  `CERASTES_JOBS=1`; then B1 and B2 first (they need only the block text and the table), B3 to B6 once the il-analyst's S61 (a)
  emission and `lower.cpp` shapes exist.
