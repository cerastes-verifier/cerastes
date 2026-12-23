import sys, random, ppdiff
CONSTS=[("u'a'",97),("U'a'",97),("u8'a'",97),("u'\\0'",0),("u'\\xffff'",65535),("U'\\xffffffff'",4294967295),("u8'\\xff'",255),("u8'\\x80'",128),("u'\\x8000'",32768),("U'\\x80000000'",2147483648),("u'\\u00e9'",233),("U'\\U0001F600'",128512),("u8'\\0'",0)]
orig=ppdiff.literal
def literal(r):
    if r.random()<0.4:
        t,v=r.choice(CONSTS); return ppdiff.V(t,v,True,set(),"char")
    return orig(r)
ppdiff.literal=literal
sys.argv=["x",sys.argv[1],"20000","99"]
ppdiff.main()
