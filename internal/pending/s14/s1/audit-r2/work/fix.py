# prototype: c4's lint with the two repairs; imported by the checks
import sys, pathlib, re
sys.path.insert(0, str(pathlib.Path(__file__).parent))
import h
def patched():
    L = h.load("c4")
    L._KEPT_TEST_RE = re.compile(r"if \(!(?:\(.*\)|t__[0-9]+|loc\(member\(.*\), (?:0|[1-9][0-9]*)\)\.v_bool)\) \{\Z")
    old = L._kept_test
    def kept_test(k, w, body, blocks, gotos, brk, prev_line, next_line):
        test = old(k, w, body, blocks, gotos, brk, prev_line, next_line)
        a = re.compile(rf"(?:[\w$']+\s*,\s*)*{re.escape(w.v)}(?:\s*,\s*[\w$']+)* := ")
        if test and any(w.loop.open < n < test and a.match(k.t(n)) for n in body):
            return 0
        return test
    L._kept_test = kept_test
    return L
if __name__ == "__main__":
    L = h.load("fix"); bad = n = 0
    for x in sys.argv[1:]:
        p = pathlib.Path(x); t = p.read_text()
        if "--*" not in t: continue
        n += 1; r = h.lint(L, t, pathlib.Path(x+".map").read_text())
        if r: bad += 1; print("REFUSED", p.name, len(r), r[0][:170])
    print(n, "walk texts,", bad, "refused")
