#!/usr/bin/env python3
# usage: tc_patch.py <edg tree> [second-level names ...]  -- the throwaway patch of T-C (never in F): marks the copy members
# of a_constant, an_operand and the structs that hold an operand, and the constant-copying functions, [[deprecated("KW...")]].
import sys, re, io
tree = sys.argv[1]
members_only = '--members' in sys.argv
if members_only:
    sys.argv.remove('--members')
def sub(path, old, new, count=1):
    p = tree + '/src/' + path
    t = open(p, encoding='latin-1').read()
    n = t.count(old)
    if n != count:
        sys.exit('%s: %r found %d times, expected %d' % (path, old, n, count))
    t = t.replace(old, new)
    open(p, 'w', encoding='latin-1').write(t)
members = lambda T, tag: ('  %s() = default;\n'
    '  [[deprecated("KWC_%s")]] %s(const %s&) = default;\n'
    '  [[deprecated("KWA_%s")]] %s& operator=(const %s&) = default;\n') % (T, tag, T, T, tag, T, T)
sub('il_def.h', 'typedef struct a_constant {\n', 'typedef struct a_constant {\n' + members('a_constant', 'CON'))
sub('exprutil.h', '  inline an_operand(const an_operand  &src) { this->copy_from(&src); }\n',
    '  [[deprecated("KWC_OPND")]] inline an_operand(const an_operand  &src) { this->copy_from(&src); }\n')
sub('exprutil.h', '  inline an_operand& operator=(const an_operand  &src)\n',
    '  [[deprecated("KWA_OPND")]] inline an_operand& operator=(const an_operand  &src)\n')
sub('exprutil.h', 'typedef struct an_arg_operand {\n', 'typedef struct an_arg_operand {\n' + members('an_arg_operand', 'ARGOP'))
sub('exprutil.h', 'typedef struct an_expr_rescan_info_entry {\n',
    'typedef struct an_expr_rescan_info_entry {\n' + members('an_expr_rescan_info_entry', 'RESCAN'))
if not members_only:
    sub('il.h', 'extern void copy_constant(const a_constant *from,', '[[deprecated("KWF_copy_constant")]] extern void copy_constant(const a_constant *from,')
    sub('il.h', 'a_constant_ptr copy_constant_full(a_constant_ptr           old_constant,',
        '[[deprecated("KWF_copy_constant_full")]] a_constant_ptr copy_constant_full(a_constant_ptr           old_constant,')
    t = open(tree + '/src/il.c', encoding='latin-1').read()
    t, n = re.subn(r'^static a_constant_ptr i_copy_constant_full\(', '[[deprecated("KWF_i_copy_constant_full")]] static a_constant_ptr i_copy_constant_full(', t, count=1, flags=re.M)
    assert n == 1
    open(tree + '/src/il.c', 'w', encoding='latin-1').write(t)
# second level: functions that copy a constant or an operand out of a parameter; their callers are named too
import glob
files = sorted(glob.glob(tree + '/src/*.h')) + sorted(glob.glob(tree + '/src/*.c'))
for name in sys.argv[2:]:
    pat = re.compile(r'^(?:(?:extern|static|inline)\s+)*[A-Za-z_][\w \t]*[\*\s]+\*?%s\(' % re.escape(name), re.M)
    done = []
    for p in files:
        t = open(p, encoding='latin-1').read()
        m = pat.search(t)
        if m and 'return ' not in m.group(0):
            t = t[:m.start()] + '[[deprecated("KWG_%s")]] ' % name + t[m.start():]
            open(p, 'w', encoding='latin-1').write(t)
            done.append(p.rsplit('/', 1)[1])
            break
    if not done:
        sys.exit('no declaration of ' + name)
    print(name, done)
print('patched')
