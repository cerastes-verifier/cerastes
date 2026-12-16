#!/bin/bash
# regenerates every fixture under fixtures/ (finished .vpr files; headers patched later by finalize.py)
cd "$(dirname "$0")"
rm -f fixtures/*.vpr
python3 gen_a.py && python3 gen_a2.py && python3 gen_b.py chain high idxtw h zero overlap table scale && \
python3 gen_c2.py memcpy memset strcpy ens strcmp_ens callers callers2 && python3 gen_d.py && python3 gen_e.py
python3 - <<'PY'
import sys
sys.path.insert(0,'.')
import lib
open('str_fz.vpr','w').write("\n".join(lib.str_fz('schar') ) + "\n")
open('str_fz_uchar.vpr','w').write("\n".join(lib.str_fz('uchar','str_fz_uchar')) + "\n")
PY
ls fixtures | wc -l
