#!/bin/bash
# cc.sh <file> <compiler and flags>
f=$1; c=$2; shift 2; D=$(dirname $0); n=$(basename $f); x=$(mktemp -p $D/cmpx XXXXXX)
if $c -std=c++20 "$@" -I $D/../b2-wt/include $f -o $x 2>$x.err; then $x; rc=$?; echo "$n [$c $*] compiles, exit $rc"; else echo "$n [$c $*] refused: $(grep -m1 error $x.err | sed 's/.*error/error/' | cut -c1-110)"; fi; rm -f $x $x.err
