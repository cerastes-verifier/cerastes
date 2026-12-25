from h import *
t, m = load(A/"v4/l1.c.vpr"); L = t.split("\n"); full = list(range(1, len(L)+1))
lab = next(i for i, l in enumerate(L, 1) if l == "  label l_ret__1")
tok = next(i for i in range(lab, len(L)) if ".tok) != write) || (!" in L[i-1])
c = [i for i, l in enumerate(L, 1) if re.match(r"  t__\d+ := f_has__\d+\(", l)][-1]
o = [n for n in full if n != c]; o.insert(o.index(tok)+1, c)
for x in lint(*permute(t, m, o)): print(re.sub(r"/home\S*/", "", x)[:260])
