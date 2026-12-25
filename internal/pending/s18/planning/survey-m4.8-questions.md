# Facts for the six owner questions (M4.5e1f and M4.8), Opus, read-only

Kept from the planning of S18 (2026-12-25); the agent's final report, unedited.

**W** is the s14 worktree and **N** is `W/tests/memory/negative/`. `nt` is `W/internal/notes/m4.8.md`, `qs` is `W/internal/questions.md`, and `ho@<c>` is `internal/handoff.md` at commit c. I ran no program. One stray `cd /dev/null` in a command failed and changed nothing.

- **Line references:** `nt` equals 76b9c7b7ae up to l. 474. Three lines are inserted there, so later references shift by 3 (l. 521 is now 524).
- **Fail-closed status:** every entry below fails closed except R1.
- **Consumers:** "none" means none found in the ports, the tutorial or plan.md:285-295.

## Question 1

**F1, loop reach by field**
1. Form (N/`range_struct_loop_keep_false_alarm.c`):
```c
int c(struct P *p, int n)   /* requires owns_range(p,n) && n > 1 && p[1].y == 3; ensures r == 3 */
{ int i = 0;
  while (i < n) { p[i].x = 0; i = i + 1; }
  return p[1].y; }
```
2. Today: `postcondition` @ L25. The other four pins give `error check`:

| Pin | Line | What is lost |
|---|---|---|
| `array_struct_loop_keep` | L24 | writes `v[i].x` from i = 1, loses `v[0].x` |
| `struct_array_loop_cell_store` | L24 | writes `s.n`, loses `s.a[2]` |
| `struct_array_loop_store` | L25 | writes `t.a[2]`, loses `s.a[2]` |
| `matrix_depth3_loop_reach` | L27 | calls `wmat2(c[i])`, loses `d[1][1][2]` |

3. Workaround: a written conjunct. `p[1].y == 3` in the invariant verifies (pin header). The page says so too (memory.adoc:770-774, 1223-1227). A member of another type is kept.
4. Q318 (`ho@9b785a0a`:1624): "a listed false alarm with a written invariant as the way out (M4.8). Alternative: a per-leaf rule by name now." Owner: "Follow recommendation" (qs:67).
5. Fix: refine the havoc rule (0043 item 11; 0063 item 10; 0064 item 10). It changes existing loops' Viper (triage l. 184). No size is recorded. **"One rule, five pins" looks wrong (inferred):**
   - A per-leaf rule covers `range_struct` and `cell_store`.
   - `loop_store` needs a per-object rule.
   - `matrix_depth3` needs a rule for calls.
   - `array_struct_loop_keep` needs an index-aware fact, because it is the same leaf.
6. Consumer: none. The tutorial's `aggregates_points.c` has this loop but claims nothing about `x`.

**F3, the places test**
1. Form (N/`owning_field_loop_chain_null_owner_false_alarm.c`):
```c
/* a.b from calloc; invariant: i == 0 || a.b == NULL */
while (i < 3) {
  if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; }
  i = i + 1; }
```
   The second pin, `chain_cell_write`, is in `W/tests/long/memory/negative/`. It frees and refills `a.b->x` while also writing an unrelated `z` whose address was taken.
2. Today: null_owner gives `invalid-free` ×3 @ L35 and ×1 @ L36. cell_write gives ten errors (L48, L55 to L57).
3. Workaround: none is named. The page says the invariant "does not help yet" (memory.adoc:3741-3744).
4. Q212: "Keep as built" (the recommendation was to narrow it) (`ho@f57ee43`:837). I did not find the question's original full wording.
5. Fix: narrow `site_pointer_written` and restore the base's live-guard places (0056 item 6, "The places test is broader than the rule"). Both programs verified on the older base. It changes loop Viper (inferred). No size.
6. Consumer: none.

**F4, `stores_type`**
1. Form (N/`owning_field_loop_struct_copy_int_false_alarm.c`):
```c
struct buf { int *data /*owning*/; int n; };
while (i < 3) { struct buf t = { NULL, 0 };
  t.data = malloc(sizeof(int)); free(s.data);
  s = t; t.data = NULL; i = tick(i); }
```
2. Today: `uninitialized` @ L34.
3. Workaround: none is named. Without the `int` member it verifies (the twin).
4. Q216 (`ho@f57ee43`:859): "Recommended: M4.8, with question 212's places test". Owner: "Follow recommendation".
5. Fix: refine `wef`'s "the loop stores a value of the pointee type" (0054, l. 371-374). No size.
6. Consumer: none.

