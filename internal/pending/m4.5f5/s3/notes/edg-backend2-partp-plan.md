# edg-backend2: Part P reader plan (M4.5f5 s3; read-only, no code; written 2026-12-09 ~16:00 UTC)

All line numbers are `src/backend/encode.cpp` in the working tree at `dbe90d62` plus the uncommitted Part C (find each site by name). [R] = read in code or output I produced
this session, [I] = inferred. I edited nothing and built nothing; the probes marked "c4" ran the frozen `build/m4.5f5/s3/c4/bin/cerastes verify` one at a time (no suite).

## 0. Where a payload is classified today [R]
All in `Encoder::struct_info`, the owning-member branch (36207-36247), reached with `node_t = edg_node(t)` (35843). Two separate refusals, both `unsupported_annotation`, both home "Part P":
1. **A struct pointee that is not a node** (`owning struct record *rec` beside a link): branch `is_struct_kind(pu) && node_t`, `link = edg_node(pu)` false, then `owning_reaches` (by-value cycle, M8, `cycle_refusal`) else
   the payload refusal 36219-36223 (`home = "Part P (an owned payload) of M4.5f5"`), reported at the payload's own marker (`own[0]->position`).
2. **An integer pointee** (`owning int *data`): `is_struct_kind(pu)` is false, so the member passes the branch unnoticed and the refusal comes from the LINK: `list_shape_refusal(cs.field_list, f, &part_p)`
   (7235, called for every link, scanning all members) returns "an `owning` pointer to an integer (an owned payload)" with `*part_p = true` (7265-7270) and `refuse_owning` reports it at the LINK's marker
   (this is why `own_list_reject_payload.c` expects L9, `next`, not L10, `data`) [R: base/rejections.txt:2054-2055, the file].
Everything else the owning member passes first (all before the branch): `owning(n)`, array, reference, function pointer, `void *`, `const`/`volatile` pointee, a pointee with an aggregate array member are refused at 35958-35974 with their
own homes (M8/M4.8/M4.7), and `mt = vtype(f->type, true)` (36151 area) has already read the pointee: `float *`, `long double *`, a union, a pointer to a non-verified struct fail there (`unsupported_declaration`, decision 0043),
`_BitInt` pointees too. So by the time the owning branch runs, an integer pointee is a `tk_integer` that `vtype_object` accepted. [R: probe below]
Also pinned: where the node's OTHER members are judged: `list_shape_refusal` refuses an array, a by-value structure, a `ref_to_uninit` member (payload included: "M8, a marked owning member of a node"), and a pointer that is not a pointer to a structure
(a non-owning `int *`, an owning `int **`), home M8.

