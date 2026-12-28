# edg-backend-C, report 3: part 3, forms refused although right

Built: `S/drafts/back.diff` (on top of c4.diff, on top of c7.diff), binaries `S/frozen/dev8`.
- (a) Rebuilt after il-analyst-4's finding (a program macro's prefixed literal was already accepted unread). One rule, count only (bytes are
  read as before): `literal_count_is_written` (literals of any prefix, raw too, in a program file or a program macro's body) and, for every
  string made by macros, `macro_literals_agree` over the node's program lines and every invoked macro's body: no literal runs over a line's
  end between its quotes, no prefixed literal holds bytes that are no UTF-8. Comparison of the accepted class (`edg-backend-C/lit/gen.py`):
  1005 literals in C23, 1525 in C++20, gcc 16 = clang 21 = front end in every one; the refused classes are from `il-analyst-4/lit/lengths.tsv`
  (its `.md` was not there). `__FILE__`, `PRId64`, `__DATE__` stay refused. Probes `edg-backend-C/lit2/`. Binaries now `S/frozen/dev8`.
- (b) A `static_assert` over a system file's enumerator is skipped again (record 0024 item 3): the lone one is skipped before C1, the last gate
  passes over such an assertion, never over the shared constant: `char b[IPPROTO_TCP];` in the same file stays refused.
- (c) Such an enumerator used as a value: "an enumerator of an enumeration declared in a system file, whose value another library may not have
  (record 0018)".
- (d) A copy of a part that a list leaves out (`struct in v = T[2].in;`) is accepted when the front end's folded members are all zeros.
  A whole element with a nested structure (`T[1]`, `T[3]`) is refused before and after as "brace elision" (older, not mine).
- Not done: an element's address (`int* p = T[0].u`, `&g` in the list). C1 (a) says "an address takes the `.` steps only"; it needs that
  sentence changed, then `address_as_written` asking `member_of_const_object` with `[]` steps and S15's element readers kept in front. Rule text:
  yours.

Not run: the prover on any of these (the probes use the hook), run_tests.py, the proof.
