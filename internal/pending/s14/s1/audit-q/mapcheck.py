# each changed .map is the base map with its line numbers shifted by the inserted rows, plus entries at inserted lines only (category permission, text of the row)
import difflib, os, sys, re
S = sys.argv[1]
def chk(b, n, k, nk=None):
    x = open(f"{b}/{k}").read().split("\n"); y = open(f"{n}/{nk or k}").read().split("\n")
    wh = {}; ins = set()
    for t, i1, i2, j1, j2 in difflib.SequenceMatcher(None, x, y, autojunk=False).get_opcodes():
        if t == "insert": ins |= set(range(j1+1, j2+1)); continue
        assert i2-i1 == j2-j1, k
        for q in range(i2-i1): wh[i1+q+1] = j1+q+1
    mx = [l for l in open(f"{b}/{k}.map").read().split("\n") if l.strip()]; my = [l for l in open(f"{n}/{nk or k}.map").read().split("\n") if l.strip()]
    sh = [f"{wh[int(l.split(chr(9),1)[0])]}\t{l.split(chr(9),1)[1]}" for l in mx]
    extra = [l for l in my if int(l.split("\t")[0]) in ins]; rest = [l for l in my if int(l.split("\t")[0]) not in ins]
    def norm(ls): return sorted(re.sub(r"_has_(no|its)_row", "_has_row", l) for l in ls)
    print("OK" if norm(sh) == norm(rest) and len({int(l.split(chr(9))[0]) for l in extra}) == len(ins) else "??", k.split("/")[-1], "rows", len(ins), "entries at them", len(extra))
    return extra
ex = []
b, n = S + "/base0/vpr", S + "/il-analyst-l/q-vpr"
for f in """fnptr_node_payload.c negative/fnptr_node_payload_untested.c negative/own_deep_limit_root_payload_site.c negative/own_deep_payload_record_also_site_call.c negative/own_deep_payload_record_also_site_return.c negative/own_deep_payload_root_also_site_call.c negative/own_deep_payload_root_also_site_return.c own_deep_payload_beside_site.c""".split():
    for m in ("c23", "c++20"): ex += chk(b, n, f"tests/memory/{f}.{m}.vpr")
b, n = S + "/base0/st", S + "/il-analyst-l/q-st"
for f in ("s13f_payload_site_new_record_verifies", "s13f_payload_site_second_record_fails", "s13f_root_payload_site_call_fails"): ex += chk(b, n, f + ".vpr")
ex += chk(b, n, "s13f_root_payload_site_one_level_has_no_row.vpr", "s13f_root_payload_site_one_level_has_its_row.vpr")
for l in sorted({"\t".join(l.split("\t")[1:]) for l in ex}): print("  ", l[:260])
