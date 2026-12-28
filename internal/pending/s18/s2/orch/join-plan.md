# The joined tree: steps
1. git merge <half B's merge hash> into s18 (its merge-note.md beside); conflicts: documents (both sides, bothsides.py), encode.cpp by the note. Its gate the last in Encoder::run.
2. git merge <M4.5e3 Commit 3 or 4>; check.sh floors: 5938/1895 (C3) or 5960/1906 (C3+C4) plus half B's additions (ask).
3. git merge main (df36a9c75f or later; documents only).
4. submodule third_party/edg at 27b2162025 (on GitHub? `git -C third_party/edg fetch`); scripts/bootstrap.sh (both EDG builds), edg-smoke and golden tests.
5. mkwt join-wt/frozen join; proof: st, regen, rejections, texts; three-way comparison (each side's own proof outputs), uncond.py.
6. merged lint: both whole suites, lint over join/vpr; test_viper_mutate; format; check-headers; static stages.
7. Audit J (Opus).
8. the check: clang4 if its load < ~170, else here at ~10 jobs in a slice of ~44 GB.