**F5, owner replaced through an alias**
1. Form (N/`owning_field_loop_owner_replaced_alias_false_alarm.c`):
```c
struct buf **pv = &v;
while (i < 3) { if (v != NULL && i == 0) free(v->data);
  if (v != NULL) free(v);
  *pv = malloc(sizeof(struct buf)); if (v != NULL) v->n = i; i = i + 1; }
```
2. Today: `invalid-free` ×3 @ L30, `lifetime` @ L32, `uninitialized` @ L40.
3. Workaround: assign `v` directly and write the invariant (`owning_field_loop_owner_replaced_written.c`). For an address-taken `v`, `owns_block(v->data)` is rejected, and `(*pv)->data` gives `permission`.
4. Q215 (`ho@f57ee43`:853): M4.8 "admits a written block site on an address-taken owning local's field". Owner: "Follow recommendation".
5. Fix: a newly admitted invariant form, using 0054 item 6's owner in memory. Existing programs probably keep their Viper (inferred). No size.
6. Consumer: none.

## Question 2

**C1, aliasing `reads`/`live` parameters**
1. Form (written by me; there is no pin):
```c
int sum6(const int *a, const int *b, const int *c, const int *d, const int *e, const int *f);
/* requires reads(*a) && reads(*b) && ... && reads(*f) */
```
2. Today (0037:388-392), for one call:

| Parameters | Result |
|---|---|
| four `reads` | 5.7 s (13 s with two sequential calls) |
| five `reads` | 22 s |
| five `live` | 5.2 s |
| six | over 300 s, exit 3 |

3. Workaround: four or fewer. The page documents the limit (memory.adoc:315-318). `owns` parameters are not in this cost.
4. Q66 (digest, `ho@2430529`:943): "the cost of aliasing parameters, M4.8". `nt` l. 252 says "fix it here". 0037 says "revisited when a port needs more (M4.8)". I did not find the original wording.
5. Fix: Silicon's joins, or a per-call split order. Neither has been tried. No size.
6. Consumer: none. By a rough scan, no test's clause has more than three such parameters.

**C2, two written `owns_block` sites through loads**
1. Form (written from the text; there is no pin):
```c
/* invariant: owns(*p) && (p->a == NULL || owns_block(p->a)) && (p->b == NULL || owns_block(p->b)) */
while (i < n) { free(p->a); p->a = NULL; i = i + 1; }
```
2. Today: about 33 s for the loop alone and 148 s with one drop in the body. Related programs with two owning fields took 218.5 s and over 1,800 s (`nt` l. 161-169, 232-237).
3. Workaround: one site per loop (inferred). The page says two "take minutes" (memory.adoc:2853).
4. Q189: "M4.8, with question 66" (`ho@262edb3`:855). The alternative was "a short session of its own".
5. Fix: "the pair and exclusivity structure", so an encoding change. No size.
6. Consumer: none.

**F6, written atoms on moved pointers**
1. Form (N/`loop_written_moved_owns_false_alarm.c`):
```c
/* invariant: ((q == a && r == b) || (q == b && r == a)) && owns(*q) && owns(*r) */
while (i < n) { int *s = q; q = r; r = s; *q = i; i += 1; }
```
2. Today: `permission` ×2 @ L27, ×1 @ L28.
3. Workaround: none is named.
4. Q79 (`ho@5ffb1a267c`:620): "fix it in M4.8 with question 66's cost work (per-place liveness amounts at the loop head, or the share named by the parameter's ghost amount)". The owner took the recommendation (`nt` l. 253-255).
5. Fix: 0040 item 5, "Amounts". It changes the Viper of loops with written atoms (inferred). No size.
6. Consumer: none.

**C9, `--exhaleMode=2`**
- Silicon consumes greedily first. Only a failed consume is retried with its more complete exhale (`nt` l. 293-299).
- It is already passed for any Viper file that declares a predicate (`W/src/driver/silicon.cpp:88-91`; 0071 item 13).
- It fixes the case where a pointer is known only as `c == a || c == b`.
- It changes no Viper. It needs an outcome comparison over the whole suite and the owner's word on each pin that flips.
- **Against "only a failure into a success":** m8.md:763-764 and 777-780 record results that differ in that mode, including wrong programs that moved from `permission` to exit 3 (the exhale mode as cause is inferred).

