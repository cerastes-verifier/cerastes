# The checker's loop and `check` rules a class read with a leaf path meets (check.cpp at f4327da6cd; lines are today's)

Contexts: a loop invariant and a `check` are `Ctx::Annot` with `in_invariant_` or `in_check_`. `in_check_` is also set for a ghost local's value and `in_invariant_` for `CERASTES_KEEPS`; neither records a `forall` position, so no member read under a binder is met there. `do ... while (0)` and C `assert` refuse the quantifier first.

| # | rule (function, line) | scalar element today | what it accepts for a leaf (phase 2) | keeps refusing: tag (check.cpp has none; the encoder's is `unsupported_annotation`) and text |
|---|---|---|---|---|
| 1 | `forall_loop_base` (8071), `bad_base` in `forall_shape` (8247) | a pointer variable not address-taken, or a named array's `AddrOf`/`GlobalAddr` | unchanged. A local array of structures is `AddrOf`, a global one `GlobalAddr`. NEW beside it (in `forall_shape`, only invariant, path non-empty, `read.elem != nullptr`, root a `Local`): the variable is a parameter's copy (`is_param_copy`) with `holds_struct_range_on(*fn_, param_index)`, the predicate of the unquantified `p[e].x` (10260-10268) and of `struct_range_carried` | loaded pointer, member: today's text. NEW text: "a member read under a quantifier in a loop invariant through a pointer that is no parameter with a range over structures in the function's `requires` (record 0082 item 1: a heap array of structures is not framed in a loop; M8)" |
| 2 | `forall_shape` ElemAddr (8213), ForallArg pointer (8227), offset arg value (8220) | value forms refused | unchanged: the `Deref` branch with `read.arg` returns after walking the index only, so `&p[i]`, `&p[i].x`, `p + i` stay refused | "the address of an element used as a value in the body of a quantifier ...", "a pointer argument used as a value ..." |
| 3 | `forall_shape` pointer read in a `check` (8233) | refused | a pointer LEAF in a `check` stays refused (question: record item 2) | today's text for a pointer element; for a non-empty path its own: "a pointer member (`p[i].next`) read under a quantifier in a `check` (record 0082 item 2: the check's rows read integers and booleans; M8)". The encoder's text is edg-backend's |
| 4 | `forall_shape` `p - i`, `*p` of an array, unindexed in a check, `BadIndex` (8246-8281) | as written | unchanged. `p[r].m`, `p->m` in a check: refused (Unindexed). In an invariant accepted; `a->m` of a named array falls under "`*p` in the body of a quantifier of an array argument" (kept, as `*a`) | "a read the bound variable does not index, in a quantifier of a `check` (record 0061 item 10 ...)" |
| 5 | `forall_member_read` (8129), asked by the `Deref` rule (10180-10201) | not asked (`p[e]`, `*p`) | ctx test widened to `Requires`, `Ensures`, or `Annot && ((in_invariant_ && !in_keeps_ && !loop-measure) or in_check_)`; every other condition unchanged (not pure, not predicate; `Class`/`Unindexed` with a path; structure as `element_arrays_direct_scalars`, no marked member; leaf bool/int/pointer of the read's type) | today's "a read in the body of a quantifier that is not `p[e]` or `*p` ... members and globals under a binder ..."; whole structure `p[i]`: "a whole structure read as a value ..." (10188). `p[i].a[j]`, a load in the chain: `Unmatched`, today's text |
| 6 | body whitelist (9785-9815), `MemberAddr` | only admitted steps | unchanged: the steps go into `forall_member_steps_` | "a construct in the body of a quantifier that the quantifier does not admit ..." |
| 7 | `ElemAddr` of a structure pointer in an invariant (11034) | not met | WOULD refuse an admitted `p[i].x`: the `Deref` rule inserts the admitted read's `ElemAddr` (base `ForallArg`) into `loop_struct_elem_ok_` (only under `cur_forall_`, after `forall_member_read`) | text unchanged for every other element address |
| 8 | `through_element_pointer` (10254) | - | no load in an admitted chain, so it passes | - |
| 9 | `forall_multi_class`, `forall_trigger_sets`, `forall_widened_read` | - | unchanged; two leaves of one slot are one class; a guard that reads a member with one class is admitted; two classes keep question 261's rules | today's texts |
| 10 | `contract_struct_element` (11329), MemberAddr contract root (10672) | contract only | not reached in Annot | - |
| 11 | `marked_reads` (7514) | contracts only | no loop/check caller; no edit | - |
| 12 | `Old` rule (9970) + `old_in_invariant` (12542) | `old(a[k])` of a scalar in an invariant | phase 2: UNCHANGED, so `old(a[k].x)` stays refused (`addr` is a `MemberAddr`): "`old` outside an `ensures`"; in a `check` the same text | phase 3 (A2): also `Deref(Member*(ElemAddr(ForallArg, Bound)))`, index exactly the bound variable, leaf bool or integer (enumeration), structure as rule 5, same root test (param copy, never assigned or address-taken) with `holds_struct_range_on`; a pointer leaf keeps the refusal by its own text |

vir.h / vir.cpp: no edit needed for F1b (the matcher already answers `Class` with a path).

# Cases (selftest_cases110.inc; no worktree or live branch holds 110-119). One range, at most 2-3 members, n <= 3.
"q" = the quantifier's site, "clause" = the invariant clause, "chk" = the check statement. Each `+` case verifies and has the vacuity tail.

## Loops over a parameter's range (struct P{int x, y})
| name | program | expected |
|---|---|---|
| fqm_loop_fill+ | owns_range(p,3); inv 0<=i<=n && all(p,i): x==0; `p[i].x=0`; ensures all(p,n) | verifies |
| fqm_loop_fill_value | writes 1 | invariant-preserved@clause |
| fqm_loop_fill_skip | no write (elements of the range hold values) | invariant-preserved@clause |
| fqm_loop_fill_entry | inv over i+1 elements | invariant-entry@clause |
| fqm_loop_two_leaves+ / _wrong | inv x==0 && y==1 under one binder / writes y=2 | - / invariant-preserved |
| fqm_loop_guard_bool+ / _wrong | inv !used || x==0 (guard reads a member, bool leaf) | - / invariant-preserved |
| fqm_loop_pairs+ / _wrong | two slot classes p[j].x <= p[j+1].x / writes descending | - / invariant-preserved |
| fqm_loop_nested+ / _sibling | T{P t; bool used}: inv t.x==0 / body writes t.y | - / invariant-preserved |
| fqm_loop_after_use+ / _wrong | return p[2].x after loop, ensures result==0 / ==1 | - / postcondition |
| fqm_loop_unindexed+ / _wrong | p[j].x <= p[r].x and p->x beside (search) / strict `<` | - / invariant-entry |
| fqm_loop_invariant+ (flip) / fqm_loop_invariant_nofact | today's fqm_rej_loop_invariant program with the fact in requires / verbatim | - / invariant-entry@clause |
| fqm_loop_frame_end | reads_range(p,2), inv all(p,i+1): entry and first turns framed, the last not (closes the notes' gap: a lost end-of-body assert changes the category) | permission@q (back edge only) |

## An invariant that survives a write to the leaf it reads (requires all x==0; inv the same)
| fqm_loop_write_root | `p[1].x = 1` | invariant-preserved |
| fqm_loop_write_alias | `P *s = &p[1]; s->x = 1` | invariant-preserved |
| fqm_loop_write_call | `set(&p[1])`, ensures s->x==1 | invariant-preserved |
| fqm_loop_write_copy | `p[1] = tmp` (tmp.x==1) | invariant-preserved |
| fqm_loop_write_sibling+ | writes y only: x kept | verifies |

## Local and global arrays
| fqm_loop_local+ | P a[3], inv a[j].x==j below i, check(a[1].x==1) after | verifies |
| fqm_loop_local_skip | no write | uninitialized@q + invariant-preserved@clause (question 254) |
| fqm_loop_local_other_leaf | writes .y for .x | the same two |
| fqm_loop_local_far | inv over i+1 | uninitialized@q at entry |
| fqm_loop_local_write | full array, later body writes a[1].x=9 | invariant-preserved |
| fqm_loop_local_outside | 4 of 3 | permission@q (entry) + out-of-bounds@q, as fql_self_write_outside |
| fqm_loop_global+ / _wrong | global P g[3] under owns(g) | - / invariant-preserved |

## permission
| fqm_loop_other_place | p's range 2, q's range 3 (same type), inv over p below 3 | permission@q |
| fqm_loop_other_type | the same with S{int x,y} for q: a same-layout structure's range frames nothing of p | permission@q |
("a member the loop does not hold": I see no program where a range-framed loop holds one member and not another; il-analyst-L's places decide. Not written until shown.)

## check
| fqm_check+ (flip) / fqm_check_nofact | today's fqm_rej_check with the fact in requires / verbatim | - / check@chk |
| fqm_check_after_writes+ / _wrong | local array, writes x,y, check x<=y (two leaves) / one y<x | - / check@chk |
| fqm_check_unwritten | a[2].y never written | uninitialized@q |
| fqm_check_outside | 4 of a 3-element array | out-of-bounds@q |
| fqm_check_unframed | reads_range(p,2), check over 3 | permission@q |
| fqm_check_nested_bool+ / _wrong | t.x and a bool leaf | - / check@chk |
| fqm_check_pairs+ / _wrong | p[i].x <= p[i+1].x | - / check@chk |
| fqm_check_global+ / _wrong | global array of structures | - / check@chk |

## Refusals (rc, no prover)
fqm_rej_loop_heap (local pointer: the new text), fqm_rej_loop_alias_local (`P *s = p`: the same), fqm_rej_check_unindexed (`p[r].x`), fqm_rej_check_arrow (`p->x`), fqm_rej_check_pointer_leaf, fqm_rej_loop_old_member and fqm_rej_check_old_member ("`old` outside"), fqm_rej_loop_member_address (`&p[i].x == 0`-style), fqm_rej_loop_member_array (`p[i].a[0]`), fqm_rej_check_whole_structure.
Flips: fqm_rej_loop_invariant and fqm_rej_check leave selftest_cases109.inc (their `at_site` lambda with them); nothing else there changes.

## Phase 3 (A2), sketched: fqm_old_*
keep+ (body writes .x, inv p[j].y == old(p[j].y) below n) / written_fail (writes .y); entry twin; refusals: pointer leaf, `old(p[j+1].x)`, assigned parameter, local array, heap, in a check.
