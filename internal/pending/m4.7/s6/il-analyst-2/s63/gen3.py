# gen3.py: a getter `check` over the local inside the loop body (read as the cell's value there).  Usage: <base.vpr> <out>
import sys
exec(open(__file__.rsplit('/', 1)[0] + '/gen.py').read().split('# leak twins inside the body')[0])
def chk(n):
    return ind([l for l in READ]) + ind([l.replace('== 1)', f'== v_i__2 + {n})') for l in CHECK])
write('b1_check.vpr', [b1('b1_check_body', body_extra=chk(1)), b1('t_check_body', body_extra=chk(2))])
