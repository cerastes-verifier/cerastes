"""The survivors of mutate-report.txt, as mutate.py's own Mutant objects over the lane's tree, with their place."""
import collections, json, re, sys
from pathlib import Path

RUN = Path(__file__).resolve().parent
TREE = RUN / "tree"
sys.path.insert(0, str(TREE / "scripts"))
import mutate as mu  # noqa: E402
import run_tests as rt  # noqa: E402


def report():
    """{set: {"SURVIVED": [...], "TOOL FAILURE": [...], "UNDECIDED": [...]}}"""
    out, cur = {}, None
    for line in (RUN / "lane/report.txt").read_text().splitlines():
        if line.startswith("== "):
            cur = line[3:].split(":")[0]
            out[cur] = collections.defaultdict(list)
            continue
        for kind in ("SURVIVED", "TOOL FAILURE", "UNDECIDED", "NOT RUN", "BASELINE", "NO KILLED MUTANT"):
            if line.startswith(kind + " "):
                out[cur][kind].append(line[len(kind) + 1:])
    return out


def subjects():
    paths = {"doc": [str(TREE / "doc/modules/ROOT/examples")],
             "mask": sorted(str(p) for p in (TREE / "tests/scalar").glob("*mask*.c"))}
    return {name: mu.generate(mu.select(p))[0] for name, p in paths.items()}


def spans_info(src):
    """[(fname, line, start, end, is_pure_or_predicate)] and the condition ranges."""
    tokens = mu.lex(src)
    pair = mu.matching(tokens)
    spans = []
    for fname, fline, fstart, fend in mu.function_spans(src):
        head_at = max((t.end for t in tokens if t.end <= fstart and t.text in (";", "}")), default=0)
        head = src[head_at:fstart]
        pure = bool(re.search(r"CERASTES_(PURE|PREDICATE)\b|cerastes::(pure|predicate)\b", head))
        spans.append((fname, fline, fstart, fend, pure))
    cond = []
    for i, t in enumerate(tokens):
        if t.text in ("if", "while", "switch") and i + 1 < len(tokens) and tokens[i + 1].text == "(":
            c = pair[i + 1]
            cond.append((tokens[i + 1].start, tokens[c].end))
        elif t.text == "for" and i + 1 < len(tokens) and tokens[i + 1].text == "(":
            c = pair[i + 1]
            semis, k = [], i + 2
            while k < c:
                if tokens[k].text in ("(", "[", "{"):
                    k = pair[k]
                elif tokens[k].text == ";":
                    semis.append(k)
                k += 1
            if len(semis) == 2:
                cond.append((tokens[semis[0]].end, tokens[semis[1]].start))
    ranges = []
    for i, t in enumerate(tokens):
        if t.kind == "ident" and t.text.startswith("CERASTES_") and i + 1 < len(tokens) and tokens[i + 1].text == "(":
            ranges.append((tokens[i + 1].start, tokens[pair[i + 1]].end, t.text[len("CERASTES_"):].lower()))
        elif t.text == "cerastes" and i + 3 < len(tokens) and tokens[i + 1].text == "::" and tokens[i + 3].text == "(":
            ranges.append((tokens[i + 3].start, tokens[pair[i + 3]].end, tokens[i + 2].text))
    return spans, cond, ranges


def place(m, src, info):
    spans, cond, ranges = info
    inside = [r for r in ranges if r[0] <= m.start < r[1]]
    if inside:
        name = max(inside, key=lambda r: r[0])[2].lower()
        outer = min(inside, key=lambda r: r[0])[2].lower()
        name = {"pre": "requires", "post": "ensures"}.get(outer, outer)
        if name in ("requires", "ensures", "invariant", "check"):
            return name
        return "other-annotation:" + name
    if mu.assert_clause(src, m.start):
        return "check"
    for fname, fline, fstart, fend, pure in spans:
        if fstart <= m.start < fend:
            if pure:
                return "pure/predicate body"
            if any(a <= m.start < b for a, b in cond):
                return "condition"
            return "statement"
    return "outside a body"


def modes_survived():
    """{mutant id: {modes}} from the lane's results."""
    got = collections.defaultdict(set)
    for f in (RUN / "lane/out").glob("*.jsonl"):
        for line in f.read_text().splitlines():
            try:
                r = json.loads(line)
            except ValueError:
                continue
            if r["mutant"] and r["outcome"] == "survived":
                got[r["mutant"]].add(r["mode"])
    return got


def survivors():
    rep = report()
    modes = modes_survived()
    out = []
    for name, subs in subjects().items():
        wanted = set(rep[name]["SURVIVED"])
        for s in subs:
            info = None
            for m in s.mutants:
                if m.id in wanted:
                    info = info or spans_info(s.source)
                    out.append((name, s, m, place(m, s.source, info), sorted(modes.get(m.id, []))))
                    wanted.discard(m.id)
        if wanted:
            print(f"{name}: {len(wanted)} survivor ids not regenerated, e.g. {sorted(wanted)[:3]}", file=sys.stderr)
    return out
