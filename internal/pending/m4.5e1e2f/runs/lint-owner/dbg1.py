import sys
sys.path.insert(0,"scripts")
import test_lint_viper as t
tc=t.PartESrangeTests("test_one_receivers_requires_at_one_type_and_ensures_at_the_other_is_refused")
text,mp=tc.with_second_allocation(4,"int")
lines=text.split("\n")
for n in (45,):
    print(n, lines[n-1][:300])
for i,l in enumerate(lines,1):
    if l.startswith("method "): print(i,l[:140])
