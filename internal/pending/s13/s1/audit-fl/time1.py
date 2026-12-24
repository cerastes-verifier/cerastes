import sys,time,importlib.util
from pathlib import Path
S=Path(sys.argv[1])
def load(p,n):
    sys.path.insert(0,str(p.parent)); sp=importlib.util.spec_from_file_location(n,p); m=importlib.util.module_from_spec(sp); sys.modules[n]=m; sp.loader.exec_module(m); return m
L=load(S/'fl1-wt/scripts/lint_viper.py','lv_new')
for l in list(open(S/'audit-fl/files.txt'))[::12]:
    f=l.split('\t')[2].strip(); t=Path(f).read_text(); m=Path(f+'.map').read_text()
    a=time.time(); r=L.lint_vpr(t,m,'F','F.map'); print(round(time.time()-a,2),len(t.split('\n')),len(r),Path(f).name)
