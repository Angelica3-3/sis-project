#!/usr/bin/env bash
# reset.sh - removes containers, network AND the data volume (deletes all data)
# Usage: ./scripts/reset.sh [--yes]
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "[reset] FAILED with exit code $code" >&2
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

confirm() {
  # Only ask when run by a person at a terminal and --yes was not given
  if [ "${1:-}" = "--yes" ] || [ ! -t 0 ]; then
    return 0
  fi
  local answer
  read -r -p "This DELETES all student data (volume $VOLUME_NAME). Continue? [y/N] " answer
  case "$answer" in
    y | Y | yes | YES) return 0 ;;
    *) return 1 ;;
  esac
}

remove_volume() {
  if docker volume inspect "$VOLUME_NAME" > /dev/null 2>&1; then
    docker volume rm "$VOLUME_NAME" > /dev/null
    echo "[reset] removed volume $VOLUME_NAME"
  else
    echo "[reset] volume $VOLUME_NAME not present"
  fi
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[reset] docker is not installed" >&2
    exit 1
  }
  load_env
  if ! confirm "${1:-}"; then
    echo "[reset] aborted, nothing was deleted"
    exit 0
  fi
  "$SCRIPT_DIR/stop.sh"
  remove_volume
  echo "[reset] done, everything removed"
}

main "$@"
