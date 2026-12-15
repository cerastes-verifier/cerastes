# edg-backend-x2 state (session 6, Part X Step 2)
## Done
- Read common.md, briefing, report 1, state, record 0074 item 12, P92 report.
- WROTE (new, uncommitted) src/backend/seq_class.h and seq_class.cpp (identification: seq_class_of, seq_class_routine, seq_class_assignment). NOT compiled yet (hold: no build before "go: Q1 committed").
## Hold
- No edit of existing src/ include/ files, no CMakeLists change, no build until orchestrator's "go: Q1 committed". At last check git log head = 26c2991c (Q1 not committed).
## Next (after go)
1. include/cerastes.h: p92b/class-block-v1.txt before "// Ghost code (decision 0074 items 13 to 18)"; diff vs p92b/final/cerastes.formatted.h.
2. CMakeLists: add seq_class.cpp; build via flock build/m4.5f3/build.lock cmake --build build/cmake; regen proof vs base and q1 commit.
3. seq_shape class-aware + is_struct_kind false for class, no reader; regen; freeze frozen/x1.
4. neutral builder split (regen identical) -> frozen/x2; 5. reader; 6. passes.
## Processes: none.
## Orchestrator additions (received before go)
- (1) one-argument member `s.subseq(i)` = `_drop(s, i)` (_drop's out-of-bounds row 0<=i<=size()). Header: beside the two-arg subseq add `template <class I> requires(detail_::integer_<I>) seq subseq(I from) const noexcept;` (formatted like the rest; p92b/class-block-v1.txt does NOT have it: add by hand + clang-format). seq_class has SeqMember::subseq_from (done in seq_class.{h,cpp}). Reader: build_seq_drop(a, i) + mark_exact_length(i).
- (2) `cerastes::seq<const int>` refused tag `sequence` (done: seq_class_of gives lookalike "qualified element").
## Progress (14:50 UTC)
- DONE: header block (+ subseq(I from), unqualified cerastes_seq_tag_), seq_class.{h,cpp}, CMake, encode.cpp (class-aware shape, gate, builders split, reader, pure-body class return+clone, ghost local/assign, lemma local, old_value class root, measure size(), sizeof/alignof refusal, F1/F3 fixes), expr_tree.cpp TI case, il_query/annotation_checks (spec routine, ghost assignment, ghost init scan).
- frozen/x1 (gate only), x2 (reader), x3 (ghost, old value, measure, F1-F3): proofs by edg-backend-x2/proof.sh <name> (regen vs q1x vpr, selftest, rejections --base, rejtexts, cmpwalk) logs edg-backend-x2/<name>-*.log. x2: 10605 vpr/map identical, selftest identical. Expected diffs: rej-out of seq_macro_define_{ghost,lemma}.c differ only by the header line of CERASTES_GHOST in a warning (239->334); walk diffs lemma_ensures_at_end/seq_macro_define_* = tests edited since base / same warning.
- TODO: twin proof (10 C tests vs class twins: compare Viper), probes of every row/refusal, mixed `c_seq()` in macros test, il-inventory.md chapter section + internal/encoding.md, report 2, `scripts/format.sh --check`, `run_tests.py --check-headers`(ask orchestrator? check-headers is no verifier run).
- Note: bool element in class ctor is accepted (class_element_operand: bool -> 0/1), unlike C's cerastes_seq_of (refuses bool): deviation, in report.
## 15:10 UTC: report 2 written (edg-backend-x2-report-2.md). x3 proof done (0 diffs). Waiting: build/ is LOCKED (= frozen/x3) until the orchestrator says the test-mutator's run is over; no rebuild. Pending after unlock (small): class-specific text for the folded enk_constant of the class; maybe array text. Then re-proof (proof.sh x4) if code changes.
