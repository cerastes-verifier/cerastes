# edg-backend-c report 1 (step 1)
Done [R]: `src/backend/encode.cpp:19228`, the owning-`static` refusal now says "M4.7, not built yet" where it said "M8"; no other change by me. Build under the lock ok, `format.sh --check`: 140 files conform.
[R] Hook run (`--cerastes_verify_selftest=silicon_timeout`) on `tests/memory/negative/fnptr_static_owning_pointer.c`, c23 and c++20: `cerastes-unsupported_declaration` at line 11 with the new text, rc=2. No test run, no lint. No process left.
Not touched (now stale, outside "nothing else changes" or not my file): the comment above `refuse_owned_on_trusted_method` ends "(M8)"; the test's `// Pins:` line says `"Not built" (M8)`.