## Question 3

**R3, two atoms on one parameter**
1. Form (N/`ptr_spec_reject_elem_forms.c`, N/`ptr_spec_reject_new_forms.c`):
```c
void swap_at(int *a, int i, int j);          /* requires owns(a[i]) && owns(a[j]) */
int range_split(int *p, int k, int n);       /* requires owns_range(p, k) && owns_range(p + k, n - k) */
```
2. Today: `rejected cerastes-unsupported_annotation` (L37 and L80). A range beside a cell is rejected the same way (`range_reject_range_beside_cell.c`, L10).
3. Workaround: one atom, `owns_range(a, n)`, or two pointer parameters called as `swap(&a[i], &a[j])` (`array_swap_symbolic.c`).
4. Q466 (qs:223-229). Owner: "All four as planned (Recommended)". The four:
   - two atoms on one parameter: M4.8
   - element atoms and ranges on a global or member base: M8
   - heap arrays of structures with an array, owning or marked member: M4.8 (sent to M8 on 2026-12-04, `nt` l. 273)
   - a non-constant `owning(n)` count on a member or global: M8

   He declined "two atoms per parameter now" and "all four now (about three more sessions)".
5. Fix: 0060 item 1. **The three sessions are for all four; no figure exists for R3 alone.** It is a new form, so old Viper should stay (inferred).
6. Consumer: none. `quicksort_array.c` and the insertion sort use one atom.

**R4, owning arrays**
1. Form:
```c
CERASTES_OWNING int *a[2];                   /* array of owning pointers */
struct buf { int *data CERASTES_OWNING; };
struct buf v[4];                             /* element with an owning member */
```
2. Today: `rejected cerastes-unsupported_annotation` (`array_reject_owning_array.c`, L10). `encode.cpp`:1159, 2460 and 2484 refuse the element forms.
3. Workaround: none is named.
4. Q313 (`ho@9b785a0a`:1613): "Alternative: quantified closures over owning fields now, as a part of its own." Owner: "Follow recommendation" (qs:67).
5. Fix: quantified closures. No size.
6. Consumer: none. VeriFast's `array_of_struct.c` has this shape but is "not owed" (consumer-audit:26).

**R5, a value stored into an element**
1. Form: `v[i] = mk(7);` or `v[i] = (struct P){1, 2};`
2. Today: `rejected cerastes-unsupported_expression` (`array_struct_reject_more.c`, L40; `_more_c.c`, L38).
3. Workaround: `struct P t = f(); v[i] = t;`, which the message itself suggests (`encode.cpp`:44419).
4. Q333 (`ho@9b785a0a`:1739): "stays rejected until M4.8". The owner let it stand (qs:69).
5. Fix: 0044 item 5's rules. No size.
6. Consumer: none.

## Question 4

**E8**
1. Form (no pin; `nt` l. 144-151):
```c
struct N { int *c; int v; };
void drop(struct N *p)   /* requires and ensures: owns_block(p) && owns(*p->c) */
{ free(p); }
```
2. Today: the right `permission`, then exit 3. A call `use(p)` after `free(p)` does the same.
3. Workaround: not needed; only a wrong program reaches it.
4. Q222: "M4.8" (`ho@f57ee43`:874).
5. Fix: "Reorder, do not guard", as 0058 item 4 did. Reordering rows changes existing Viper (inferred).
6. Consumer: none.

**E9**
1. Form: a `must_init` filler whose invariant has `s == sum_to(a, i)` beside `sum_to(a, n)`. No pin.
2. Today: exit 3 at 300 s. The `uninitialized` row itself fails in 11 s, and the rest is Silicon going on.
3. Workaround: none is named.
4. Q287 (`ho@68384d1`:1127). Owner: "Follow recommendation", which was M4.5e2. The re-plan of 2026-12-01 moved it to M4.8.
5. Fix: a driver retry with one error per member, or asserting the row before the loop (which changes the reported rows).
6. Consumer: none.

**E10**
1. Form (no pin; `nt` l. 119-122):
```c
void f(int *p, int n, int *q, int m)  /* requires reads_range(p,n) && reads_range(q,m) && n > 0 && m > 0 */
{ int i = 0; while (i < 1) { p[0] = 1; i = i + 1; } }
```
2. Today: `permission` at the write, then exit 3.
3. Workaround: not needed; it is a wrong program.
4. Q246 (`ho@bdf3581`:964): "list it for M4.8". It was taken under "automatically accept the recommended answer for the remainder of this session". I found no individual answer.
5. Fix: a marked write row, which "would change every existing program's write rows".
6. Consumer: none.

