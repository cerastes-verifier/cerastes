import random, subprocess, sys, os, concurrent.futures as cf
A=os.path.dirname(os.path.abspath(__file__)); S=os.path.dirname(A)
drv=S+"/frozen/b1/cerastes"
rnd=random.Random(int(sys.argv[1])); n=int(sys.argv[2])
L=b"CERASTES_BUILT_WITH_LIBSTDCXX(16)"
GOOD=[L+b";", b"CERASTES_BUILT_WITH_LIBSTDCXX (16) ;", b"CERASTES_BUILT_\\\nWITH_LIBSTDCXX(16);", b"CERASTES_BUILT_WITH_LIBSTDCXX(\n16);"]
BAD=[b"ID("+L+b");", b"static_assert(true, XS("+L+b"));", b"static_assert(true, XS(a, "+L+b"));", b"F("+L+b");"]
JUNK=[b"/*\xc3*/", b"/*\x80*/", b"/*\x80\x80\xbf*/", b"/*\xc3\xa9*/", b"/*\xf0\x9f\x98\x80*/", b"/*\xe2\x82*/", b"\t", b" ", b"\\\n", b"/* ??/ */", b"\v", b"\f",
      b"static_assert(true, \"\xc3\xa9\");", b"static_assert(true, \"\xe6\x97\xa5\");", b"static_assert(true, u8\"x\");", b"static_assert(true, R\"(CERASTES_BUILT_WITH_LIBSTDCXX(16))\");",
      b"static_assert(true, R\"(\n)\");", b"/*\n*/", b"<::>", b"static_assert('\\'' == 39, \"\");", b"/*\xff*/", b"/*\xf0\x9f*/", b"/*\xe6\x97\xa5*/", b"int \xc3\xa9%d;", b"static_assert(1'0 == 10, \"\");", b"/*\r*/", b"\n"]
JUNK.remove(b"<::>")
JUNK=[j for j in JUNK if b"R\"(CER" not in j and all(True for _ in [0]) and (lambda b: b.decode("utf8","ignore").encode()==b)(j) and b"??/" not in j and b"\r" not in j]
HEAD=b"#include <cerastes.h>\n#include <cstddef>\n#define ID(x) x\n#define F ID\n#define S(...) #__VA_ARGS__\n#define XS(...) S(__VA_ARGS__)\n"
def one(k):
    r=random.Random(rnd_seeds[k]); parts=[]; bad=False
    for _ in range(r.randint(2,9)):
        x=r.random()
        if x<0.28: parts.append(r.choice(GOOD))
        elif x<0.42: parts.append(r.choice(BAD)); bad=True
        else:
            j=r.choice(JUNK); parts.append(j.replace(b"%d", str(len(parts)).encode()))
    if not any(b"CERASTES" in p for p in parts): parts.append(GOOD[0])
    body=b"".join(parts)
    src=HEAD+body+b"\nint main() { return 0; }\n"
    mode=r.random()
    if mode<0.12: src=b"\xef\xbb\xbf"+src
    elif mode<0.24: src=src.replace(b"\n",b"\r\n")
    f=f"{A}/fz/z{sys.argv[1]}_{k}.cpp"; open(f,"wb").write(src)
    p=subprocess.run([drv,"verify","--cerastes_verify_selftest=silicon_timeout",f],capture_output=True,timeout=100)
    out=(p.stdout+p.stderr).decode("latin1")
    st="OK" if "did not finish" in out else ("CMR" if "config_macro_read" in out else "ERR")
    tag=",".join(sorted({w.split(":")[0] for l in out.splitlines() if "error #" in l for w in [l.split("error #",1)[1]]}))
    return k,bad,st,tag,f,body
rnd_seeds=[rnd.random() for _ in range(n)]
from collections import Counter
c=Counter(); shown=0
with cf.ThreadPoolExecutor(8) as ex:
    for k,bad,st,tag,f,body in ex.map(one,range(n)):
        c[(bad,st,tag if st!="OK" else "")]+=1
        if bad and st=="OK": print("HOLE",f,body)
        elif not bad and st=="CMR" and shown<6: shown+=1; print("false refusal",f,body)
        elif bad==False and st=="OK": os.remove(f)
        elif st!="OK" : os.path.exists(f) and shown>=6 and os.remove(f)
for k,v in sorted(c.items(),key=str): print(v,k)
