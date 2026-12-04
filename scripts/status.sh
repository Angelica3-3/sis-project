#!/usr/bin/env bash
# status.sh - shows container, network and volume status
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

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
  load_env
  echo "== Containers =="
  docker ps -a --filter "name=$DB_CONTAINER" --filter "name=$APP_CONTAINER" \
    --format 'table {{.Names}}\t{{.Status}}\t{{.Image}}'
  echo
  echo "== Network =="
  if docker network inspect "$NETWORK_NAME" > /dev/null 2>&1; then
    echo "$NETWORK_NAME: present"
  else
    echo "$NETWORK_NAME: missing"
  fi
  echo
  echo "== Volume =="
  if docker volume inspect "$VOLUME_NAME" > /dev/null 2>&1; then
    echo "$VOLUME_NAME: present"
  else
    echo "$VOLUME_NAME: missing"
  fi
}

main "$@"
