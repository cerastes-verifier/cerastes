import sys,re
for f in sys.argv[1:]:
    exp=[int(m.group(1)) for l in open(f) if (m:=re.match(r"// expect: error \S+ @ L(\d+)",l))]
    out=open(f[:-4]+".out").read()
    act=[int(m.group(1)) for m in re.finditer(r"\.vpr@(\d+)\.",out)]
    miss=sorted(set(exp)-set(act)); extra=sorted(set(act)-set(exp))
    print(f, "markers",len(exp),"errors",len(act),"not failing",miss,"extra",extra, "(verified)" if "successfully" in out else "")
