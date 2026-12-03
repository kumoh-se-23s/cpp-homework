#!/usr/bin/env bash
set -u

DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BIN="${BIN:-$DIR/../../../../cmake-build-debug/bin/week8_ManageStudentMain}"
DATA="$DIR/TestCase1"
DELAY="${DELAY:-0.05}"

if [[ ! -x "$BIN" ]]; then
    echo "binary not found: $BIN" >&2
    exit 1
fi

if [[ $# -eq 0 ]]; then
    set -- "$DIR"/cmd_*.txt
fi

work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

run_with_echo() {
    local commands="$1"
    local fifo="$work/input"

    rm -f "$fifo"
    mkfifo "$fifo"

    (cd "$work" && "$BIN" TestCase1 < "$fifo") &
    local pid=$!

    exec 3> "$fifo"
    while IFS= read -r line || [[ -n "$line" ]]; do
        sleep "$DELAY"
        printf '%s\n' "$line"
        printf '%s\n' "$line" >&3
    done < "$commands"
    exec 3>&-

    wait "$pid"
}

failed=0

for cmd in "$@"; do
    if [[ ! -f "$cmd" && -f "$DIR/$cmd" ]]; then
        cmd="$DIR/$cmd"
    fi

    name="$(basename "$cmd" .txt)"
    name="${name#cmd_}"
    expect_output="$DIR/expect_$name.txt"
    expect_file="$DIR/expect_$name.file"
    if [[ ! -f "$expect_file" ]]; then
        expect_file="$DATA"
    fi

    echo "===== $name"
    cp "$DATA" "$work/TestCase1"

    run_with_echo "$cmd" > "$work/output"
    status=$?
    cat "$work/output"

    echo "--- saved file"
    cat "$work/TestCase1"

    result="PASS"
    if [[ $status -ne 0 ]]; then
        echo "--- exit code $status"
        result="FAIL"
    fi

    if [[ -f "$expect_output" ]] && ! diff -u "$expect_output" "$work/output" > "$work/diff"; then
        echo "--- output diff (expected vs actual)"
        cat "$work/diff"
        result="FAIL"
    fi

    if ! diff -u "$expect_file" "$work/TestCase1" > "$work/diff"; then
        echo "--- file diff (expected vs actual)"
        cat "$work/diff"
        result="FAIL"
    fi

    echo "--- $result"
    [[ $result == "PASS" ]] || failed=1
    echo
done

exit $failed
