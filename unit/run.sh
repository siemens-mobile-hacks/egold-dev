#!/bin/bash
set -eu

root="$(cd "$(dirname "$0")/.." && pwd)"
name="${1:?Usage: unit/run.sh TEST [boot options]}"
shift
loader=ramloader
case "$name" in
	dsp-chip-reset|wdt-internal|wdt-reset|trace|cpu-protected)
		loader=ramloader-watchdog
		;;
esac
cmake -S "$root" -B "$root/build" >&2
cmake --build "$root/build" --target ramloader "$loader" "$name" >&2
exec "$root/boot.sh" --test --loader "$root/build/loaders/$loader.bin" "$@" "$root/build/unit/$name.bin"
