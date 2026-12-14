#!/usr/bin/env bash
# persistence.sh - proves data survives stop.sh and start.sh (named volume)
set -uo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1

cleanup() {
  ./sis delete --id 9100 > /dev/null 2>&1 || true
}
trap cleanup EXIT

./scripts/start.sh > /dev/null
./sis delete --id 9100 > /dev/null 2>&1 || true
./sis add --id 9100 --name Persist --surname Test --dept CSE \
  --email persist@school.edu > /dev/null
./scripts/stop.sh > /dev/null
./scripts/start.sh > /dev/null

if ./sis list | grep -q "persist@school.edu"; then
  echo "PASS: data survived stop and start"
else
  echo "FAIL: data was lost after restart"
  exit 1
fi
