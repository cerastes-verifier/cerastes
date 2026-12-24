"""selftest.cpp: S2's case file beside B2's (a mechanical merge; argument: the checkout)."""
import re, sys
from pathlib import Path
p = Path(sys.argv[1]) / 'src/viper/selftest.cpp'; t = p.read_text()
if 'selftest_cases97.inc' not in t:
    inc = re.findall(r'#include "selftest_cases\d+\.inc"\n', t)[-1]; assert t.count(inc) == 1
    t = t.replace(inc, inc + '#include "selftest_cases97.inc"\n')
    calls = re.findall(r'^( *)(define_\w+\(\);)\n', t, re.M); last = calls[-1]; line = last[0] + last[1] + '\n'; assert t.count(line) == 1
    t = t.replace(line, line + last[0] + 'define_static_leaks();\n'); p.write_text(t); print('selftest.cpp: cases97 added after', inc.strip(), last[1])
