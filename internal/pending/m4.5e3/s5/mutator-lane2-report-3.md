# mutator-lane2 report 3 (00:08Z): the draft's expect lines
Cause: not the judge (it compares (category, file, line)). I removed two double blank lines from the draft at 23:54:36Z, after the run at 23:54:02Z, and did not run it again;
"gives its headers in both modes" and "lint clean" described the older text.
Now: expect overflow @ L17, out-of-bounds @ L28, permission @ L28; run_tests.py c23 and c++20: 2 passed; lint of both Viper files clean; 3 row drops (c23) each lose their error.
Copies removed; W's tree holds nothing of mine (the status difference meanwhile is others' files under internal/pending/m4.5e3/s5/).
Report 2 affected: only the draft paragraph. The other numbers ran on Viper of W's tests, which I did not edit.
Separate omission found in the check: two_counts_wrong (added 23:48Z) had not been run. Run now (with weakenings for it and guarded_wrong): no survivor of a new kind; report 2 updated (17 files).
