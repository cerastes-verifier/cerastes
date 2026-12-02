cd /work/cerastes
t() { local n="$1"; shift; local s=$(date +%s); "$@" > build/e1e2f-pf/$n.log 2>&1; local rc=$?; echo "$n rc=$rc $(( $(date +%s) - s ))s: $(tail -1 build/e1e2f-pf/$n.log | cut -c1-140)"; }
mkdir -p build/e1e2f-pf
git rev-parse --short HEAD; echo status=[$(git status --short | wc -l)]; date -u; uptime
t bash_n bash -c 'for s in scripts/*.sh; do bash -n "$s"; done'
t shellcheck shellcheck scripts/*.sh
t format scripts/format.sh --check
t pycompile python3 -m py_compile scripts/*.py
t boxlane bash scripts/box_lane.sh --self-test
t vircount bash -c 'rm -rf build/e1e2f-pf/vir; mkdir -p build/e1e2f-pf/vir; vir_out="$(build/cerastes-vir-selftest build/e1e2f-pf/vir)"; printf "%s\n" "$vir_out" | tail -1; vir_cases="$(printf "%s\n" "$vir_out" | sed -n "s/^cerastes-vir-selftest: \([0-9][0-9]*\) lowering cases written to .*, 0 problems$/\1/p")"; echo "stated=$vir_cases min=$(sed -n "s/^VIR_CASES_MIN=//p" scripts/check.sh)"; [[ "$vir_cases" =~ ^[0-9]+$ ]] && (( vir_cases >= $(sed -n "s/^VIR_CASES_MIN=//p" scripts/check.sh) )) && echo VIR-COUNT-OK'
t edgcfg scripts/check_edg_config.sh
t edgopt scripts/check_edg_options.sh
t vlibchdr scripts/check_vlibc_headers.sh
t walker python3 scripts/walker_oracle.py
echo; git status --short | wc -l
