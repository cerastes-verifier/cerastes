# Generator of the fork's //type:fn tests for the clean ghost series.  Each case's code marks its error line with
# "// E:<regex>" (the diagnostic expected at that line) and may mark a note, warning or remark line with
# "// N:<kind>:<regex>"; the line numbers of the marks become the anchors of the test's match_regex.  When every case has
# exactly one error, a second regex requires that count ("1 error detected").  A file whose cases have no error
# is an accepting test: its regex requires that the output has no "error".
import re
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork/tests/tests/changes/'
def build(name, ext, opts, cases, remark, intro, extra_header=(), quiet=False):
    hdr = ['//type:fn', '//options_all:' + opts, '//remark:' + remark, '//require:INCLUDE_EDG_TEST_ATTRIBUTES 1']
    hdr += list(extra_header)
    hdr += ['//cases:%d' % len(cases), 'MATCH', '// 12/10/26  [GH #?]', '//'] + intro + ['']
    body = []
    for i, (comment, code) in enumerate(cases, 1):
        body.append(('#if' if i == 1 else '#elif') + ' TEST_NUMBER == %d' % i)
        body.append('// ' + comment)
        body.extend(code.split('\n'))
    nerr = []
    for l in body:
        if l.startswith('#if TEST_NUMBER') or l.startswith('#elif TEST_NUMBER'):
            nerr.append(0)
        if re.search(r'// E:', l):
            nerr[-1] += 1
    has_alts = any(re.search(r'// [EN]:', l) for l in body)
    count_line = has_alts and all(x == 1 for x in nerr)
    alts = []
    nerr = []
    clean = []
    lineno = len(hdr) + (1 if count_line else 0)
    for l in body:
        lineno += 1
        if l.startswith('#if TEST_NUMBER') or l.startswith('#elif TEST_NUMBER'):
            nerr.append(0)
        m = re.search(r'// E:(.*)$', l)
        if m:
            alts.append('line %d: error:\\s+%s' % (lineno, m.group(1).strip()))
            nerr[-1] += 1
        m = re.search(r'// N:(\w+):(.*)$', l)
        if m:
            alts.append('line %d:\\s+%s:\\s+%s' % (lineno, m.group(1), m.group(2).strip()))
        clean.append(re.sub(r'\s*// [EN]:.*$', '', l))
    clean.append('#endif')
    if not alts:
        match = '//match_regex:\\A(?![\\s\\S]*(error|warning))' if quiet else '//match_regex:\\A(?![\\s\\S]*error)'
    else:
        match = '//match_regex:(' + '|'.join(alts) + ')'
        if count_line:
            match += '\n//match_regex:^1 error detected in the compilation'
    text = '\n'.join(hdr).replace('MATCH', match) + '\n' + '\n'.join(clean) + '\n'
    open(F + name + ext, 'w').write(text)
    print(name + ext, len(cases), 'cases', nerr)
