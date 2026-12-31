"""stamp.py: copies stdin to stdout line by line; a stage line of check.sh (`==== name`) gets the time (UTC) at its end."""
import datetime
import sys


def now():
    return datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M:%S')


for line in sys.stdin:
    if line.startswith('==== '):
        line = line.rstrip('\n') + '  [' + now() + ']\n'
    sys.stdout.write(line)
    sys.stdout.flush()
print('END [' + now() + ']')
