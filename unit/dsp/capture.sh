#!/usr/bin/env bash
# Usage: capture.sh DEVICE
# Runs the instruction test on the phone twice and stores the results when both runs agree.
set -euo pipefail

if (($# != 1)); then
	echo "Usage: $0 DEVICE" >&2
	exit 2
fi
dsp_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
project_dir=$dsp_dir/../..
logs=$(mktemp -d)
trap 'rm -r "$logs"; cmake -S "$project_dir" -B "$project_dir/build" -DDSP_CAPTURE=OFF >/dev/null' EXIT

cmake -S "$project_dir" -B "$project_dir/build" -DDSP_CAPTURE=ON >/dev/null
for run in 1 2; do
	"$dsp_dir/../run.sh" dsp-instructions -d "$1" > "$logs/$run.log" 2>&1 || {
		tail -n 20 "$logs/$run.log" >&2
		exit 1
	}
	grep -a '^# DSPCASE' "$logs/$run.log" > "$logs/$run.cases"
	echo "Run $run: $(wc -l < "$logs/$run.cases") cases"
done
cmp "$logs/1.cases" "$logs/2.cases"
perl -lane 'BEGIN { binmode STDOUT; $\ = undef } print pack "v*", map { hex } @F[3 .. $#F]' "$logs/1.cases" \
	> "$dsp_dir/instructions-golden.bin"
