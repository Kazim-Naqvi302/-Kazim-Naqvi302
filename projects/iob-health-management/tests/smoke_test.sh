#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
CXX="${CXX:-g++}"
"$CXX" -std=c++17 -Wall -Wextra -Wpedantic -O2 "$ROOT/IoB_Advanced_Health_Management_System.cpp" -o "$TMP/iob_system"
cat > "$TMP/input.txt" <<'INPUT'
1
demo_user
pass123
Demo User
25
Not specified
03000000000
demo@example.com

2
demo_user
pass123
1
72
110
98
36.8
120
80
6500
test note, "quoted"

2

4
Smart Band
Model X1
1

5

0
3
admin
admin123
7

8

9

10

0
0
INPUT
(cd "$TMP" && "$TMP/iob_system" < input.txt > run.log)
grep -q "Account created successfully" "$TMP/run.log"
grep -q "Login successful. Welcome, Demo User" "$TMP/run.log"
grep -q "Record saved successfully" "$TMP/run.log"
grep -q "Total records: 1" "$TMP/run.log"
grep -q "Device registered (simulated only)" "$TMP/run.log"
grep -q "SYSTEM ANALYTICS REPORT" "$TMP/run.log"
grep -q "CSV report exported" "$TMP/run.log"
grep -q "Admin logged out successfully" "$TMP/run.log"
grep -q 'test note, ""quoted""' "$TMP/iob_health_report.csv"
test -s "$TMP/backup_iob_users.txt"
test -s "$TMP/iob_activity_log.txt"
echo "PASS: compile, registration, login, record creation/history, device registration, admin analytics, CSV escaping, audit log, backup, and logout."
