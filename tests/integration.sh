#!/usr/bin/env bash
# integration.sh - end-to-end CRUD tests against the running stack.
# Run ./scripts/start.sh first.
set -uo pipefail

cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1
SIS="./sis"
pass=0
fail=0

# expect NAME EXPECTED_EXIT EXPECTED_TEXT COMMAND...
expect() {
  local name="$1" want_code="$2" want_text="$3"
  shift 3
  local out code
  out="$("$@" 2>&1)"
  code=$?
  if [ "$code" -eq "$want_code" ] && [[ "$out" == *"$want_text"* ]]; then
    echo "PASS: $name"
    pass=$((pass + 1))
  else
    echo "FAIL: $name (exit $code, output: $out)"
    fail=$((fail + 1))
  fi
}

cleanup() {
  for id in 9001 9002; do
    "$SIS" delete --id "$id" > /dev/null 2>&1 || true
  done
}
cleanup

expect "add student" 0 "added" \
  "$SIS" add --id 9001 --name Test --surname User --dept CSE --email t1@school.edu
expect "list shows new student" 0 "t1@school.edu" "$SIS" list
expect "update email" 0 "updated" "$SIS" update --id 9001 --email t1.new@school.edu
expect "list shows updated email" 0 "t1.new@school.edu" "$SIS" list
expect "duplicate id rejected" 1 "already exists" \
  "$SIS" add --id 9001 --name Dup --surname User --dept CSE --email other@school.edu
expect "duplicate email rejected" 1 "already exists" \
  "$SIS" add --id 9002 --name Dup --surname User --dept CSE --email t1.new@school.edu
expect "invalid email rejected" 1 "invalid value" \
  "$SIS" add --id 9002 --name Dup --surname User --dept CSE --email nope
expect "missing option rejected" 2 "is required" "$SIS" add --id 9002
expect "update unknown student" 1 "not found" "$SIS" update --id 99999 --name X
expect "delete student" 0 "deleted" "$SIS" delete --id 9001
expect "delete missing student" 1 "not found" "$SIS" delete --id 9001
expect "unknown command" 2 "unknown command" "$SIS" frobnicate

cleanup
echo
echo "Passed: $pass  Failed: $fail"
[ "$fail" -eq 0 ]
