"""Which check rows are the count's own reads: a binder-free row (no `forall`) about a read, on a quantifier's source line or a contract's."""
import re
READISH = re.compile(r'reads _|may be read|dereferences|adds to|forms _|overflow|conversion|divisor|before it is given|which reads')


def own(lane, case, p, n):
    if 'forall ' in case.lines[n - 1]:
        return False
    src = p.read_text().split('\n')
    _cat, msg, cline = lane.message(case, n)
    if not READISH.search(msg) or msg.startswith('returns'):
        return False
    return 'cerastes_forall(' in src[cline - 1] or 'the contract of' in msg or 'which reads _' in msg
