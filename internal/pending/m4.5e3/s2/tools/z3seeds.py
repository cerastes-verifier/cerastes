"""seeds.py <z3> <log> <first> <end> <cap-seconds>: replays one SMT log of Silicon over z3 seeds, one line a seed:
  seed status claims=<answers> errors=<n> wall=<s> cpu=<s> load=<1-minute>
status: ok (z3 ended with 0), EXIT<n>, KILLED-SIG<n> (ended by a signal that is not ours), TIMEOUT (our cap).
claims: the answers to the queries that refute the claim (the check-sat after `(assert (not (= <the byte> 100)))`, on one line or several), in
order; `-` when none was answered.  A run is complete only if it is `ok` with every claim answered."""
import os, re, resource, signal, subprocess, sys

z3, log, first, end, cap = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), float(sys.argv[5])
lines = open(log).read().split('\n')
text, claims, pending, expr, depth = [], 0, False, [], 0
for l in lines:
    text.append(l)
    if expr or l.startswith('(assert '):
        # a whole assertion, over as many lines as it has: the claim's negation ends in the literal 'd' (100)
        expr.append(l.strip())
        depth += l.count('(') - l.count(')')
        if depth <= 0:
            if re.match(r'\(assert \(not \(= .* 100\)\)\)$', ' '.join(expr), re.S):
                pending = True
            expr, depth = [], 0
    elif pending and l == '(check-sat)':
        text.append('(echo "@claim")')
        claims += 1
        pending = False
assert claims, 'no claim query in the log'
src = '\n'.join(text)
for seed in range(first, end):
    pre = '(set-option :smt.random_seed %d)\n(set-option :sat.random_seed %d)\n' % (seed, seed)
    before = resource.getrusage(resource.RUSAGE_CHILDREN)
    t = os.times().elapsed
    try:
        r = subprocess.run([z3, '-smt2', '-in', '-memory:4000'], input=pre + src, capture_output=True, text=True,
                           timeout=cap)
        rc, out = r.returncode, r.stdout
        status = 'ok' if rc == 0 else ('KILLED-SIG%d' % -rc if rc < 0 else 'EXIT%d' % rc)
    except subprocess.TimeoutExpired as e:
        out = e.stdout.decode() if isinstance(e.stdout, bytes) else (e.stdout or '')
        status = 'TIMEOUT'
    wall = os.times().elapsed - t
    after = resource.getrusage(resource.RUSAGE_CHILDREN)
    cpu = after.ru_utime + after.ru_stime - before.ru_utime - before.ru_stime
    got, last = [], None
    for o in out.split('\n'):
        if o == '@claim':
            got.append(last)
        elif o != 'success':
            last = o
    print('%d %s claims=%s/%d:%s errors=%d wall=%.1f cpu=%.1f load=%s' % (
        seed, status, len(got), claims, ','.join(got) or '-', out.count('(error'), wall, cpu,
        open('/proc/loadavg').read().split()[0]), flush=True)
