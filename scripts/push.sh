#!/usr/bin/env bash
# push.sh - builds the application image and pushes it to Docker Hub
# Usage: ./scripts/push.sh [version]    e.g. ./scripts/push.sh v1.0
# The image is always pushed as <version> and as "latest".
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"
VERSION="${1:-latest}"

cleanup() {
  local code=$?
  if [ "$code" -ne 0 ]; then
    echo "[push] FAILED with exit code $code" >&2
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

check_version() {
  if [ "$VERSION" != "latest" ] && \
    ! [[ "$VERSION" =~ ^v[0-9]+\.[0-9]+(\.[0-9]+)?$ ]]; then
    echo "[push] version must look like v1.0 (or 'latest'), got: $VERSION" >&2
    exit 1
  fi
}

push_tag() {
  local tag="$1"
  echo "[push] pushing $IMAGE_NAME:$tag"
  if ! docker push "$IMAGE_NAME:$tag"; then
    echo "[push] push failed. Are you logged in? Run: docker login -u ${IMAGE_NAME%%/*}" >&2
    exit 1
  fi
}

main() {
  command -v docker > /dev/null 2>&1 || {
    echo "[push] docker is not installed" >&2
    exit 1
  }
  check_version
  load_env
  echo "[push] building $IMAGE_NAME:$VERSION"
  docker build -q -t "$IMAGE_NAME:$VERSION" -t "$IMAGE_NAME:latest" \
    "$PROJECT_ROOT" > /dev/null
  push_tag "$VERSION"
  if [ "$VERSION" != "latest" ]; then
    push_tag latest
  fi
  echo "[push] done: https://hub.docker.com/r/$IMAGE_NAME"
}

main "$@"
