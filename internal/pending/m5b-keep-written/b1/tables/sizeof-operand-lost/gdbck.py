# gdb -x script: env IL = il_display output path; prints the own expr of every constant that a scope's reference names
import gdb, os, re
text = open(os.environ['IL']).read()
addrs = sorted(set(re.findall(r'constant-expr referrer:\s+file-scope constant@([0-9a-f]+)', text)))
for a in addrs:
    c = gdb.parse_and_eval('((a_constant*)0x%s)' % a)
    lref = int(c['local_expr_ref'])
    ex = int(c['expr'])
    info = 'none'
    if ex:
        e = gdb.parse_and_eval('((an_expr_node*)0x%x)' % ex)
        k = int(e['kind'])
        info = 'kind%d' % k
        if k in (13, 16):
            info = ('enk_sizeof' if k == 13 else 'enk_alignof') + ',is_type=%d' % int(e['variant']['sizeof_info']['is_type'])
    print('CK', a, 'local_expr_ref=%d' % lref, 'own_expr=%s' % info)
