# S15 `const` objects: every `const` object is held below `write`, and the rules that stood in for that go (five sessions, likely six): plan

Planned 2026-12-25 on `s15` = `main` = `s14` = `cac04e8c37`, beside S14's session 2 (live since 14:04Z) and the planning of
M5b's pin move; approved by the owner the same day.

## Context

**Why.** Question 78 (the owner, 2026-10-30): a `const` object is a cell held below `write` after its initializer; then
record 0040 item 2's rules across `const` go. M4.6 built that for literals and for `const` arrays of static storage (record
0075 items 8 to 11) and left the rest to this row (question 580). Today the VIR has no notion of `const`: a `const` local that
is a cell is held at full `write`, and only three refusals keep it from being written (`(int *)cp` in code; any comparison or
conversion across `const` in a contract; `owns` of a `const` place). So no `strchr`-style function can be written, and every
other `const` object is refused where it is declared. **A user gets** every `const` object of §2's table, `(int *)cp`,
contracts across `const`, and `permission` at any write to a `const` object, through whatever pointer.

**The owner's answers at this planning (2026-12-25, the question dialogs):**
- **1500** Spikes during planning: yes, 2 Silicon runs at a time.
- **1501** Scope: **everything the row names** (against the recommended middle option).
- **1502** The pointer conversions: **one commit, first, before the pin move**, never in pieces (§1).
- **1503** A result into an argument: the contract form **and the string atom on a result**.
- **1504** All four edge forms too: `owning` on a pointer to `const`; `const` arrays of pointers; a read-only block's address
  as a pointer global's initializer (a spike first, a pin if it fails); `K *const *` to `K **`.
- **1505** M5b's pin move waits for **the conversions commit in `main`** (Commit 2), not for the row.
- His message during the planning: S14's session 2 runs beside; no collision with its Part F (§1).

