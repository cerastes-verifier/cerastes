#!/usr/bin/env python3
"""attrib.py <log.smt2>: bytes of the log after each '; [exec]' statement, grouped by the call to push that precedes it, and the largest statements."""
import sys, re, collections
lines = open(sys.argv[1]).read().split("\n")
# keep from the first statement of main
st, cur, size = [], None, 0
for i, l in enumerate(lines):
    if l == "; [exec]":
        if cur is not None:
            st.append((cur, size))
        cur, size = lines[i + 1][2:].strip(), 0
    else:
        size += len(l) + 1
st.append((cur, size))
starts = [k for k, (s, _) in enumerate(st) if s.startswith("v_head__0 := alloc")]
st = st[starts[-1]:] if starts else st
call = 0
tot = collections.Counter()
kind = collections.defaultdict(collections.Counter)
for s, n in st:
    tot[call] += n
    k = re.sub(r"\s+", " ", s)[:70]
    kind[call][k] += n
    if s.startswith("f_push__3("):
        call += 1
for c in sorted(tot):
    print("segment after %d calls (ends with call %d): %.3f MB" % (c, c + 1, tot[c] / 1e6))
    for k, n in kind[c].most_common(4):
        print("      %8.3f MB  %s" % (n / 1e6, k))
