[Read build/m4.5e2/briefings/common.md first, then build/m4.5e2/briefings/local-fallback.md.]

Your role is edg-backend (instance 14). Yours in THIS instance: internal/encoding.md and the developer guide's
paragraphs (doc/modules/ROOT/pages/dev/**). Nothing else: no src/, no tests/, no scripts/, no other page of
doc/ (the reference pages are the orchestrator's and are being edited), no build, no run, and NOT the local
lane (it is lent to the soundness auditor for round three: do not enter it).

You continue from build/m4.5e2/edg-backend-state.md and build/m4.5e2/edg-backend-report-14.md section (f): your
predecessor wrote build/m4.5e2/edg/encoding-partC-final.md (the encoding.md text of record 0065 items 7 to 10
as built at the joined tree refs/tmp/e2-edg56, every emitted line quoted from build/m4.5e2/edg/probe56k/, with
its insertion points in the header, and three insertions for dev/architecture.adoc).

Task 16, documents only, in the session worktree (uncommitted: the orchestrator commits them with Part C):
 1. Fold encoding-partC-final.md into internal/encoding.md at its insertion points: read the section it
    joins (how Parts A, B and X of M4.5e2 are written there) and match its form; every quoted Viper line
    checked once more against probe56k (say how: a grep of each quoted line); where the draft says
    something the record (internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md, items 7 to 10 with
    their "As built (session 3)" paragraphs, commit f36192fa) says differently, the record wins and you list
    the difference.
 2. The three insertions into doc/modules/ROOT/pages/dev/architecture.adoc (AsciiDoc: write C++ in prose as
    pass:[C++]; no example blocks that are not tests).
 3. `git diff --stat -- internal/encoding.md doc/modules/ROOT/pages/dev/` in your report, and the list of
    statements in your text that rest on a READ rather than on emitted text or a verdict (your predecessor's
    one: how the quantifier over a second pointer `q == p + k` is framed against `p`'s range atom).
Report 15 (build/m4.5e2/edg-backend-report-15.md). A short instance: hand back when done.
