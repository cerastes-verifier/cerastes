# Commands (a) to (d), run in a tree's root (bootstrapped; build/env.sh with libstdc++, libc++, libstdc++-15, -16)
E=/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s2/edg-pin
Needs: clang++-21, g++-16, g++-15 with libstdc++-15-dev, libc++-21-dev. None of the four reaches a prover.
Times: clang4, container cxxlib-s2, one tree. Lower the job numbers on the shared workstation.

(a) header sweep, 59 s at 56 jobs:
    "$E/tools/sweep.sh" . build/pinsweep 56
    cmp build/pinsweep/results.tsv "$E/results/sweep-new/results.tsv"
    expect: identical (468 rows; libc++ 107 clean of 117, libstdc++ and -16 117, -15 111; the rest "cannot open source file")
(b) value probe, about 2.5 min (948 rows per library; the directory takes the outputs, so copy it first):
    mkdir -p build/pinvalues && cp -r "$E/values/." build/pinvalues/
    "$E/tools/values.sh" build/pinvalues .
    diff "build/pinvalues/$(basename "$PWD")/compare.txt" "$E/results/values/new/compare.txt"
    expect: identical (libc++ 34 rows front end alone, EDG bug 0043; libstdc++ 16 and 15 none; "verify rc 2" three times)
(c) shim fingerprint, 55 s at -j 12:
    python3 scripts/shim_fingerprint.py --all -j 12
    expect last line: 1115 forms over rows, 6365 runs, 0 differences not allowed, 0 stale entries
    (the counts are snapshot w2's; a later tree may add forms)
(d) standard-header macros, 10 s at -j 12:
    python3 scripts/stdlib_macros.py -j 12
    expect: 387 headers over rows, 903 runs, 0 differences not listed, 0 headers not read, 0 stale entries
Also (not asked; all golden tests, both passes, a few seconds): python3 "$E/tools/goldens.py" . 56
