#!/usr/bin/env bash
set -euo pipefail
dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
root="$(cd "$dir/../../.." && pwd)"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cxx=${CXX:-g++}
problems=(pair_waiting circular_lights gcd_records coastal_express one_day_shortcut xor_mountain)
for mode in normal local ubsan; do
    flags=(-std=c++23 -O2 -Wall -Wextra -Werror)
    if [[ "$mode" == local ]]; then flags+=(-DLOCAL); fi
    if [[ "$mode" == ubsan ]]; then flags+=(-fsanitize=undefined -fno-sanitize-recover=all); fi
    mkdir -p "$tmp/$mode"
    for problem in "${problems[@]}"; do
        for file in solution.cpp main.cpp; do
            [[ -f "$dir/$problem/$file" ]] || continue
            name="${problem}_${file%.cpp}"
            # 単体解答にはリポジトリの include path を渡さない。
            if [[ "$file" == main.cpp ]]; then
                "$cxx" "${flags[@]}" -I"$root" "$dir/$problem/$file" -o "$tmp/$mode/$name"
            else
                cp "$dir/$problem/$file" "$tmp/standalone.cpp"
                "$cxx" "${flags[@]}" "$tmp/standalone.cpp" -o "$tmp/$mode/$name"
            fi
            for input in "$dir/$problem"/sample*.in; do
                "$tmp/$mode/$name" < "$input" > "$tmp/actual"
                diff -u "${input%.in}.out" "$tmp/actual"
            done
            echo "$mode $problem/$file: OK"
        done
    done
    if [[ "${1:-}" == --random ]]; then
        python3 "$dir/verify.py" "$tmp/$mode"
    fi
done
