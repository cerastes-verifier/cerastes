# edg-backend-B state
Done: header macros (include/cerastes.h, end of file, both-branches); exemption (macro_channel.cpp exempt_build_checks +
annotation_checks.{h,cpp} hooks); abuse programs edg-backend-B/abuse; pairs/, compilers.txt; format, selftest 6159 ok,
test_run_contracts ok. Running: scans (scan-base/new .txt). Left: libc++ scans, verify run with wrong ensures, switches.tsv
from il-analyst (add one line each), report edg-backend-B-report-1.md.
20:13 libstdc++ scan same (14019 runs; 1 artifact of base-wt paths, checked from W). Header now uses ::__builtin_strcmp
(a namespace-scope __builtin_strcmp hid the builtin). Running: lc scans (lc-base/lc-new.txt).
final: report written
