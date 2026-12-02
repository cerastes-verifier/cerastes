import sys, importlib.util
lint = sys.argv[1]
spec = importlib.util.spec_from_file_location("lv", f"{lint}/scripts/lint_viper.py")
L = importlib.util.module_from_spec(spec); sys.modules["lv"] = L; spec.loader.exec_module(L)
for vpr in sys.argv[2:]:
    mp = vpr + ".map"
    probs = [p for p in L.lint_vpr(open(vpr).read(), open(mp).read(), "t.vpr", "t.vpr.map") if "decreases" not in p]
    print(f"{lint:28s} {vpr.split('/')[-1]:45s} {len(probs)}", ("; " + probs[0][:200]) if probs else "")
