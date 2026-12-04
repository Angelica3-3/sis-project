#!/usr/bin/env bash
# stop.sh - removes containers and network (the data volume is kept)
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

remove_container() {
  if docker ps -a --format '{{.Names}}' | grep -qx "$1"; then
    docker rm -f "$1" > /dev/null
    echo "[stop] removed container $1"
  else
    echo "[stop] container $1 not present"
  fi
}

remove_network() {
  if docker network inspect "$NETWORK_NAME" > /dev/null 2>&1; then
    docker network rm "$NETWORK_NAME" > /dev/null
    echo "[stop] removed network $NETWORK_NAME"
  else
    echo "[stop] network $NETWORK_NAME not present"
  fi
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[stop] docker is not installed" >&2
    exit 1
  }
  load_env
  remove_container "$APP_CONTAINER"
  remove_container "$DB_CONTAINER"
  remove_network
  echo "[stop] done (volume $VOLUME_NAME kept, use reset.sh to delete data)"
}

main "$@"
