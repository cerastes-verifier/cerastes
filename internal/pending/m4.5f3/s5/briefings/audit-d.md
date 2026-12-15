# Audit D (M4.5f3 session 5): the user pages of M4.5f3, 30 minutes (45 at most)

You are the soundness-auditor (read-only). **Never call the `advisor` tool.** Write nothing but notes and probes under
`build/m4.5f3/s5/audit-d/` of the session worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3`
and your report `build/m4.5f3/s5/auditor-report-3.md` (as well as handing it back). At most 3 verifier runs at a time.
Stop every process you start. Lead with the verdict.

**Why.** Part D documents what M4.5f3 built (ghost sequences, sequence getters, ghost locals, lemmas, the preprocessor
rule, the lemma anchor). A page that tells a user something is verified, allowed or harmless when it is not is a
soundness defect of the documentation: a user who trusts it writes a program whose meaning differs from what they
believe. The rule text is record 0074 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`); it wins over the
pages.

**What you read** (in the audit worktree `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-audit`,
detached at the snapshot named in your spawn message, with the session's binaries in its `build/`): `git diff
<base> <snapshot> -- doc/` (the base is named in your spawn message): `pages/annotations.adoc` ("Ghost sequences",
"Ghost code", the edits near the top and in the predicates and pure-function sections), `pages/error-messages.adoc`,
`pages/verifying.adoc` ("Preprocessor operations that change its state"), `pages/ordinary-compilers.adoc` ("Ghost code and
sequences"), `pages/memory.adoc`, `pages/dev/soundness.adoc`, the new chapter `pages/tutorial/sequences.adoc`, and the
examples they include (`doc/modules/ROOT/examples/{tutorial/sequences_*,annotations/seq_*,annotations/ghost_*,
annotations/lemma*,memory/pred_seq_values.c,verifying/pp_counter_rejected.c}`).

**Check, by reading against the record and, where a sentence makes a claim about behaviour, by a program:**
1. Every claim that something is **accepted, verified or harmless** (a ghost statement erased natively; the lemma anchor
   and what a prefix in front of it does; a macro wrapping `CERASTES_LEMMA`; the raw attribute for a ghost statement; a
   sequence's length being exact in the listed positions; the element range "needs not be written"; "no program written
   with them reaches" the sequence-range precondition; a lemma's fact holding because its body proved it; the
   attribute spellings that are "not read"): true by the record and by behaviour?
2. Every claim that something is **refused or reported**, and with which tag or category and message text: does the
   tool say exactly that (the tags `cerastes-sequence`, `cerastes-ghost`, `spec_only_*`, `cerastes-preprocessor_*`; the
   quoted messages)? Quote any that differ.
3. Anything the pages leave out that a user would need to avoid a wrong belief: the listed limits of record 0074 (items
   8, 13, 16's "Listed limits", 18's "Still open") that a user can meet.
4. The `console` blocks of the tutorial chapter against a run of the included example.
Classify each finding blocking (a page that would lead a user to believe a wrong program is verified, or that an
unverified property holds) / should-fix (a wrong tag, text or rule) / note; mark each claim [R] or [I]; give the page
and line.
