# il-analyst-m report 1 (Task 1: the lemma marker line) 15:35Z
Outcome: done, not built. Compile-checked (g++-15 and clang++-21, -Wall -Wextra -Werror, -c -o /dev/null): clean. `scripts/format.sh --check`: "123 files conform".
- [R] src/vir/lower.cpp:31980-31981 (function()): the method comment is now
  `m.comment = std::string {f.lemma ? "C/C++ lemma `" : "C/C++ function `"} + f.c_name + "`";`
  so a lemma's own method reads `// C/C++ lemma `<c_name>``; nothing else in the line changed (the closing backtick is unchanged).
- [R] The lemma's `__wf` method is written elsewhere (lower.cpp:34368, "well-formedness of the contract of C/C++ function `...`"): untouched. Getter/pure-function Viper functions (33822-33823): untouched. A non-lemma function's comment is byte-identical.
- [I] Only lemma programs' Viper changes (one comment line per lemma method). Not verified by regeneration (no build, per the briefing): the edg-backend's l2 regen/vprdiff run covers it.
- Files changed this task: src/vir/lower.cpp only. Processes: none.
- Note [R]: the lint must match the marker at the start of the comment line, not the substring "C/C++ function", since the `__wf` comment contains "C/C++ function".
