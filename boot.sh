#!/bin/bash
set -eu

root="$(cd "$(dirname "$0")" && pwd)"
marker="$root/node_modules/.modules.yaml"
if [[ ! -f $marker || $root/pnpm-lock.yaml -nt $marker ]]; then
	pnpm --dir "$root" install --frozen-lockfile --prefer-offline >&2
fi
exec node "$root/host/src/boot.ts" "$@"
