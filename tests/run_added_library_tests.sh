#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cxx=${CXX:-g++}
shopt -s nullglob
sources=(tests/*_test.cpp tests/*/*_test.cpp)
if (( ${#sources[@]} == 0 )); then
    echo "No *_test.cpp found under tests/" >&2
    exit 1
fi
echo "$("$cxx" --version | head -1)"
for source in "${sources[@]}"; do
    for mode in normal local ubsan; do
        case "$mode" in
            normal) flags=(-O2);;
            local) flags=(-O2 -DLOCAL);;
            ubsan) flags=(-O1 -g -fsanitize=undefined -fno-sanitize-recover=undefined);;
        esac
        "$cxx" -std=c++23 -Wall -Wextra -I. "${flags[@]}" "$source" -o "$tmp/check"
        if ! "$tmp/check" >"$tmp/stdout" 2>"$tmp/stderr"; then
            cat "$tmp/stdout" "$tmp/stderr" >&2
            exit 1
        fi
        if [[ "$mode" != local && -s "$tmp/stderr" ]]; then
            cat "$tmp/stderr" >&2
            exit 1
        fi
        printf '%s [%s]: OK\n' "$source" "$mode"
        cat "$tmp/stdout"
    done
done
