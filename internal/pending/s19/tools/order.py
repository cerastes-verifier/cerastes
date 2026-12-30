# a method local (t__N, b__N, bl__N) read on a line before its first assignment in the method body
import re,sys
for fn in sys.argv[1:]:
    cur=None; seen=set(); inm=False
    for n,l in enumerate(open(fn),1):
        m=re.match(r"method (\w+)",l)
        if m: cur=m.group(1); seen=set(); continue
        if re.match(r"\s*(var|requires|ensures|returns|label|//)\b",l): continue
        a=re.match(r"\s*((?:t|b|bl)__\d+)((?:, (?:t|b|bl)__\d+)*) := (.*)",l)
        body=a.group(3) if a else l
        for v in set(re.findall(r"\b(?:t|b|bl)__\d+\b",body)):
            if v not in seen: print(fn.split("/")[-1],cur,"line",n,"reads",v,"before its assignment:",l.strip()[:110])
        if a:
            seen.add(a.group(1)); seen.update(re.findall(r"(?:t|b|bl)__\d+",a.group(2)))
