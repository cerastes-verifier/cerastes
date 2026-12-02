#!/usr/bin/env python3
"""weaken.py <scripts dir>: for each weakening of lintcmp.py / lint_mutate.py (a textual edit), copy the scripts to a scratch dir, apply it and run the tool's
self-test: it must FAIL.  Prints one line per weakening; exit 1 if any weakening survives (the self-test stays green)."""
import shutil, subprocess, sys, tempfile
from pathlib import Path
S = Path(sys.argv[1]).resolve()
W = [
 ("lintcmp", "test_lintcmp.py", "newly refused files never computed", "if new_lines[p] and not base_lines.get(p))", "if False)"),
 ("lintcmp", "test_lintcmp.py", "kept-flag site not recognised", 'if _KEPT.search(vpr_line):\n        return "kept-flag"', 'if False:\n        return "kept-flag"'),
 ("lintcmp", "test_lintcmp.py", "amount site not recognised", 'if _AMOUNT.search(vpr_line):\n        return "amount"', 'if False:\n        return "amount"'),
 ("lintcmp", "test_lintcmp.py", "gone lines not computed", '"gone": sorted(base_all - new_all)', '"gone": []'),
 ("lintcmp", "test_lintcmp.py", "new lines not computed", '"new": sorted(new_all - base_all)', '"new": []'),
 ("lintcmp", "test_lintcmp.py", "a raising lint is a clean file", 'return [f"{name}:0: lintcmp: the lint raised {type(err).__name__}: {str(err)[:200]}"]', 'return []'),
 ("lintcmp", "test_lintcmp.py", "exit status ignores newly refused files", "if diff[\"newly_refused_files\"] or (args.strict_lines and diff[\"new\"]):", "if False:"),
 ("lintcmp", "test_lintcmp.py", "strict-lines ignored", "(args.strict_lines and diff[\"new\"])", "False"),
 ("lintcmp", "test_lintcmp.py", "skip ignored", "if not (skip and skip.search(f))]", "]"),
 ("lintcmp", "test_lintcmp.py", "job count ignores the environment", 'int(os.environ.get("CERASTES_JOBS", "1") or "1")', '1'),
 ("lint_mutate", "test_lint_mutate.py", "regressions never counted", 'if r["new_clean"] and r["base_clean"] is False and base_ok:', 'if False:'),
 ("lint_mutate", "test_lint_mutate.py", "regression counted on a file the base refuses", 'and r["base_clean"] is False and base_ok:', 'and r["base_clean"] is False:'),
 ("lint_mutate", "test_lint_mutate.py", "expected-class clean mutants never counted", 'if r["new_clean"] and r["cls"] in expect:', 'if False:'),
 ("lint_mutate", "test_lint_mutate.py", "control counted as a hole", 'if r["cls"] in CONTROLS:\n                continue', 'if False:\n                continue'),
 ("lint_mutate", "test_lint_mutate.py", "doubled row does not shift the map", 'shifted.append("\\t".join([str(n + 1 if n > a else n), *f[1:]]))', 'shifted.append("\\t".join([str(n), *f[1:]]))'),
 ("lint_mutate", "test_lint_mutate.py", "doubled row copy gets no map entries", "if n == a:\n                        shifted.append", "if False:\n                        shifted.append"),
 ("lint_mutate", "test_lint_mutate.py", "dropped rows keep their map entries", "if entries is not None and mut.drops:", "if False:"),
 ("lint_mutate", "test_lint_mutate.py", "the whole-comment drop leaves the comment marker", 'return re.sub(r"[ \\t]*//[ \\t]*$", "", text)', 'return text'),
 ("lint_mutate", "test_lint_mutate.py", "allocations are mutated by count-restated", 'if meth.name.startswith("alloc_struct_"):\n                continue', 'if False:\n                continue'),
 ("lint_mutate", "test_lint_mutate.py", "a one-entry comment is dropped entry by entry", 'len(entries) >= 2', 'len(entries) >= 1'),
 ("lint_mutate", "test_lint_mutate.py", "renamed to the same type", "if other != typ:", "if True:"),
 ("lint_mutate", "test_lint_mutate.py", "unclean files are mutated", "if own_new:\n        return path, False, None, []", "if False:\n        return path, False, None, []"),
 ("lint_mutate", "test_lint_mutate.py", "no ensures-false class", 'if "ensures-false" in classes and kw == "ensures"', 'if False and kw == "ensures"'),
 ("lint_mutate", "test_lint_mutate.py", "R3 regrouping dropped", 'out.append(("R3",', 'out.append(("R3x",'),
 ("lint_mutate", "test_lint_mutate.py", "exit status ignores clean expected mutants", "return 1 if regressions or expected_clean else 0", "return 1 if regressions else 0"),
 ("lint_mutate", "test_lint_mutate.py", "exit status ignores regressions", "return 1 if regressions or expected_clean else 0", "return 1 if expected_clean else 0"),
 ("lint_mutate", "test_lint_mutate.py", "the cap is ignored", "if len(group) > cap:", "if False:"),
 ("lint_mutate", "test_lint_mutate.py", "tag lines end a method's clauses", 'or lines[j].strip().startswith("//")):', '):'),
 ("lint_mutate", "test_lint_mutate.py", "the coverage line always says all rows are read", 'present - attributed} ROWS NOT READ', 'present - attributed} ROWS NOT REAd'),
 ("lint_mutate", "test_lint_mutate.py", "contracts scope ignored", 'if scope == "contracts" or not m.has_body]', 'if not m.has_body]'),
 ("lint_mutate", "test_lint_mutate.py", "loads_pointer counts the permission's field", 'code = strip_acc(row.split("//", 1)[0])', 'code = row.split("//", 1)[0]'),
 ("lint_mutate", "test_lint_mutate.py", "loads_pointer misses hv_", 'or re.search(r"(?<![\\w$\'.])hv_", code) is not None', ''),
 ("lint_mutate", "test_lint_mutate.py", "loaded-restated takes every row", 'if not loads_pointer(text):\n                    continue', 'if False:\n                    continue'),
 ("lint_mutate", "test_lint_mutate.py", "loaded-restated restates the whole group", 'out.append(Mutant("loaded-restated", n, f"{meth.name}: a row that loads a pointer, counts {old_count} restated as {new_count}", {n: restate(text, old_count, new_count)}))', 'out.append(Mutant("loaded-restated", n, f"{meth.name}: a row that loads a pointer, counts {old_count} restated as {new_count}", {r: restate(lines[r - 1], old_count, new_count) for r in meth.rows}))'),
 ("lint_mutate", "test_lint_mutate.py", "head class on every head", 'cls = "witness-added-formal" if c_built else "witness-added-head"', 'cls = "witness-added-head"'),
 ("lint_mutate", "test_lint_mutate.py", "formal class re-adds an existing entry", "if ref in have:\n                    continue", "if False:\n                    continue"),
 ("lint_mutate", "test_lint_mutate.py", "program_start's globals are not roots", 'if meth.name == "program_start":\n                names =', 'if False:\n                names ='),
 ("lint_mutate", "test_lint_mutate.py", "an added entry replaces the existing comment", "return rebuild(before, [*entries, entry], after)", "return rebuild(before, [entry], after)"),
 ("lint_mutate", "test_lint_mutate.py", "an added entry makes no comment marker", 'return line + (" " if "//" in line else " // ") + "cerastes:struct-types " + entry', 'return line + " cerastes:struct-types " + entry'),
 ("lint_mutate", "test_lint_mutate.py", "a length takes any later equality", 'if depth == 0 and (e := _EQ_COUNT.match(text, j)):', 'if (e := re.search(r"==\\s*(\\d+)", text[j:])) and False:'),
 ("lint_mutate", "test_lint_mutate.py", "the paren of len( is not matched", 'depth, j = 1, m.end()\n        while j < len(text) and depth:', 'depth, j = 0, m.end()\n        while j < len(text) and depth:'),
]
bad = 0
for tool, test, name, old, new in W:
    with tempfile.TemporaryDirectory() as d:
        dd = Path(d) / "scripts"
        shutil.copytree(S, dd, ignore=shutil.ignore_patterns("testdata", "__pycache__"))
        p = dd / f"{tool}.py"
        s = p.read_text()
        if s.count(old) < 1:
            print(f"?? {name}: the text to weaken is not in {tool}.py"); bad += 1; continue
        p.write_text(s.replace(old, new, 1))
        r = subprocess.run([sys.executable, "-B", str(dd / test)], capture_output=True, text=True)
        print(("killed   " if r.returncode else "SURVIVES ") + f"{tool}: {name}")
        bad += r.returncode == 0
print("survivors/errors:", bad)
sys.exit(1 if bad else 0)
