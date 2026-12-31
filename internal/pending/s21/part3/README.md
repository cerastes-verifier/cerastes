# F5: a written block site on an address-taken owner's field (record 0087 item 4)

**State.** In the code since session 2 (2026-12-31 UTC), with the repair of the hole that its audit found (record 0087 item 7, question 2314). What follows is session 1's text, kept for the drafts beside it; nothing in it is still to do.

**State.** Written, not proved, not audited; stopped on 2026-12-30 before its runs ended (`il-analyst-O2-report-2.md`, "Cut or not run").
**The code:** `part3-src.patch` (checker, lowering, self-test and rejection cases). It was cut on a snapshot with Commit 1 and the first F3 and F4: `git checkout 1a51161637`, `git apply p2-src.patch`, `git apply part3-src.patch` gives that tree back. On the branch's code it has to be moved by hand; the report's section "What is built, and where" names the four functions.
**The record's text for it,** with question 2307's limit: `record-0087-with-2307.md`; the refusals and their texts: `refusals.md`.

**What to do, in this order**
1. Move the patch onto the branch after F3 (`order_written_through_sites` and `WBlock::written_through` stand beside F3's places).
2. The finding in the report: a `data` that points to a structure with `owning` members is refused with a text that names an atom the user did write. Give it a true message, or admit it with a mark for the encoder's own atom.
3. The runs that never started: `f5_uaf`, `f5_uaf_data`, the alias pin, the probes in `programs/p3/`, the two variants without the order and with the flag; and Silicon on the six `lown_taken_` cases, **whose `// expect` lines no run has confirmed**.
4. The audit (Opus), the proof, tests in the long tier with short twins. The two verifying programs (`programs/f5/f5_pos*.c`) took 205 to 296 s on the loaded lane, against a limit of 300 s, and 82 and 123 s on a quieter one.
