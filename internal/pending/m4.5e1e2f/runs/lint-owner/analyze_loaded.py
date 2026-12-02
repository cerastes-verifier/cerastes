import sys, re, collections
from pathlib import Path
sys.path.insert(0, "scripts")
import lint_mutate as lm
tot = collections.Counter(); ex = {}
for row in Path(sys.argv[1]).read_text().splitlines():
    f = row.split("\t")
    if f[0] != "CLEAN" or f[1] != "loaded-restated":
        continue
    path, line, desc = f[2], int(f[3]), f[4]
    text = Path(path).read_text().split("\n")[line - 1]
    code = lm.strip_acc(text.split("//", 1)[0])
    kind = []
    if re.search(r"len\(member\(", text): kind.append("len-fact")
    if re.search(r"\([a-z]\d* < \d+\)", text): kind.append("bound")
    if re.search(r"(?<![\w$'.])hv_", code): kind.append("hv_")
    if ".v_ptr_struct_" in code: kind.append("v_ptr")
    k = "+".join(kind) or "other"
    tot[k] += 1
    ex.setdefault(k, (path.split("/")[-1], line, desc, text.strip()[:260]))
for k, v in tot.most_common(): print(v, k)
for k, e in ex.items(): print("EX", k, e)
