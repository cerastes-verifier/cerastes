#!/usr/bin/env bash
# rec.sh <log>: one line a second, synced every line: time, package temperature, highest and mean clock, load, free memory
o=$1; z=$(grep -l x86_pkg_temp /sys/class/thermal/thermal_zone*/type | head -1); z=${z%type}temp
echo "start $(date -u +%FT%TZ) boot $(cat /proc/sys/kernel/random/boot_id)" >> $o
while :; do
  read -r m a < <(cat /sys/devices/system/cpu/cpu*/cpufreq/scaling_cur_freq | awk '{s+=$1; if ($1>m) m=$1} END {printf "%d %d", m/1000, s/NR/1000}')
  echo "$(date -u +%T) t=$(( $(cat $z)/1000 )) max=$m mean=$a load=$(cut -d' ' -f1 /proc/loadavg) avail=$(awk '/MemAvailable/ {print int($2/1024)}' /proc/meminfo)" >> $o; sync -d $o; sleep 1
done
