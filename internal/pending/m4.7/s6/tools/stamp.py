"""stamp.py: copies stdin to stdout line by line; a stage line of check.sh (`==== name`) gets the time (UTC) at its end."""
import sys, datetime
for l in sys.stdin:
    if l.startswith('==== '): l = l.rstrip('\n') + '  [' + datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M:%S') + ']\n'
    sys.stdout.write(l); sys.stdout.flush()
print('END [' + datetime.datetime.now(datetime.timezone.utc).strftime('%H:%M:%S') + ']')
