import sys,importlib.util
from pathlib import Path
S=Path(sys.argv[1]); sys.path.insert(0,str(S/'fl1-wt/scripts'))
import lint_viper as L
if __name__=='__main__':
    fs=[Path(l.split('\t')[2].strip()) for l in open(S/'audit-fl/files.txt')]+sorted((S/'f1/st').glob('s13f_*.vpr'))
    t,e=L.token_check_files(fs); print(len(fs),'files; error',e,'; files with a token problem',sum(1 for v in (t or {}).values() if v),'; results',len(t or {}))
