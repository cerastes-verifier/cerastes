import re, sys, collections
def load(p, roots):
    ev = []
    for l in open(p, errors="surrogateescape"):
        for r in roots:
            l = l.replace(r, "@")
        m = re.match(r"cerastes-event (\d+): (_Pragma|__pragma|__COUNTER__) at (.*?), written at (.*?): (.*)$", l.rstrip("\n"))
        if m:
            ev.append([m.group(2), m.group(3), m.group(4), m.group(5), []])
            continue
        m = re.match(r'cerastes-event \d+: chain \d+: "(.*?)" invoked', l)
        if m and ev:
            ev[-1][4].append(m.group(1))
    return ev
S = "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-keep-written/build/m5b-keep-written/b1"
W = S.split("/build/")[0]
a = load(sys.argv[1], [S + "/base-wt", W])
b = load(sys.argv[2], [W])
print("events", len(a), len(b))
diff = collections.Counter()
for x, y in zip(a, b):
    if x[:3] != y[:3]:
        diff["position"] += 1
    elif x[3] != y[3]:
        diff["verdict %s -> %s" % (x[3], y[3])] += 1
    elif x[4] != y[4]:
        diff["chain only"] += 1
equal_places = [y for y in b if y[1] == y[2]]
print("differences", dict(diff))
print("kinds", dict(collections.Counter(y[0] for y in b)), "bare (equal places)", dict(collections.Counter((y[0], y[3], len(y[4]) == 0) for y in equal_places)))
