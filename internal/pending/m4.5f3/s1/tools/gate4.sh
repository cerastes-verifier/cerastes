#!/usr/bin/env bash
# Gate 4 (advisor, before Commit 1): the final regeneration with frozen/a2 once tests and lint are final, both lint
# commands as check.sh runs them, the token corpus test.
set -u
cd /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3
. build/env.sh
F=build/m4.5f3/s1/final4
B=build/m4.5f3/s1/frozen/a4
date -u
python3 scripts/regen_vpr.py --out $F/vpr --cerastes $B/cerastes -j 6; echo "regen exit $?"
python3 scripts/vprdiff.py build/m4.5f3/s1/base/vpr $F/vpr 2>&1 | tail -5; echo "vprdiff exit $?"
mkdir -p $F/selftest && $B/cerastes-vir-selftest $F/selftest | tail -2; echo "selftest exit $?"
date -u
python3 scripts/lint_viper.py $F/vpr 2>&1 | tail -5; echo "lint vpr exit ${PIPESTATUS[0]}"
date -u
python3 scripts/lint_viper.py $F/selftest/*.vpr 2>&1 | tail -5; echo "lint selftest exit ${PIPESTATUS[0]}"
date -u
CERASTES_TOKEN_CORPUS=$F/vpr:$F/selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table 2>&1 | tail -4; echo "token corpus exit ${PIPESTATUS[0]}"
date -u
