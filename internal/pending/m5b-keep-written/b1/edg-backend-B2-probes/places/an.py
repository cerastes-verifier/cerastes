import re, sys
out = open(sys.argv[1], errors="surrogateescape").read()
n = eq = 0
for l in out.splitlines():
    m = re.match(r"cerastes-event (\d+): (_Pragma|__COUNTER__) at (.*?), written at (.*?): ", l)
    if m:
        n += 1
        a = re.sub(r" \[.*?\]", "", m.group(3)).split("/")[-1]
        b = re.sub(r" \[.*?\]", "", m.group(4)).split("/")[-1]
        if a == b:
            eq += 1
            print("equal    ", m.group(2), a)
        else:
            print("DIFFERENT", m.group(2), a, "|", b)
print("events", n, "equal places", eq)
