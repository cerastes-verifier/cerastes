import gdb
def blocks(b):
    if int(b) == 0:
        return
    yield from blocks(b['left_subtree'])
    yield b
    yield from blocks(b['right_subtree'])
class Dump(gdb.Command):
    def __init__(self):
        super().__init__("dumpinv", gdb.COMMAND_USER)
    def invoke(self, arg, tty):
        h = gdb.parse_and_eval("il_header")
        n = int(h['num_macro_invocation_records'])
        print("records", n)
        for b in blocks(h['root_macro_invocation_record_block']):
            first = int(b['first_record_in_block'])
            for k in range(128):
                i = first + k
                if i <= 0 or i >= n:
                    continue
                r = b['records'][k]
                m = r['assoc_macro']
                name = "-"
                if int(m) != 0:
                    try:
                        name = m['source_corresp']['name'].string()
                    except Exception as e:
                        name = "?" + str(e)
                seq = int(r['start']['seq'])
                fl = ""
                if seq:
                    gdb.execute("set $buf = (char*)malloc(64)", to_string=True)
                    gdb.execute("call conv_seq_to_physical_file_and_line(%d, (a_source_file_ptr*)$buf, (a_line_number*)($buf+16), (a_boolean*)($buf+32))" % seq, to_string=True)
                    f = gdb.parse_and_eval("*(a_source_file_ptr*)$buf")
                    fl = "%s:%d" % (f['file_name'].string() if int(f) else "?", int(gdb.parse_and_eval("*(a_line_number*)($buf+16)")))
                print(i, "parent", int(r["parent_macro_index"]), name, "seq", seq, "col", int(r["start"]["column"]), "end", int(r["end"]["seq"]), int(r["end"]["column"]), fl)
Dump()
