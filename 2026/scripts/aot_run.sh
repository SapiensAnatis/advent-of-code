#!/usr/bin/env bash

set -euo pipefail
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
dotnet publish "$root/Runner" -c Release -o "$root/aot.out" --nologo -v quiet
exec "$root/aot.out/Runner" "$@"
