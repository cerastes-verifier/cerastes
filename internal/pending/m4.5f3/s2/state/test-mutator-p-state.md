# test-mutator-p state (M4.5f3 session 2, Part P), 2026-12-10
Done: the two ports tests/memory/verifast/reverse.c and sum_full.c and 12 twins (tests/memory/negative/reverse_*.c x6, sum_full_*.c x6), written; native compile (gcc, g++, clang, clang++, -Wall -Wextra -Wpedantic -Werror, C23 and C++20) clean; run_tests.py --check-headers 8861 ok; front-end pass (silicon_timeout hook, one file at a time, both modes) clean for all 14 files; every twin's expected (category, line) has a row in the emitted .vpr.map. NOT run through Silicon (no go).
Generators (scratch, regenerate only if an expectation or text must change; edit by hand otherwise): build/m4.5f3/s2/test-mutator-p/{reverse.body,sum_full.body,gen_ports.py,gen_twins.py,mapinfo.py,native.sh}; fe/ holds the emitted .vpr/.map.
Next: on the orchestrator's go + build: run_tests.py on the 14 files (28 verifier runs), corrections by hand with the reason in the header (question 160).
Processes started: none running.
