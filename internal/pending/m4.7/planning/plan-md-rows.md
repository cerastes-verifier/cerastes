# `plan.md`: the changes of the planning of M4.7 (2026-12-21)

Prepared by the planning session, which wrote nothing on `main` (answer 703: M4.6 session 10 was rewriting
`plan.md` at the same time). M4.7 session 1's close-out commit applies the four changes below; at Merge M they are
applied to `main`'s text of the same lines.

## 1. The header paragraph ("This file holds what is live …")

Add as the first of its dated changes:

> The last change is the planning of M4.7 (2026-12-21: its row at nine sessions, likely eleven; questions 700 to
> 716; the "Questions" line of "Running a session"); before it, M4.6 session 9 …

## 2. The order table, row 2

Replace the row `| 2 | **M4.7 Function pointers** | done sessions only | 1 |` with:

> | 2 | **M4.7 Function pointers** | done sessions only | **9 (11)**, planned 2026-12-21 (`.claude/plans/m4-7-function-pointers.md`): the row's 1 became 5 (6) for the core, 2 for the owner's answer 700 (every position), 1 (2) for 701 (the by-reference form), 1 for 715 and 716 |

## 3. The scope table, the row "M4.7 Function pointers"

Replace it with:

> | **M4.7 Function pointers** (record 0076, filed by its first session; plan `.claude/plans/m4-7-function-pointers.md`) | a contract on a function type, written on its typedef (a fork series, a pin move); function pointers in every position (parameters, locals, results, structure members, globals, arrays, `const` tables); calls through pointers checked against the type's contract; the conversion of a function as the proof that it satisfies the type (a verified dispatcher; one trusted method per function type for what the unit did not convert); declared-only functions that take or return function pointers; a predicate instance over a place (`nodes(*n)`, with `&v->m` and `&x` as its argument); the ports `byref.c` (whole) and `functions.c` (without its predicate families); the tutorial chapter "Function pointers". Not built, with homes (M8, M6, S15): its plan's §1 |

## 4. "Running a session", the line that begins "**Questions**"

It names the question dialog, which the owner forbade on 2026-12-19 (`internal/handoff.md` §4). Replace it with:

> - **Questions** go to the advisor first; one that blocks a commit or a part goes to the owner the moment it blocks,
>   by the handoff's §4 (a push notification, the question in text in the session, a 15-minute timer, then the
>   recommended fail-closed answer, built and logged; never the question dialog, which blocks the whole session).

## Not changed

The Done table (M4.7 has used no session); the rows of S10 to S15 and M4.8; the budgets (`plan.md` stays within
45 KB with these changes: about +0.9 KB).
