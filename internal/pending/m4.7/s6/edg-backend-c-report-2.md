# edg-backend-c report 2, M4.7 session 6: Part L, the encoder (2026-12-24 02:44Z)

**Outcome: Part L's encoder half stands, in W. With il-analyst-b's half the opening forms verify and their twins fail at their rows (Silicon, c23). The only rejection outcome that changes is the listed flip `negative/pred_place_reject_second_instance.c`.**

## Built [R: `part-l-encoder.patch`, against `refs/tmp/m4.7-s6-t1`]
`src/backend/encode.cpp`, per il-analyst-b's 02:40Z lines:
- A list with an instance over a place takes at most one more instance, of the same user predicate (`places_of`, `instance_pred`). Three, two predicates, and a node instance of `owning` members beside a place are refused, with corrected texts.
- `owns(*n)`: one per place; in a list with no instance, ONE lone atom of one of the other list's places.
- Two lists: the same set of places and predicate, or no instance in the other.
- A getter beside a place: `*n`, or a bare parameter over which that list (`old`, `decreases`: the `requires`) holds its predicate.
- Lists without a place: nothing changed (two different predicates over plain parameters were never refused here).
- No statement that builds VIR changed: only refusal conditions and their bookkeeping.
`internal/encoding.md`: the encoder's section, and the lowering section's stale sentences (rows written from `part-l-rows.md`: il-analyst-b may want to read them).

## Probes [R: `edg-backend-c/{l,lv,l1,l2}`]
- Verified (c23; both modes pass the encoder): swap of two places; place + parameter in either order; a parameter disposed and not handed back; an instance over the result; getters over the parameter and over both places with `cerastes_old_value` and `decreases`; `&s->a, &s->b`; one lone atom; two predicates over plain parameters.
- Fail at their rows: `check(false)` (5 places), a wrong getter clause (`postcondition`), a list lost or not handed back (`leak`, `permission`), one list passed as place and parameter, `swap(&x, &x)` and `swap(h, h)` (`permission`).
- Refused at their line: 3 instances (3 orders), 2 predicates (3 forms), one place twice, one parameter twice, two lone atoms, unequal place sets (4 forms), a third place's atom, a missing `owns`, a second `owns`, a getter over another pointer.
- Unchanged from before: three instances over plain parameters that may be null still fail at return (`permission`, same text as the Part T binary).

## Differentials [R]
- Rejections over W's tests, Part T binary against both halves: only `pred_place_reject_second_instance.c`; its 3 refusals become `error leak` at L37, L44, L51 (no `ensures`), in both modes.
- Viper of the 1850 predicate and `owning` test files (not the 15 `.adoc`), in `a1-wt`: 15 tests differ, all named for two instances, il-analyst-b's rows as they stood at 21:24 local. **His `rowdiff` on the final build is the authority, not this.** A 16th (`pred_addr_two_alias`) differed because its source changed between my runs.
- **`a1-wt/tests` was written during my run** (55 files at 21:29 local), by someone else.
- `format.sh --check`: 157 files conform. Not run: `run_tests.py`, lint, the VIR self-test, `check.sh`.

## For you
1. **A limit a user would meet, fail-closed:** a function that gives up two lists cannot say so: `ensures(owns(*a) && owns(*b))` is refused (both the encoder and `check.cpp` allow one lone atom). The way round: keep both instances (`ensures(owns(*a) && nodes(*a) && owns(*b) && nodes(*b) && *a == NULL && *b == NULL)` with two `fold(nodes(NULL))`: verified, `lv/destroy_both.c`). Either pin it under "Not built" or open it (encoder: one line; `check.cpp`: the `alone` count; the lowering not read). I built the narrow form.
2. Item 22 does not state the two-list rule or the getter rule built here (il-analyst-b flagged the first).

No process of mine is running.
