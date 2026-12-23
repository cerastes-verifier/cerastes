import ppdiff
r=ppdiff.evaluate("c","sanity",["__GNUC__ == 4","'\\xff' < 0","(0u - 1) > 0","1 + 1 == 2","-1 < 0u"],None)
for t,v in r.items(): print(t,v[0],dict(v[1]))
