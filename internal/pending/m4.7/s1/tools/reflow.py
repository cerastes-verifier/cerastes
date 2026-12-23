"""reflow.py <file>: wrap prose and list paragraphs of a record at 119 columns; tables, headings and blanks stay."""
import re, sys, textwrap
p = sys.argv[1]
out, para = [], []
def flush():
    global para
    if not para:
        return
    first = para[0]
    m = re.match(r'^(\s*)((?:[-*]|\d+\.)\s+)?', first)
    ind, mark = m.group(1), m.group(2) or ''
    text = ' '.join([first[m.end():].strip()] + [l.strip() for l in para[1:]])
    if len(para) == 1 and len(first) <= 119:
        out.append(first)
    else:
        hang = ' ' * len(ind + mark)
        if not mark and len(para) > 1:
            hang = re.match(r'^\s*', para[1]).group(0)
        out.extend(textwrap.wrap(text, 119, initial_indent=ind + mark, subsequent_indent=hang, break_long_words=False, break_on_hyphens=False))
    para = []
for l in open(p).read().split('\n'):
    if not l.strip() or l.startswith('#') or l.lstrip().startswith('|'):
        flush(); out.append(l); continue
    if re.match(r'^\s*([-*]\s|\d+\.\s\S)', l) and not (para and re.match(r'^\s*\d+\.\s', l) and len(l) - len(l.lstrip()) > 3):
        flush()
    para.append(l)
flush()
open(p, 'w').write('\n'.join(out))
