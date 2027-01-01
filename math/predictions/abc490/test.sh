#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../../.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cxx=${CXX:-g++}
problems=(modular_inversions periodic_gates kth_pack_sum clock_log radio_towers circular_water)
for mode in normal local ubsan; do
    flags=(-std=c++23 -O2 -Wall -Wextra -Werror)
    if [[ "$mode" == local ]]; then flags+=(-DLOCAL); fi
    if [[ "$mode" == ubsan ]]; then flags+=(-fsanitize=undefined -fno-sanitize-recover=all); fi
    for problem in "${problems[@]}"; do
        dir="math/predictions/abc490/$problem"
        for file in main.cpp solution.cpp; do
            if [[ "$file" == main.cpp ]]; then
                "$cxx" "${flags[@]}" -I. "$dir/$file" -o "$tmp/run"
            else
                cp "$dir/$file" "$tmp/standalone.cpp"
                "$cxx" "${flags[@]}" "$tmp/standalone.cpp" -o "$tmp/run"
            fi
            for input in "$dir"/sample*.in; do
                "$tmp/run" < "$input" > "$tmp/actual"
                diff -u "${input%.in}.out" "$tmp/actual"
            done
            echo "$mode $problem/$file: OK"
        done
    done
done
