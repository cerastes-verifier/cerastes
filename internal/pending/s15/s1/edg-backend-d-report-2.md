# edg-backend-d, report 2 (S15 session 1): Part C prepared, T-F measured

Table: `$S/t-f-c.md` (summary for the owner's question at its top). Patch: `$S/edg-backend-d/part-c.patch` (`encode.cpp`, two comments of `vir.h`, `internal/encoding.md`; `git apply --check` passes on the tree with N1's edit; builds in `$S/partc-wt` without warnings; `format.sh --check` clean there). `W/src` is not edited for Part C. All [R].

- C1 to C17 built as mapped, but for C2's condition (stricter, to the record's text: t-f-c.md, last section). New readers, positive: `pointees_differ_only_in_const` (one type but for top-level `const`, never an array), `is_const_only_pointer_cast` (an `eok_cast` between two such pointers, no reference), `is_peeled_literal_cast` (the same under `kConstCastOfLiteral`), `pointee_volatile_or_const_row`.
- Probes of the lift (`edg-backend-d/probe/`): writes to a `const` local, array, table and literal through a cast fail `permission`; a `strchr`-style function verifies for a mutable array and fails for a `const` one; `volatile`, below-the-pointee and `const`-row conversions stay refused.
- Seen: at a store through a local pointer to a `const` array or table the `permission` message says "may have ended", not "is a `const` object" (the root is not known there; record item 13).
- Not run: Part C's proofs (item 6): after Commit 1 lands.

No counsel call.
