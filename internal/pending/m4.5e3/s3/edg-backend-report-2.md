M4.5e3 session 3, edg-backend, report 2: the encoder's gates of Part F1b (briefing 2, items 1 to 4 and 6)

## What is in W/src/backend/encode.cpp (md5 99cfdee64c00...; patch S/edg-backend/gates.patch, 56 changed lines; clang-format dry run clean; builds -Werror)
1. member_reads_under_binder: requires/ensures as before, OR a `cerastes::check` (cx_.check_statement) OR a loop invariant (loop_clause && loop_invariant && !keeps_clause); never a pure function or predicate. Not a KEEPS condition, a measure or a ghost value.
2. element_base: a structure element under a binder passes under that predicate (else today's member text).
3. subscript_address (invariant): for a ForallArg base, what the loop carries is asked of argument_root(argument): a named array passes; anything else goes through struct_range_carried (a parameter with an owns_range/reads_range), with today's two texts.
4. member_read: the unindexed `p->m`, `(*p).m` under a binder get forall_deref_ok (there was no argument test on this path).
5. forall_loop_body_ok: a Deref whose address is member steps over an element or over `*p`: in a `check` the index must name the bound variable (`(*p)` / `(a[r])` in a `check`, question 259); else only the index is walked. The pointer-leaf test of a `check` stays first.
6. forall_trigger_sets_ok in every position (was `cx_.contract &&`).
old_element_in_quantifier is unchanged (A2).

## Seen on probes (probes/gengates.py, gates.out against base1 in gates.base1.out; silicon_timeout hook, so: front end and lowering accept, no verdict)
Accepted, both positions: parameter range (also `p + 1`, nested member), local array (also `&v[1]`), global array, `const` automatic array, `const struct P *` parameter, 8 combinations. Invariant only: unindexed `p->x`, `(*p).x`, `a[r].x`, `q->x` over a pointer local, a pointer leaf. Check only: heap structure, `q = p`, `p` with only owns(*p).
Refused: in a check `a[r].x`, `p->x`, a pointer leaf; in an invariant `q[i].x` of a pointer local, a heap structure, `p[i].x` with only owns(*p); conditional or loaded argument (p->x and p[i].x); `p->x` of a named array ("`*p` of a quantifier's array argument (write `a[0]`...)"); `&a[i]`, `&a[i].x`, `a + i`; a load in the chain; `a[i].a[1]`; 9 combinations; static const array; member array argument; do-while(0); measure; the four cerastes_old member shapes (today's other_shape text).
Text changes against the merged base in programs that stay refused: `cerastes_old(a[k]).x` and `cerastes_old(a[k].x)` lose the extra member-read error (the first error of the former is now the conversion one). No test of the corpus is affected (below).

## Partial proof (frozen S/frozen/g2 = W's build at 19:51Z with il-analyst-l's lowering of then; over a copy of 67b4675793's tests in edg-backend/merge-tree)
- Viper and maps: every 20th verify test and all forall_* (637 programs, 1231 runs written, 2462 files): 0 differ from S/base/vpr with paths normalized, none only new. 2 runs not written: vlibc source fixtures, which the hook reads only from W/tests (my tree copy).
- Rejections: all 6757 runs of the merged tree: 2 differ from S/base/rej-out, both forall_struct_reject_code.c (c23, c++20), now exit 0 "verified (2 functions...)": the flip of question 1980. (296 front-end script runs and 32 vlibc fixtures had to be rerun with third_party linked / from W's root; all equal then.)
The full V-0 is still to run on the snapshot. The self-test was not built or run by me (selftest_cases110.inc was half-written at my first build; il-analyst-v's).

## Item 4, the `const` automatic array
probes/const_check.c, --keep-vpr (edg-backend/vpr/const_check.vpr): after `fz_sarr_struct_0_P` the object holds write/2 per cell; the check's rows assert `acc(..., wildcard)`, and the exit exhales write/2. So the reads are framed by the share the function holds, not by a full one. Not run through Silicon.

## Said in the state file for others
The one-line program for mutator-f1b's pair; `owns(*p) && owns_range(p + 1, n - 1)` is refused by the atom rule (0060 item 1), since settled by rulings 9 and 10. mutator-land's runs use S/frozen/g1, which has the gates but an older lowering than g2.

## Not done
- internal/encoding.md (item 5): il-analyst-l's report 2 does not exist yet. check.sh floors: after the landing.
- The landing check (merge commit against 67b4675793): no S/BASE-READY yet.

## Slips
- My first edit attempt failed, but the command went on to run scripts/format.sh with no argument, which formats all of src/ in place. lower.cpp's mtime (14:42:36 local) may be from that: il-analyst-l may have met a "file changed" on it; layout only. Since then I format encode.cpp alone.
- The rejection run started Silicon for the two flip programs (now accepted) inside a pool of 8, outside memrun.
- `--keep-vpr` with no path wrote const_check.vpr(.map) into W's root; moved to edg-backend/vpr/.

No counsel call.
