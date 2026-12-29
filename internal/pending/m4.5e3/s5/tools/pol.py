def top(s, op):
    depth, out, i = 0, [], 0
    while i < len(s):
        c = s[i]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        elif depth == 0 and s.startswith(op, i):
            out.append(i)
            i += len(op)
            continue
        i += 1
    return out


def closes(s):
    depth = 0
    for i, c in enumerate(s):
        depth += c == '('
        depth -= c == ')'
        if depth == 0:
            return i
    return -1


def pol(s, a, b, p):
    """polarity of position p of the whole string within s[a:b]"""
    while a < b and s[a] == ' ':
        a += 1
    while b > a and s[b - 1] == ' ':
        b -= 1
    t = s[a:b]
    if t.startswith('(') and closes(t) == len(t) - 1:
        return pol(s, a + 1, b - 1, p)
    m = re.match(r'(forall|exists) [^:]+:: ', t)
    if m:
        j = a + m.end()
        while s[j] == '{':
            depth = 0
            for k in range(j, b):
                depth += s[k] == '{'
                depth -= s[k] == '}'
                if depth == 0:
                    break
            j = k + 1
            while s[j] == ' ':
                j += 1
        return pol(s, j, b, p)
    arr = [i for i in top(t, '==>')]
    if arr:
        i = a + arr[0]
        return -pol(s, a, i, p) if p < i else pol(s, i + 3, b, p)
    for op in ('||', '&&'):
        pos = top(t, op)
        if pos:
            cuts = [a] + [a + x for x in pos] + [b]
            for k in range(len(cuts) - 1):
                lo = cuts[k] + (2 if k else 0)
                if lo <= p < cuts[k + 1]:
                    return pol(s, lo, cuts[k + 1], p)
            return 0
    q = top(t, ' ? ')
    if q:
        if t[q[0]:].replace(' ', '') == '?1:0':
            return pol(s, a, a + q[0], p)
        col = top(t, ' : ')
        if col and p > a + q[0]:
            i = a + col[-1]
            return pol(s, a + q[0] + 3, i, p) if p < i else pol(s, i + 3, b, p)
        return 0
    for suffix, sign in ((' != 0', 1), (' == 0', -1)):
        if t.endswith(suffix) and t.startswith('(') and closes(t) == len(t) - len(suffix) - 1:
            return sign * pol(s, a, b - len(suffix), p)
    if t.startswith('!(') and closes(t[1:]) == len(t) - 2:
        return -pol(s, a + 1, b, p)
    return 1


