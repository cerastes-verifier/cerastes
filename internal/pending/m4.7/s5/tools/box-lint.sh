#!/usr/bin/env bash
# box-lint.sh (runs on the box): the two later stages that read the tests' Viper, over a regenerated corpus (box-rest.sh ran a single test first, and that emptied build/vpr)
cd ~/cerastes-m4.7/base || exit 1
docker exec -e CERASTES_JOBS=48 m4.7-s5-check bash -c 'cd /work/cerastes; set -eo pipefail; rm -rf build/m47s5-vpr
python3 scripts/regen_vpr.py --out build/m47s5-vpr | tail -3
echo "viper files: $(find build/m47s5-vpr -name "*.vpr" | wc -l)"
echo "== viper lint"; python3 scripts/lint_viper.py build/m47s5-vpr | tail -15
echo "== token table"; CERASTES_TOKEN_CORPUS=build/m47s5-vpr:build/vir-selftest python3 scripts/test_viper_tokens.py AllowListTests.test_the_corpus_of_the_table 2>&1
echo "== the single test, kept by its real run, against the regeneration"; for f in $(cd build/vpr && find tests -name "*.vpr"); do cmp build/vpr/$f build/m47s5-vpr/$f && echo same $f; done'
echo "exit ${PIPESTATUS[0]}"; date -u
