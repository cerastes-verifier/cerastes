#!/usr/bin/env bash
# LW audit: two given lints' CLIs over every .vpr under a corpus (batches), set differences.  usage: bash cmp3.sh <lintA> <lintB> <corpus> <out prefix> [jobs]
export PYTHONDONTWRITEBYTECODE=1
A=$1; B=$2; c=$3; o=$4; j=${5:-24}
find $c -name '*.vpr' | sort > $o.files
xargs -a $o.files -n 40 -P $j python3 $A 2>&1 | grep -v '^lint_viper: ' | sort -u > $o.A
xargs -a $o.files -n 40 -P $j python3 $B 2>&1 | grep -v '^lint_viper: ' | sort -u > $o.B
echo "files $(wc -l < $o.files); A lines $(wc -l < $o.A); B lines $(wc -l < $o.B); B-not-A $(comm -13 $o.A $o.B | wc -l); A-not-B $(comm -23 $o.A $o.B | wc -l)"
comm -3 $o.A $o.B | head -5
