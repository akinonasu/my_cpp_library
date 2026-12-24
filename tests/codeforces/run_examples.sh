#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/../.."
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

check() {
    local name=$1 expected=$2
    "${CXX:-g++}" -std=c++23 -O2 -Wall -Wextra -I. "tests/codeforces/$name.cpp" -o "$tmp/check"
    "$tmp/check" > "$tmp/actual"
    if [[ "$name" == cf613a ]]; then
        awk -v want="$expected" '
            NR == 1 && NF == 1 && $1 ~ /^[0-9]+([.][0-9]+)?([eE][+-]?[0-9]+)?$/ {
                d = $1 - want
                ok = (d >= -1e-7 && d <= 1e-7)
            }
            END { exit !(NR == 1 && ok) }
        ' "$tmp/actual"
    else
        printf '%s\n' "$expected" > "$tmp/expected"
        diff -u "$tmp/expected" "$tmp/actual"
    fi
    printf '%s: OK\n' "$name"
}

check cf1083e '9' <<'INPUT'
3
1 5 0
2 3 1
4 1 0
INPUT

check cf613a '40.8407044966673' <<'INPUT'
4 0 0
2 -1
4 -1
4 1
2 1
INPUT

check cf566d $'NO\nYES\nNO\nYES\nYES\nYES' <<'INPUT'
6 9
3 1 6
2 2 4
3 2 4
3 1 4
1 1 3
3 1 4
2 4 6
3 1 6
3 6 6
INPUT

check cf160d $'at least one\nat least one\nat least one\nany\nany\nnone' <<'INPUT'
5 6
1 2 1
2 3 1
1 3 1
3 4 2
4 5 3
2 5 5
INPUT

check cf2060e $'5\n0' <<'INPUT'
2
5 3 2
1 2
2 3
4 5
1 3
3 4
3 2 2
1 2
1 3
1 2
2 3
INPUT

check cf786b '0 5 7 7 8' <<'INPUT'
5 3 1
1 1 2 5
2 2 3 4 2
3 5 3 4 1
INPUT

check cf1925c $'YES\nNO\nba\nNO\naaa' <<'INPUT'
3
2 2 4
abba
2 2 4
aabb
3 1 2
aa
INPUT

check cf1000e '3' <<'INPUT'
7 7
1 2
2 3
3 1
3 4
4 5
4 6
6 7
INPUT

check cf380c $'4\n0\n2' <<'INPUT'
())(()
3
1 6
2 5
4 6
INPUT

check cf427d '3' <<'INPUT'
abab
baba
INPUT

check cf1100f $'6\n3\n7' <<'INPUT'
4
5 3 1 7
3
1 2
2 3
1 4
INPUT

check cf342e $'3\n2\n1\n0' <<'INPUT'
5 6
1 2
2 3
2 4
4 5
2 5
1 3
2 4
1 5
2 4
2 5
INPUT

check cf87e $'YES\nYES\nNO' <<'INPUT'
4
0 0
2 0
2 2
0 2
4
0 0
2 0
2 2
0 2
4
0 0
2 0
2 2
0 2
3
0 0
2 2
3 1
INPUT

check cf622f '55' <<'INPUT'
5 2
INPUT

check cf706d $'5\n7\n7\n1' <<'INPUT'
8
? 5
+ 6
+ 6
? 1
- 6
? 1
- 6
? 1
INPUT

check cf817e $'1\n0' <<'INPUT'
5
1 3
1 4
3 6 3
2 4
3 6 3
INPUT

check cf546e $'YES\n1 2 0\n0 0 0\n0 0 1' <<'INPUT'
3 1
3 0 1
1 2 1
1 2
INPUT

check cf429d '37' <<'INPUT'
3
1 6 6
INPUT

check cf438e $'1\n3\n9\n31' <<'INPUT'
2 4
1 2
INPUT

check cf835d '10 6 1 0' <<'INPUT'
aaaa
INPUT

check cf628d '3' <<'INPUT'
3 1
21
81
INPUT

check cf471d '2' <<'INPUT'
13 5
2 4 5 5 4 3 2 2 2 3 3 2 1
3 4 4 3 2
INPUT

check cf1200e 'Iwantorderpizza' <<'INPUT'
5
I want to order pizza
INPUT

check cf1200e 'sampleaseinout' <<'INPUT'
5
sample please ease in out
INPUT
