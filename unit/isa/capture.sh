#!/usr/bin/env bash
# Usage: capture.sh CORPUS DEVICE
# Runs the corpus on the phone twice and stores the results when both runs agree.
set -euo pipefail

if (($# != 2)); then
	echo "Usage: $0 CORPUS DEVICE" >&2
	exit 2
fi
corpus=$1
device=$2
isa_dir=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
project_dir=$isa_dir/../..
logs=$(mktemp -d)
trap 'rm -r "$logs"; cmake -S "$project_dir" -B "$project_dir/build" -DISA_CAPTURE=OFF >/dev/null' EXIT

cmake -S "$project_dir" -B "$project_dir/build" -DISA_CAPTURE=ON >/dev/null
for run in 1 2; do
	"$isa_dir/../run.sh" "isa-$corpus" -d "$device" > "$logs/$run.log" 2>&1 || {
		tail -n 20 "$logs/$run.log" >&2
		exit 1
	}
	echo "Run $run: $(grep -ac '^# ISACASE' "$logs/$run.log") cases"
done
"$isa_dir/import_golden.pl" "$isa_dir/golden/$corpus.inc" "$logs/1.log" "$logs/2.log"
