# Parses attack.py logs into records. Usage: table.py <log>...  -> JSON on stdout
import re, sys, json
recs = []
for log in sys.argv[1:]:
    cur = None
    for line in open(log, errors='replace'):
        line = line.rstrip('\n')
        m = re.match(r'^== (.*?)  \(files: (.*)\)$', line)
        if m:
            cur = {'path': m.group(1), 'files': m.group(2), 'verify': {}, 'native': {}, 'lint': {}, 'extra': [], 'summary': ''}
            recs.append(cur)
            continue
        if cur is None:
            continue
        m = re.match(r'^verify (c23|c\+\+20)\s*: (.*)$', line)
        if m:
            cur['verify'][m.group(1)] = m.group(2)
            continue
        m = re.match(r'^native (c\+\+|c)\s*: (.*)$', line)
        if m:
            cur['native'][m.group(1)] = m.group(2)
            continue
        m = re.match(r'^lint (c23|c\+\+20)\s*: (.*)$', line)
        if m:
            cur['lint'][m.group(1)] = m.group(2)
            continue
        if 'SUMMARY:' in line:
            cur['summary'] = line.split('SUMMARY:', 1)[1].strip()
            cur = None
            continue
        if line.startswith(('native ', 'contracts', 'leaks', '    !!!')):
            cur['extra'].append(line)
json.dump(recs, sys.stdout)
