#!/usr/bin/env python3
"""The rule of record 0074 item 18, the session 11 paragraphs (parts (1) to (4)), written from the record's text, plus the
existing refusals of the scan (unterminated literal, unterminated raw string, a quote after a number that holds `$`, a
byte from 0x80 or a UCN, `__has_include`/`__has_embed`/`#embed`).  Strings are latin-1 decodings of the bytes.
check(bytes, cpp) -> None (accepted) or (part, line).  Every part is applied in every reading (their union)."""
import re, sys

BLANK = ' \t\r\f\v'
INC = ('include', 'include_next', 'import', 'embed')
# name: (digit separator, header names, raw line for warning/error/pragma mark)
READINGS = {'edg-live': (True, 'first-noesc', False), 'edg-skip': (False, 'none', False), 'gcc': (True, 'all', False),
            'clang-live': (True, 'first-clang', True), 'clang-skip': (True, 'none', False)}
UCN = re.compile(r'\\u[0-9a-fA-F]{4}|\\U[0-9a-fA-F]{8}')
RAWPREFIX = re.compile(r'(?:LR|uR|UR|u8R|R)"')
DELIM = re.compile(r'[^ \t\f\v()\\\n"]{0,16}\(')

def splice(t):
    """(spliced text, raw offset of each kept char, physical line of each kept char)"""
    s, raw, line = [], [], []
    i, ln = (3 if t.startswith('\xef\xbb\xbf') else 0), 1
    n = len(t)
    rx = re.compile(r'\\[ \t\f\v\r]*\n')
    while i < n:
        if t[i] == '\\':
            m = rx.match(t, i)
            if m:
                ln += 1; i = m.end(); continue
        s.append(t[i]); raw.append(i); line.append(ln)
        if t[i] == '\n': ln += 1
        i += 1
    return ''.join(s), raw, line

def idstart(c): return c.isascii() and (c.isalpha() or c in '_$') or ord(c) >= 0x80
def idchar(c): return idstart(c) or ('0' <= c <= '9')

def part4a(s, a, b, line, info):
    """a maximal token of identifier characters is s[a:b] (latin-1 decoded bytes): no UCN, valid UTF-8, table characters"""
    run = s[a:b]
    if UCN.search(run):
        info.append(('(4a) a universal character name', line[a])); return
    if run.isascii(): return
    try: u = run.encode('latin-1').decode('utf-8')
    except UnicodeDecodeError:
        info.append(('(4a) invalid UTF-8', line[a])); return
    for ch in u:
        o = ord(ch)
        if o >= 0x80 and not (0xC0 <= o <= 0x24F and o not in (0xD7, 0xF7)):
            info.append(('(4a) a character outside ASCII that is not of a name for all three', line[a])); return

