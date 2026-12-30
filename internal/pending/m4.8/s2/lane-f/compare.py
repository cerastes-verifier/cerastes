#!/usr/bin/env python3
"""compare.py DIR/results.jsonl [--confirm-list FILE]: the tables of lane F stage 2 (stage2.py's records).
Standard library only; runs here or in the lane.  Round 2 and later of a test are its confirmation: a difference counts when
the test differs in its last round too.  --confirm-list writes the tests to run again (round 2): every difference, time-out
and run that was not measured."""
import argparse
import collections
import json
import sys


def status(runs):
    """One word per run: ok, FAIL, TIMEOUT, or NOT-MEASURED (a kill by a limit that is not the test's)."""
    out = []
    for r in runs:
        rc = r["rc"]
        if any(x in (-9, 137) for x in rc):
            out.append("NOT-MEASURED")
        elif r["time_limit"] or "harness-timeout" in rc:
            out.append("TIMEOUT")
        else:
            out.append("ok" if r["ok"] else "FAIL")
    return out


def verdict(record, setting):
    return [(r["mode"], s, tuple(r["problems"]) if s != "ok" else ()) for r, s in zip(record[setting], status(record[setting]))]


def seconds(record, setting):
    return sum(r["seconds"] for r in record[setting])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("results", nargs="+")
    ap.add_argument("--confirm-list")
    a = ap.parse_args()
    rounds = collections.defaultdict(dict)
    for path in a.results:
        for line in open(path, encoding="utf-8"):
            try:
                r = json.loads(line)
            except ValueError:
                continue
            rounds[(r["part"], r["test"])][r["round"]] = r
    parts = sorted({k[0] for k in rounds})
    confirm = set()
    for part in parts:
        items = sorted((test, by) for (p, test), by in rounds.items() if p == part)
        first = [(t, by[min(by)]) for t, by in items]
        last = [(t, by[max(by)], len(by)) for t, by in items]
        counts = {s: collections.Counter(w for _, r in first for w in status(r[s])) for s in ("today", "flag")}
        print(f"\n=== part {part}: {len(items)} tests; runs today {dict(counts['today'])}; flag {dict(counts['flag'])}; "
              f"confirmed in a second round: {sum(1 for _, _, n in last if n > 1)}; kills by memory: "
              f"{sum(r['oom'] for _, r in first)}")
        diffs, both_fail, text_only = [], [], []
        for t, r, n in last:
            today, flag = verdict(r, "today"), verdict(r, "flag")
            words = [w for s in ("today", "flag") for w in status(r[s])]
            if today != flag:
                diffs.append((t, r, n))
            elif any(w != "ok" for w in words):
                both_fail.append((t, r, n))
            elif [x["sig"] for x in r["today"]] != [x["sig"] for x in r["flag"]]:
                text_only.append(t)
        for t, r in first:
            words = [w for s in ("today", "flag") for w in status(r[s])]
            if verdict(r, "today") != verdict(r, "flag") or any(w in ("TIMEOUT", "NOT-MEASURED") for w in words) or r["oom"]:
                confirm.add(t)
        print(f"\n--- differences (today != flag, last round): {len(diffs)}")
        for t, r, n in diffs:
            print(f"* {t}  (rounds: {n})")
            for s in ("today", "flag"):
                for x, w in zip(r[s], status(r[s])):
                    print(f"    {s:5} [{x['mode']}] {w} {x['seconds']:.0f}s" +
                          "".join(f"\n            {p[:220]}" for p in x["problems"][:12]))
        print(f"\n--- the same under both, and not ok: {len(both_fail)}")
        for t, r, n in both_fail:
            print(f"* {t}: " + " ".join(status(r["today"])))
        print(f"\n--- the same verdict, another output text: {len(text_only)}")
        for t in text_only[:40]:
            print(f"* {t}")
        rows = [(seconds(r, "flag") - seconds(r, "today"), seconds(r, "today"), seconds(r, "flag"), t) for t, r in first
                if not any(w == "NOT-MEASURED" for s in ("today", "flag") for w in status(r[s]))]
        st, sf = sum(x[1] for x in rows), sum(x[2] for x in rows)
        print(f"\n--- wall time, first round, {len(rows)} tests (summed over modes): today {st:.0f} s, flag {sf:.0f} s "
              f"({(sf - st) / st * 100 if st else 0:+.1f}%)")
        for lo, hi in ((0, 10), (10, 60), (60, 1e9)):
            b = [x for x in rows if lo <= x[1] < hi]
            if b:
                bt, bf = sum(x[1] for x in b), sum(x[2] for x in b)
                print(f"    tests with today in [{lo}, {hi if hi < 1e9 else 'inf'}) s: {len(b)}, today {bt:.0f} s, flag {bf:.0f} s "
                      f"({(bf - bt) / bt * 100 if bt else 0:+.1f}%)")
        for title, order in (("slower", sorted(rows, reverse=True)[:50]), ("faster", sorted(rows)[:50])):
            print(f"\n    the 50 largest {title} (change, today, flag):")
            for d, t0, t1, t in order:
                print(f"    {d:+8.1f} {t0:8.1f} {t1:8.1f}  {t}")
    if a.confirm_list:
        open(a.confirm_list, "w").write("".join(t + "\n" for t in sorted(confirm)))
        print(f"\n{len(confirm)} tests to confirm, in {a.confirm_list}", file=sys.stderr)


if __name__ == "__main__":
    main()
