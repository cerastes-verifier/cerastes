# edg-backend-x2 report 1 (interim): frozen/x2 is ready for the test-mutator's first run

2026-12-15 ~14:10 UTC. Nothing running except the proof of x2 (build/m4.5f3/s6/edg-backend-x2/proof.sh x2; logs edg-backend-x2/x2-*.log).

## State
- Header block in include/cerastes.h (class-block-v1 + the one-argument `subseq(I from)`; `::cerastes_seq_tag_` made unqualified: the qualified name broke the existing test header_in_namespace.cpp (cerastes.h included inside `namespace foo`)).
- New src/backend/seq_class.{h,cpp} (identification), CMakeLists, encode.cpp (class-aware seq_shape, is_struct_kind false for the class, vtype gate, builders split, reader: class_member_call, class_init_value, pure-body class return/clone), expr_tree.cpp (enk_temp_init of the class), il_query.cpp and annotation_checks.cpp (spec routines, ghost assignment shape, ghost class initializer scan).
- frozen/x2 (cerastes 17ba8a5d...): the 23 class tests under tests/annotations and tests/memory: 17 produce Viper with no diagnostic. Still refused (next steps): ghost local/assignment of the class (seq_class_ghost_loop, seq_class_lemma), `cerastes_old_value(g(p))` of a class getter and `decreases g(p).size()` (pred_seq_*_class).
- x1 proof (header+gate only) vs q1x: 10605 .vpr/.map identical, selftest identical, rejections/rejtexts only new tests; walk: 4 files differ = 1 real (header_in_namespace, fixed in x2) + 3 tests edited since base (identical under the frozen base binary).
