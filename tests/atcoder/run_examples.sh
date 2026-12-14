#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
cxx=${CXX:-g++}

check() {
    local name=$1
    printf '%s\n' "$2" > "$tmp/in"
    printf '%s\n' "$3" > "$tmp/expected"
    "$cxx" -std=c++23 -O2 -Wall -Wextra -Werror -I. "tests/atcoder/$name.cpp" -o "$tmp/run"
    "$tmp/run" < "$tmp/in" > "$tmp/actual"
    diff -u "$tmp/expected" "$tmp/actual"
    printf '%s: OK\n' "$name"
}

check abc294_g '5
2 1 7
2 3 1000000000
4 2 1000000000
4 5 1000000000
8
2 3 5
2 2 2
1 1 42
2 5 3
1 2 1
2 3 4
2 1 5
2 1 1' '3000000000
0
3000000000
1000000001
2000000042
0'

check abc321_f '7 4
+ 2
+ 2
+ 1
- 2
+ 3
- 1
+ 5' '0
1
1
0
1
0
0'

check abc339_g '6
1000000000 7 7 0 1000000000 1000000000
5
1 6 1000000000
3000000012 3000000010 3000000009
12 13 8
1 1 1000000000
1000000004 1000000006 1000000000' '3000000014
14
0
1000000000
0'

check abc342_g '3
1 8 3
10
1 1 3 6
3 1
1 1 1 10
2 1
3 1
3 3
1 2 3 9
3 2
2 3
3 1' '6
10
3
9
1'

check abc356_f '11 3
1 1
1 7
2 1
1 4
2 7
1 4
2 7
1 10
2 7
1 1
2 10' '1
3
1
2
2'

check abc370_d '3 3 4
2 2
2 2
2 2
1 1' '3'
