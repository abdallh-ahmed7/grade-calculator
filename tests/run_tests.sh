#!/bin/sh
# Compile with warnings as errors, then run scripted input cases.
# Run: sh tests/run_tests.sh
set -eu
cd "$(dirname "$0")/.."
BIN="$(mktemp -d)/grade_calculator"
gcc -std=c11 -Wall -Wextra -Werror -o "$BIN" grade_calculator.c

check() { # $1 = description, $2 = expected substring, $3 = stdin
    out="$(printf '%s' "$3" | "$BIN")"
    case "$out" in
        *"$2"*) echo "ok - $1" ;;
        *) echo "FAIL - $1: expected to see: $2"; echo "$out"; exit 1 ;;
    esac
}

# Normal run: 90 (A+, 4.0) x3cr + 80 (B+, 3.3) x3cr -> GPA 3.65
check "semester GPA" "Semester GPA: 3.65" "2
Math
3
90
Physics
3
80
n
"

# 3.9 courses must be rejected and re-asked, not truncated to 3.
check "fractional course count rejected" "whole number" "3.9
1
Math
3
90
n
"

# Zero / out-of-range counts rejected too.
check "zero courses rejected" "whole number" "0
1
Math
3
90
n
"

# Name longer than 63 chars: tail discarded, credit hours still read right.
LONG="$(printf 'A%.0s' $(seq 1 100))"
check "long name does not leak into next answer" "Semester GPA: 4.00" "1
$LONG
3
95
n
"

# Trailing junk after a number is rejected, not ignored.
check "junk after credits rejected" "Please enter a number" "1
Math
3abc
3
90
n
"

# Cumulative combination: prev 3.5 over 60cr + this semester 4.0 x3cr
# -> (210 + 12) / 63 = 3.52
check "cumulative GPA" "New cumulative GPA: 3.52" "1
Math
3
90
y
3.5
60
"

# Failing mark gives 0 points.
check "fail mark" "Semester GPA: 0.00" "1
Math
3
40
n
"

echo "grade-calculator: all tests passed"
