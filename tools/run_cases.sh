#!/bin/bash
# Runs console test cases. Usage: bash tools/run_cases.sh PROGRAM OUTPUT_DIR CASE_DIR...
# Every case starts in an empty folder with its own accounts.csv.
program=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
mkdir -p "$2"; out=$(cd "$2" && pwd)
shift 2
failed=0

same() {   # compare two files, ignoring Windows line endings
    cmp -s <(tr -d '\r' < "$1") <(tr -d '\r' < "$2")
}

for case_dir in "$@"; do
    case_dir=$(cd "$case_dir" && pwd)
    id=$(basename "$case_dir")
    work=$(mktemp -d)
    result="$out/$id"; rm -rf "$result"; mkdir -p "$result"
    [ -f "$case_dir/accounts.csv" ] && cp "$case_dir/accounts.csv" "$work/"
    if [ -f "$case_dir/blocked_folders.txt" ]; then    # makes saving fail
        for folder in $(tr -d '\r' < "$case_dir/blocked_folders.txt"); do mkdir "$work/$folder"; done
    fi
    problems=""
    expected_exit=0
    [ -f "$case_dir/expected_exit.txt" ] && expected_exit=$(tr -d '\r\n' < "$case_dir/expected_exit.txt")

    for n in "" 2 3; do
        [ -f "$case_dir/input$n.txt" ] || continue
        (cd "$work" && $RUN "$program" < "$case_dir/input$n.txt" > "$result/console$n.txt")
        code=$?
        [ "$code" = "$expected_exit" ] || problems="$problems exit-code=$code"
        same "$case_dir/expected_console$n.txt" "$result/console$n.txt" || problems="$problems console$n"
    done

    for f in accounts transactions; do
        [ -f "$work/$f.csv" ] && cp "$work/$f.csv" "$result/$f.csv"
        if [ -f "$case_dir/expected_$f.csv" ]; then
            { [ -f "$work/$f.csv" ] && same "$case_dir/expected_$f.csv" "$work/$f.csv"; } || problems="$problems $f.csv"
        elif [ -f "$work/$f.csv" ]; then
            problems="$problems unexpected-$f.csv"
        fi
    done
    rm -rf "$work"

    title=$(tr -d '\r' < "$case_dir/info.txt" | sed -n 's/^Title: //p')
    if [ -z "$problems" ]; then
        echo "$id | $title | PASS"
    else
        echo "$id | $title | FAIL:$problems"
        failed=1
    fi
done
exit $failed
