#!/usr/bin/env bash
# boxwait.sh: returns when the joint check on the box has written its exit file, or its container is gone; a dropped connection is asked again.
# Read only.  Prints the exit status and end time (empty when the container went away without them).
B=(ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30 -i /home/matt/.ssh/id_rsa matt@clang4.cpp.al)
# the remote shell expands the single-quoted command
# shellcheck disable=SC2016
until "${B[@]}" 'test -e cerastes-e1f/base/build/joint-check.exit || test "$(docker inspect -f "{{.State.Running}}" e1f-check 2>/dev/null)" != true'; do
    sleep 120
done
"${B[@]}" 'cat cerastes-e1f/base/build/joint-check.exit 2>/dev/null || echo "no exit file: the container is not running"'
