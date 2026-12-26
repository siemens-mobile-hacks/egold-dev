#!/bin/bash
set -eu

root="$(cd "$(dirname "$0")/.." && pwd)"
name="${1:?Usage: unit/run.sh TEST [boot options]}"
shift
cmake -S "$root" -B "$root/build" >&2
cmake --build "$root/build" --target ramloader "$name" >&2
exec "$root/boot.sh" --test "$@" "$root/build/unit/$name.bin"
