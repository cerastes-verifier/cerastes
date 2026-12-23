"""Merge M2 (session 5): main with M5b's pin and 747 into m4.7; documents only."""
import re, sys
W = sys.argv[1]
RX = re.compile(r'^<<<<<<< HEAD\n(.*?)^=======\n(.*?)^>>>>>>> main\n', re.S | re.M)
def rd(p): return open(f'{W}/{p}').read()
def wr(p, s):
    assert not re.search(r'^(<<<<<<<|>>>>>>>)', s, re.M), p
    open(f'{W}/{p}', 'w').write(s)
p = 'doc/modules/ROOT/pages/verifying.adoc'; s = rd(p); assert len(RX.findall(s)) == 1; wr(p, RX.sub(lambda m: m.group(1), s))
p = 'internal/handoff.md'; s = rd(p); wr(p, RX.sub(lambda m: m.group(1), s))
p = 'internal/questions.md'; s = rd(p); assert len(RX.findall(s)) == 1; wr(p, RX.sub(lambda m: m.group(1).rstrip('\n') + '\n\n' + m.group(2).strip('\n') + '\n', s))
p = 'internal/status.md'; s = rd(p); assert len(RX.findall(s)) == 1; wr(p, RX.sub(lambda m: m.group(2).strip('\n') + '\n\n' + m.group(1).strip('\n') + '\n', s))
p = 'internal/decisions/0001-toolchain-pins.md'; s = rd(p); h = list(RX.finditer(s)); assert len(h) == 2
o = h[0].group(1); k = "currently at the fork's `0fb5ec0fc83e8b99b1314204eaf75c4fa546ac50` (2026-12-22, M4.7 Part E): the tip of the branch `cerastes-fntype`,"
assert o.count(k) == 1
o = o.replace(k, "currently at the fork's `23c58997bf` (2026-12-23, M4.7 session 5): the merge of `cerastes-1010` (`76cfd06573`, one fix: question 1010, record 0007's amendment of that day) into `0fb5ec0fc83e8b99b1314204eaf75c4fa546ac50` (2026-12-22, M4.7 Part E), the tip of the branch `cerastes-fntype`,")
b = h[1].group(1).rstrip('\n') + '\n' + h[1].group(2).rstrip('\n') + '''
- **Both on one pin (M4.7 session 5, 2026-12-23).** `0fb5ec0fc8` → `23c58997bf`, the fork branch `cerastes-1010-fntype`: the merge of the fix into the typedef series, made and audited by M5b's session. It closes question 1010 on the branch `m4.7`, whose
  pin had the form too. cerastes built against it for the first time here: @@PROOF@@
'''
s = s[:h[0].start()] + o + s[h[0].end():h[1].start()] + b + s[h[1].end():]
wr(p, s)
