# edg-backend report 6 (documents only)

Files changed: internal/encoding.md, internal/il-inventory.md. No code, no run, no git command. Read: record 0065's three session-5 paragraphs, il-analyst reports 4, 5, 6, 8, edg-backend reports 1, 2, 3, 5, the probe tree (ran ex.py on build/m4.5e2/s5/edg/probe/p1.c.c23.il to read the L8/L9/L10 trees).

internal/encoding.md
- line 599 (+1 line): the heap paragraph's view sentence now points to the counted view ("an array's counted view ... is the paragraph 'Heap arrays of integers' below").
- lines 632 to 691 (new paragraph "Heap arrays of integers (M4.5e2 Part H1, record 0065 items 16 to 19 ...)"): the spelling and refusals; encoder (counted_size, counted_allocation, comma(product, call(view,{count})), shared count node, T9); the counted view (n, requires 0 <= n, ensures r == NULL || owns_block(r, n), Expr::b, cache key with counted, reason text, check_program's counted_block_rule, ownsblock-readers.md); the lowering's block part; the unit-wide array-allocated test keyed by VIR integer type; per-type free rows (token, offset, liveness, marked range rows, deallocation view's quantified requires and its own reason text, one range sequencing access); the len == 1 user rows (callee, return, owner value rows, loop entry and back edge, flag_follows); the loop place (guard = token place's guard null-tested + token ghost tk_<tag>, amounts at entry, entry/invariant/back-edge rows, other value places' gv, inv_harrs_, holders, the M8 limit); borrow; evidence names.

internal/il-inventory.md
- line 9237 (P86 heading): "R13 (session 5, H1) adds the trees of a counted size wider than size_t".
- line 9299 (new R13, after R8): (1) a long long / unsigned long long count's product is typed in unsigned long long and arrives as cast(multiply(...)){size_t:g} (read from probe p1.c L8, L9); (2) the folded sizeof is wrapped a second time for such a count (constant 4ULL whose original is a generated cast of 4UL whose original is the enk_sizeof): taken from edg-backend report 3 "Fix in my patch"; (3) neighbour trees from the same probe (n*n*sizeof, (s+1)*sizeof, n*sizeof*2, volatile, wchar_t).

Caveats (not hidden):
- Probe build/m4.5e2/s5/edg/probe2/p2.c (report 3's) is NOT on disk; the second-constant fact (2) is the report's, not re-run, and R13 says so. p1.c's own rows show one constant level (sizeof of the count's own type). If you want (2) shown from the IL, a probe `(int *)malloc(ll * sizeof(int))` run through internal/pending/m4.5e2/s1/p86/il.sh under the run lock is needed (not run: the task said no runs).
- Report 1 names probe files build/m4.5e2/s5/tmp/probe/h1.c, h1.cpp; they are not on disk either; R13 cites p1.c instead.
- The loop-place text states that a record "Q" of the encoding paragraph's S53 timing (212.9 vs 237.1 to 255.6 CPU-seconds) comes from record 0065's text, not re-measured.
