# auditor-d3 report 1 (M4.6 session 8): third read of the page fixes after re-read D2, saved by the orchestrator

**Verdict: PASS WITH SHOULD-FIX. Blocking: none** (every finding fails closed). Probes (frozen/a, C23, foreground):
audits/d2/lit_back.c exit 3 (lifetime at each name() call, pointer-comparison at 24, an internal check at 39);
cell_beside_lit.c exit 3 (internal checks at 24 and 33): the page's B4/S-b wording confirmed.
Should fix: (1) the removed "lent and held" item was a real limit now on no page: lit_recursion_own_literal_keeps_alarm.c
(a false alarm at the call: a function that holds a literal passes it to itself, permission @ L16); (2) "One limit is
known ... cerastes_owns(*p)" narrower than record item 9 (a char cell, reads(*p) or owns_range in a loop; loaded or
global pointers beside a held group; the rows parameter of the As built); (3) the B4 paragraph: any call of a function
returning a pointer is lifetime at the call even with the result discarded (lit_returned_unread.c header); "(at the call
that returns it)" fits only the returned half; the read-back half not determined by probe (record 10 (e) says lifetime).
Notes: S-c "plain number" exact for the pinned forms (the rule is "one integer constant"; an enumerator index, a C++
constexpr array and a local const array not determined); S-a correct by code (encode.cpp:22214-22220, 22428-22431);
note 1 exact; S-d true (lit_keeping_callee_holder*.c, lower.cpp:24311); a callee with a no-atom pointer parameter cannot
write `(void)p` (lifetime).
