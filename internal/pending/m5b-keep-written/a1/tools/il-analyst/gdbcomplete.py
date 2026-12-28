# Run under `gdb -batch -nx -x gdbcomplete.py cerastes-fe` (il-analyst, M5b keep-written A0).
#
# il_display prints a file-scope entry only when the file-scope walk reaches it: a type, constant or expression node that
# only a function's memory region refers to has a reference but no record.  This script stops the front end after the
# display (in clean_up_front_end_f_display, so every region is still in memory), reads the output so far, and calls
# disp_entry for every referenced file-scope entry that has no record, until none is left.  The completed listing is
# the inferior's stdout.  Jobs: the file named by JOBS holds lines "OUTFILE<TAB>ARGS" (ARGS shell-quoted); one
# "DONE<TAB>outfile<TAB>result" line per job is printed.
import gdb, os, re

REF = re.compile(rb'(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)')
HDR = re.compile(rb'^(?:file|func)-scope [a-z0-9\-]+@([0-9a-f]+)\r?$', re.M)
# Kinds that are printed inline, never as a record of their own, or that are never needed.
SKIP = {b'id-name', b'other-text', b'string-text', b'macro', b'source-sequence-entry', b'pragma',
        b'src-seq-end-of-construct', b'src-seq-secondary-decl', b'src-seq-sublist', b'source-file',
        b'seq-number-lookup-entry'}

gdb.execute('set pagination off')
gdb.execute('set confirm off')
gdb.execute('set print thread-events off')
gdb.execute('set print inferior-events off')


class Stop(gdb.Breakpoint):
    def stop(self):
        return True


Stop('clean_up_front_end_f_display')
kinds = None


def run_job(out, args):
    global kinds
    gdb.execute('set args ' + args + ' > ' + out + ' 2>/dev/null')
    gdb.execute('run', to_string=True)
    if gdb.selected_inferior().pid == 0:
        return 'noexit'          # the front end ended before the display's end
    if kinds is None:
        kinds = {}
        for i in range(0, 250):
            try:
                kinds[gdb.parse_and_eval('il_entry_kind_names[%d]' % i).string().encode()] = i
            except gdb.error:
                break
    gdb.execute('call (int)fflush(0)', to_string=True)
    defined, want, asked, total = set(), {}, set(), 0
    with open(out, 'rb') as f:
        while True:
            chunk = f.read()
            if chunk:
                defined.update(HDR.findall(chunk))
                for k, a in REF.findall(chunk):
                    if k not in SKIP and a not in asked:
                        want.setdefault(a, k)
            todo = [(a, k) for a, k in want.items() if a not in defined]
            want = {}
            if not todo:
                break
            for a, k in todo:
                asked.add(a)
                if k in kinds:
                    gdb.execute('call disp_entry((char*)0x%s, (an_il_entry_kind)%d)' % (a.decode(), kinds[k]),
                                to_string=True)
                    total += 1
            gdb.execute('call (int)fflush(0)', to_string=True)
    gdb.execute('continue', to_string=True)
    if gdb.selected_inferior().pid != 0:
        gdb.execute('kill', to_string=True)
    return 'added=%d' % total


with open(os.environ['JOBS']) as jf:
    for line in jf:
        out, args = line.rstrip('\n').split('\t', 1)
        try:
            r = run_job(out, args)
        except Exception as e:  # noqa
            r = 'ERR ' + str(e).replace('\n', ' ')
            try:
                gdb.execute('kill', to_string=True)
            except gdb.error:
                pass
        print('DONE\t%s\t%s' % (out, r), flush=True)
