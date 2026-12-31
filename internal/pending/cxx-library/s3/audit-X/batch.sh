#!/usr/bin/env bash
# batch.sh <gen.py>: runs every program of the generator, output to tmp/<gen>.out
A=$(dirname $(readlink -f $0)); g=$(basename $1 .py); : > $A/tmp/$g.out
for n in $(python3 $A/$g.py); do echo $A/p/$n.cpp; done | FAST=1 xargs -P ${J:-8} -n 1 $A/one.sh >> $A/tmp/$g.out 2>&1; echo done >> $A/tmp/$g.out
