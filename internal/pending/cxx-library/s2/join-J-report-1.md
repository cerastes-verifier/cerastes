# join-J report 1
Outcome: the join is final (23:26Z). J index tree 2f38130d67: src/, scripts/, tests/, include/. doc/ and internal/ in J are not part of it.
Parents: ea5ea37979/second commit 4090494a52 and M5b a9f3546302. Merged: b4663038b0, 5a4d6e5099, a9f3546302, c2b, then c2c's nine tests and the newer config_read_cpp_wide_overload_pick.cpp.
Join-only code: encode.cpp: cxx_library_directories() returns verify_config().cxx_libraries.front().dirs (used by of_cxx_library and M5b's reads_library_header); #include <cstdint>. Other differences from an automatic merge: conflicts kept both.
Gate order in verify_main.cpp: M5b's empty-braces gate is an ordinary refusal before our late reports.
Ran on the final tree: build -Werror; --selftest 2284; r13, later1, later2, ov, b1, b2 refused (both libraries); later-contract tables; right repeated contracts verified; trait tables 0 accepted; hook over 13,433 C++ runs, 0 differ.
Ran on the tree before a9f3546302: goldens both passes 146/0; the twelve audit programs refused; hook over 12,758 C runs, 0 differ.
Not run here: prover (full check is the joint one), format.sh, lints, docs, goldens and C runs on the final tree.
Open: p/later3.cpp, a library trait that yields a const parameter type in a later contract, verified wrongly (both libraries); with M5b; the old base accepts it too.
Evidence: S/edg-backend-J/: scan.py, scan-all2.txt, scan-c.txt, later*.py, later-all.sh, later-*/result.tsv, traits*.py, traits*/result.tsv, p/. Binaries S/frozen/j-0 (before a9f3546302).
No counsel calls. No commit.
