# edg-backend-A state
- base driver self-test: 6113 checks passed (before changes)
- probes of g++-16/g++/clang++-21: edg-backend-A/probe-*.{out,err}; rule as written accepts all three
- written: cxx_library.{h,cpp} (judging), compiler_query.{h,cpp} (runner), verify_main.cpp, CMakeLists.txt
- DONE: built, selftest 6159 (+46), format ok, hand runs ok; report edg-backend-A-report-1.md
- round 2 (audit C) DONE: selftest 6208, frozen c2, report edg-backend-A-report-2.md
- task 3 (G1) DONE: selftest 6212, report edg-backend-A-report-3.md; waits: names for library_switches()
- task 3 follow-up (absolute framework line) DONE: selftest 6213
- task 4 (B1: framework lines refused on Linux) DONE: selftest 6215, report-3 rewritten
