#!/usr/bin/env bash

set -euo pipefail

aot=false
args=()
root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

for arg in "$@"; do
  if [[ "$arg" == "--aot" ]]; then
    aot=true
  else
    args+=("$arg")
  fi
done

export MSBUILDTERMINALLOGGER=on

if $aot; then
  dotnet publish "$root/Runner" -c Release -o "$root/aot.out"
  exec "$root/aot.out/Runner" "${args[@]}"
else
  dotnet build "$root/Runner" # Explicit build step for better output on failure
  exec dotnet run --project "$root/Runner" --no-build -- "${args[@]}"
fi
