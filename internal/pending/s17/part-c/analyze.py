#!/usr/bin/env python3
"""Count builds and causes from compile.py's JSON.  usage: analyze.py <json> [--list CAUSE-substring]"""
import collections, json, re, sys

d = json.load(open(sys.argv[1]))


def norm(row):
    if row["errors"]:
        line = row["errors"][0]
        line = re.sub(r"^.*?(?:fatal )?error: ", "", line)
    else:
        line = f"rc={row['rc']}"
    line = re.sub(r"‘[^’]*’|'[^']*'|`[^']*'", "'X'", line)
    line = re.sub(r"(?<![A-Za-z_])[0-9]+", "N", line)
    return line.strip()


def warn_text(w):
    return re.sub(r"‘[^’]*’|'[^']*'", "'X'", re.sub(r"^.*?warning: ", "", w))


total = len(d)
base_ok = {k for k, v in d.items() if v["0"]["rc"] == 0}
base_clean = {k for k in base_ok if not d[k]["0"]["warnings"]}
print(f"eligible {total}; build without opt-in {len(base_ok)} (rest: {total - len(base_ok)}); clean without warnings {len(base_clean)}")
causes0 = collections.Counter(norm(d[k]["0"]) for k in d if k not in base_ok)
print("  without opt-in, not building, by first error:", causes0.most_common(8))
for level in ("1", "2"):
    ok = [k for k in base_ok if d[k][level]["rc"] == 0]
    newundef = {k: sorted(set(d[k][level]["undef"]) - set(d[k]["0"]["undef"])) for k in ok}
    newundef = {k: v for k, v in newundef.items() if v}
    clean = [k for k in base_clean if d[k][level]["rc"] == 0 and not d[k][level]["warnings"]]
    print(f"\nlevel {level}: build {len(ok)} of {len(base_ok)} ({100 * len(ok) / len(base_ok):.1f}%); "
          f"warning-free {len(clean)} of {len(base_clean)} ({100 * len(clean) / len(base_clean):.1f}%); "
          f"objects with a new undefined cerastes symbol (would not link): {len(newundef)}")
    for k, v in list(newundef.items())[:5]:
        print("    undef", k, v[:3])
    refused = [k for k in base_ok if d[k][level]["rc"] != 0]
    causes = collections.defaultdict(list)
    for k in refused:
        causes[norm(d[k][level])].append(k)
    for c, ks in sorted(causes.items(), key=lambda i: -len(i[1])):
        print(f"  {len(ks):5d}  {c}    e.g. {sorted(ks)[0]}")
    newwarn = collections.defaultdict(list)
    for k in ok:
        base = {warn_text(w) for w in d[k]["0"]["warnings"]}
        for w in {warn_text(x) for x in d[k][level]["warnings"]} - base:
            newwarn[w].append(k)
    for w, ks in sorted(newwarn.items(), key=lambda i: -len(i[1])):
        print(f"  warning new with the opt-in {len(ks):4d}  {w}    e.g. {sorted(ks)[0]}")
if len(sys.argv) > 3:
    for level in ("1", "2"):
        for k in sorted(base_ok):
            if d[k][level]["rc"] != 0 and sys.argv[3] in norm(d[k][level]):
                print(level, k)
