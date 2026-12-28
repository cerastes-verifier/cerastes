import gdb
def pos(p):
    try:
        return "%d:%d/%d:%d" % (int(p['seq']),int(p['column']),int(p['orig_seq']),int(p['orig_column']))
    except gdb.error:
        return "%d:%d" % (int(p['seq']),int(p['column']))
class BP(gdb.Breakpoint):
    def __init__(s,spec,var):
        super().__init__(spec); s.var=var; s.silent=True; s.spec=spec
    def stop(s):
        f=gdb.selected_frame()
        try:
            op=f.read_var(s.var)
            if int(op['kind'])!=int(gdb.parse_and_eval('(int)ok_constant')): return False
            c=op['variant']['constant']
            o=(pos(op['position']),pos(op['end_position']))
            k=(pos(c['source_corresp']['decl_position']),pos(c['end_position']))
            v=''
            if str(c['kind'])=='ck_integer': v=str(c['variant']['integer_value']['part'][0]) if 'part' in [x.name for x in c['variant']['integer_value'].type.fields()] else str(c['variant']['integer_value'])
            par=f.older().name()
            expr='expr' if int(c['expr'])!=0 else 'noexpr'
            print("M9 %-34s from %-40s op=%s..%s con=%s..%s %s %s %s %s"%(s.spec,par,o[0],o[1],k[0],k[1],'SAME' if o==k else 'DIFF',c['kind'],v,expr))
        except gdb.error as e:
            print("M9 err",e)
        return False
BP('extract_constant_from_operand','operand')
BP('alloc_node_for_constant_operand','operand')
