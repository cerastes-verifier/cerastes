import re, sys, pathlib, collections
O = pathlib.Path(sys.argv[1])
R = [(r'\bmergesort\b', 'merge_sort'), (r'mergesort_', 'merge_sort_'), (r'_mergesort', '_merge_sort')]
for f in ("merge_sort_array.c", "negative/merge_sort_array_flip.c", "negative/merge_sort_array_wrong.c"):
    for m in ("c23", "c++20"):
        p = f"tests/long/memory/{f}.{m}.vpr.map"
        a = (O / "norm/vpr" / p).read_text()
        for x, y in R:
            a = re.sub(x, y, a)
        a, b = a.splitlines(), (O / "vpr" / p).read_text().splitlines()
        assert len(a) == len(b), (p, len(a), len(b))
        deltas = collections.Counter()
        for x, y in zip(a, b):
            if x == y:
                continue
            u, v = x.split("\t"), y.split("\t")
            assert len(u) == len(v), (x, y)
            d = [(i, s, t) for i, (s, t) in enumerate(zip(u, v)) if s != t]
            for i, s, t in d:
                deltas[(i, int(t) - int(s) if s.isdigit() and t.isdigit() else "TEXT", u[4])] += 1
        print(p, dict(deltas))
