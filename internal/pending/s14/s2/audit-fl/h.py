import sys, time
sys.path.insert(0, "/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/g1-wt/scripts")
import lint_viper as L
def lint(path_or_text, mp=None, name="x.vpr"):
    if mp is None:
        t=open(path_or_text).read(); mp=open(path_or_text+".map").read(); name=path_or_text.split("/")[-1]
        return L.lint_vpr(t, mp, name)
    return L.lint_vpr(path_or_text, mp, name)
if __name__=="__main__":
    n=bad=0
    for f in (l.strip() for l in sys.stdin):
        t0=time.time(); p=lint(f); n+=1
        if p:
            bad+=1; print("REFUSED", f, len(p)); [print("   ", x[:600]) for x in p[:3]]
    print(n,"files",bad,"refused")