**The driver rule.** Today any failed internal row becomes a tool failure, exit 3 (`report.cpp`:210-216; 0011 item 11).

| Entry | Right user error first? |
|---|---|
| E8, E10 | yes |
| E11 | yes, `permission` |
| E13 | yes |
| E14 | yes ("beside a usable error", `nt` l. 425) |
| **E12** | **not stated** |

- E12 (`nt` l. 113, 123) is a pass-through of `owns(*pp) && owns(**pp)` that looks correct in C. The notes name only an exit 3, so a rule that needs a user error may not cover it.
- E9 is a time-out, so it needs the retry instead.

## Question 5

**R1, question 529**
1. Form:
```c
struct S s;  int *p = &s.x, *q = &s.y;
CERASTES_CHECK(!(p < q));    /* verifies; C says p < q is true */
```
2. Today: `check(p < q)` is `error check` (`ptr_spec_order_members_wrong.c`, L19). No test expects the negation to verify.
3. Documented at annotations.adoc:933 and memory.adoc:1474.
4. Q529 (qs:751-761). Recommended: keep it for M4 and "decide with M4.8's differential set whether 'one object' should become 'one outermost object'". Owner: "Follow recommendation."
5. CH2O Def. 6.3.1 (references.md:121): `<` and `<=` are "defined iff both addresses have the same object identifier, meaning the whole variable or allocation", then compared by offset, "so member order counts". The records are 0028 items 3 and 16, 0065 items 5 and 7, and 0037 item 12.

**Is it unsound for code? No, by reading.**
- An `if (&s.x < &s.y)` first emits a one-object obligation (`lower.cpp`:7684-7702). It fails as `pointer-comparison`, so the program is never verified (`ptr_arith_order_two_objects.c`, L28). Nothing is silently assumed.
- For a global, `&gs.x < &gs.y` is rejected as a folded constant.
- The one route to unchecked code was a function without a body that `requires(!(a < b))`. M4.6 session 9 closed it (question 663, `reject_trusted_ptr_cmp_order_req_not.c`).
- One caveat: in S17's opt-in C++26 build `CERASTES_CHECK` becomes `contract_assert`, so this verified check would fail at run time (inferred; 0008).

**Tests and trial.**
- About 35 to 45 test files order pointers (a rough pattern count, with some false hits).
- "The trial" is not defined in the triage. I read it as building the change and comparing the outcomes of those files.
- **The triage's condition "flips no test's outcome" cannot hold for CH2O's reading (inferred):** `ptr_spec_order_members_wrong.c` would flip by design, and so would L28 above if code is included.

**Cost** (il-analyst-report-8.md:57-59).
- The *undecided* option is about 60 lines of lowering, a prelude function, a record and about 12 cases: "one session-half".
- It changes only programs that order pointers in an annotation.
- The *decided* option is "the same size plus" a comparison of member positions.

6. Consumer: acceptance only (plan.md:292, "any analysis of pointers must be correct").

## M4.5e1f

N/`range_call_reads_unequal_pin.c`: `// expect: error permission @ L29`
```c
void keep_slot(const int *x);  /* requires reads(*x); ensures live(x) */
void pinned(const int *p, int n) /* requires reads_range(p, n) && n > 1 */
{ keep_slot(&p[1]); keep_slot(&p[1]); peek(p, n); }   /* L29: peek */
```
- **Consumers of 238:** none beyond the three pins (`_unequal_pin`, `_two_atoms_pin`, `_two_atoms_local`). The page lists the limit (memory.adoc:1058-1063).
- **238, owner** (`ho@bdf3581`:978): "This sounds like unsoundness, so we need to relook this case and how we can fix it." The relook found a false alarm, not unsoundness.
- **242, owner** (:1005): "Follow recommendation, but add where we are going to address this, because it seems incorrect."
- **394:** I found no pin. The owner concurred on 2026-12-01: "I concur with each of the answers from last session". The recommended home was M4.5e1f.
- **Spike:** S45 (r) showed that Silicon takes the fix (the pin verifies in 2.4 s). It would be the encoder's first `inhale`, and it changes the Viper of every `reads_range` call.
