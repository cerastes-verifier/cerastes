import gdb
class BP(gdb.Breakpoint):
    def stop(s):
        f=gdb.selected_frame()
        try:
            imp=int(f.read_var('is_implicit_cast'))
        except Exception as e:
            imp='?'
        c=f.read_var('constant')
        chain=[]
        g=f.older()
        while g and len(chain)<5:
            chain.append(g.name()); g=g.older()
        try: line=int(c['source_corresp']['decl_position']['seq'])
        except Exception: line='?'
        print("TC line=%s implicit=%s %s"%(line,imp,' <- '.join(str(x) for x in chain)))
        return False
BP('type_change_constant_full')
