# VeriFast survey: open/close, kept traversals, unknown-length buffers

Source: /home/mborland/Documents/verifast (generic2, 0fb63506). Tags: [read: path:line] or [inferred]. Not run, not built. All counts below are `grep -c` of the words open/close, so comments are included (upper bounds).

## 1. Automatic open and close

VeriFast's automation is a rule table consulted only when a consume finds no matching chunk. [read: src/assertions.ml:1088; the lookup at src/assertions.ml:1202-1213 concatenates `rules` (open/close rules) and `lemma_rules`, tries each, and on success retries the consume ("Consuming chunk (retry)"); if none works the error is "No matching heap chunks"]. Nothing is tried on a hit, and nothing is done eagerly before statements.

(a) Transitive auto-open for precise predicates. [read: src/assertions.ml:2086-2272 (rule), 1625-1738 (edge construction), 1868-1877 (transitive closure)]
- Precise = declared with `;` between input and output parameters (instance predicates too), and the compiler checks that the inputs fix the heap shape and the outputs [read: help/precise.html]. "VeriFast automatically performs certain open and close operations for precise predicates" [read: help/precise.html].
- Edges: for each precise predicate body, `find_edges` records every field/points-to chunk and every precise predicate call whose address and input arguments are "fixed" (`expr_is_fixed`: computable from the outer predicate's input parameters), under the branch conditions of `?:`/`if` that are themselves fixed [read: src/assertions.ml:1625-1700, 1757-1821].
- Trigger: a wanted chunk Q(args) is missing; the heap holds a chunk of a predicate P with an edge P to Q whose actual args and path conditions (checked with `ctxt#query`) match. The rule consumes P, produces its body, and repeats down the path [read: src/assertions.ml:2090-2250].
- Depth: the edge relation is closed transitively (`close1_`, iterated to fixpoint), so one rule can open several nested levels. Self-recursion adds only one edge: `close1_` skips a new edge when one with the same (from, indices, to) exists, with the comment "todo: improve by taking path into account" [read: src/assertions.ml:1827-1866]. So a rule does not unfold a list node by node [inferred from that dedup; I did not run a test].
- Cannot: it needs the target chunk's inputs to be determined by the opened predicate's inputs. For `node(n; v) = n->next |-> ?m &*& node(m; ...)` the field `n->next` is reachable, but `node(m)` is not an edge because `m` is a body-bound output, not fixed [read: src/assertions.ml:1625-1700 `expr_is_fixed inputParameters`; consequence inferred]. Non-precise predicates (comma-separated, e.g. `nodes(node, count)` in tutorial_solutions/push_all.c:11) get no auto-open or auto-close [read: src/assertions.ml:1757-1763 `None -> []`].
- Example that shows it working: examples/counter_with_pred_auto.c has `Counter(c; v)` (precise) and `increment`/`swap`/`get` read fields with no open or close.
- The upstream's own test comments show where it is thin: "no auto-open? XXX", "no autoclose of inductive preds? XXX" [read: examples/usbkbd/src/ghost-facade.h:57,305,324].

(b) Transitive auto-close, the converse. Wanted P is missing but a chunk Q reachable by the same edges is present; it consumes the nested chunks and produces P [read: src/assertions.ml:1915-2084]. The same fixed-input restriction applies.

(c) Auto-close of "empty" precise predicates. `empty_preds` finds precise predicates whose body, under fixed conditions on the inputs, is only `emp`/pure facts (including `switch` on a fixed expression with nullary constructors). When such a chunk is wanted and a condition holds under the prover, the rule consumes the body and produces the chunk [read: src/assertions.ml:1559-1599 (computation), 2523-2560 (rule, "Auto-closing predicate")]. This is the null-base-case close (`list(0)`), but only for precise predicates.

(d) Struct and field chunk rules. Wanted `generic_points_to`/padding is produced from field chunks and the reverse, with auto-open of struct chunks into field chunks [read: src/assertions.ml:2277-2335, 2335-2431 (autoclose of struct points-to from fields), 2438-2441]. Field chunk to field-chunk-with-uninit conversion: [read: src/assertions.ml:2500-2512]. Reading `t->f` calls `consume_chunk` for the field predicate, so these rules fire there [read: src/verify_expr.ml:3230-3238 comment: "this might trigger a rule (i.e. an auto-open or auto-close) and rewrite the heap"].

(e) Auto lemmas (`lemma_auto`). Two kinds, [read: src/verifast.ml:3036-3170]:
 - Pure (pre and post both pure): `ctxt#assume_forall` with an optional trigger, e.g. `lemma_auto(pointer_of_chars(chars_of_pointer(p)))` [read: bin/prelude.h:343]. Used for fixpoint facts, no heap change.
 - Spatial auto lemmas, two shapes. (i) Pre `P(...)`, post `P(...) &*& pure`: stored in `auto_lemmas` and applied whenever a chunk of P is produced ("Applying autolemma") [read: src/assertions.ml:456-487; src/verifast.ml:3103-3127], e.g. `chars_inv` adding `length(cs) == count` to every `chars` chunk [read: bin/prelude.h:397-403]. (ii) General shape: pre over precise predicates whose input arguments are lemma parameters, post producing a precise predicate chunk: becomes a rule on the post's predicate that runs when that chunk is missing, via `add_rule_for_lemma` [read: src/verifast.ml:3160-3178, 2968-3034]. It must be a precise predicate in the post and the inputs must be determined by the lemma parameters, else "no suitable predicates found in postcondition to generate rules". That is how `chars_split`/`chars_join`/`string_to_chars` fire without a call [read: bin/prelude.h:382-424, 1020-1046, all `lemma_auto`]. Example test: examples/auto.c (`ints_length_positive`).

Search: no backtracking search over open orders; the rules are tried in list order, each being a deterministic pattern (path through chunk dependencies), with `ctxt#query` for conditions. Matching chunks is by `definitely_equal` on the prover's terms [read: src/assertions.ml:2090-2250].

Options: the console options list has nothing that enables, disables or tunes these rules [read: src/vfconsole/vfconsole.ml:588-639 (`-verbose`, `-prover`, `-allow_assume`, `-allow_dead_code`, ...), and src/frontend/verifast0.ml:321-339 Vfparam_* are overflow/aliasing/provenance/data-model settings]. `-verbose 2` shows produce/consume steps, which includes "Auto-opening predicate" contexts [read: src/assertions.ml `with_context (Executing ... "Auto-opening predicate")`].

What is not automatic: the user writes `open` for any non-precise predicate; for recursive structures where the next node is an output (not an input); to expose a payload that sits under a null/ghost-value dependent branch the prover cannot decide; and to `close` where the shape is not one of the edge paths. Opening a predicate chunk that is not consumed by anything missing (e.g. to learn witness values) is also by hand ("To produce witness field", examples/iter_with_auto.c:154).

## 2. What users still write (rough counts)
(open / close word count, file length)
- tutorial_solutions/push_all.c: 206 lines, open 19, close 16, 4 lemma declarations (list as non-precise `nodes`, plus `lseg`).
- tutorial_solutions/stack.c: 81 lines, open 5, close 5.
- tutorial_solutions/reverse.c: 169 lines, open 8, close 8, 2 lemmas.
- examples/lists.c: 127 lines, open 10, close 13, 5 lemmas.
- examples/iter.c: 433 lines, open 38, close 32, 6 lemmas; examples/iter_with_auto.c: 391 lines, open 26, close 14, 6 lemmas (the auto variant saves roughly a third of the open/close).
- examples/sorted_bintree.c (tree, non-precise): 518 lines, open 16, close 23, 12 lemmas.
- examples/doubly_linked_list.c: 156 lines, open 7, close 7. examples/Composite.c: 910 lines, open 22, close 25, 26 lemmas.
- examples/counter_with_pred_auto.c (precise, flat struct): 0 open and 0 close.
Typical count: roughly one open and one close per function body that touches a node, plus a ghost lemma per list/tree shape change. [inferred from counts]

## 3. Traversals that keep their structure
Pattern in tutorial_solutions/push_all.c:
- `nodes(first, count)` (recursive, non-precise) and an auxiliary `lseg(first, last, count)` (segment from first to last, [read: push_all.c:36-44]). Conversion lemmas `nodes_to_lseg_lemma`, `lseg_to_nodes_lemma` (recursive lemmas, [read: :46-66]) and `lseg_add_lemma` (append one node at the end of a segment, [read: :68-84]); `lseg_append_lemma` (join two segments, [read: :119-132]).
- `stack_get_count` loop [read: :86-113]:
```
//@ nodes_to_lseg_lemma(head);
//@ close lseg(head, head, 0);
while (n != 0)
  //@ invariant lseg(head, n, i) &*& lseg(n, 0, count - i);
{
  //@ open lseg(n, 0, count - i);
  n = n->next; i++;
  //@ lseg_add_lemma(head);
}
//@ open lseg(0, 0, _);
//@ lseg_to_nodes_lemma(head);
```
Invariant = prefix segment (already walked) &*& remaining suffix. Per iteration: one open, one lemma call. After the loop: one open of the empty tail, then the conversion lemma back. Library version: bin/lseg.gh is a generic `lseg<T>(ms, p, next_pred)` with per-item predicates [read: bin/lseg.gh:1-80]; examples/iter.c and iter_with_auto.c use `lseg`/`lseg2` and an iterator holding the prefix [read: iter_with_auto.c:149-170, 312-340]. Lemma names `lseg_add`, `lseg_append` appear as `lseg_add_lemma`, `lseg_append_lemma` in tutorial_solutions/push_all.c (I found no `lseg_add` in bin/lseg.gh itself; the library header holds only the predicate).
Loop contracts: besides `invariant`, a loop may carry `requires`/`ensures` as for a function, with `old_x` naming entry values [read: tutorial_solutions/strlen.c:8-10, tutorial_solutions/memcpy.c:6-8; old_ prefix handling src/verifast.ml:2080]. This gives the "frame the rest, prove the loop as a lemma" style: the loop ensures the structure back for the position `old_i`.
Tree traversal by a loop: examples/schorr_waite.c, 59 lines. Uses pointer reversal. Predicates `tree(t, marked)` and `stack(t)` (path stack, with a flag `c` selecting which child is the reversed one); the loop invariant is `current-node fields &*& tree(l, marked) &*& tree(r, marked) &*& stack(p)` [read: schorr_waite.c:10-30]. 5 open and 6 close in 59 lines. The stack predicate encodes the one-hole context by hand; nothing like a wand is used. The rest of the tree examples (sorted_bintree.c, Composite.c) traverse by recursion.
Magic wands: none. grep for "wand" in src/frontend, src/*.ml, docs, *.md, and for `-*` in lexer/parser found nothing; examples with "wand" none. Closest equivalents are hand-written `lseg`/`stack` predicates (a segment is a wand-like "list minus tail"), plus the lemmas that join them. [read: negative search; absence in the source tree I searched, not proof of absence elsewhere]. (Rust side has a lifetime logic [read: docs/rust-reference/src/lifetime-logic.md], not examined.)

## 4. Trees
- examples/sorted_bintree.c: `predicate tree(struct tree* t, bintree b)` with ghost inductive `bintree`; body is a `switch(b)` giving `t==0` or fields `&*& malloc_block_tree(t) &*& tree(l,bl) &*& tree(r,br) &*& inorder(b)==true` [read: sorted_bintree.c:11-18]. Functions are recursive and abstract the tree as an inductive value, so postconditions say `result == t_contains(b, x)` [read: :337-362].
- Cost [read: :337-420]: `contains` has 1 open per branch and a close before each return (about 2 opens, 5 closes counted textually in 25 lines); `add` and `remove` additionally `open tree(l,?bl); close tree(l,bl);` pairs to learn that a child is `0` or not (e.g. `maximum` lines 407-411: open t, open and re-close `tree(r,?br)`), each with a 12-lemma library on min/max/inorder invariants. The file totals 16 open, 23 close, 12 lemmas in 518 lines.
- Composite.c, composite2-5.c: parent-pointer trees, larger, 22-25 open/close each.
- Schorr-Waite (section 3): no inductive value, 5 open and 6 close in 59 lines.
Each recursive call to a child is preceded by the open of the parent and followed by the close of the parent. [read: sorted_bintree.c:337-362]

## 5. Buffers of unknown length
All in bin/prelude.h unless noted.
- `chars(char* array, int count; list<char> cs)` and `chars_(...; list<option<char>> cs)` (uninitialised), both precise, recursive: one `character`/`char_` chunk then `chars(array+1, count-1, ?cs0)` [read: prelude.h:351-361].
- `string(char* s; list<char> cs)`: `character(s, ?c) &*& c == 0 ? cs == nil : string(s+1, ?cs0) &*& cs == cons(c, cs0)` [read: prelude.h:1013-1018]. So a zero-terminated string is the node-by-node recursive predicate, the same form as a list, and its content is a ghost list.
- Lemmas, all `lemma_auto`: `chars_split(array, offset)`, `chars_join`, `chars_inv` (length(cs)==count), `chars_to_chars_`, `chars__split/join/inv`, `string_to_chars`, `chars_to_string`, `chars_separate_string` (find the first `\0` in `chars` and split into `string` plus rest), `chars_unseparate_string`, `string_to_body_chars` [read: prelude.h:370-424, 1020-1046]. Because they are precise-predicate rules (section 1e), arithmetic-indexed splits and joins of `chars` happen on demand when a sub-range is missing.
- `malloc_block(void* p; int size)` and per-type `malloc_block_chars(p; count)`, `malloc_block_ints(...)` with `divrem` facts [read: prelude.h:989-1007]; `malloc` returns `chars_(result, size, _) &*& malloc_block(result, size)` [read: bin/malloc.h:26]; `free` takes `malloc_block` and `chars_` of the same size [read: bin/malloc.h:44-49]. Array slice syntax `a[i..n] |-> cs` is sugar for `chars`/`integers` of that range [read: tutorial_solutions/memcpy.c:23-34, unverified equivalence beyond the example, which uses it with the same loop proof].
- Standard-library specs [read: bin/string.h]: `strlen(s)`: `[?f]string(s, ?cs)` to same plus `result == length(cs)`. `memcpy`: `chars_(dest,count,_) &*& [?f]chars(src,count,?cs0)` gives `chars(dest,count,cs0)` and the source back. `memcmp`: two `chars` chunks of lengths `n`,`n0` ≥ count, `(result == 0) == (take(count,cs) == take(count,cs0))`. `strcmp`, `strchr`, `strdup`, `memset` (`all_eq`), `memmove` similarly. Specs are about ghost lists with the fixpoints `length`, `take`, `drop`, `append`, `index_of`, `mem`.
- Tutorial proofs [read: tutorial_solutions/strlen.c, memcpy.c, memcmp.c]: `strlen` has a loop with `requires [f]string(s+i, ?cs1)` and `ensures [f]string(s+old_i, cs1) &*& i == old_i + length(cs1)` and one `open [f]string(s+i, cs1)` per iteration (1 open in 25 lines); `memcpy` loop opens `chars_`/`chars` of the rest each iteration and the ensures restores the whole range (4 opens, 0 closes).

## 6. For cerastes [inferred, separate from the reads above]
1. Automatic folding. VeriFast restricts automation to precise predicates and fixed-input paths, which makes it a lookup, not a search. cerastes's null-guarded recursive predicate for a list node is like `nodes(n)`: pointer-valued, shape fixed by the pointer. To get the same, the predicate's body must be viewable as "inputs: the node pointer; outputs: payload and the child's pointer", and the child's `unfold` is not reachable by an edge (the pointer is a heap value, not a function of the input). VeriFast therefore stops after one node and leaves the next `open` to the user, the same boundary as cerastes's "fold one node deep". On-demand rules fired only when a chunk is missing (not before every statement) avoid useless unfolds and fold/unfold churn, and can be a model for a consume-time retry in Viper terms, where the encoder has to choose in advance.
2. Close of the null case is automatic in VeriFast (`empty_preds`): `list(0)` appears when needed if the guard condition holds. cerastes's null-guarded form could do the same: close the guarded predicate for a pointer provably null at the use.
3. Kept traversals. VeriFast needs a segment predicate (`lseg`) with `add` and `append` lemmas, and the loop invariant is prefix-segment &*& suffix; the cost is about one open and one lemma call per iteration plus conversion lemmas before and after. This is what wands abstract (the prefix is "list minus tail", re-closable by one step). VeriFast has no wand and pays with `lseg` plus lemmas; for trees it pays by a hand-written stack predicate (Schorr-Waite). Loop `requires`/`ensures` with `old_` is a compact way to specify a loop as a function and could fit a "walks and keeps the structure" row.
4. Unknown-length buffers. VeriFast uses a recursive per-element predicate (`chars(p, n; cs)` for a counted buffer, `string(s; cs)` for a terminated one), the ghost list as logical content, and `lemma_auto` split/join/convert-to-string lemmas that fire on demand. It does not have a primitive array-slice chunk; slices are sugar. Specs of library functions state results in `take`/`append`/`index_of` over those lists. For cerastes in Viper, the analogue is a quantified permission/array-slice chunk with a sequence, plus a sequence-valued terminated-string predicate, but this is not something VeriFast shows.
5. Caveat: I did not test whether the auto-open rule really stops at one self-recursive level, nor how robust the rules are; the evidence is the dedup in `close1_` and the `XXX` comments in the usbkbd example.
