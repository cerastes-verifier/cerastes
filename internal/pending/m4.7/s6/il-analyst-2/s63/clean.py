# clean.py: the positives without probes, one file per form, for the lint.  Usage: clean.py <base.vpr> <out-dir>
import sys, re
src = open(__file__.replace('clean.py', 'gen2.py')).read()
exec(src[:src.index("drop_list2 = ")])
write2('lint_b1.vpr', [b1('b1_pos')])
write2('lint_c.vpr', [c_loop('c_pos')])
write2('lint_b2.vpr', [b2('b2_pos')])
write2('lint_b1ret.vpr', [b1ret('b1ret_handback')])
write2('lint_none.vpr', [])
