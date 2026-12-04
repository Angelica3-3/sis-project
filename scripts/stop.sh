#!/usr/bin/env bash
# stop.sh - stops the Student Information System (skeleton)
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "[stop] FAILED with exit code $code" >&2
  fi
}
trap cleanup EXIT

load_env() {
  local env_file="$PROJECT_ROOT/.env"
  if [ ! -f "$env_file" ]; then
    env_file="$PROJECT_ROOT/.env.example"
  fi
  set -a
  # shellcheck source=/dev/null
  source "$env_file"
  set +a
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[stop] docker is not installed" >&2
    exit 1
  }
  load_env
  echo "[stop] would stop $APP_CONTAINER and $DB_CONTAINER, remove $NETWORK_NAME"
  echo "[stop] skeleton OK (real logic comes in a later PR)"
}

main "$@"
