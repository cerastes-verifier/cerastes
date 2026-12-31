import collections, re, json
import load
rep = load.report()
def cause(d):
    if "an internal note beside" in d: return "NOTE"
    if "Could not resolve expression" in d: return "A warning"
    if "did not finish within" in d: return "B time limit"
    if "position map does not explain" in d: return "C if.failed not mapped"
    if "exemption of a list instance" in d or re.search(r"warning #177-D: variable .result.", d): return "D exemption never read"
    if "prover yielded null" in d or "Interaction with prover" in d: return "E prover crashed"
    if "own the whole allocation" in d: return "F internal check of a loop invariant"
    return "OTHER " + d[:200]
runs = collections.Counter(); muts = collections.defaultdict(set); files = collections.defaultdict(set); ex = {}
for name, r in rep.items():
    for line in r["TOOL FAILURE"]:
        mid, mode, d = re.match(r"(.*) \[(c23|c\+\+20)\]: (.*)", line, re.S).groups()
        k = (name, cause(d))
        runs[k] += 1; muts[k].add(mid); files[k].add(mid.split(":")[0])
        ex.setdefault(k, mid)
for k in sorted(runs):
    print(k, "runs", runs[k], "mutants", len(muts[k]), "files", len(files[k]), "e.g.", ex[k].split("examples/")[-1][:100])
    if k[1] != "B time limit":
        print("     files:", sorted(f.split("examples/")[-1] for f in files[k])[:12])
nr = rep["doc"]["NOT RUN"]
print("NOT RUN", len(nr), "files", collections.Counter(x.split("examples/")[-1].split(":")[0] for x in nr).most_common(8))