The VIR side that still refuses (the il-analyst's, listed so the order below is complete): `check.cpp:552-566` (`!link && is_node(st)`: "it is a payload of a node, which is Part P"), `check.cpp:1313-1365` and `1493-1497`
(a predicate with payloads), `lower.cpp:9651-9692`, `10040-10046`, `10641-10647` (the fold on demand and the `fold` of a node with a payload reaching lowering), self-test `nodepl_payload_on_a_node_predicate`
(`selftest_cases56.inc:136`). `PredicateBody::Payload {member, member_name, loc, pointee}` and `payloads` already exist (`vir.h:1008-1017`), empty until Part P.

## 1. What item 1 admits, as the reader's rule (positive identification)
In the owning branch, for `node_t`, an owning member `f` (not `ref_member`) is, by `pu = skip_typerefs(pointee)`:
- **link**: `is_struct_kind(pu) && edg_node(pu)` (today's code, unchanged).
- **payload (integer)**: `pu->kind == tk_integer` and `mt.ok` (the member already passed `vtype`): `bool`/`_Bool` (`bool_type`), an enumeration (`enum_type`, C and C++ scoped), `char`, `signed/unsigned char`, `short`, `int`, `long`,
  `long long`, `wchar_t`, `char16_t`, `char32_t`, `__int128` (every `tk_integer` that `vtype` maps; `_BitInt` fails `vtype` earlier). I probed a plain (non-node) struct with each as an `owning` pointee with c4: all verify (`float`, `double`, `long double`, a
  union and a `void *` are refused at the member, as above) [R: scratchpad `p/q.c` series].
- **payload (structure)**: `is_struct_kind(pu)`, `!edg_node(pu)`, not a by-value cycle (`owning_reaches` is false: kept as is), and a new front-end-list test `edg_payload_struct(pu)` (declaration-order independent, like `edg_node`; `struct_info`
  runs while VIR structures are partial, so no `vir_struct_has_marked` here): no member, at any depth of by-value members (a `seen` set and the 32-depth bound `vir_struct_has_marked` uses), carries the `owning` or `ref_to_uninit` marker. (An aggregate
  array member is refused earlier, at 35972, M8; a union member or other struct failures make `mt` fail silently and the node `!ok`.)
- **not admitted**, each at its own member (one error, one cause), with home:
  | pointee | refused where today | home / text |
  |---|---|---|
  | a structure with an `owning` or `ref_to_uninit` member at any depth (a holder, a structure holding a list) | new, at the member | M8 (record 0073 "Not built"), "a payload whose structure has an owning or marked member" |
  | `owning int **` / `struct s **` (pointer to pointer) | `list_shape_refusal` at the link, as today ("a pointer that is not a pointer to a structure") | M8 (item 1: "anything but one integer or one plain structure"); text updated: it no longer says nothing of the home |
  | `owning` array, `owning(n)`, `void *`, `const` pointee, function pointer, aggregate-array structure | unchanged (35958-35974) | unchanged homes |
  | a marked (`ref_to_uninit`) owning member of a node, integer or structure | `list_shape_refusal` at the link ("which is `ref_to_uninit`") | M8; **the payload branch must skip a `ref_member`** so that the cause is reported once (today a marked structure payload is reported twice: at the link and at the member [I: not run, no test]) |
  | `char *` meant as a string | NOT refused at the member (see 2) | M4.6, refused at the allocation |
  | a structure with an array-of-scalars member | open, see Question 1 | decided with the il-analyst |

## 2. `char *` as a string: the reader cannot tell, and need not [R]
The member `CERASTES_OWNING char *name` is, by record 0055, one `char` object, for a node as for any structure; nothing in the front end's type separates it from "one char" (no length, `owning(n)` is refused M8 at 35961). What closes every route
to a string is elsewhere and already pinned: a counted allocation of a character type is refused at the allocation ("a counted allocation of a character type (`malloc(n * sizeof(char))`: M4.6, decision 0065 item 1)", c4 on `p->name = malloc(n * sizeof(char))`),
a bare variable size "write `n * sizeof(T)`" (c4 on `malloc(n)`), a string literal stored into an owning member ("a constant that is not an integer or a bool", c4). `malloc(sizeof(char))` stored and freed verifies (c4, plain struct). So:
**proposal: admit `char` as one `char` payload (item 1 says "`char` included"), no member-level test for strings; the M4.6 home is the allocation; the page says so in one sentence; one must-fail test pins `e->name = malloc(n * sizeof(char))` on a node's payload
(refused at the allocation, naming M4.6) and one verifies the one-char payload.** An external `CERASTES_OWNING char *dup(...)` result is one object by contract, as for any structure's member (a trusted manifest, unchanged).

## 3. How the payloads reach `PredicateBody` (the API I need from the il-analyst; to be agreed in `partp-api.md`)
Reader side (mine, `struct_info`/`finish_struct_chain`):
- a second vector next to `list_links`: `list_payloads` (the index of the member in `st` at `add_member` time, as `list_links` does; a `continue` between the push and the `add_member` is safe only because it sets `ok = false`, which stops the chain: same as links);
  `NodePending` gets `std::vector<int> payloads`; `finish_struct_chain` passes them; `link_node_predicate(st, links, payloads, at, spelled)` appends per payload a `PredicateBody::Payload {member = index, member_name = m.name, loc = m.loc (the member's declaration; links use the structure's `l`: the il-analyst may prefer one convention), pointee = m.type.pointee}` in ascending member order.
- the `links.empty()` internal error stays (a node has a link); a node's text nouns are by the links alone (unchanged, record item 2).
- **agreement net at the end of `finish_struct_chain`** (next to item 3's): for each node of the chain, the owning members of `st` that are not `vir::is_node_link` are exactly `pbody.payloads` (same indices, same order), and each payload's pointee is an integer/bool/enumeration or a non-node structure with `!vir_struct_has_marked`; `lib_internal_error` otherwise (fail closed: a payload the reader dropped would otherwise be an unowned block).
What I need from the il-analyst:
1. `PredicateBody` as it stands is enough; confirm `Payload::member` indexes `StructType::members` and the two vectors are each ascending and disjoint; `predicate_decl` merges links and payloads **by member index** for the body (item 2: "per owning member in declaration order"), the folds list links first then payloads (item 8).
2. `check.cpp` 552-566: admit a payload (`!link && is_node(st)`) only when the pointee is an integer/bool/enumeration or a structure that is not a node and has no owning/`ref_to_uninit` member by value at any depth; its own rule "a node predicate's payloads are exactly the node's non-link owning members" (the agreement from their side, so a reader that drops one is an internal error in `check_program` too); 1313-1365 and 1493-1497 as the record says (only `list_predicate` has payloads; user's predicate M8, question 565).
3. **Question 1 (array cells):** can the payload clause, built as 0055's block clause of that leaf, cover a pointee structure with an array-of-scalars member (Part D)? If yes, the reader admits it (item 1's "that a block site can cover today"). If no, I refuse it at the member, home M8, and the page lists it: a narrowing of item 1's wording that needs the owner's nod (memory: prefer completeness) and one pin test.
4. the payload rows and texts use `member_name` and the spelling of the parameter; nothing is derived from the node's type.
5. the Part-P-naming refusals of `lower.cpp` stay as the fail-closed backstop until the lowering lands; I will not lift the reader before their step 3 below is in.

## 4. The M4.8 refusal of a site over a node with a payload (item 4) [R, c4 on the form that exists today]
No new reader code is needed for the refusal, only a check and a wording. `close_source` (7683) covers each owning leaf of the site's structure (`owning_leaves`, 7148: link leaves AND any other owning leaf); `lists` is true when some leaf is a list/node leaf and the check
`lists && cv.list == nullptr` (7923-7931, the Audit A SF3 refusal) rejects every leaf that is not a node leaf, marked or not, at the atom: "`owns_block(h)` covers the owning field `h->extra`, which is not a list or a tree, beside a list or a tree: ... (M4.8, record 0071 item 4)".
Run on c4 for a holder with a tree link and an `owning int *extra` leaf: exactly that error, one, at the `requires` line [R: scratchpad `p/h1.c`]. For a node `entry` with a payload under `requires(cerastes_owns_block(e))` (or an `ensures` on the result), the covers are the link `next` (node leaf, so `lists`) and `rec` (`cv.list == nullptr`): the same branch fires [I: to be run after the lift, probe P8].
Everything else is also refused first by `why` (guarded, in a loop invariant, vlibc, through a load, pure/bodiless): unchanged.
The written instance `e == NULL || cerastes_owns_block(e)` is NOT a site: `convert_list_sites` turns it into the node's instance, whose predicate now carries the payload; so a node with a payload is handed over folded exactly as item 4 says.
Work: (a) reword the message when the site's structure is a node (the text says "a list or a tree": for a node with a payload say "a payload `e->rec` beside the links of the node `e`: a node with a payload is handed over folded (write `e == NULL || cerastes_owns_block(e)`), M4.8, record 0073 item 4"), a message change of a refusal that only a new shape reaches (no existing test: the text is not in any `expect:`); (b) one test per position (requires site, ensures site over the result, loop invariant), each one error.
A site over a holder whose link leaf points to a node with a payload is accepted and its closure is the node's instance (payload inside): a positive test.

## 5. Order (the refusal lifted last; as Part C)
1. **il-analyst: `partp-api.md`** (their note first), agreeing sections 3 and Question 1 with me. No code from me.
2. **R1 (reader, refusal retained, behaviour-neutral):** `edg_payload_struct`; the classification into `list_payloads`; `NodePending::payloads`; `link_node_predicate(..., payloads)`; the agreement net; `list_shape_refusal` loses `part_p`
   (an owning integer pointee returns "" there: classified at its own member). The payload refusal stays as one `if (payload) { refuse(today's text, Part P); continue; }` for both pointee kinds, reported **at the same position as today** (struct: at the payload;
   integer: today's report is at the LINK, so R1 keeps the integer refusal inside `list_shape_refusal` unchanged, and moves it in R2). Proof: regeneration byte-identical (vprdiff 0 differences against `base/`/`c4/`), `rejections.py --base` no change except the new tests, VIR self-test unchanged, `format.sh --check`.
3. **il-analyst's lowering of payloads** (`predicate_decl`, both folds, sibling row, leak rows, `check.cpp`, self-test twins), their order; the reader's fail-closed refusals stay until it is in and proven.
4. **R2 (last, one small change):** delete the payload refusal and the integer refusal; the payload becomes `list_payloads.push_back`; the messages that name Part P (36220, 36226, the comment at 7230, `internal/encoding.md:2229`) are lifted; the M4.8 wording (section 4); refusals of section 1's table get their texts and homes. Then probes P1-P12 below, once each, serially.
5. Proofs before Commit 5 (the briefing's): vprdiff vs Commit 4's regeneration (no existing program changes), `rejections.py --base` (only F5 and messages), self-test, lint (alone), check-headers, format, the new tests once, `viper_mutate.py` on the new must-fail tests; the docs sentences that turn false (below) change in Commit 5.

## 6. Probes (after R2, each once; every one in C23 and C++20; the pre-lift expectation in brackets is today's behaviour)
P1 (E) functions alone: `entry_push` (store `e->rec = rec`, fold at `return e`), `entry_pop`, `entries_dispose` (the loop frees record and entry), `main`; then the whole (E) beside `shelf` [today: refused Part P at `rec`].
P2 every integer pointee as a payload beside a self link, one malloc/free function each: `int`, `char`, `unsigned char`, `bool`, an enumeration (C and `enum class`), `long long`, `wchar_t`, `__int128` [today: refused at the link].
P3 a payload structure: `{int id; int score;}`; with a non-owning pointer member back to the node (`struct entry *owner`), declared before and after the node, `struct record;` forward-declared, and read first (a function parameter `struct record *` before the node, so `struct_info(record)` is in progress when the node is read) [declaration-order independence of `edg_payload_struct`; the VIR pointee is complete at `finish_struct_chain`].
P4 payload before the link, after it, between two links; in a 3-cycle node; on a mutual-cycle node (the parked `own_nodes_reject_payload_beside_links.c` becomes its positive).
P5 two payloads of one pointee type (the sibling row, shared and not), two of different types, an `int` and a `record`.
P6 each refusal of section 1's table: `owning int **`, a holder (owning member) as payload, a structure with a `ref_to_uninit` member, a by-value member holding an owning member, `ref_to_uninit` integer and structure payloads (one error each: the cause reported once), union, `float *`, `void *`, `const int *`, `owning int a[3]`, `owning(2)`, an array-of-scalars structure (Question 1); each in a self-list and a mutual node.
P7 `char *`: `malloc(sizeof(char))` verifies, `malloc(n * sizeof(char))`, `malloc(n)` and a string literal each refused at the allocation/store with M4.6 / the existing text; no new member-level diagnostic.
P8 a node with a payload under a block site: requires, ensures (result), guarded, loop invariant; a holder site over a link leaf to a node with a payload (accepted).
P9 the reader's other sites with a payload present: the inserted `unfold` for `e->rec->id`, `e->rec->id = v`, `free(e->rec)`, `struct record *r = e->rec; free(r);` (`list_derefs`: a `Deref` found by recursion, 27246ff); the item 11 forms must NOT take a payload for a link (`node_link_place`, `holder_link_place`: both key on a node pointee): `f(e->rec)` and `e->rec = f(...)` stay what they are today for a non-link member; item 11 on a link beside a payload (`entries_dispose(s->entries)` of `shelf`) unchanged.
P10 loops: `entries_dispose` without `free(rec)` (leak at the back edge), with it freed twice, an `invariant` omitted (the existing missing-invariant behaviour), nested.
P11 a payload node as a link target: `shelf` over `entry` with `rec` (E's whole), and a node whose link points to a node with a payload (the nested predicate carries the payload clause inside).
P12 determinism and neutrality: `--keep-vpr` twice byte-identical; a program with no payload has the same Viper and map as before (vprdiff 0); `PL_` names and function ids of existing programs unchanged (a payload adds no function: [I] the predicate is the only function).

## 7. Existing tests whose behaviour could change (F5: one; searched) [R]
- Search method: a grep/regex over `tests/**`, `doc/modules/**`, `scripts/testdata` and `build/m4.5f5/s3/{partp,item3}-tests` for every structure with a self- or mutual owning cycle and an owning member to something that is not on the cycle (scratchpad `scan.py`, `scan2.py`, `scan3.py`), and over `base/rejections.txt` for payload-named entries.
- Result: exactly one tracked test: `tests/memory/negative/own_list_reject_payload.c` (`node { owning node *next; owning int *data; }`, expects `unsupported_annotation @ L9`, both modes): **retired** (F5), replaced by the P2 forms. Every other hit is a link to another node (`shelf` -> `entry`, `item` -> `folder`: node pointees, so links) or a marked link (`own_tree_reject_marked_link.c`: M8, unchanged; the payload branch skips a `ref_member`).
  The untracked draft `own_nodes_reject_payload_beside_links.c` (expects `unsupported_annotation @ L17`) flips to its positive and a twin, as the briefing says.
- Not covered by that search [I]: a test that writes the owning marker in a spelling my regexes do not see (a `typedef`'d struct pointee, a macro that expands to `CERASTES_OWNING`, C++ `[[cerastes::owning]]` through a using-alias): to be settled by R1's proof, which regenerates every program and compares: a test that would change shows as a vprdiff difference or a rejections.py change. That is the definitive check, not the scan.
- Not mine, but affected: the self-test case `nodepl_payload_on_a_node_predicate` (il-analyst, F5 class: flips with the lowering) and `docs`: `doc/modules/ROOT/pages/memory.adoc:2628` and `:3041` ("a node with an owning member that points to anything but a node (an owned payload): planned, M4.5f5") and `annotations.adoc:542` turn false in Commit 5; `memory.adoc` 3041's "a structure that holds a list beside another owning member ... under any `cerastes_owns_block` that covers it" stays true (M4.8).
- Message-only changes in `src/` (no test's expect line holds a message): the two reader messages naming Part P, the `list_shape_refusal` text, the `close_source` wording for a node, the `check.cpp` and `lower.cpp` ones (il-analyst).

## 8. Questions for the orchestrator
1. **Array-of-scalars payload (Question 1 above):** default I will take unless told otherwise: ask the il-analyst; if their clause covers array cells, admit (item 1 as written); if not, refuse M8 and list it on the page (needs the owner's OK: it narrows item 1).
2. **`char *`:** admit as one char (section 2); the string stays M4.6 at the allocation. Alternative (refuse every `char` payload at the member, M4.6) contradicts item 1's "`char` included" and would refuse a legitimate one-char payload; I recommend admitting.
3. A marked structure payload is today reported twice (link and member); R2 reports it once (the link's report). No test exists [R: scan]; it changes no existing verdict. Confirm.
4. Payload `loc`: the member's declaration (my default) vs the structure's `l` as links use. Their choice; it moves only a note line.