def read(t, sp, cpp, name, info):
    """the state at each newline of the spliced text; info collects the refusals this reading sees"""
    sep, hdr, rawline = READINGS[name] if name in READINGS else (True, 'first-clang', False)
    s, raw, line = sp
    n = len(s)
    states = []          # (physical line, state)
    i = 0
    line_start, after_hash, directive, first, pragma_first = True, False, None, False, False
    objlike = None
    def eol(p):
        e = s.find('\n', p)
        return n if e < 0 else e
    def literal(p, q, noesc=False):
        j = p + 1
        while j < n and s[j] != '\n':
            if s[j] == '\\' and not noesc and j + 1 < n and s[j + 1] != '\n': j += 2; continue
            if s[j] == q: return j + 1, True
            j += 1
        return j, False
    def after_quote(e, at):
        if cpp and RAWPREFIX.match(s, e):
            info.append(('(4b) a raw string prefix right after a closing quote', line[at]))
    while i < n:
        c = s[i]
        if c == '\n':
            states.append((line[i], 'code'))
            line_start, after_hash, directive, first, pragma_first = True, False, None, False, False
            i += 1; continue
        if c in BLANK or c == '\0': i += 1; continue
        if s.startswith('/*', i):
            e = s.find('*/', i + 2)
            stop = n if e < 0 else e
            for k in range(i + 2, stop):
                if s[k] == '\n': states.append((line[k], 'block'))
            i = n if e < 0 else e + 2; continue
        if s.startswith('//', i): i = eol(i); continue
        was_ls, was_ah, was_first, was_pf = line_start, after_hash, first, pragma_first
        line_start = after_hash = first = pragma_first = False
        inc = directive in INC
        if inc and c == '<' and (hdr == 'all' or (hdr in ('first-noesc', 'first-clang') and was_first)):
            e = s.find('>', i + 1, eol(i))
            if e >= 0: i = e + 1; continue
        if inc and c == '"' and (hdr == 'all' or (hdr in ('first-noesc', 'first-clang') and was_first)):
            noesc = hdr != 'first-clang'
            e, ok = literal(i, '"', noesc)
            body = s[i + 1:e - 1] if ok else s[i + 1:e]
            if '\\' in body and name != 'scan': info.append(('(2) backslash in a quoted header name', line[i]))
            if not ok: info.append(('unterminated literal', line[i]))
            if ok: after_quote(e, i)
            i = e; continue
        if c == '\\' and (s.startswith('u{', i + 1) or s.startswith('N{', i + 1) or UCN.match(s, i)):
            info.append(('(4a) a universal character name', line[i]))
        if c == '#' or s.startswith('%:', i):
            L = 1 if c == '#' else 2
            if s.startswith('##', i) or s.startswith('%:%:', i): i += 2 * L; continue
            if not was_ls and (directive in ('if', 'elif') or (directive == 'define' and objlike)):
                info.append(('(6) a `#` token on a #if or #elif line, or in an object-like macro', line[i]))
            after_hash = was_ls
            i += L; continue
        if c.isascii() and c.isdigit() or (c == '.' and i + 1 < n and s[i + 1].isascii() and s[i + 1].isdigit()):
            j = i + 1; exotic = False
            while j < n:
                d = s[j]
                m = UCN.match(s, j)
                if idchar(d) or d == '.':
                    exotic = exotic or d == '$' or ord(d) >= 0x80
                    j += 1
                elif m:
                    exotic = True
                    j = m.end()
                else:
                    if d in '+-' and s[j - 1] in 'eEpP': j += 1
                    elif d == "'":
                        if exotic:
                            info.append(('a quote after a number that holds $, a high byte or a UCN', line[j]))
                        if sep and j + 1 < n and s[j + 1].isascii() and (s[j + 1].isalnum() or s[j + 1] == '_'): j += 1
                        else: break
                    else: break
            part4a(s, i, j, line, info)
            i = j; continue
        m = UCN.match(s, i)
        if idstart(c) or m:
            start = i; word = ''
            while i < n:
                m = UCN.match(s, i)
                if idchar(s[i]): word += s[i]; i += 1
                elif m:
                    v = int(m.group()[2:], 16); word += chr(v) if v < 0x80 else m.group(); i = m.end()
                else: break
            part4a(s, start, i, line, info)
            if i < n and s[i] == '"' and cpp and word in ('R', 'LR', 'uR', 'UR', 'u8R') and not (was_ah and directive is None):
                mm = DELIM.match(s, i + 1)
                if mm:
                    closing = ')' + mm.group()[:-1] + '"'
                    frm = raw[mm.end() - 1] + 1
                    found = t.find(closing, frm)
                    if found < 0:
                        info.append(('unterminated raw string', line[start]))
                        for k in range(mm.end(), n):
                            if s[k] == '\n': states.append((line[k], 'raw ' + closing))
                        i = n; continue
                    end_raw = found + len(closing)
                    k = mm.end()
                    while k < n and raw[k] < end_raw:
                        if s[k] == '\n': states.append((line[k], 'raw ' + closing))
                        k += 1
                    after_quote(k, start)
                    i = k; continue
                else:
                    info.append(('(4c) a raw string prefix with no delimiter and `(`', line[start]))
            if was_ah and directive is None:
                directive = word
                objlike = None
                if cpp and word in ('elifdef', 'elifndef'):
                    info.append(('(6) #elifdef or #elifndef in C++', line[start]))
                if directive == 'embed': info.append(('#embed', line[start]))
                first = True
                if rawline and directive in ('warning', 'error'): i = eol(i)
                pragma_first = directive == 'pragma'
                continue
            if rawline and was_pf and word == 'mark': i = eol(i); continue
            if directive == 'define' and objlike is None: objlike = not s.startswith('(', i)
            if word in ('__has_include', '__has_include_next', '__has_embed'): info.append((word, line[start]))
            continue
        if c in '"\'':
            # GCC lexes every literal of an include-family line without escapes (angled_headers)
            e, ok = literal(i, c, inc and hdr == 'all')
            if not ok: info.append(('unterminated literal', line[i]))
            else: after_quote(e, i)
            i = e; continue
        i += 1
    return states

def part3(t, nul=True):
    r = []
    for k, c in enumerate(t):
        if c == '\r' and not t.startswith('\n', k + 1): r.append(('(3) lone carriage return', t.count('\n', 0, k) + 1))
        if c == '\0' and nul: r.append(('(3) null character', t.count('\n', 0, k) + 1))
    return r

def check(data, cpp):
    t = data.decode('latin-1')
    refusals = part3(t)
    sp = splice(t)
    res = {}
    for name in READINGS:
        info = []
        res[name] = read(t, sp, cpp, name, info)
        refusals += [x for x in info if x[0].startswith('(') or x[0].startswith('a quote after')]
    info = []
    read(t, sp, cpp, 'scan', info)     # the existing scan: digit separators, `<` header names, literals, tokens
    refusals += info
    names = list(READINGS)
    for idx in range(max(len(v) for v in res.values())):
        col = [res[x][idx] if idx < len(res[x]) else None for x in names]
        if any(c != col[0] for c in col):
            refusals.append(('(1) a line end read in two ways: ' + ' '.join('%s=%s' % (nm, c and c[1]) for nm, c in zip(names, col)),
                             min(c[0] for c in col if c))); break
    if not refusals: return None
    return sorted(set(refusals), key=lambda x: x[1])[0]

def check_body(body, cpp, objectlike=True):
    """a macro's replacement text (a -D body): parts (4), (6) and part (3)'s carriage return, and the existing refusals"""
    t = body.decode('latin-1') if isinstance(body, bytes) else body
    r = part3(t, nul=False)
    if objectlike:
        info = []
        read('#define D ' + t, splice('#define D ' + t), cpp, 'scan', info)
        r += [x for x in info if x[0].startswith('(6)')]
    sp = splice(t)
    for name in ('scan', 'edg-skip'):
        info = []
        read(t, sp, cpp, name, info)
        r += [x for x in info if x[0].startswith('(4') or x[0].startswith('a quote after') or x[0].startswith('unterminated')]
    return sorted(set(r), key=lambda x: x[1])[0] if r else None

if __name__ == '__main__':
    for f in sys.argv[1:]:
        r = check(open(f, 'rb').read(), f.endswith(('.cpp', '.hpp', '.cc')))
        print(f, 'accepted' if r is None else 'refused %s line %d' % r)
