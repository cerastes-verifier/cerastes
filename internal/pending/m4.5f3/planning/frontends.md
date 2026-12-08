# Fold/unfold placement, wands and buffers in Viper front ends: survey report

Tags: [read: source] = read in the named file; [inferred] = my reading of what the evidence implies.
Nothing was built or run. Clones are shallow.

Commits read:
- Prusti `viperproject/prusti-dev` @ 682edd0677366365f2ea07c1c20cd11c5762dcab. The `pcg` submodule (`prusti/pcg`, the Place Capability Graph analysis) is not cloned, so its internals were not read.
- Nagini `marcoeilers/nagini` @ c4679cffcd743a87db1ffc2cf37eb112168627e5
- VerCors `utwente-fmt/vercors` @ b3e46a28a33f8c91a40ab71bed83f8b985476644
- Gobra: the copy bundled in the Fusion artifact (Zenodo 10.5281/zenodo.20955382 v1.0.1). It has no `.git`, so there is no commit hash. Paths below are relative to that bundle's `gobra/` directory. **This copy contains Fusion's experimental `tryfold` package, which is not stock Gobra** (see 2).
- Silicon @ 6b540aa45e5af214f4727b7be463ce84b328fabd, Silver @ f02e7010639f314447d74732146644565aa8d135 (cerastes's pin)

## 1. The Viper tutorial on magic wands

Sources: https://viper.ethz.ch/tutorial/magic-wands.html, the next chapter https://viper.ethz.ch/tutorial/magic-wands-package.html, and the one-page print version https://viper.ethz.ch/tutorial/print.html, which holds all chapters.

**What wands are for.** [read: tutorial] The chapter opens with a note: "this section introduces a somewhat advanced feature of the Viper language, which users who are just starting out with Viper may wish to skip over for the moment."

**It does compare wands with list-segment predicates.** The paragraph reads: "Directly specifying such prefixes (or more generally, instances of data structures with a 'hole'), tends to lead to auxiliary predicate definitions (e.g. an lseg predicate for list segments), which in turn necessitate additional lemmas or ghost methods for converting between multiple views of the same structure. Viper includes a powerful alternative mechanism, which is often useful for evading these problems: the magic wand connective." The chapter gives no measurement and no cost comparison. The claim is qualitative.

The segment predicate itself appears earlier, in the Predicates chapter. Its two versions are `lseg(first, last, values: Seq[Int])` and `lseg(this, last)` with a `values` function (print.html, Predicates and Functions chapters). Those chapters use it for `removeFirst`, `prepend` and `append` exercises. They do not put it in a loop and do not mention wands.

**Semantics.** [read: tutorial] "A magic wand instance A --* B abstractly represents a resource which, if combined with the resources represented by A, can be exchanged for the resources represented by B." For a traversal, "A could represent the permissions to the postfix of a linked-list (where we are now), and B could represent the permissions to the entire list; the magic wand then abstractly represents the leftover permissions to the prefix." The tutorial's loop invariant is `list(tmp) && list(tmp) --* list(l1)`.

**Operations.**
- `apply A --* B` consumes the wand and A, and produces B.
- `applying (A --* B) in e` is the expression form.
- `package A --* B { ghost ops }` creates a wand.
- A wand is also a resource: it can be inhaled, exhaled, and written in invariants.
- `old[lhs](e)` can be used only on the right-hand side of a wand. It evaluates `e` in the state of the wand's left-hand side. The tutorial uses it for `elems`.

**What a `package` needs.** [read: tutorial, Package operations section]
1. A subset of the current state (the "footprint") must be identified as sufficient. Given the left-hand side plus the footprint, the right-hand side must be producible. Footprint permissions are consumed from the current state: "the permission to l1.next has been used up in the wand's footprint."
2. The footprint is chosen by matching the right-hand side against the left-hand side first and then the current state. It is not given by the user. The tutorial points to the ECOOP'15 paper for how footprints are chosen.
3. Ghost operations in the braces may be needed to get from left-hand side plus footprint to right-hand side. In the example it is `fold list(l1)`, inside the package block. In the loop it is `fold list(prev); apply list(prev) --* list(l1)`, which uses the previous wand. So each loop iteration packages a new wand that chains the old one.
4. The tutorial's exercises say removing the `fold` gives an error and that moving an `assert acc(l1.next)` after the package fails.

**Costs, incompleteness, tool limits.** The wand chapters say nothing about cost, incompleteness or tool limits beyond the "advanced feature" note. The word "incomplete" in the tutorial refers only to quantifier triggers. The `@exhaleMode`, `@moreJoins` and similar per-method annotations are described generally (print.html), not in relation to wands. The only further reading it gives is the ECOOP'15 paper and the online examples repository.

## 2. Who places fold/unfold, per front end

### Prusti (the current main-branch rewrite, `prusti-encoder`)
- **Who places them:** an analysis. [read: `docs/dev-guide/src/pipeline/prusti.md:5,37`] "`fold`/`unfold` statements, magic wands and other ghost code of impure functions are derived from the results of the PCG (Place Capability Graph) analysis of their MIR."
- **How the encoder uses it:**
  - `prusti-encoder/src/encoders/mir_impure.rs:1055` (`pcg_repack`) maps PCG `RepackOp::Expand` to `data.unfold(...)` and `RepackOp::Collapse` to `data.fold(...)` (lines 1073-1110). The PCG decides where. The encoder only translates.
  - `fold_or_unfold` (line 533) does the same for borrow-graph edges.
  - Shared references are never unfolded: "for immutable refs we only use snapshot read/writes" (line 547).
- **Depth for recursive types:** the PCG expands the places the MIR code names (`(*x).next` and so on) and collapses them again. So depth follows the program's place expressions, not the type. [inferred from the above plus `docs/dev-guide/src/encoding/types-snap.md:272`, "the snapshot function cannot completely unfold potentially unbounded recursive types".]
- **What the user still writes:** specs (pre/postconditions, `body_invariant!`, `#[after_expiry]` pledges). No fold/unfold. Type predicates are generated from Rust types (`prusti-encoder/src/encoders/ty/kinds/*.rs`).
- **Wands:** yes. They are generated, not written. Reborrows and function calls with lifetimes produce `package`/`apply` (`mir_impure.rs:772-830`, `package_wands` at line 2321, `pcs_package_script` at line 876). They come from borrows and from pledges (`#[after_expiry]`, `docs/user-guide/src/verify/pledge.md`).
- **Documented incompleteness:**
  - `docs/user-guide/src/verify/loop.md`: "Loans that cross a loop boundary (e.g. loans defined outside the loop, expiring in the loop): Not supported yet."
  - `mir_impure.rs:779-782`: "a hack to get around the fact that Viper doesn't support hyperwands."
  - TODOs: "this applies *all* the wands for the referenced function call" (line 787) and "wands" (`ty/generics/trait_impls.rs:116`).
  - Array and slice expansion with `from_end` constant index is `todo!()` (`mir_impure.rs:520`).
- Note: the old `prusti-viper/src/encoder/foldunfold` algorithm no longer exists in this tree.

### Gobra
- **Stock Gobra: the user writes them.** [read: `docs/tutorial.md:360`] "Gobra requires an additional `unfold` annotation... Conversely, the `fold` annotation exchanges the predicate body with the predicate instance." Line 373 adds `unfolding ... in` for contexts where statements are not allowed. For interface implementation proofs: "Gobra uses a simple heuristic that fails if the proof requires folding and unfolding of predicates" (line 546).
- **Fusion's `tryfold` (in this bundle, off by default):**
  - Config: `src/main/scala/viper/gobra/frontend/Config.scala:85, 1020-1068`, `--tryFold` described as "Experimental: enable tryFold mode for Silicon."
  - It is a verify-fail-search loop. `tryfold/TryFoldWorklistEngine.scala` re-verifies and reads the Silicon failure state. It enumerates fold/unfold annotation sequences along paths of a predicate dependency graph. Defaults are path depth 3, 5 concrete candidates per path and 64 children per failure (`Config.scala:87-89`). `TryFoldInsertionPlanner.scala` inserts the winner at the error location or at a return marker. The directives are `Fold`, `Unfold` and `DeferFold`.
  - Paper: `paper.txt` in the Fusion artifact, "Fusion: A Fold and Unfold Annotation Synthesis Tool for Viper-Based Verification" (Lee, Klose, Lee, Müller, Oh, 2026).
- **Wands:** user-written `package ... --* ... { }`, `apply`, `old[#lhs](...)`. They are tested in `src/test/resources/regressions/features/wands/{list,ghost-list,wand-simple-01,wand-fail-01}.gobra`. The tutorial does not mention wands (grep for "wand" and `--*` found nothing).

### Nagini
- **The user writes them:** `Fold(...)`, `Unfold(...)`, `Unfolding(...)` in `nagini_contracts`. They are translated one-to-one in `src/nagini_translation/translators/contract.py:438-559`.
- **The only automatic placement** is lock invariants. `translators/call.py:719-732` ("Automatically fold/unfold the invariant predicate") unfolds after `acquire` and folds before `release`. `call.py:339-353` folds a lock's invariant before the constructor call.
- **Wands:** none exposed. `nagini_contracts/contracts.py` has no `Package` or `Apply`. `wand`, `package` and `apply` appear only in `lib/constants.py:178-205` as reserved Viper names. [read: grep]

### VerCors
- **The user writes them** (`fold`, `unfold`, `\unfolding ... \in`): `src/parsers/antlr4/SpecParser.g4:73-74, 267, 292`. I found no automatic fold/unfold pass in the source tree. [read: grep over `src/`; a miss is not proof of absence]
- **Wands:** user-written and passed through. The parser has `apply` (`SpecParser.g4:72`). The AST nodes are `Wand`, `WandPackage` and `WandApply`, which become `silver.MagicWand`, `silver.Package` and `silver.Apply` (`src/viper/viper/api/transform/ColToSilver.scala:547, 904, 918`). Tests are in `test/main/vct/test/integration/features/MagicWandSpec.scala` and `examples/WandSpec.scala`.
- Documented caveat: the tree-wand examples run with `--backend-option --moreJoins=2` (`WandSpec.scala:10-12`), and the examples are Silicon-only (`// tools silicon`). Nothing states why. [inferred: it is a performance setting, as in the Silicon option text.]

## 3. Traversals that keep their structure

- **Gobra, wand.** `src/test/resources/regressions/features/wands/list.gobra` (iterative `Append`). Predicate `Mem` is null-guarded and recursive. The loop invariant is `tmp.Mem() --* (l1.Mem() && elems(l1) == old(...[:index] ++ old[#lhs](elems(tmp))))`. Each iteration does `unfold tmp.Mem()`, advances, then `package tmp.Mem() --* ... { fold prev.Mem(); apply prev.Mem() --* ... }`. After the loop it does `unfold; assign; fold; apply`. It is the tutorial's example transliterated. `ghost-list.gobra` is the same with `decreases tmp.Mem()` on the loop. The predicate instance serves as the termination measure.
- **VerCors, wand, list.** `examples/concepts/wand/ListAppend.java` (`append_iter`). The predicate `list(seq<int> c)` is guarded with `next?.list(c.tail)`. Ghost `prefix` and `suffix` carry the sequences. The invariant is `cursor.list(suffix+L2) -* this.list(L1+L2)`. Each iteration repackages: `package ... { fold tmp.list(...); apply tmp.list(...) -* ...; }`. The `get_next()` helper in the loop guard does `unfold`, return and `then fold`.
- **VerCors, wand, tree.** `examples/concepts/wand/TreeWandSilver.java` (BST node deletion). It walks down a tree keeping `cur.state_contains(...) -* top.state_contains(...)` (lines 59-94). Run with `--moreJoins=2`.
- **VerCors, no recursive predicate, C.** `examples/concepts/c/xor_linked_list.c` (lines 28-37). The list is a ghost `seq<struct Node*>` of node pointers with `\forall* int i = 0 .. length+2; ... Perm(*nodes[i], write)`. It uses quantified permissions over the sequence index and no recursive predicate.
- **Nagini, segment predicate with lemmas.** `tests/sif-true/verification/examples/no_obligations/secc-db-pred.py`. The segment predicate is `ar_sec(a, n)` (n-node segment starting at `a`). The lemma methods are `ar_sec_snoc`, `ar_sec_join`, `split`, `expose` and `cover`, each a body of `Unfold`/`Fold` calls. The loop (`lookup`, lines 105-120) has invariants `ar_sec(p, len-i)`, `ar_sec(elems, i)` and `ar_sec_last(elems, i) is p`, so it keeps the prefix as a segment (the "growing prefix" form). It is a SIF-mode test adapted from SecC.
- **Prusti, no loop example found.** I found no Prusti test with a loop that walks a linked list and keeps it.
  - `prusti-tests/tests/verify/pass/magic-wands/from_nth.rs` walks a list by recursion (`from_nth(r: &mut List, n)` with `#[after_expiry(r.len() == n + before_expiry(result.len()))]`). The pledge is the wand.
  - The only loop over a list is `Drop` in `prusti-tests/tests/verify/pass/larger/first-final.rs` (lines 164-175). It consumes the list (moves nodes out) and does not keep it.
  - `loop.md` says loans crossing a loop boundary are unsupported. [read: grep over tests; a miss is not proof of absence]
- **Viper tutorial itself:** the same example in Viper (section 1 above).

## 4. Buffers of unknown length

- **VerCors C:** quantified permissions over a range, plus a length term. [read] `examples/concepts/c/vector_add.c:10-15`: `\pointer_length(a) >= n` and `(\forall* int i; 0<=i && i<n; Perm(a[i], 1\2))`. `pointer_array.c` uses `\forall* int i = 0 .. 10; Perm(a[i], write)` and `\pointer_length(c) == 10 * 5`. C strings: I found no `strlen`, NUL-termination or `char*` string support in `examples/concepts/c` or `src` (matches only in the SMT-LIB string feature and one VerifyThis PVL example). [read: grep]
- **Gobra slices:** quantified permissions, built in. [read: `src/main/scala/viper/gobra/translator/encodings/slices/SliceEncoding.scala:139-140, 175, 228`]: "inhales forall i: int :: {loc(a, i)} 0 <= i && i < [cap] ==> Footprint[ a[i] ]". `docs/tutorial.md:292-297` states the choice: recursive predicates are "a natural choice for modeling entire data structures which are traversed in an orderly top-down fashion", and quantified permissions suit "random-access data structures such as arrays". Strings are immutable values in a domain (`translator/encodings/StringEncoding.scala`), with no permissions.
- **Prusti:** array elements are expanded one at a time. The array predicate is opaque and has an `index(ref, i)` predicate, with `fold_index`/`unfold_index` methods and a frame function (`prusti-encoder/src/encoders/ty/kinds/arraylike.rs:60-170`). The PCG expansion carries an `Index` guide. Slices and `Vec` are specified through pure snapshot functions (`len()`, indexing) and `forall` over values (`tests/verify/pass/slices/slice-split.rs`). Quantified permissions over a range did not appear in the files I read.
- **Nagini:** a `list` is one field `list_acc : Seq[Ref]` (`src/nagini_translation/resources/list.sil:8`). Its length is `|self.list_acc|` and it needs `acc(self.list_acc, wildcard)`. So the whole list is one permission over a sequence value, and no per-element permissions exist.
- **No tool uses a wand for a contiguous range.** Wands appear only for structure prefixes (lists, trees, borrows). [read: grep over the four sources; a miss is not proof of absence]

## 5. Silicon's wands (pinned 6b540aa4)

- **`package`** is `magicWandSupporter.packageWand` (`src/main/scala/rules/MagicWandSupporter.scala:235`). The doc comment cites Malte Schwerhoff's PhD thesis (ch. 3, 5) and Nils Becker's BA report. The algorithm:
  1. Produce the left-hand side with a fresh snapshot root.
  2. Execute the proof script with `reserveHeaps = [hUsed, hOps, hLHS, ...]` and `exhaleExt = true`. Each ghost operation (fold, apply and so on) takes permissions from the lower heaps ("transferring") and adds new chunks.
  3. Consume the right-hand side. The permissions taken from the outer heap become the footprint, and the wand chunk and its snapshot function are created (`createWandChunkAndRecordResults`, lines 306-345).
  - If every branch is inconsistent, a chunk is still created (line 412).
- **`apply`** is `applyWand` (line 455): consume the wand, consume the left-hand side, label the heap `lhs`, look up the right-hand-side snapshot by applying the left-hand-side snapshot to the wand's snapshot function, produce the right-hand side, then consolidate. A comment says that equating the two snapshots "is sound iff a wand is applied only once", which is why a snapshot function is used.
- **Executor:** `Executor.scala:651-690` (`ast.Package`) and `ast.Apply` call these. A `triggerWandIfNeeded` step handles quantified wand chunks (`HeapSupporter.scala:549`).
- **Quantified wands** exist (`QuantifiedMagicWandChunk`, `QuantifiedChunkSupport.scala:481-561`). Fractional wands do not exist (`Consumer.scala:575-577`: "Since fractional wands do not exist").
- **Stated limits and comments:**
  - `MagicWandSupporter.scala:254-256`: branch parallelisation during package is disabled because "some of the runtime assertions in the code below crash".
  - `Executor.scala:272`: "TODO: BUG: Variables declared by LetWand show up in this list, but shouldn't!"
  - `Executor.scala:576-584`: an issue #996 workaround for duplicate permissions while packaging.
  - The proof-script `unfolding` and `applying` are executed through the same `exhaleExt` machinery.
- **Options and exhale modes** (`Config.scala:557-585`):
  - `--exhaleMode` is 0 greedy (the default), 1 more-complete, 2 more-complete on demand.
  - `--exhaleModeQP` defaults to complete (1).
  - `--moreJoins` is off by default.
  - There is no wand-specific option. `MoreCompleteExhaleSupporter.scala:95` handles the wand sort, so wands are in the more-complete path too. `--maskHeapMode` is experimental and treats wand chunks as `BasicMaskHeapChunk` (`MaskHeapSupporter.scala:1253`).
- **Release-note history** (`silver/ReleaseNotes.md`; the wand-related items are on lines 37, 203, 253, 314 and 324-340):
  - A "long-standing unsoundness and incompleteness related to packaging magic wands" was fixed (Silicon#757).
  - Snapshot encodings for wands and `applying` were repaired (#836, #985).
  - Quantified magic wands were an unsoundness source (Carbon#473, Silicon#985).
  - [inferred] So wand packaging has been a recurring site of bugs.
- **Termination and predicates:** the termination plugin (`silver/src/main/scala/viper/silver/plugin/standard/termination/`) handles loops with `decreases`, handles `Applying`, and replaces wand assertions by `true` in its checks (`ExpTransformer.scala:74, 196`). The `predicateinstance` plugin lets a predicate instance appear as a measure, which Gobra's `ghost-list.gobra` uses (`decreases tmp.Mem()`). I did not trace how the wand-carrying loop invariant interacts with the termination checks.

## 6. For cerastes [inferred]

These are my inferences from sections 1-5, kept separate from what I read.

**(1) Where fold/unfold go.**
- Nagini and VerCors (Silicon-style front ends) and stock Gobra leave placement to the user, apart from Nagini's lock invariant. Only Prusti automates it, and it relies on a dedicated analysis (the PCG) over a language with ownership types, where the place expressions in the MIR give the expansion tree.
- cerastes's rule ("unfold before a dereference, fold one level at hand-over") resembles what the PCG derives for Prusti. The difference is the one level.
- Fusion's search is the only evidence on a search approach. Its bounded defaults (depth 3, 5 candidates per path) suggest the authors expect short fixes, and it is driven by verification failures. So it complements a rule-based encoder and does not replace it. I have not read the paper's evaluation here.

**(2) Loops that keep a structure.**
- The evidence has two working routes:
  - A wand `cur-suffix --* whole`. Gobra, VerCors and the Viper tutorial all have working list and tree examples with it. Each iteration needs a `package` with an inner `fold` and `apply`.
  - A segment predicate plus lemmas (Nagini's `secc-db-pred.py`), which needs `snoc`/`join`/`split` lemmas. This is the burden the tutorial names as the reason to prefer wands.
- Both routes require the user, or the front end, to write ghost code at every iteration. In all four tools no automation exists for it. The one tool that automates ghost code for loops (Prusti) treats loops as borrow-graph abstractions and lists loans crossing a loop boundary as unsupported.
- If cerastes generates the package block mechanically, the shape is fixed and short: `unfold`, advance, `package cur.P --* head.P { fold prev.P; apply prev.P --* head.P }`. That makes it a candidate for an encoder rule. I have not tested that it fits cerastes's non-ghost-variable model (the `prev` variable here is ghost).
- Wand costs are only partly documented. The tutorial states none. Silicon's history shows repeated soundness and incompleteness fixes in the area, and VerCors needs `--moreJoins=2` for its tree examples. Gobra, VerCors and the tutorial examples I read are all single-loop list or tree examples. I found none with nested or mutually recursive structures.
- The `old[lhs]` form is needed if the loop must also keep functional facts about the prefix. Without it the wand only restores permissions.

**(3) Buffers of unknown length.**
- All four tools use quantified permissions over `[0, n)` (VerCors C, Gobra) or one opaque whole-sequence permission (Nagini), or per-element expansion (Prusti). None uses a recursive predicate or a wand for a contiguous buffer. For a zero-terminated C string, no tool I read has an example. [read: grep]
- So any cerastes choice for `char*` (a quantified-permission range with a length ghost, or a sentinel-indexed predicate) has no precedent in these four front ends. It would have to rest on the Viper tutorial's quantified-permission chapters. I did not read those for this report.

## Gaps
- Not read: the PCG crate (Prusti submodule), the Fusion paper's evaluation, the Viper ECOOP'15 wands paper, and the tutorial's quantified-permissions chapters.
- Gobra has no commit hash (bundle without `.git`).
- Absence claims ("no automatic pass", "no wands") come from grep and directory listings of the shallow clones, not from exhaustive reading.
