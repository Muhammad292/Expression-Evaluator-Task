#!/usr/bin/env bash
set -euo pipefail

make

actual_output=$(mktemp)
expected_output="expected_output.txt"

./evaluator sample_input.txt > "${actual_output}"
if diff -u "${expected_output}" "${actual_output}"; then
    echo "PASS: sample input output matches"
else
    echo "FAIL: sample input output mismatch"
    rm -f "${actual_output}"
    exit 1
fi

run_error_case() {
    local label="$1"
    local expression="$2"
    local temp_input
    temp_input=$(mktemp)
    printf '%s\n' "${expression}" > "${temp_input}"

    local temp_output
    temp_output=$(mktemp)
    ./evaluator "${temp_input}" > "${temp_output}"

    if grep -q '^Error: ' "${temp_output}"; then
        echo "PASS: ${label}"
    else
        echo "FAIL: ${label}"
        cat "${temp_output}"
        rm -f "${temp_input}" "${temp_output}"
        exit 1
    fi

    rm -f "${temp_input}" "${temp_output}"
}

run_error_case "divide by zero" "5 / 0"
run_error_case "undefined variable" "z + 1"
run_error_case "unbalanced parentheses" "(3 + 4"
run_error_case "invalid character" '3 $ 4'

rm -f "${actual_output}"
