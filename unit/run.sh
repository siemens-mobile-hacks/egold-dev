#!/bin/bash
set -eu

root="$(cd "$(dirname "$0")/.." && pwd)"
name="${1:?Usage: unit/run.sh TEST [boot options]}"
shift
loader=ramloader
if [[ $name == wdt-internal ]]; then
	loader=ramloader-watchdog
fi
cmake -S "$root" -B "$root/build" >&2
cmake --build "$root/build" --target ramloader "$loader" "$name" >&2
exec "$root/boot.sh" --test --loader "$root/build/loaders/$loader.bin" "$@" "$root/build/unit/$name.bin"
