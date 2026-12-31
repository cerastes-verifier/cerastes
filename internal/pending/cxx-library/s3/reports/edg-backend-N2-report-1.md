# edg-backend N2, report 1: the repair after Audit N is in S/n-wt (uncommitted). Green but ONE script self-test.
RED: scripts/test_stdlib_macros.py:96 asserts 13 aliases, now 19 (pin added by part N; outside my src/ assignment): change 13 -> 19.
- Finding 1: bit_AES, bit_CMPXCHG8B, bit_FXSAVE, bit_PCLMUL, bit_SSE4_1, bit_SSE4_2 in kPlatformAliases. Value and type one in gcc-16,
  gcc-15, clang-21 (C, C++) and the front end. No other name of <cpuid.h> of this kind (audit's reach.txt). bit_PKU differs (8/4): listed.
- The system-file test holds for clang's own cpuid.h. A program's #define (verified file, own header) and -D of bit_AES to a listed name: refused.
- Finding 5: header sentence corrected; has_other_spelling() left the program-reads loop (82 are among the 419 by construction); the six
  __cpp_* messages end "(whether it is defined may be tested: write `#ifdef X`)".
- Ran: -Werror build; selftest 5849; format --check; table --check; hook: 138 config files 238/0, libc++ 28/0 (as n2); audit ord+g
  against n2: c25_cpuid now accepted, d04/e17/e18 message only, rest same; prover: a1_sse42.c and .cpp verified, sketch wrong twin fails
  (postcondition). Three prover runs. No counsel call. Not run: check.sh, mutants, docs.
- S/frozen/n3, S/n.diff (87 files, with the test-mutator's 5 untracked tests as of 15:40Z), S/n-fix.diff (the repair alone). Applies to W.
- Test sketch: already written by the mutator (tests/scalar/config_differ_cpuid_bits.c and _wrong.c; 7 runs of its new files, 0 differ).
- For the record's text: add the six to "Not refused though they reach"; they are among the 419 names with another text (paste/# open).
