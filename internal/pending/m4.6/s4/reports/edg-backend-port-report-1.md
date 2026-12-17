# edg-backend-port report 1 (Part 1)

Outcome: DONE. `internal/encoding.md`'s "vlibc's own sources" paragraph, the bullet "`void *` in the body" (line 2166, one long line), now lists exactly which positions are searched and which are not. Text only; no file under `src/` touched by me [R: `git status` shows the V2 src changes that were already in the tree; I ran no edit there].

Changed: only `internal/encoding.md` (+0 lines net in that bullet; the file's whole diff against HEAD is V2's). Before-copy `build/m4.6/s4/edg-backend-port/encoding.before.md`; my diff `build/m4.6/s4/edg-backend-port/encoding.diff` (one line replaced).

Now states [R: read against `byte_param_in_type`, `byte_param_in_expr`, `byte_param_in_unevaluated`, encode.cpp:36969-37111, and the call sites at :14220, :18029, :33454]:
- Searched: (a) operand of folded sizeof/alignof/__datasizeof; (b) typeof(expression)/decltype type; (c) the type of any expression; (d) the type and initializer of an automatic local.
- Search rules: free kinds; pointers, aliases, typeof/decltype, function types and arrays walked; everything else (and depth > 32) "not shown free"; folded constant whose recorded expression cannot be fetched not shown free.
- Not searched (listed limits, stated not fixed): static local's type and initializer; unused typedef; the definition's own parameter types; scalar compound literal's type; type attributes (`trk_for_type_attributes` followed without reading attributes; `sizeof(char __attribute__((aligned(sizeof(__s)))))` accepted).
- Removed the earlier sentence's claims that were broader than the code (none of the removed text is left contradicting the list); kept `_Generic` refusal and the contract-casts sentence.

Notes [I]: the "initializer of an automatic local" is searched because it is read as an ordinary expression through `expr()` (taken from the briefing, not separately probed). The record draft `drafts/0075-item15-asbuilt.md` was read, not edited; its list matches. Its "two build rounds were spent" sentence is not repeated in encoding.md.

Not run: no build, no tests (text-only change). No processes started. State file: `build/m4.6/s4/edg-backend-port-state.md`. Part 2 awaits your go.
