# Audit P: F5 (record 0087 items 4 and 2), build f5a against base 6a648313a2

**Verdict: BLOCK.** One cause, six wrong programs: a false loop invariant about ownership verifies. The base refuses each of the six (exit 2). The same cause is in the base without `&v` (seven base twins verify), so it also needs an entry of its own.
What is false is the claim in the invariant. I found no program whose *body* does something wrong (double free, use after free, leak, uninitialized read) and that verifies.
Programs: S/auditor-P/progs/*.c; logs: S/auditor-P/logs/<name>.<std>.<build>.log; all on the lane. Lines are S/f5a-wt's; `src/vir` there equals the working tree.

## Blocking

**B1. A written atom of the loop is silently dropped when its pointer or guard reads a cell that becomes a place later.**
- `resolve_blocks` (lower.cpp:38724) lowers a site's pointer (:38754) and guard (:38784) over the places known *so far*, and throws the framing reads away (`inv_reads_.clear()`). `resolve_written` (:34201, called at :35570) does the same for `owns`/`reads` atoms, before any block site.
- The user's clause is lowered later over *all* places (:36599, :36683), so its framing rows pass.
- In the site, the unframed read is the default: `null` or 0. The site is then off, asks for nothing and carries nothing. Emitted: `ab_q0__0 := null` (k3r, k5), `aw_q0__0 := null` (k7).
- F5 opens this by making `*v`'s cells places in a loop the base refuses.

| Program (all: `&v` taken, site on `v->data`) | False claim | f5a | base |
|---|---|---|---|
| k3r_held_twice | `owns_block((*pv)->data)` written *before* `owns_block(v->data)`: one held block claimed twice | **verified** 54 s, C++20 too | exit 2 |
| k3m_moves_twice | the same, loop replaces `*pv` (`lpb_`) | **verified** 126 s | exit 2 |
| k5_alias_aux_freed | `owns_block((*pv)->aux)` before the site; `aux` freed before the loop | **verified** 51 s, C++20 too | exit 2 |
| k7_owns_alias | `owns(*(*pv)->data)` beside the site, either way round (resolved first; run: after) | **verified** 50 s, C++20 too | exit 2 |
| g8_range_guard_freed | `a[0] == 0 \|\| .. owns_block(v->data)`, `a[0] == 1`, `v->data` freed; `a` a `reads_range` parameter | **verified** 31 s, C++20 too | exit 2 |
| g6_guard_w_freed | the same, guard `w->n == 0` of a second address-taken owner `w` | **verified** 191 s | exit 2 |

Controls, all exit 1 at mapped rows: k3_held_twice and k5_alias_aux_after (alias *after* the site), g6_noguard_freed.

**The base has the cause without `&v`:** verified there: g9_range_guard_plain (9 s, both modes, the shortest), g8_range_guard_plain_v 22, g5_base_guard_w_false 37, g6_plain_v 111, k8b_base_peek_freed 25 (`owns(*w->peek)`, freed), k8d_base_alias_peek_freed 58, k8e_base_alias_twice 76 (one block twice). I found no entry for it in internal/ (one grep of notes, decisions, cerastes_bugs).

**Smallest repair (by reading, not built): in the checker, fail closed.** In the new block at check.cpp:8504, for a loop with a site `v->data` of item 4, walk `sites` and `bsites`:
- the site written through `v`: its guards may read variables by name and `Deref(MemberAddr(Local v))` with the same `v`, nothing else through a pointer or an array;
- every other written atom of that loop: neither pointer nor guard reads through a pointer or an array, except another item-4 site under its own rule.

Otherwise a refusal that names the reason. The precedent is the `reads_heap(*g.cond)` refusal a few lines above. The base refuses every such loop, so nothing that verifies today is lost, and no other loop's Viper changes. It refuses k3_block_pvdata (right, verifies on f5a). By reading it keeps every f5_*, held2, second2, peer, two_small shape and my h1, k1.
- Reordering the sites is *not* enough: it leaves ranges (g8) and the atoms of `resolve_written` (k7).
- The base's hole needs the general repair (frame the site's own reads over the places it was lowered with): it changes other programs' Viper, so a row of its own.

## Should fix
- **S1. Record 0087 has two sentences that B1 refutes.** "Why it is sound", first bullet: "A site whose guard is wrongly off reads null, is not carried, and its token fails the leak row": there is no token when the block is not held, and another site carries it in k3r. Item 4: "The spelling through an alias stays a `permission` error": beside a site it verifies or is dropped.
- **S2. Refusal text.** `owns(v->n)`, `reads(v->n)` or `live(v)` beside the site is reported *at the site* with the generic "an `owns_block` atom of something other than a pointer parameter ..". The site alone is accepted, so the user is sent to the wrong atom (check.cpp:8519). Say that no other permission through `v` may stand beside it.

## Notes
- **N1. Exit 3, base alike:** a stale write through a saved `v->data` (x2_stale_write, c1_drop_stale: mapped errors plus `assignment.failed`; plain twin on base: exit 3); `owns_vlibc_block` over a `malloc`ed block (k4_vlibc; plain twin exit 3); `owns(**pv)` (k2_owns_starpv, *only* the internal line; without the site the base is exit 3 too, k2n_nosite).
- **N2. Right but still refused:** c1_drop_ok (`uninitialized`: `v->n`'s flag is not kept for a callee taking `*pv` whole; verifies with the clause `v->n >= 0`, c3_drop_ok); v1_value_ok (`*v->data == 1` in the invariant: `permission`); b7_moved_ok (`*pv = NULL` after moving `v` to a non-owning local: `leak`); q2_get_ok (exit 2).

## The four questions
1. **Wrong programs.** Exit 1 at mapped rows: `*pv = NULL` then `break` (b1), field lost then `break` (b2) or `continue` (b6), `return` (b3), use after a `break` (b5); entry guard off over a held block (e1); field freed before the loop (e2); `v` freed at the end (x1); two members one block (t1); a plain owner's alias (t2); two owners one block (d1); stale value (h1_freed, h1_leak); non-decreasing measure over `v->n` (m1_same); unset `v->n` in an invariant (u1) and unset `v->a[1]` after the loop (p2); array block part unset (p3_arrdata_uninit); callee and double free (c3_drop_twice_dfree); inner and outer loop (o1, o2); `*pv` on another owner (s1); `v = NULL` by name (n1). Right twins that verify: b4, g4_true, h1, k1, m1, n1, p2, p3 (three), r1 (`ref_to_uninit`), t2, u1, z1, c3.
2. **Gate.** Exact by reading: every new branch hangs on `written_through`, set only for a user's site that the base refuses. The regeneration (0 of 39930 differ) is the builder's; I did not repeat it. 54 admission probes (chk/, no prover), base and f5a. Newly admitted: `(*v).data`, `(&*v)->data`, `((struct buf *)v)->data`, a `const` or `ref_to_uninit` `v`, `?:` guards, `owns_vlibc_block`, a pointee without `owning` members, `*pv` atoms beside the site. Refused: parameter, non-`owning` member or `v`, nested member, `(*&v)->data`, `old`, measure, `check`, negation, list node, C++ references. A `static` `v` is a global: accepted by the base too. The probes of a quantifier and of `owning(n)` had syntax errors of mine: **not determined**.
3. **Exit 3:** N1 only; none found where `v` was freed before the read, nor at `break`, `return`, `continue`.
4. Items 2 and 4 match the code but for S1. No inhale, assume or axiom is added.

## Not run, not determined
- g7_guard_w_freed_moves: 600 s, not measured. Six runs that the lane's memory killed were taken out (logs/*.killed); all but p1_arrdata_make_ok and p1_data_make_leak, which p3_* replace, were run again.
- C++20 only for k3r, k5, k7, g8, g9. `goto` and `do` exits: the builder's runs, not repeated. Two owners with a site each: only d1. No refusal corpus, self-test, lint or mutants. The repair is not built.
- One `cd /` inside a subshell of mine, against the rule; no effect. No process of mine is left here or was started outside the lane runner.