**Settled by the planner, for the owner's review** (each fails closed or has no soundness content):
- **1506** The const share is `write / 2` for every declared `const` object (M4.6's arrays have it); a local gives the other
  half up by an `exhale` where its initialization ends. No `inhale`, no axiom, no predicate.
- **1507** A `const` member in a heap block is no `const` object (C23 6.7.3p7: objects *defined* `const`) and stays at `write`.
  A whole-object atom over a structure type with `const` members asks the const share on those leaves (item 10; table T-M
  may cut it to "asks `write`", pinned, M8).
- **1508** Only `const` is lifted: `volatile`, `_Atomic` and `restrict` conversions stay; a qualifier changed **below** the
  pointee (`int **` to `const int *const *`) stays refused byte for byte (it is what the pin move changes).
- **1509** Stay refused (M8): an atom on a read-only block of static storage; the markers (`must_init`, `ref_to_uninit`,
  `not_invalidating`) on a pointer to `const`; `const` compound literals (two may share one object; told at 1501).
- **1510** vlibc's `strchr` family: a vlibc side session after the pin move (its pin is frozen until then).
- **1511** Each session writes the page sentences of what it lands; the tutorial section and "As built" come last.
- **1512** Where a local's initialization ends is a field of a statement (`Stmt::freezes`), not a new statement kind.
- **1513** Fable by 1401 (§6). A call refused for the limit (it resets 2026-12-28, 03:00 New York) is Opus's, and the same
  read is owed before M4.8, named in the handoff with its commits. **1514** The planning's commit is on `s15`.

**The spikes** (S14's frozen build of `cac04e8c37`, pinned Silicon; `internal/pending/s15/planning/spikes.md`):
- **A frozen `const` local verifies** (4 s; `cl_frozen.vpr`: a `const int` whose address is taken, a `const int[3]`, a loop
  over it, a `reads` and a `reads_range` lend, two scope exits; today's Viper edited by hand as item 2 says). **Seven wrong
  variants each fail at their own row:** a store through a pointer to the scalar, a store into the array, a share missing at
  each exit, `assert false`, an `owns` lend, today's exit after a freeze.
- **The non-`const` twins of a `strchr`-style function verify today** (over a string and over a counted range, each with a
  caller that reads through the result): only the lift's refusals stand between them and the `const` form.
- **`strlen(p)` on such a result** is refused today. With the result in the argument's place in today's rows for a
  string-rooted argument (`ts_tie.vpr`) it verifies in 7 s; a result one past the terminator fails at the range row, a callee
  that orders nothing fails, `assert false` fails. Item 12 is that tie.

**The cold read** (Opus, before the approval; `cold-read.md` there) found two blocking faults of the first text, both
repaired in item 2: a `goto` over the declaration of a `const` array or structure left it at `write`, and an exit *before*
the declaration would have reported `lifetime` on a correct program. It moved five flips from "known" to "survey", added
the local table of function pointers and `constexpr` to Part L, and named four functions and three records the first text
had missed. It found no wrong program through the sums, the lends or the loop rule. **The surveys** (three, Opus;
`survey-*.md` there): no form has a consumer but the row itself; the read-only machinery is array-only in nine places
(item 6); six silent traps (Audit C's list, §4).

## 0. Start

- **The owner's command:** `cd /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15 && claude --agent orchestrator
  --model opus --effort xhigh`, first message `S15, session 1, from Step 0 (.claude/plans/s15-const-objects.md)`.
- **Worktree** `.claude/worktrees/s15`, branch `s15`. No submodules and no build yet: `git -C <worktree> submodule update
  --init --reference` against the main checkout's modules, then `scripts/bootstrap.sh --build-only`. Session directory `S =
  build/s15/s<k>`; builds under `flock build/s15/build.lock`; kept reports in `internal/pending/s15/s<k>/`. **Never `cd` into
  a worktree:** `git -C`, absolute paths.
- **Tools:** edg-backend copies what is used from `internal/pending/s14/s1/tools/` to `S/tools/` with this worktree's paths
  and the slice `cerastes-s15.slice` (copy and re-point, never run S14's).
- **Machines** (the handoff's §4 binds). This workstation while another session is live: at most 6 verifier runs, never more
  than 20 minus `pgrep -c java`, each through `memrun` (16 GB for the session, 10 GB a run). The old computer
  (`mborland@192.168.1.167`, lane `~/cerastes-lanes/s15`): the targeted runs, its load read first, 12 across all sessions.
  clang4: the full check only, a lane of our own.
- **Read at start** (session 1, 107 KB measured): this plan; `internal/handoff.md` (§4 binds); record 0075 item 8, the first
  paragraph of item 9 (lines 221 to 236) and item 11 (520 to 556); 0040 item 2 (lines 93 to 113); 0043 items 2 and 4; 0044
  item 3. **To the briefings only:** 0037 item 12, 0045 item 13 and 0065 item 7's "Across qualifiers" (Part C); 0067 items 1,
  3 and 17 (the lint); `internal/pending/s15/planning/`; `internal/notes/s15.md`. Session 2 reads 0017 items 1 to 3, 0041
  items 2 to 4 and 12, 0044 item 8 and the rest of 0075 items 9 and 10 in their place.
- **Every later session** starts with a merge of `main` (never a rebase), a new baseline and its parts' table T-F, before any
  code. Three documents conflict at a merge: `internal/handoff.md` (take `main`'s text, put back S15's passages: §9),
  `internal/status.md` (keep every entry), `plan.md` (each side's own row).

## 1. Beside S14's session 2, and before the pin move

**The same files, no function in common.** Both sessions edit `encode.cpp`, `vir.h`, `vir.cpp`, `check.cpp`, `lower.cpp`,
`lint_viper.py` and `memory.adoc`. S14's functions, read from its live tree (`git -C <s14> diff HEAD`) and its briefings
(`build/s14/s2/briefings/`); **S15's session 1 edits none of the middle column:**

| File | S14's session 2 | S15's session 1 |
|---|---|---|
| `vir.cpp` | the walkers `collect_local_uses`, `each_stmt_expr`, `calls_in_stmt`, `literals_in_stmt`, **`read_only_in_stmt`**; `kept_walk` and its helpers, `place_give_backs` | `Function::mark_address_taken`, the builder. Holders stay as they are for the whole row: a new read-only block is a `Global` with `read_only`, named by `GlobalAddr` |
| `vir.h` | `KeptReject`, `KeptWalk`, `KeepsClause`, `loop_declares` | fields of `Var`, `Param`, `Stmt` |
| `check.cpp` | both `stmt()` (1934, 8702), `keeps_clause` and the kept rules (11534 on), **`ro_stmt`**, `apply` (13292), `application_graph` (14204) | a new `frozen_rules`; `goto_problems` |
| `lower.cpp` | the kept-walk block (22906 to 23273), **`loop()`** (29535 to 31860), `ret()`, `leak_row`, `predicate_leak_rows`, `predicate_decl`, new `pgw_` functions; the walkers `escapes_in_stmt`, `stmt_touches`, `collect_global_uses`, `seq_node` | `scope_exit`, `array_scope_exit`, `ap_perm`, `range_perm`, a new `freeze` called at the end of `stmt()` (23309) and at a parameter's copy-in |
| `encode.cpp` | the clause reader (41464 to 42060), `settle_predicate_loops` (42153), the `while` and `for` cases (47852 to 48120), `encode_body`, `settle_kept_loops`, `Encoder::run` | `declaration()` (42191 on), `init_statement`, `initializer`, `struct_initializer`, `array_initializer`, the signature's reader (`var_quals`, 7278), `local_const_use`; Part C: `pointer_conversion`, `fn_pointer_conversion`, `comparison`, `pointer_difference`, `spec_atom`, `range_pointee_ok`, the block atoms, `heap_call`, `allocation_view`, the four `owning` gates, `ro_site_key` |
| `emit.cpp`, `lowered.*`, `src/driver/`, `selftest_cases101.inc` | `stmt()`, the wand kinds, the map's marked ids | nothing |
| `lint_viper.py` | `MAP_CATEGORIES`, `parse_map`, `lint_kept_walks` (24939 on), `KIND_IDS`, the header | a new `lint_freezes` |

S14's session also builds question 1421 (b) (an inserted `unfold` before a `return`: `ret()`, the function's ends). Near,
not shared: `function()` in `lower.cpp` (S15: the copy-in of a parameter cell; S14: its ends) and the end of `stmt()`, right
below S14's kept-walk block. From session 2 on S14 is merged and the middle column lapses.

**Where both add** (a conflict at the merge is certain and trivial; both sides' lines stay): `src/viper/selftest.cpp`'s
include list (S14: `selftest_cases103.inc`; **S15: `104` on**); `scripts/check.sh`'s two floors (S15 leaves them: the merge
commit sets the merged counts); `internal/notes/m8.md`, `s9.md`, `internal/encoding.md`, `internal/questions.md`, `plan.md`
rows 7 and 8. Not touched by S15 in session 1: `scripts/run_tests.py`, `test_run_tests.py`, `scripts/viper_tokens/`,
`include/`. New classes in `viper_mutate.py` and `lint_mutate.py` are functions of their own, registered beside the `ro_*`
classes. Tests: `const_obj_*`, `const_conv_*`, `const_stat_*`. Pages: only §2's sentences; none lies in S14's sections.

**The merge.** Whoever closes second merges `main` into its branch. Proof for S15 after S14: the merged regeneration, run
through `S/tools/unfreeze.py`, is S14's side byte for byte; every refusal is one side's; the self-test's counts are the sums.

**The conversions commit and the pin move (1502, 1505).** Commit 2 is cut whole: code, flips, tests, page sentences and
audit in one commit. It starts when Commit 1 has landed. **If the owner starts the pin move before Commit 2 has landed,**
nothing of Part C is committed: its tree is saved as `internal/pending/s15/part-c.patch` with its tests as drafts, and Part
C is built again as the first part of the next S15 session on the new pin, T-F run again there. Commit 2 leaves
`pointer_conversion`'s below-the-pointee branch and the pins `reject_qualified_pointer_{init,arg,both}`,
`reject_const_laundering_{arg,init}.cpp`, `reject_const_cast_launder.c` and `reject_pure_pointer_qualification_implicit.cpp`
byte for byte. **For the pin move, "S15 merged" means Commit 2 in `main`;** sessions 2 to 5 run on either side of it.

## 2. Scope, with each form's consumer

Every form's consumer is the owner's row (580, 1501), and where noted his answers 1503 and 1504.

| Part | Form | Session |
|---|---|---|
| L | `const` (and `constexpr`) locals that are cells, held at the const share: a scalar, pointer or function pointer whose address is taken; an array of integers, characters or function pointers; a structure, local or by-value parameter, of such leaves; the copy of a `const` parameter; a C++ `case` value that names such a local | 1 |
| C | the lift, one commit: conversions that add or drop `const` at the pointee, in code and contracts; comparisons, orderings and differences across `const` in contracts; `owns`, `owns_range`, `owns_block`, `owns_string` and member atoms over a pointer to `const`; `owning` on one (1504); `free((void *)cp)`; an allocation cast to a pointer to `const`; `K *const *` to `K **` (1504); a read-only array's address behind a written cast; a `strchr`-style function of the user's with its callers | 1 |
| G1 | a scalar of static storage: `&K` of a `const` global in code; `static const` scalar locals; `const` function-pointer objects (static storage, a pointer to one, a parameter whose address is taken) | 2 |
| G2 | a `const` structure of static storage (global, `static` local), function-pointer members included (710) | 2 |
| A | `const` arrays of `bool` and enumerations, through a typedef, of structures, of rows, of pointers to globals (1504); the `const` row parameter; such arrays as members of `const` structures and as locals | 3 |
| Z | `sizeof("abc")` | 3 |
| S | `cerastes_string(r)` on a result inside an argument's string (1503) | 4 |
| P | the address of a read-only block as a pointer global's initializer (1504) | 4 |
| M | `const` members and `const` array members | 5 |
| D | the tutorial's section, record 0078 "As built", the row's close | 5 |

**Flips** (pre-approved by this plan, **each only with exactly the outcome listed**; any other outcome, and every "survey"
pin, is one question to the owner after that part's table T-F and before its commit). All in `tests/memory/negative/`.
- **Part C, known:** `reject_contract_qualifier_{cast,result}.c`, `_{const_cast,static_cast}.cpp`: `error permission @ L15`;
  `_{cast_cell,pointer_pointer}.c`: `error permission @ L18`; `_{cast_levels,levels}.c`: `error permission @ L17`;
  `lit_reject_cast_away_const.c`: `error permission @ L12`; `reject_owns_const_{int,inner,cell_inner}.c`: `error permission @
  L16`; `reject_owns_const_pointer_cell.c`: `error permission @ L18`. Each keeps its program: the lift's must-fail tests.
- **Part C, survey:** `reject_contract_qualifier_{cond,cond_cell}.c` (0037 item 12 may still refuse them),
  `ptr_spec_reject_diff_qualifiers.c`, `const_array_reject_{cast_away_c.c,const_cast.cpp,const_cast_store.cpp}`,
  `reject_owns_block_const.c`, `reject_struct_const_pointee_contract.c`, `const_array_reject_owns_range_param.c`,
  `str_reject_owns_atom_const.c`, `reject_free_const.c`, `const_array_reject_free_cast.c`, `char_reject_malloc_const_cast.c`,
  `heap_char_reject_const.c`, the six `reject_owning_*const*`, the nine `fnptr_kconst_reject_{cast,const_cast,contract_mixed,
  void,drop_const*}`.
- **Part L:** `reject_struct_const_object.c`, `reject_struct_value_const_param.c`, `reject_case_const_address_taken.cpp`,
  `fnptr_const_address_taken.c`: `verified`; survey: `fnptr_cell_reject_const_struct_local.c`.
- **Parts G1, G2:** `reject_address_of_const_global.c`, `static_local_const.c`, `reject_struct_global_const.c`,
  `reject_struct_static_const_local.c`: `verified`; survey: the `fnptr_cell_reject_const_*` and `fnptr_kconst_reject_*` pins of
  static storage.
- **Parts A, Z, P, M:** survey, at their session's Step 0 (the `const_array_reject_*` pins of element kinds and
  initializers, `array_rows_reject_const.c`, `fnptr_const_tab_reject_{struct,matrix}.c`, `reject_sizeof_string.c`,
  `reject_struct_const_member.c`, `struct_array_reject_members.c`, `fnptr_cell_reject_const_member.c`,
  `fnptr_node_reject_const.c`).

**Existing programs whose Viper changes, by rule** (any other is a stop): exactly the programs with a frozen local (table
T-L), by item 2's rows; `S/tools/unfreeze.py` removes them and must give the base text byte for byte; no verdict changes.
Part C changes no Viper (a conversion is the identity in the VIR). From session 2: only programs that declare a newly
accepted object.

**Pages** (each with its commit; lines of `cac04e8c37`): `memory.adoc` 69, 125 to 130, 259 to 266, 1603, 3706,
`annotations.adoc` 657, 680 (C); `memory.adoc` 646 to 656, 2038 to 2045 (L, G2, M); 1736 to 1738, 1913 to 1946 (G1); 997,
1378, 3600 to 3602 (A); 1994 (Z); `verifying.adoc` 1843 to 1918. New: a section "`const` objects" in `memory.adoc`.

**Not built** (each keeps today's refusal, pinned where no pin exists; home M8): 1508's and 1509's lists; a string table
(`const char *const names[] = {"a", "b"}`: literal addresses in static storage are refused for every global); `K == p`
outside Part P's form; a pointer to a read-only block stored into memory by code or returned; a read-only block where
record 0075 items 9 and 11 refuse one (`old`, a quantifier, a `pure` function, a predicate, a lemma, a bodiless or `main`'s
contract); `extern const` without a definition; a read-only array as `memcpy`'s byte argument; a frozen local with a `goto`
over its declaration; C++ class features of a `const` object (M7); vlibc's `strchr` family (1510).

## 3. Rule text: record 0078 "`const` objects" (filed as Commit R, before code)

**1. The rule.** An object *defined* with a `const`-qualified type (C++: or `constexpr`) holds, from the end of its
initialization to the end of its lifetime, **the const share** `write / 2` of each of its value and flag cells, and its
liveness cell whole. Nothing holds or hands out more. A store needs `write` (0032 item 6), so no path writes a `const`
object, through whatever pointer. The qualifiers of a pointer type carry no meaning in the model; they are the front end's
check. Not `const` objects: a heap block (no declared type), the pointee of a `const T *` as such. Literals (`write / (L +
1)`) and M4.6's arrays (`write / 2`) are the rule already.

**2. Locals** (Part L). A local or a parameter's copy that is a cell and that `is_const_object` or `is_const_array_object`
names (a parameter: by its own declaration's qualifiers, `var_quals`) is **frozen** (`Var::frozen`, `Param::frozen`). The
statement that ends its initialization carries `Stmt::freezes = x`: the last statement its initializer makes (`initializer`,
`struct_initializer`, `array_initializer`, `init_statement`: the leaf stores of a list or a string, a copy, a zero fill, a
dynamic initializer), or the declaration itself where there is none (a C array or structure). A parameter's copy is frozen
right after its copy-in.
- **Lowered:** after that statement the rows that the cells are held at `write` (`internal`), then per leaf `exhale
  acc(c.v_T, write / 2) && acc(c.d_T, write / 2)` (an array leaf: the two quantified permissions at `write / 2`).
- **From the freeze on, in the text of its block,** every row that states the local's whole permission states the const
  share: a scope exit (a scalar leaf `perm == write / 2`; an array leaf's marked rows at `write / 2`; the liveness `== write`;
  the `exhale` of exactly those) and a loop's array place (`ap_perm`). **Before it they state `write`, as today** (a `return`,
  `break` or `goto` out that stands before the declaration; a loop before it): the lowering keeps the set of locals whose
  freeze it has lowered in the open blocks. Text order is path order because a backward `goto` is refused already
  (`encode.cpp` 46609) and so is a `case` past an initialized declaration (47555), and because of the next bullet.
- **A `goto` over the declaration:** `goto_problems` (`check.cpp`) refuses a skipped declaration of a frozen local, with or
  without an initializer expression (today only with one, so an array or a structure slips through; the front end's own
  #546 is suppressed in `verify_main.cpp`). Pinned in both modes.
- **Its own initializer** may not name the local (`const int k = f((int *)&k);` would hand out `write` before the freeze).
- **Default deny:** a `const` local cell without a `freezes`, or of a kind table T-I does not place, is refused
  (`unsupported_declaration`, M8). `check_program` (`frozen_rules`): one `freezes` per frozen local's declaration, in its
  block, before any statement that is not of its initialization; no store, fill or copy into it afterwards (internal).
- **The case value** (C++; `local_const_use`): a `case` that names a frozen local is accepted (its value cannot change).
- **Sound:** permissions are only given up. The exit's proof that no share is out is today's with the total at the half:
  the `exhale` is the only place the other half goes, and nothing `inhale`s. A callee is lent a fraction (`perm / (n + 1)`)
  and gives it back. Snapshot rows (`kv := perm(..)`) and `reads` lends keep their text.

**3. The lift** (Part C; one commit). With items 1 and 2:
- a pointer conversion, written or compiler-generated, whose target pointee differs from the source's only by `const` at
  the pointee's top level, added or dropped, is the identity, **in code and in a contract** (`(int *)cp`, `const_cast`,
  `static_cast`, a `?:` arm, a comparison's composite type); the same over a pointer to a function pointer (`K **` and `K
  *const *`, both ways); a read-only block's address behind such a written cast is its address (`ro_site_key`);
- in a contract, `==`, `!=`, an ordering and a difference of two pointers whose pointees differ by `const` at the top level
  are accepted; 0037 item 12's and 0065 item 7's other rules stand (which forms a bodiless contract may state at all);
- `owns`, `owns_range`, `owns_block`, `owns_string`, an atom on a member, and `owning` (parameter, result, variable, field)
  over a pointer to `const` are accepted and mean what they mean without `const`: they ask `write`, which no `const` object
  gives (`permission` at the call or the hand-over); `free((void *)cp)` and the typed view of an allocation behind a cast to
  a pointer to `const` are read as without `const`.
Amends 0040 item 2, 0043 item 2, 0045 item 13, 0047 items 2, 4 and 11, 0052 item 3, 0060 item 3, 0065 item 7, 0075 items 3
and 11 (c), 0076 item 10. Unchanged: 1508's list; a refusal that stays keeps a text that names what it still refuses.
- **Sound only if every `const` object of an accepted program is below `write`:** frozen locals and parameter copies
  (tables of function pointers included); literals; M4.6's arrays and `const` tables of static storage; every other `const`
  object still refused at this commit. Audit C's first task is that list.
- **Sums.** Const shares of two objects reach `write` at one receiver only in a branch that equates two distinct declared
  objects, or one and a literal, which no conforming execution reaches (0075 item 11 (e)); a lent share has a symbolic
  amount, never provably the missing half.
- **Not new:** a bodiless contract that mints permission (`ensures(r, r == v && owns(*r))`) is as wrong over `const int *v`
  as it is today over `int *v`.

**4. A scalar of static storage** (Part G1). A named constant (0017) keeps its folded uses. Where the unit takes its
address it is also a read-only block of one cell (`Global::read_only`; the value row is its initializer's value). A `static
const` scalar local is a named constant of its function (checked as 0017 item 4 checks one; a C++ initializer that names a
local stays refused), and a block of the function's when its address is taken. A `const` function pointer of static storage
is such a block. The places of `&K`: a read through it, an argument for a parameter with a `reads` atom or none, a pointer
local's initializer (0075 item 6 (iv)), a null test. Record 0075 item 9 applies, one cell wide. Question 841's rule covers
a header's `static const` once it has an address; a `pure` function, predicate or lemma that names `&K` is refused.

**5. A structure of static storage** (Part G2). `const struct S g = {...};` (a global, a `static` local) with a braced
constant initializer is a read-only block with, per leaf, a mutable structure global's rows (0044 item 8) at `write / 2`,
**every value known** (whatever the linkage: no unit may write a `const` object). Leaves: integers, `bool`, enumerations,
pointers (null or a global's address), function pointers, arrays of integers or characters, nested structures. Places:
`g.x`, `g.a[i]`; `&g` and `&g.x` as item 4's; a copy from it; a by-value argument. A contract or loop clause may read `g.x`
(the function is a holder), with record 0075 item 11 (b)'s exceptions.

**6. What the read-only machinery learns** (Parts G1, G2, A): `ro_k1` and `ro_walk` (`Deref(GlobalAddr)`, `MemberAddr`);
`program_start_method` (its structure and scalar branches test `read_only` first: today they would hand out `write`); the
group builder per leaf with a share (`array_leaf_start_rows`, `agg_array_start_rows`, `matrix_start_rows` take one); one
`HeldGroup` per leaf **and one liveness term per block**; every leaf's rows at a `return` and before a holder's call (today
`rows[0]`, `rows[1]`); the contract read's framing and the pre and post agreement; `held_keys` (no cell place for a
read-only block in the entry's loops); `make_unknown` never reaches one; the lint's `ROBlock` with several leaves, and
`ro_is_facts_row` with a structure's `len(member(..))` conjuncts (which ends today's false refusal of a structure global
beside a `const` array, `m4.8.md`).

**7. Arrays** (Part A). Element kinds `bool` and enumerations; an array reached through a typedef, an alias or `typeof`; of
structures (item 5's leaves per element); of rows; of pointers (null or a global's address; a literal element: refused,
M8); one of static storage without an initializer (zeros, internal linkage); each also as a member of a `const` structure
and as a frozen local (`elem_leaf_perm`, `row_perm`, `mat_perm` take the share). A `const` row parameter is a pointer type
like any other after item 3.

**8. `sizeof("abc")`** (Part Z): the constant, where the literal passes record 0075 item 10 (d)'s written-literal test.
**9. Left out on purpose:** §2's "Not built".

**10. Members** (Part M; amended at its session before code, with the advisor's read). A `const` member's leaf is at the
const share in every object of static or automatic storage, from the end of that object's initialization; in a heap block
at `write` (1507). A whole-object atom, copy or lend over a structure type with `const` members asks and gives the const
share on those leaves; `owns_block` and `free` ask `write` of every leaf.

**11. A read-only block's address as an initializer** (Part P). (a) A `const` pointer of static storage so initialized is
a named constant whose value is that address: its uses fold to it. (b) A mutable pointer global so initialized:
`program_start` states its value; every function that names it holds the block's group; `p == K` is accepted as a
designation in a contract and in code.

**12. A string atom on a result** (Part S). In an `ensures`, `cerastes_string(r)` over the result, beside `s <= r && r <= s
+ cerastes_strlen(s)` for a string parameter `s` of the same contract and under the same guard, states no permission: `r`'s
string is the rest of `s`'s, and `cerastes_strlen(r)` there reads `cerastes_strlen(s) - (r - s)`. In a caller, a pointer
local whose one initializer is such a call and which is never assigned is tied to the root of the argument for `s`, with
0075 item 6's rows for a string-rooted argument and the result in the argument's place; where it may be null, under `r !=
NULL`.

**13. Categories and tags:** none new. `permission` gains "writes to the `const` object `x`" where the store's root is known.
**The lint** (record 0067; default deny), `lint_freezes`: an `exhale` with an amount only in item 2's shape, once per frozen
local, behind its `internal` rows; that local's exits and loop rows at `write / 2` after the freeze in the text and at `write`
before it (`lint_scope_exits` reads arrays of aggregates only); items 4 to 7's group shapes by their exact texts. That a
frozen local is exactly a `const` object is not derivable from the text: an admission in `internal/notes/s9.md`, with
`viper_mutate.py` on the twins as its check.

| Table | Question | Expected; else |
|---|---|---|
| T-L (edg-backend, Part L's first build; 30 min) | which programs of the tests, examples, long tier and self-test cases have a frozen local | some dozens; each keeps its verdict; a changed verdict or a newly refused program: stop |
| T-I (edg-backend, IL evidence from the il-analyst, before Part L's code; 45 min) | where each kind of initialization of a `const` local ends, C and C++: constants at the declaration, pending dynamic ones, a string, a copy, a zero fill, none | one statement per kind; a kind whose end is not one statement stays refused (M8); counsel is told |
| T-P (il-analyst-L, before Part L's code; 45 min) | every row of `lower.cpp` that states a local's permission as `write` or a bare `acc`; which run for a cell before its declaration (`ret`, `leave_to`, a loop's places) | `scope_exit`, `array_scope_exit`, `ap_perm`'s three users, each by the lowered-freeze set; any other reachable row takes the share or its form stays refused; counsel |
| T-F (test-mutator, per part, on its first build) | the outcome of every pin §2 lists for the part, both modes | the listed outcomes exactly; any other, and every "survey" pin: one question to the owner before the commit |
| T-C (il-analyst-V, read-only, before Part C's code; 30 min) | which rules of `check.cpp` lean on "a contract never crosses `const`"; what 0037 item 12 still refuses across `const` | none lean on it (`TrustedPointerEq`, `pure_compares`, `may_write_through` do not); one that does: counsel, and Audit C is told |
| T-A (il-analyst, IL evidence, session 2; 30 min) | is `address_taken` set on a named constant whose address is taken in code, in a contract, in an initializer; is `g.x` folded | code: yes; a site that does not set it stays refused; a folded `g.x` reads the leaf's value from `Global::leaves` |
| T-S (il-analyst-L, session 4, before Part S's code; 45 min) | the planning's `ts_tie.vpr` on that day's tree, and the result used where it may be null | verifies under 15 s; the three twins and the null one fail at their rows: build; else pin (M8), counsel, the owner at the close |
| T-P2 (il-analyst-L, session 4, before Part P's code; 90 min) | item 11 by hand: `main` reads `*gp` after `program_start`; a function with `gp == K` in its `requires` reads `gp[1]`; twin: `gp` reassigned | the two verify, the twin fails: build; (a) alone if only it works; else pin (M8) |
| T-M (il-analyst-V and -L, session 5, before the amendment; 90 min) | every reader of `obj_cells` and `object_leaves` that writes a permission amount; which are silent for a leaf at the half | a share per site; over about 40 sites, or a site with no fail-closed answer: item 10's atoms ask `write` (pinned, M8) and the owner is told |

## 4. The sessions

**Session 1: Step 0, Commit R, Part L (Commit 1), Part C (Commit 2).**
- **Step 0** (edg-backend): submodules, build, `S/tools/`, the frozen base (README last), the baseline (`regen_vpr.py`, the
  self-test's files, `rejections.py` with raw texts), the watchdog; `S/tools/unfreeze.py` (after S14's `unwand.py`) with its
  test. Meanwhile the orchestrator writes record 0078 from §3 and gets **the advisor's read**; il-analyst-V writes
  `S/interface-notes.md` within 30 minutes (the three fields, the lowered-freeze set); tables T-I and T-P.
- **Part L (Commit 1).**
  - *edg-backend:* the frozen test, `freezes` by T-I in the five functions of §1, the structure gate, the function-pointer
    local, the own-initializer refusal, `Param::frozen` from `var_quals`, `local_const_use`; `internal/encoding.md`.
  - *il-analyst-V:* the fields, the builder, `mark_address_taken`, `frozen_rules`, `goto_problems`.
  - *il-analyst-L:* `freeze` with its `internal` rows, its two call sites, the lowered-freeze set, the share in `scope_exit`,
    `array_scope_exit`, `ap_perm`, `range_perm`; `src/viper/selftest_cases104.inc`. Compared against `cl_frozen.vpr`.
  - *lint-owner:* `lint_freezes`; `lint_mutate.py` classes: the freeze dropped, doubled, at another amount; an exit at `write`
    after a freeze; a half exit before one or without one; a loop row at the wrong amount.
  - *test-mutator:* positives `const_obj_local_*`, one per form of §2's row L and per lend (`reads`, `reads_range`, a string
    parameter), and: a parameter declared without `const` first; a declaration in a loop body left by `break`, `continue`
    and `return`; **a `return`, a `break` and a `goto out` before the declaration**; a loop before it; a copy from a `const`
    structure. Twins: a callee that keeps a read share (`lifetime` at the exit), a wrong value, a `goto` over an array's and
    a structure's declaration, the local in its own initializer. T-L, T-F. Both modes.
  - *Proofs:* `unfreeze.py` exact; the changed programs are T-L's and keep their verdicts; the rejection corpus identical in
    tag, line and text but for Part L's flips; the self-test's files but for `104`; the lint over the final cut.
  - **Audit L (Opus, 60 min):** a path that skips the freeze, meets it twice, or exits at the wrong amount before or after
    it; a jump over the declaration in every statement form; a `const` cell neither frozen nor refused; a row that still
    says `write` after the freeze. **Audit LL (Opus, 30 min):** the lint.
- **Part C (Commit 2; §1's rule).** *edg-backend:* item 3's sites; T-C from il-analyst-V first. *test-mutator:* T-F on the
  first build, then the flips; positives `const_conv_*`, one per bullet of item 3: `find` over a string and over a range with
  `return (char *)(s + i)` and callers that read, and that write where they own the buffer; `owns(*p)` over a pointer to
  `const` given a mutable object; `owning const int *p` freed through a cast. Twins beside the flipped pins: a write through
  `find`'s result into a literal, a read-only array and a frozen local; a write through `(unop *)t` into a frozen and into a
  static table; `owns` lent a `const` array; `free` of a frozen local's address. *il-analyst-L and lint-owner:* nothing (no
  Viper changes); session 2's surveys, read-only. *The orchestrator:* the records' amendments, the pages' sentences.
  *Proofs:* the regeneration is Commit 1's byte for byte; the rejection corpus differs in tag and line by the flips only,
  and in text only where a listed refusal is reworded.
  - **Audit C (Fable, `xhigh`, 120 min; the session's one Fable audit):** item 3's list of `const` objects, each shown below
    `write` or refused; a wrong program that verifies through a conversion, a comparison, an atom or `owning` over `const`;
    the sums; the surveys' six traps (`const` locals at `write`; `const` members under `owns(*p)`: refused until Part M;
    compound literals; a header's `static const`; a `pure` body that names `&K`; `program_start` and a read-only block that is
    no array); a `const` cell that reaches Viper unfrozen; Commit 1's fixes.
- **The close:** the full check (§7), proposed as one joint check with S14's session 2 where both end the same day; the merge
  of `main`; the handoff says that the pin move may start.

**Session 2: Parts G1 (Commit 3) and G2 (Commit 4).** *edg-backend:* `encode_named_variable`, `address_of`,
`static_local_decl`, `global_vtype`, `read_struct_global_init`, the function-pointer gates (`encode_body`'s too), the
private-name exemption, `mention_use`. *il-analyst-V:* `ro_k1`, `ro_walk`. *il-analyst-L and lint-owner:* item 6.
*test-mutator:* `const_stat_*` positives and one twin per row of the groups (a wrong value read through `&K`; a store
through `(int *)&K`; a callee that keeps the share; a holder's loop; a `static const` in a recursive function; a member
claimed wrong; two blocks). **Audit G (Fable, 120 min):** a read-only block handed `write` anywhere; a leaf without its rows
at a return or a call; the liveness counted twice or not at all; a value the unit cannot know. **Audits G1, GL (Opus, 45 min).**

**Session 3: Parts A and Z (Commit 5).** As session 2 for item 7's shapes, and frozen locals of those shapes. **Audit A
(Fable, 90 min):** the shares of the three builders. **AL (Opus).**

**Session 4: Part S (Commit 6), Part P (Commit 7).** T-S and T-P2 first, each with its pin if it fails. **Audit P (Fable,
90 min):** a read through a pointer global that no longer points at K. **Audit S (Opus, 60 min).**

**Session 5: Part M (Commit 8), Part D (Commit 9), the close.** T-M, item 10's amendment with **the advisor's read**, then
code. **Audit M (Fable, 120 min):** a `const` member written through any atom, copy, lend or cast in an object of static or
automatic storage. **ML and the pages' audit (Opus).**

**Split points:** after each commit. If session 1 reaches its 10-hour point or a compaction before Commit 2 has begun, Part
C opens session 2 (still before the pin move; the handoff says so). A part not reached moves to the next session of this
plan. Sessions used against planned go into each status entry; at ten sessions the next step is a question to the owner.

## 5. The time rule

A new test over 120 s alone is made smaller or goes to `tests/long/`. A changed program that slows by more than half is
reported with its times before the commit.

## 6. Ensemble (1401: Fable twice a session at most)

- **The orchestrator** (Opus, `xhigh`): the record and its amendments, the pages, every briefing at spawn, every commit,
  `S/orchestrator-state.md`.
- **`advisor`** (Fable): one read a session, of the rule text that session files (session 1: record 0078; session 5: item
  10's amendment; sessions 2 to 4: the items their tables changed, else none). 1513 where it is refused.
- **`counsel`** (Opus): the orchestrator's checkpoints (before each commit, a split point, the close) and question batches;
  the Sonnet agents' own advisor, at most three calls an agent a part. A change of rule text, of scope or of an `expect:`
  line goes to the orchestrator; an unsound question to the owner at once.
- **`soundness-auditor`**, a fresh instance per round: Fable for the one audit §4 names per session (C, G, A, P, M); `model:
  opus` on the call for every other round and every re-read of a fix (30 min, scoped to its diff).
- **Sonnet agents, one owner per file:** edg-backend (build, tools, lanes, `src/backend`, `internal/encoding.md`, the full
  check); il-analyst-V (`src/vir/vir.*`, `check.cpp`); il-analyst-L (`src/vir/lower.cpp`, the new `.inc`); test-mutator
  (`tests/`, doc examples, `viper_mutate.py`, the mutation lane with its own `--vpr-dir`); lint-owner, a test-mutator instance
  (`scripts/lint_viper.py`, `lint_mutate.py`, their tests). In session 1 nobody edits §1's middle column.
- The handoff's §4 holds the agents' standing rules (reports to `S/<role>-report-<k>.md`, replacement at about 350k tokens,
  one `run_tests.py` runner per machine). Shares of the 6 local runs: test-mutator 3, an auditor 1, the others 2.

## 7. Test budget

| Run | When | Expected |
|---|---|---|
| the baseline | Step 0 of each session; after a merge of `main` | recorded |
| §3's tables | as they say | their rows |
| the proofs (`unfreeze.py`, rejection tags, lines and texts, self-test cases, the lint over the final cut) | before each commit | as written |
| new and changed tests through `run_tests.py`, once each, timed, both modes | with their part, on a build no queued fix replaces | as written |
| `test_lint_viper.py`, `test_lint_mutate.py` through `run_selftests.py` | before each commit with a lint change | pass |
| an auditor's probes | its time box and share | reported |
| `viper_mutate.py` on the new must-fail tests | after Commits 2, 4, 5 and 8, background lane (Part L's freeze is killed only by Part C's twins) | each row of items 2 and 4 to 7 killed by a named test, or listed with its reason |
| `scripts/run_contracts.py` at levels 1 and 2 over the new verified programs with a `main` | each commit | none stops |
| `scripts/build_docs.sh`, `check_doc_examples.py --html build/doc`; `static-stages.sh` | each commit with a page; before the box | clean |
| `CERASTES_LONG=1 scripts/check.sh` | once a session, after its last code change; a joint check where another session ends the same day | green |

No other run. A test lost to the 300 s limit in the full check is run alone before anything is concluded.

## 8. Questions, stop rules, acceptance, verification

Question numbers 1520 to 1599. A question goes to counsel first; one that blocks a commit or a part goes to the owner at
once by the handoff's §4 (never the question dialog). **Stop and ask:** an `expect:` line or a golden outside §2's known
flips; a change `unfreeze.py` does not prove; a wrong program that verifies and has no fix inside its part; an existing
program newly refused or with another verdict; an `inhale`, an axiom or a trusted row; an `exhale` outside item 2's shape;
a `const` object that reaches Viper at `write`; a piece of Part C in a commit of its own; an edit in §1's middle column
during session 1; an EDG change; a Silicon option; anything of another session's. A finding that fails closed and is still
open after three rounds is pinned with a home and committed. A form the work turns up that is not in §2 is pinned at once
(M8) and listed as a deviation.

**Acceptance.** Commit R with the advisor's read before code. **Commit 1:** the planning's program and Part L's positives
verify in both modes; `unfreeze.py` exact; T-L's programs keep their verdicts; Audits L and LL passed. **Commit 2:** one
commit; the known flips at exactly their outcomes, the surveyed ones on the owner's word; a `strchr`-style function with a
`const` parameter verifies with its callers; every refusal item 3 lifts has a positive and a must-fail twin; the
below-the-pointee pins untouched; Audit C passed. **Commits 3 to 8:** the same for their items, each table's outcome
recorded. **Commit 9:** the pages and the tutorial say what is built and what §2 leaves out; record 0078 "As built". Each
session: its full check green (or the joint one recorded as owed), its Fable calls by name in the status entry, the cleanup
per machine. The row closed in `plan.md` and `internal/notes/done.md`.

**End to end:** `build/cerastes verify` says `verified` on `tests/memory/const_obj_local_array_loop.c` and
`tests/memory/const_conv_find_string.c`; `--keep-vpr` shows one `exhale ... write / 2` per frozen local and its exits at the
half; `tests/memory/negative/reject_contract_qualifier_result.c` reports `permission` at line 15; a program without a `const`
cell keeps its Viper byte for byte; `python3 scripts/run_tests.py tests/memory` over `const_obj_*`, `const_conv_*` and
`const_stat_*` passes.

## 9. What the planning session left (on `s15`, documents only, nothing pushed)

- This file; `internal/pending/s15/planning/`: the three surveys and the cold read (from the agents' transcripts),
  `spikes.md`, and under `spikes/` the programs, their Viper, Silicon's outputs, `run.sh` and `sil.sh` (both hard-code S14's
  frozen build of that day: copy and re-point).
- `internal/questions.md`, "The planning of S15 (2026-12-25): questions 1500 to 1514"; `internal/notes/s15.md` rewritten
  (it points here and corrects the inventory); `plan.md`'s row 8 ("planned": 5 sessions, likely 6) and its scope sentence.
- **S15's passages in `internal/handoff.md`** (to put back after a conflict with `main`): "Start S15's session 1" in §2; in §3
  "S15 `const` objects", with "for the pin move, S15 merged means Commit 2 in `main`" and the Fable read owed, if any.
- The status entry, with the start-up reading measured. **Changed after the approval** (the reading budget; nothing of scope
  or rule text): §0's "Read at start", cut from 191 KB as first listed to 107 KB by sending five record items to the
  briefings and four to session 2.
