#!/usr/bin/env bash
# start.sh - creates network and volume, starts PostgreSQL, waits for readiness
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

container_exists() {
  docker ps -a --format '{{.Names}}' | grep -qx "$1"
}

container_running() {
  docker ps --format '{{.Names}}' | grep -qx "$1"
}

ensure_network() {
  if docker network inspect "$NETWORK_NAME" > /dev/null 2>&1; then
    echo "[start] network $NETWORK_NAME already exists"
  else
    docker network create "$NETWORK_NAME" > /dev/null
    echo "[start] network $NETWORK_NAME created"
  fi
}

ensure_volume() {
  if docker volume inspect "$VOLUME_NAME" > /dev/null 2>&1; then
    echo "[start] volume $VOLUME_NAME already exists"
  else
    docker volume create "$VOLUME_NAME" > /dev/null
    echo "[start] volume $VOLUME_NAME created"
  fi
}

start_db() {
  if container_running "$DB_CONTAINER"; then
    echo "[start] $DB_CONTAINER already running"
  elif container_exists "$DB_CONTAINER"; then
    docker start "$DB_CONTAINER" > /dev/null
    echo "[start] $DB_CONTAINER restarted"
  else
    docker run -d --name "$DB_CONTAINER" \
      --network "$NETWORK_NAME" \
      -v "$VOLUME_NAME":/var/lib/postgresql/data \
      -e POSTGRES_USER="$POSTGRES_USER" \
      -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
      -e POSTGRES_DB="$POSTGRES_DB" \
      "${POSTGRES_IMAGE:-postgres:16}" > /dev/null
    echo "[start] $DB_CONTAINER created"
  fi
}

wait_for_db() {
  local tries=30
  echo "[start] waiting for PostgreSQL..."
  # -h 127.0.0.1 forces a TCP check, so the temporary init server is ignored
  until docker exec "$DB_CONTAINER" pg_isready -h 127.0.0.1 \
    -U "$POSTGRES_USER" -d "$POSTGRES_DB" > /dev/null 2>&1; do
    tries=$((tries - 1))
    if [ "$tries" -le 0 ]; then
      echo "[start] PostgreSQL did not become ready in time" >&2
      exit 1
    fi
    sleep 2
  done
  echo "[start] PostgreSQL is ready"
}

build_app() {
  echo "[start] building image $IMAGE_NAME:$IMAGE_TAG"
  docker build -q -t "$IMAGE_NAME:$IMAGE_TAG" "$PROJECT_ROOT" > /dev/null
}

start_app() {
  if container_exists "$APP_CONTAINER"; then
    docker rm -f "$APP_CONTAINER" > /dev/null
  fi
  docker run -d --name "$APP_CONTAINER" \
    --network "$NETWORK_NAME" \
    --env-file "$PROJECT_ROOT/.env" \
    "$IMAGE_NAME:$IMAGE_TAG" > /dev/null
  echo "[start] $APP_CONTAINER is running"
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[start] docker is not installed" >&2
    exit 1
  }
  load_env
  ensure_network
  ensure_volume
  start_db
  wait_for_db
  build_app
  start_app
  echo "[start] ready. Try: ./sis"
}

main "$@"
