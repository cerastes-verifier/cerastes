# il-analyst report 2: READY
The patch build/m4.5f5/s4/il-analyst.patch is applied in src/ (git apply -p1, clean). `git diff --stat -- src/vir src/viper`:
 src/viper/selftest_cases60.inc | 28 +++++++++++++++++++++++++++-
 src/vir/check.cpp              | 15 +++++++++------
 2 files changed, 36 insertions(+), 7 deletions(-)
Both files are clang-format clean (pinned 23.1.3, no diff). Not built, not run. The new case partp_loop_rows_name_the_payload is unrun: if its first run fails on a text, send the quoted map and I correct the text only (rule 11, reason in the case header).
