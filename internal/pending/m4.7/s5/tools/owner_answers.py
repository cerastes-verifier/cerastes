"""owner_answers.py: the owner's answers of 2026-12-23, 19:47Z, into questions.md, plan.md, the notes and record 0076."""
W='/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/'
def edit(name, pairs):
    p=W+name; s=open(p).read()
    for a,b in pairs:
        assert s.count(a)==1,(name,s.count(a),a[:90]); s=s.replace(a,b)
    open(p,'w').write(s)
# questions.md
p=W+'internal/questions.md'; s=open(p).read()
a="## M5b session 1 (2026-12-23; numbers 1010 on)"; assert s.count(a)==1
s=s.replace(a,'''**The owner's answers after the last commit** (2026-12-23, 19:47Z, written into the handoff's §8; the questions in full: `git show ca7cabbf:internal/handoff.md`). His message: "I have answered each of the questions. I think we can
consider fixing all of these as another session of M4.7 or two before we move onto 4.8". So the row gets one or two more sessions; their input: `internal/notes/m4.7.md`, "For sessions 6 and 7".

- **738** (a function of another file returns the wrong object through a `void *`; **unsound where that file breaks the trust**): **"Fix it now".** The question's fix was (b), a refusal that changes existing `expect:` lines: those are listed for him first.
- **801** (two lists in one contract that may both be empty; fail closed): **"a"**, both forms stay as they are. It conflicts with his 803 (b), whose text builds 801's (b) with it, and with "all of these": asked again (handoff §8).
- **803** (`push(&head, -1)`, `push(&head, i - 1)`, `push(&head, p->v)`; a list built by `push(&head, i)` in a loop; fail closed): **"b"**, built before M4.8.
- **800** (a callback type whose parameter is a table of callbacks; fail closed): **"b"**, built.
- **740, the third form** (what a predicate says about a callback: `== NULL`, `== f`, a getter that returns it; fail closed): **"c"**, all three.
- **789** (three calls of a function without a body on real cells take two minutes; no soundness content): **"a"**, the fix stays.

'''+a); open(p,'w').write(s)
# plan.md
edit('plan.md',[
("**done** (2026-12-23; its full check: `internal/status.md`): 5 sessions of the planned 9 (likely 11), against the 1 of its row; record 0076 accepted; Commits 1 to 10 (`bd865404` to the chapter's, \"M4.7 Commit 10\") with 3b, 5b, 5c, 5d and 6b; three wrong verifications older than the row closed on the way (questions 717, 736, 747) and three taken from `main` (727, 792, 1010) |",
 "**the planned parts done** (2026-12-23): 5 sessions of the planned 9 (likely 11); record 0076 accepted; Commits 1 to 10 (`bd865404` to `e29ce979`); **1 (2) more before row 9** (the owner, 2026-12-23), after a planning session: questions 738 (unsound, first), 803, 800, 740's third form; input: `internal/notes/m4.7.md`, \"For sessions 6 and 7\" |"),
("(2026-12-23: its row done after five sessions, its scope row moved to `internal/notes/done.md`)","(2026-12-23: its planned parts done after five sessions, one or two sessions added by the owner)"),
("merged and M5b's fork sessions; rows 3 and 9 need it; 1 (2), planned when M4.7 is in `main`.","merged and M5b's fork sessions; rows 3 and 9 need it; 1 (2), planned when M4.7 is in `main` (after its sessions 6 and 7)."),
])
# done.md
edit('internal/notes/done.md',[("**done (2026-12-23, five sessions of the planned nine, likely eleven; record 0076 accepted)**: ","**the planned parts done (2026-12-23, five sessions of the planned nine, likely eleven; record 0076 accepted); the owner added sessions 6 and 7 the same day (`m4.7.md`)**: ")])
# the notes
n='''## For sessions 6 and 7 (the owner, 2026-12-23: "another session of M4.7 or two before we move onto 4.8"): the planning's input

The questions in full: `git show ca7cabbf:internal/handoff.md`, §8; his answers: `internal/questions.md`, "M4.7 session 5". The sizes are earlier estimates of agents' hours, without audits; nothing here is a design.

1. **Question 738, first: it is the only unsound one.** Probes: `internal/pending/m4.7/s3/probes/q738_this.c`, `q738_other.c` (they verify; the check is false with clang at `-O0` and `-O2` and with gcc at `-O0`). The rule in place: record 0076 item 8 (the cover lists the
   outputs whose type fits a handed-out `static`; a function that returns another type through a `void *` escapes it) and the page "Verifying a program". The fix the question named: refuse a handed-out `static` local beside any function without a body whose output the cover does not list exactly. **Not known:** how many tests and examples it refuses
   (their `expect:` lines go to the owner before anything is built), and whether a narrower rule closes it: the cover taking every pointer output whatever its type was not tried.
2. **Question 803.** (a) The arguments beside an instance: record 0069 item 4 (a constant or a plain variable), so that the argument's value is taken before the callee's rows; `-1`, `i - 1`, `p->v`. (b) A loop that carries a list held by a local whose address is taken: 0070 item 11 and 0076 item 17
   (the liveness is in the framed unit: a plain `struct node *h = *n;` in such a loop is `lifetime`, a `return` in it `permission`; S12's landings touch the same code: merge S12 first). Also `auditor-report-11.md`, note 8.
3. **Question 800.** A table or a pointer to `const` callbacks as a parameter of a callback type: about ten lines in `fn_routine_signature`, a check, 4 to 6 tests.
4. **Question 740's third form, all three:** `p->cb == NULL` (about 1 hour), `p->cb == f` and `!= f` (about 3: a predicate becomes a place where a function is converted), a getter that returns the callback (3 to 4). Sized in `internal/pending/m4.7/s4/il-analyst-b-report-1.md`.
5. **Question 801, if the owner wants it** (his answers disagree; asked): `internal/pending/m4.7/s5/il-analyst-c-report-1.md` (the counting of record 0074 item 10 at calls and returns; about 60 lines in the lowering, 60 to 100 in the lint; it changes the Viper of programs with two lists and two pinned false alarms).
- **Flips:** the pins of the refused forms of 2, 3 and 4 are listed at the planning for the owner's approval, as in this row's plan ("Flips").
- **Found on the way, no question asked:** ten by-reference calls in one function do not end in 290 s (`internal/pending/m4.7/s5/slow/`); a diagnosis may come before (2) makes such programs more common.

'''
edit('internal/notes/m4.7.md',[("## Session 5 (2026-12-23), the last: what a later session must know","## Session 5 (2026-12-23): what a later session must know")])
p=W+'internal/notes/m4.7.md'; s=open(p).read(); a="## Session 5 (2026-12-23): what a later session must know"; s=s.replace(a,n+a); open(p,'w').write(s)
edit('internal/notes/m8.md',[
("- **A predicate's clauses over a callback** besides `p->cb != NULL` (740's third form, sized; the owner's), and","- (To M4.7's sessions 6 and 7, the owner, 2026-12-23: a predicate's clauses over a callback, 740's third form.) `!= NULL` as"),
("- **A callback type with a table or a pointer to `const` callbacks among its parameters** (question 800): about ten lines in `fn_routine_signature` and a check.\n","- (To M4.7's sessions 6 and 7, the owner, 2026-12-23: question 800, a table as a callback type's parameter; question 803, the arguments beside an instance and a list built by `push(&head, i)` in a loop, which the next items name too.)\n"),
])
edit('internal/decisions/0076-function-pointers.md',[
("- **The sizes:** five sessions of the nine (likely eleven) planned.","- **The sizes:** five sessions of the nine (likely eleven) planned.\n- **Still to be built in this row** (the owner, 2026-12-23; sessions 6 and 7, `internal/notes/m4.7.md`): questions 738 (item 8 is unsound there), 803 (items 13 and 17), 800 and 740's third form (item 9). They amend this record before their code."),
])
print('ok')
