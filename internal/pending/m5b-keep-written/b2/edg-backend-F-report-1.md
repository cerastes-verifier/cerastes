# edg-backend-F, report 1 (hand-over to edg-backend-F2; details in S/edg-backend-F-state.md)

## Outcome
STOP item before the pin: the six suites on the tip 2242292c51 (still running) show a new internal error
("unexpected reclaimed expression", il_walk.c traverse_expr) on three imported C++20 class-type template argument tests.
Cause, inferred from reading: the region fix of (I) in il.c traverses every file-scope constant's expression.  Fail
closed (a crash), a regression of (I); not fixed (F2's).

- (I) built, committed (ea51e10d27): the operand of sizeof/alignof is kept inside a function; `is_written_type`,
  `EDG_SIZEOF_WRITTEN_TYPE`, il_display, ext_intf, pending entry, 3 fork tests passing locally.  Also changed beyond the
  briefing: il.c's region fix also moves a tree whose top is in file scope but that holds a kept operand; cp_gen_be.c
  follows the scope reference for an enumerator.  An operand with a GNU statement expression stays a type, flag FALSE
  (the copy would be an internal error).
- lost.py and tmpl.py on the final (I) code before the cp_gen_be change: every "GONE" row of table (a) is now KEPT;
  none shows "type, flag FALSE".  Table (b) (template argument, array designator) unchanged: no sizeof node.  The bound
  in a block-scope function-pointer type keeps no node either (as before).
- (II) done (820f86f735, merged 2242292c51): upstream reproduces it; a character device is read; a pipe ends the search
  with an error (GCC and Clang read it); socket and unreadable block device pass by as before, where both compilers
  fail; `#embed` of a device is now an error (it passed by and read another file; GCC reads devices, Clang refuses).
  Bug file 0046 and index line written in W, uncommitted.  A readable block device was not tried.
- (III) running; not read to the end.  (IV) not started; draft S/drafts/0001-entry.md.

## For the orchestrator
- F2 first fixes the abort, then the suites again on the new tip.  The pin waits for that.
- A new, unfiled upstream error was seen and left: a combination of GNU statement expressions under sizeof in one
  function gives "read_memory_region: not all expected entries were read" in stock cpfe at the pin too.

## Not run
No prover, no `cerastes verify`.  No suite for ac0827d3f8/ea51e10d27 alone.  0046's `changes` suite against upstream's.
The other ten configurations.  Counsel calls: none.
