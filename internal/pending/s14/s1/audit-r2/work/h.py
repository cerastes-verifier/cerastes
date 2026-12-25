import importlib.util, sys, pathlib
A = pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r2")
def load(which):
    d = A / which / "scripts"
    sys.path.insert(0, str(d))
    for m in ("lint_viper", "run_tests", "token_check"):
        sys.modules.pop(m, None)
    spec = importlib.util.spec_from_file_location("lint_viper", d / "lint_viper.py")
    mod = importlib.util.module_from_spec(spec); sys.modules["lint_viper"] = mod
    spec.loader.exec_module(mod)
    sys.path.pop(0)
    return mod
def lint(L, t, m): return L.lint_vpr(t, m, "t.vpr", "t.vpr.map")
