#!/bin/bash
set -eu

root="$(cd "$(dirname "$0")/.." && pwd)"
name="${1:?Usage: unit/run.sh TEST [boot options]}"
shift
cmake -S "$root" -B "$root/build" >&2
cmake --build "$root/build" --target "$name" >&2
exec "$root/boot.sh" "$@" "$root/build/unit/$name.bin"
