# edg-backend-A5, report 1

## Outcome [run unless marked]
- New tip of `cerastes-keep-written`: **27b2162025fb0e0a6414320a8f8d88ce0b6f84f7** (one commit on 59dcfb6e98, text and comments only, no
  trailer, nothing pushed). Built as `m-fin2` (stock and cerastes): 0 errors; 30 warnings in the cerastes build (macro.c 29, lexical.c 1),
  as `m-fin`; 0 in the stock build.
- Branch `0035` at fe443d74f1 (lane runs `a5-0035`; upstream's regressions `a5-reg-up`; `chg-up`): `changes` and `regressions`, both
  64-bit configurations, 0 differences from the commit's expectations. Raw logs against upstream 6c9d69db9f: one extra line,
  `GH-kept-expressions-stmt-expr.sft.cpp:fp:-DTEST_NUMBER=1:ABORT` in `edg_x86_64_cp`, the commit's own new test, recorded by the commit.
  Its message is bug 0041's (`check_for_and_take_source_seq_entry: wrong entry`).
- Its own two new tests are in the executed list.

## For the coordinator
- fe443d74f1's message and the test's comment say the statement-expression test "is not run with" the C++-generating back end. It is run in
  `edg_x86_64_cp` and recorded as ABORT. A wrong sentence in a commit for upstream; not amended (not asked).
- The text promises nothing about which copies clear the elements. `forget_origin_of_constant_copy` (the named constant) leaves a
  `ck_init_repeat`'s constant alone [read: its comment and body]; I did not reach that path by a run (C++ folds the copy in the
  interpreter, C23 `constexpr` does not parse here).
- Probe at 59dcfb6e98, stock `cpfe` (edg-backend-A5/n1.c): `__builtin_choose_expr`, `_Generic`, a cast and `?:` over two compound literals
  all give an outer list with nothing recorded and an inner `{8, 9}` with `cno_literal`. Counsel's B1 is confirmed by a run.
- Left in the lane, safe to delete: build/m-fin2, out/m-fin2, cbuild/m-fin2, runs/a5-*, queue6.sh; `tree` is detached at 27b2162025.
- Counsel calls: none.

## git -C F diff 59dcfb6e98 -- src doc
```diff
diff --git a/doc/source/ext_intf.rst b/doc/source/ext_intf.rst
index e8fb9c1b83..6a5b3812ad 100644
--- a/doc/source/ext_intf.rst
+++ b/doc/source/ext_intf.rst
@@ -6086,8 +6086,16 @@ The rules that go with the values:
   returns an argument, a statement expression, ``__extension__``,
   ``__builtin_addressof``, a read of a constant, of an element or of a member,
   the value of a named constant, an enumerator made by incrementing or
-  truncating) has nothing recorded, and neither have the elements of an
-  aggregate that such a construct copies.
+  truncating) has nothing recorded.  The elements of an aggregate that such a
+  construct copies or hands on are not necessarily cleared with it: they may,
+  at every depth, still record their origins.
+* An element's origin says that the element was written, not that the list that
+  holds it is the one that the program uses:
+  ``__builtin_choose_expr(1, (struct R){{8, 9}, 1}, (struct R){{10, 11}, 1})``
+  records nothing on the list that it picks, but the list ``{8, 9}`` inside it
+  and the two numbers are still ``cno_literal``.  So a reader that takes an
+  element from the value of an aggregate has to judge every container around
+  it, out to the constant that it started from.
 * ``__generic`` (C) leaves no node and no other trace of its selection.  A
   constant that it picks records no origin, but an argument that is not a
   constant operand (a string, which decays, a compound literal or a variable)
diff --git a/src/il.c b/src/il.c
index 703a6c9283..4b9ac21231 100644
--- a/src/il.c
+++ b/src/il.c
@@ -6333,7 +6333,8 @@ void forget_constant_origin(a_constant *cp)
 /*
 cp is the result of an operation or a selection that can hand on a constant of
 its operands unchanged: the value is not as written, so leave nothing recorded
-about the origin of it (see a_constant_origin).
+about the origin of it (see a_constant_origin).  The elements of an aggregate
+keep theirs: a reader of an element judges the containers around it.
 */
 {
   cp->origin = cno_unknown;
diff --git a/src/il_def.h b/src/il_def.h
index 563388d041..ac98db93c9 100644
--- a/src/il_def.h
+++ b/src/il_def.h
@@ -4600,7 +4600,11 @@ enum a_constant_origin : a_byte {
   /* What the source wrote for the value of a constant.  A value other than
      cno_unknown says that the front end did not compute the value, so it can
      be taken at its word; the constants of the IL never hold both an
-     expression (or a reference to one) and such a value. */
+     expression (or a reference to one) and such a value.  It speaks of its own
+     constant only.  An element of an aggregate may have such a value although
+     the aggregate, which the front end may have selected, has none: a reader
+     that takes an element from an aggregate has to judge every container
+     around it, out to the constant that it started from. */
   cno_unknown,		/* Nothing is recorded: the value may have been
 			   computed. */
   cno_literal,		/* The value of one literal token (an integer,
diff --git a/src/pending_changes/gh-constant-origin.txt b/src/pending_changes/gh-constant-origin.txt
index edbd952012..9459e33873 100644
--- a/src/pending_changes/gh-constant-origin.txt
+++ b/src/pending_changes/gh-constant-origin.txt
@@ -16,8 +16,11 @@ has it):
 
 Nothing is recorded for a value that the front end computed, converted in a way
 that changes it, or copied through a construct that selects it, and a constant
-with an expression never has an origin.  Identical strings are still one
-object: a shared string that stands for strings of different origins has none.
+with an expression never has an origin.  The elements of an aggregate that is
+selected may still record theirs, so a reader that takes an element from an
+aggregate has to judge every container around it.  Identical strings are still
+one object: a shared string that stands for strings of different origins has
+none.
 The message of a static_assert and the strings of an attribute are not shared
 with the strings of the program.
 --il_display prints the field.
```
