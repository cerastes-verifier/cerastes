#!/bin/bash
# usage (in the lane, cwd /work/cerastes): shardlint.sh <lint script> <outfile> <dir> [<dir> ...]
# lints every *.vpr under the directories in batches of 60 files with xargs -P 32; the output is the sorted problem lines
# (path:line: message), the batches' summary lines dropped; prints the number of files and of problem lines.
lint=$1; out=$2; shift 2
tmp=$(mktemp -d)
find "$@" -name '*.vpr' | sort > $tmp/files
nfiles=$(wc -l < $tmp/files)
export lint tmp
cat $tmp/files | xargs -P 32 -n 60 bash -c 'python3 -B $lint "$@" > $(mktemp -p $tmp out.XXXXXX) 2>&1' _
cat $tmp/out.* | grep -v '^lint_viper:' | sort > $out
echo "files $nfiles; problem lines $(wc -l < $out)"
rm -rf $tmp
