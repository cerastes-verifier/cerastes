# Generator of the fork's //type:fp tests (il_display) of the clean ghost series.
# build_fp(name, ext, opts, remark, intro, body, checks): body is a list of source lines; checks is a list of
#   ('entity', name, 'attr'|'none')                         the entity's source_corresp has (no) attributes
#   ('pos', name, needle_line_substring, token)             the entity's decl_position is the token's own (line seq, column)
#   ('stmt', line_substring, expr)                          an expression statement with that start/end position, with an attribute
#   ('regex', text)                                         a raw regex
# The line (seq) of a source line is its index in the file; the header has H lines.
import re
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork/tests/tests/changes/'
X = 'X+'
def build_fp(name, ext, opts, remark, intro, body, checks, require_extra=()):
    hdr = ['//type:fp', '//options_all:' + opts, '//remark:' + remark, '//require:INCLUDE_EDG_TEST_ATTRIBUTES 1',
           '//require:DO_IL_LOWERING 1'] + list(require_extra)
    nm = len(checks)
    first = len(hdr) + nm + 1   # first line number of the intro
    intro_lines = ['// 12/10/26  [GH #?]', '//'] + intro + ['']
    start = len(hdr) + nm + len(intro_lines)   # lines before the body
    def find(sub, tok):
        for i, l in enumerate(body):
            if sub in l:
                return start + i + 1, l.index(tok, l.index(sub)) + 1
        raise Exception('not found ' + sub)
    rx = []
    for ck in checks:
        if ck[0] == 'entity':
            _, n, k = ck
            if k == 'attr':
                rx.append(r'^  name:\s+file-scope id-name@%s: "%s"\n(  .+\n)*?  attributes:\s+file-scope attribute@%s\nnext:' % (X, n, X))
            else:
                rx.append(r'^  name:\s+(file|func)-scope id-name@%s: "%s"\n(  .+\n)*?  attributes:\s+NULL\nnext:' % (X, n))
        elif ck[0] == 'varattr':
            _, n = ck
            rx.append(r'^  name:\s+func-scope id-name@%s: "%s"\n(    .+\n|  .+\n)*?  attributes:\s+file-scope attribute@%s\nnext:' % (X, n, X))
        elif ck[0] == 'pos':
            _, n, sub, tok = ck
            seq, col = find(sub, tok)
            rx.append(r'^  name:\s+(file|func)-scope id-name@%s: "%s"\n  decl_position\.seq:\s+%d\n  decl_position\.column:\s+%d\n' % (X, n, seq, col))
        elif ck[0] == 'stmt':
            _, sub, t1 = ck
            seq, c1 = find(sub, t1)
            seq2, c2 = seq, c1 + len(t1)
            rx.append(r'^position\.seq:\s+%d\nposition\.column:\s+%d\nend_position\.seq:\s+%d\nend_position\.column:\s+%d\nnext:.*\nparent:.*\nattributes:\s+file-scope attribute@%s\nhas_associated_pragma:.*\nkind:\s+stmk_expr' % (seq, c1, seq2, c2, X))
        elif ck[0] == 'stmtdecl':
            _, sub, t1 = ck
            seq, c1 = find(sub, t1)
            seq2, c2 = seq, c1 + len(t1)
            rx.append(r'^position\.seq:\s+%d\nposition\.column:\s+%d\nend_position\.seq:\s+%d\nend_position\.column:\s+%d\nnext:.*\nparent:.*\nattributes:\s+NULL\n(has_associated_pragma:.*\n)?kind:\s+stmk_decl' % (seq, c1, seq2, c2))
        elif ck[0] == 'regex':
            rx.append(ck[1])
    assert len(rx) == nm, (len(rx), nm)
    lines = hdr + ['//match_regex:' + r for r in rx] + intro_lines + body
    open(F + name + ext, 'w').write('\n'.join(lines) + '\n')
    print(name + ext, nm, 'checks')
