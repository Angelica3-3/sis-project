#!/usr/bin/env bash
# start.sh - starts the Student Information System (skeleton)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "[start] FAILED with exit code $code" >&2
  fi
}
trap cleanup EXIT

load_env() {
  local env_file="$PROJECT_ROOT/.env"
  if [ ! -f "$env_file" ]; then
    echo "[start] .env not found, creating it from .env.example"
    cp "$PROJECT_ROOT/.env.example" "$env_file"
  fi
  set -a
  # shellcheck source=/dev/null
  source "$env_file"
  set +a
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[start] docker is not installed" >&2
    exit 1
  }
  load_env
  echo "[start] network=$NETWORK_NAME volume=$VOLUME_NAME db=$DB_CONTAINER"
  echo "[start] skeleton OK (orchestration comes in a later PR)"
}

main "$@"
