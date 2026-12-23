# il-analyst report 1 (M4.7 s2, step 1): the VIR interface is in; PASSES its proofs

- [R] `$S/INTERFACE-READY` and `$S/interface-notes.md` written (names, 4 differences from interface.md, and the exact shape of `fnptr_call_<k>`/`fnptr_ext_<k>` check.cpp will require: the edg-backend builds from it).
- [R] Files: src/vir/vir.h, vir.cpp, check.cpp (fail-closed: any function type, synthesized function, `fn_nonnull` clause or `fn_impl` branch is refused), dec.h (`range_of` of an `is_fn` type throws). Formatted with the pinned clang-format (these four only).
- [R] `flock build/m4.7/build.lock cmake --build build/cmake -j 8`: no error or warning lines (build ran to completion; binaries dated 20:05/20:06 local).
- [R] VIR self-test: rc 0, "4802 lowering cases written ..., 1418 rejection cases checked, 0 problems"; `diff -rq $S/base/st $S/il-analyst/st`: no difference (9604 files). (Run on the build before the clang-format pass; the pass changed layout only [I], the tree was rebuilt after it.)
- [R] Regeneration hook on 8 base tests (14 .vpr, `scripts/regen_vpr.py -j 1`): every .vpr and .map byte-identical to `$S/base/vpr`.
- Not run: run_tests.py, the lint, format.sh --check over the whole tree (others mid-edit).
- Processes: none of mine left (the running regen_vpr.py with frozen/base is the baseline's).
- Decision for you: none blocking. Next when resumed: step 2 (check.cpp's rules), 3 (lower.cpp), 4 (self-test cases, the enum-site table, the question 722 sizing).
