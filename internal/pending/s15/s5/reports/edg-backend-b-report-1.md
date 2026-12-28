# edg-backend-b report 1: Part M in the encoder (S15 session 5)

**Outcome: built.** Full build rc=0, no warnings; `$S/FIX-READY` (17:50Z) [R]. Files: `src/backend/encode.cpp` (formatted), `internal/encoding.md` (new section). No `diagnostics.def` change. Nothing
committed. M4.5e3's and M5b's functions untouched [R: diff].

**Accepted now (positive):** `const` members of `bool`/integer/enum/pointer/fnptr, arrays or rows of those, structures of those; members-only freeze of a non-`const` cell (local, by-value parameter);
C heap nodes/payloads with `const` members; C++ deleted implicit copy/move assignment of a class with a `const` leaf. Const objects frozen whole (test first).
**Refused (with rows in v-cases rules 2-6):** volatile/_Atomic; `const` + owning/marked member; array of const-leaf structures not itself `const` (decl, ranges, `owns(p[i])`, heap counted, `owning(n)`);
object with const leaf and owning/marked member; markers over const-leaf types; C++ heap view/`free`/`owns_block`/owning/predicate parameter; compound literal object; the bodiless/contract-type rule.
**Contract rule:** `requires` holds a const leaf by whole `owns` => an `ensures` reads it only as `L == cerastes_old(L)`; refused through any pointer (second parameter under `reads`, result, `pure`
argument, whole-struct read), and any read no atom places. Matches check.cpp's `const_contract_rule` and refuses more.
**C++ gates reading "trivially copyable":** only `class_implicit_` (read by `struct_info`); nothing else in `src/backend` [R: grep].

**Proof, through the no-Silicon hook [R: edg-backend-b/probe.py, probe*.txt]:**
- refusal drafts: all at their tag and line except `const_mem_reject_cpp_owns_block.cpp` (we say `unsupported_expression` per the record; draft guessed `_annotation`: test-mutator-b corrects).
- positives all accepted except two draft errors: `const_mem_array.c` (brace elision; the base refuses it without `const` too), `const_mem_pred_node.c` (`fold` over `n->next`, record 0069 item 6;
  accepted when rewritten over a variable).
- other negatives reach Silicon except draft errors by older rules: `const_mem_array_{memset,store_char,store_int,vacuity,wrong}` (brace elision), `array_owns_range` (range over a member array),
  `const_{array,object}_static_store` (`&F`/`&g` stored), `pred_node_fold_owns`, `two_atoms_return_same`.
- my probes (edg-backend-b/{ct,edge}): 12 contract reads refused at the read, 14 accepted (both modes); by-value, fnptr, static, calloc, loop, switch probes: no internal error.
**Not run:** the regeneration and refusals against the base (waiting for your snapshot); any Silicon; the selftest (il-analyst-l-b's). `format.sh --check` still names `lower.cpp` and
`selftest_cases114.inc` (il-analyst-l-b's).

**For you:** (1) the contract rule follows the record's words, so `ensures(r, r == cerastes_old(p->id))` (a natural getter) is refused though check.cpp accepts `old` reads; keep (default, fail closed)
or ask. (2) Drafts above need test-mutator-b. **Counsel calls:** none.
