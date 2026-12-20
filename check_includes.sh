#!/bin/bash
set -euo pipefail

find src -type f -name '*.c' | sort | while read -r file; do
    output=$(iwyu_tool -p . "$file" < /dev/null 2>&1 || true)

    filtered=$(printf '%s\n' "$output" | awk '
        /should add these lines:/    { print_block=1; print; next }
        /should remove these lines:/ { print_block=1; print; next }
        /The full include-list for/  { print_block=0; next }
        /^---$/                      { print_block=0; next }
        print_block                  { print }
    ')

    if [[ -n "$filtered" ]]; then
        echo "=== $file ==="
        printf '%s\n\n' "$filtered"
    fi
done
