#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."

# 引数なしなら全例。名前指定時も同じ名前の入出力はすべて検証する。
name_pattern='^[a-zA-Z0-9_]+$'
declare -A selected=() seen=()
names=()
list_only=false
if [[ $# == 1 && $1 == --list ]]; then
    list_only=true
else
    for name in "$@"; do
        if [[ ! $name =~ $name_pattern ]]; then
            printf 'Invalid example name: %q\n' "$name" >&2
            exit 2
        fi
        selected[$name]=1
    done
fi

# check はファイル末尾まで追加できるよう、未登録名の検出は終了時に行う。
finish() {
    local status=$? name source
    if ! "$list_only"; then rm -rf "$tmp"; fi
    if (( status != 0 )); then return; fi
    for name in "${!selected[@]}"; do
        if [[ ! -v seen[$name] ]]; then
            printf 'Unknown example: %s\n' "$name" >&2
            exit 2
        fi
    done
    if (( ${#seen[@]} == 0 )); then
        echo 'No examples registered' >&2
        exit 1
    fi
    if (( ${#selected[@]} == 0 )); then
        for source in tests/atcoder/*.cpp; do
            name=${source##*/}
            name=${name%.cpp}
            if [[ ! $name =~ $name_pattern || ! -v seen[$name] ]]; then
                printf 'Missing check for %s\n' "$source" >&2
                exit 1
            fi
        done
    fi
    if "$list_only"; then printf '%s\n' "${names[@]}"; fi
}

if ! "$list_only"; then tmp=$(mktemp -d); fi
trap finish EXIT
cxx=${CXX:-g++}

check() {
    local name=$1
    if (( ${#selected[@]} )) && [[ ! -v selected[$name] ]]; then return 0; fi
    if [[ ! $name =~ $name_pattern || ! -f tests/atcoder/$name.cpp ]]; then
        printf 'Invalid or missing example: %s\n' "$name" >&2
        exit 1
    fi
    if "$list_only" && [[ ! -v seen[$name] ]]; then names+=("$name"); fi
    seen[$name]=1
    if "$list_only"; then return 0; fi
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

check abc186_e '3
12 8 8
12 5 8
7 1 12' '2
-1
4'

check abc259_d '3
0 2 5 1
0 0 2
3 0 1
5 0 1' 'Yes'

check abc305_g '3 2
aa
baab' '5'

check abc308_g '10
1 0
1 1073741823
3
1 0
3
2 0
3
1 7
2 1073741823
3' '1073741823
0
1073741823
7'

check abc331_d '2 4
BW
WW
0 0 0 0
1 1 1 1
1 1 4 6
0 0 999999999 999999999' '1
0
6
250000000000000000'

check abc351_d '4 4
#...
....
....
....' '15'

check abc353_e '5
a ab a b abc' '7'

check abc357_e '6
2 3 2 1 6 6' '14'

check abc358_e '3
2 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0' '8'

check abc359_g '6
1 2
2 3
1 4
4 5
4 6
2 3 1 2 1 1' '11'

check abc389_f '4
1 1
1 1
2 2
500000 500000
5
1
2
3
499999
500000' '3
3
3
499999
500001'

check abc032_d '4 7
8 6
5 3
6 4
7 5' '11'

check abc172_d '6' '57'

check abc223_f '4 6
()()
2 1 4
2 2 3
1 2 3
2 2 3
1 1 4
2 1 4' 'Yes
No
Yes
No'

check abc267_f '4
1 2
2 3
3 4
4
1 3
4 2
2 2
3 3' '4
2
4
-1'

check abc280_d '72' '6'

check abc296_g '4
0 0
2 0
2 2
0 2
4
1 1
2 1
3 0
0 0' 'IN
ON
OUT
ON'

check abc328_f '3 6
1 2 4
2 3 -1
1 3 3
3 1 -4
2 2 0
1 2 4' '1 2 3 5 6'

check abc354_f '2
5
3 1 2 2 4
3
7 7 7' '4
2 3 4 5
3
1 2 3'

check abc362_d '4 4
5 100 2 3
1 2 0
2 4 1
1 4 4
3 4 0' '105 14 12'

check abc362_g 'ababa
4
aba
bab
abab
aa' '2
1
1
0'

check abc398_f 'XYZABBA' 'XYZABBAZYX'

check abc075_c '4 4
1 2
2 3
1 3
2 4' '1'

check abc135_f 'aaaba
a' '4'

check abc150_f '4
1 2 1 2
4 7 4 7' '0 5
1 6
2 5
3 6'

check abc151_f '4
0 0
0 4
3 0
3 4' '2.500000000000000'

check abc174_f '5 4
1 1 2 3 2
2 5
1 2
4 4
1 3' '3
1
1
2'

check abc193_e '3
4 2 3 3
3 2 4 1
1 1 2 2' '4
4
infinity'

check abc241_d '8
2 5 1
1 5
1 5
1 8
2 5 2
3 5 3
2 7 1
3 6 2' '-1
5
8
5
-1'

check abc270_g '5
7 0 4 2 4
7 1 2 3 2
7 3 1 3 5
7 2 1 0 3
7 0 3 2 2' '1
3
-1
2
0'

check abc271_d '3 9
3 1
2 6
4 5' 'Yes
HHH'

check abc285_d '4
a b
b a
c d
d e' 'No'

check abc383_c '2 5 1
H.H#.
.#...' '5'

check abc392_f '5
1 1 3 2 4' '2 4 1 5 3'

check abc145_d '6 6' 6

check abc203_d '3 2
9 8 7
6 5 4
3 2 1' 2

check abc214_d '4
2 3 7
1 2 2
3 4 2' 32

check abc253_f '2 3 7
1 1 2 5
2 1 7
1 2 3 4
3 1 1
3 1 2
3 2 2
3 2 3' '7
11
9
4'

check abc256_e '6
2 1 2 5 6 4
8 5 1 7 4 6' 9

check abc272_f '4
abab
baba' 12

check abc281_e '6 3 2
4 1 1 5 3 2' '2 2 4 5'

check abc284_f '4
adcbabcd' 'abcd
1'

check abc293_e '4 5 12' 5

check abc306_f '2 3
2 6 3
1 4 5' 11

check abc322_d '####
####
....
....
#...
#...
#...
#...
...#
...#
...#
...#' Yes

check abc351_e '4
0 0
2 4
1 0
0 5' 9

check abc138_e 'abc
cca' 7

check abc160_f '4
1 2
2 3
3 4' '1
3
3
1'

check abc162_f '5
-8 -2 -1 -2 -9' -4

check abc205_f '3 3 3
1 1 3 3
1 1 1 1
1 1 1 1' 2

check abc234_b '4
0 0
3 0
1 1
0 4' 5.0000000000

check abc250_d 375 3

check abc254_f '3 4
10 4 16
2 6 14
1 1 1 1
1 1 1 3
1 3 1 1
1 3 1 3' '12
4
6
2'

check abc268_g '4
a
aa
abc
z' '499122178
3
3
499122179'

check abc341_e '4 7
0011
2 1 4
1 2 3
2 1 4
1 1 4
2 2 2
1 4 4
2 3 4' 'No
Yes
Yes
No'

check abc348_d '1 5
S...T
2
1 3 2
1 1 2' Yes

check abc361_f 64 11

check abc381_d '9
9 1 1 2 2 1 1 3 3' 6

check abc483_d '3
5 -2 4' 12

check abc483_e '5 3
aaa
aaa
aab
abb
bbb' 8

check abc483_g '3
4 1
4 2
5 2' '96
0
5280'

check abc484_e '5 -1 0
1 -1 0 2 -2' 9

check abc484_f '3 6
-1 2 3
2 1 3
1 3 -1
2 1 3
1 2 -1
2 1 3
2 2 2' 'No
Yes
Yes
Yes'

check abc485_d '10
ABCABCABCA' 3

check abc485_e '4 4
1 2 2
2 4 2
2 3 1
3 4 3' 3

check abc485_g '5
1 1 257 1 1' 4

check abc486_e '2
4 4
1 2 1
2 3 1
3 4 2
1 4 3
4 3
1 2 999999998
2 3 999999999
3 4 1000000000' '6
2999999997'

check abc486_g '2
3
2 1
3 1
1 1
2
1 1
2 2' '9
-1'

check abc487_e '3 11 3' 99999

check abc487_f '4 2
1 2
1 3
1 4
5 1 4 4' 6

check abc488_d '5
2 1 1 3 2' 4

check abc488_e '3 4
1 3 2' 2

check abc488_g '3
4 3
5 9
1 8' '15
45
2'

check abc208_c '4 6
40 10 30 20' '1
2
1
2'

check abc217_d '12 6
2 3
1 7
1 3
2 1
2 5
2 11' '12
3
4
5'

check abc237_g '7 4 4
6 7 2 1 3 4 5
1 1 5
2 2 7
1 3 6
2 1 4' 2

check abc334_b '7 4 -4 2' 1

check abc340_d '5
20 2 4
30 3 5
8 7 3
50 1 2' 6

check abc350_g '5 8
0 0 2
0 1 2
1 0 1
0 3 1
249561089 4 1
0 2 1
249561089 0 2
1 2 3' '3
3
0
5'

check abc357_f '4 6
0 1 2 998244352
1 2 3 4
3 1 4
1 1 3 2
2 2 4 3
3 1 4
3 3 3
3 4 4' '4
34
24
998244346'

check abc392_g '4
7 1 3 5' 2

check abc399_c '6 6
1 2
2 3
1 3
4 5
5 6
4 6' 2

check abc419_f '3 3
ab
b
bc' 1

check abc424_c '7
0 0
1 2
5 3
0 0
5 3
4 5
6 6' 5

check abc442_d '3 6
8 2 5
2 1 3
1 1
2 1 1
1 2
2 1 2
2 3 3' '15
2
7
8'

check abc472_g '3 5
--#++
++#--
++#-+' 4

check abc248_e '6 3
0 0
0 2
-2 0
0 -3
2 0
0 1' 2

check abc263_d '6 2 3
9 8 -10 -6 8 9' -6

check abc283_g '4 2 4
6 3 5 3' '3 5 6'

check abc334_g '2 6
####.#
##....' 855638019

check abc349_c 'acb
ABX' Yes

check abc377_g '5
abc
abcd
abc
ab
ax' '3
1
0
1
2'

check abc387_c '96 100' 4

check abc393_e '5 2
6 10 15 10 7' '3
10
5
10
1'

check abc394_g '2 3
9 1 9
7 7 7
4
1 1 9 1 3 8
1 1 6 1 3 5
1 3 9 1 3 2
1 1 1 1 2 1' '3
1
7
0'

check abc404_b '3
##.
...
...
..#
..#
.#.' 2

check abc405_d '3 5
.##.#
.#.E.
E.#.#' 'v##v#
v#>E<
E<#^#'

check abc481_e '3
1
1 0
3
2 -1
1 2
3 0
3
1 0
-1 1
-1 -1' '1
3
2'

check abc315_g '4 2 4 6 24' 5

check abc325_c '3 5
#..#.
.#...
..#.#' 3

check abc369_f '3 4 5
2 3
1 2
1 4
2 2
3 3' '4
RDRDR'

check abc374_c '5
7 7 3 3 1' 11

check abc391_b '4 2
#...
...#
.##.
..#.
##
.#' '3 2'

check abc404_c '6 6
1 2
2 3
3 1
4 5
5 6
6 4' No

check abc411_c '5 8
2 4 3 3 2 4 1 5' '1
2
1
2
1
0
1
2'

check abc412_e '8 16' 5

check abc416_e '3 1
1 2 4
1 9
1
5
3
2 3
3
1 2 3 2
3' '8
52
24'

check abc441_g '4 12
1 1 4 7
2 2 3
1 1 4 5
3 1 4
3 2 3
2 1 4
1 1 4 9
3 2 3
2 1 4
1 1 4 8
3 1 1
3 2 3' '12
0
9
8
0'

check abc442_e '6 5
1 0
3 0
0 1
-1 0
0 -1
0 -2
2 1
1 3
3 1
1 4
4 2' '2
6
3
5
4'

check abc460_b '5
4 7 4 4 7 4
3 3 7 4 3 2
2 1 1 5 5 4
0 0 500000000 1000000000 2 500000000
0 0 5 0 3 2' 'Yes
No
Yes
No
Yes'

check abc222_d '3
0 0 1
1 2 3' 13

check abc266_c '0 0
4 0
1 1
0 4' No

check abc306_e '4 2 7
1 7
2 7
3 5
2 0
1 5
3 2
4 8' '7
14
14
12
10
7
13'

check abc327_d '6 4
1 4 5 6
2 5 6 4' No

check abc361_e '6
1 2 6
2 3 1
3 4 3
3 5 7
5 6 2' 22

check abc362_b '4 3
0 5
1 2' Yes

check abc382_f '7 5 5
1 1 5
4 2 3
3 1 2
2 4 2
4 5 1' '5
7
6
6
7'

check abc385_b '4 5 2 2
#####
#.@.#
#@#@#
#####
LRDLDURRDD' '3 4 3'

check abc400_e '7
99
100
143
144
224
225
900' '36
100
100
144
196
225
784'

check abc430_e '4
0011
1001
1111
1111
0001
1001
0101
1010' '3
0
-1
1'

check abc434_d '3
1 3 1 3
2 3 3 4
2000 2000 2000 2000' '3999995
3999990
3999989'

check abc452_d 'ababa
aa' 10

check abc020_c '3 5 24
S###G
.###.
..#..' 17

check abc178_e '4
1 9
8 2
8 2
4 4' 14

check abc223_b bcabca 'abcabc
cabcab'

check abc256_d '6
9 12
3 4
1 3
11 16
10 12
2 6' '1 6
9 16'

check abc318_b '4
0 4 0 2
2 6 1 4
2 6 1 4
6 7 1 3' 20

check abc320_b ZABCCBAY 6

check abc330_e '5 6
0 0 2 3 4
1 1
2 1
5 0
3 1000000000
3 2
5 0' '5
0
4
2
4
4'

check abc352_e '5 3
3 9
1 2 3
3 2
2 3 4
2 4
1 5' 17

check abc367_e '6 4
2 3 4 3 5 1
10 20 30 40 50 60' '30 40 30 40 50 40'

check abc390_c '3 4
.?#?
.#?#
..?.' Yes

check abc407_f '6
1 4 2 4 1 3' '15
19
16
12
8
4'

check abc442_g '4 4
3 10 1
2 6 2
1 1 10
3 2 10' 12

check abc218_c '4
....
.###
.#..
....
##..
.#..
.#..
....' Yes

check abc233_d '5 0
2 -2 0 2 -2' 7

check abc241_e '4 1000000000000
1 1 6 10' 2666666666665

check abc251_g '4
0 0
4 0
4 4
0 4
3
0 0
1 0
0 2
5
0 2
1 2
4 4
3 1
5 2' 'No
Yes
Yes
No
No'

check abc311_c '5
2 4 2 3 4' '3
2 4 3'

check abc334_e '3 5
###.#
#.#.#
###.#' 748683266

check abc340_a '7 28 7' '7 14 21 28'

check abc340_e '5 3
0 0 0 8 0
3 0 2' '0 3 0 2 3'

check abc350_d '8 5
1 2
2 5
3 4
4 6
6 7' 4

check abc355_d '4
0 2
2 4
5 6
0 2' 3

check abc366_g '5 5
1 2
2 3
3 4
4 5
1 5' 'Yes
1 1 1 1 1'

check abc478_g '3 1 2
0 0
4 0
0 4' '16 9'

check abc097_c 'bab
4' ba

check abc110_c 'abca
zyzz' No

check abc130_d '5 7
2 1 4 3 1' 7

check abc137_e '5 5 3
1 2 7
2 2 9
1 3 4
3 4 2
4 5 8' 5

check abc141_e '7
aaaaaaa' 3

check abc150_b '10
ABCABCZABC' 3

check abc154_e '101
2' 82

check abc194_e '6 3
0 1 0 2 0 1' 1

check abc196_f '1110001
1101' 1

check abc204_d '4
6 6 6 3' 12

check abc223_d '5 4
3 1
2 4
5 4
3 1' '2 3 1 5 4'

check abc224_c '5
0 0
0 1
0 2
1 0
1 1' 9

check abc230_e 20 66

check abc231_f '4
0 2 2 2
3 1 1 3' 11

check abc232_c '6 6
1 2
2 3
3 4
4 5
5 6
1 6
1 2
2 3
1 3
4 5
5 6
4 6' No

check abc237_b '2 3
5 1 8
2 9 4' '5 2
1 9
8 4'

check abc248_d '6
2 2 5 1 2 5
4
1 6 2
3 6 5
1 1 2
1 4 3' '3
2
1
0'

check abc250_f '4
0 0
5 0
5 3
0 3' 30

check abc262_b '5 7
1 2
1 3
1 4
2 3
2 4
3 4
4 5' 4

check abc264_d tacoder 1

check abc267_c '5 3
-4 -3 -2 -1 -5' -10

check abc275_c '.#.......
#.#......
.#......#
.........
.........
.........
.........
.........
.........' 1

check abc284_d '3
12
18
605' '2 3
3 2
11 5'

check abc287_e '5
code
cod
code
coast
z' '4
3
4
2
0'

check abc289_g '4 3
5 5 10 1
0 2 20' '15 21 84'

check abc309_c '5 7
2 3
5 2
2 5
6 1
9 4' 3

check abc317_e '4 5
S...G
..^..
.#...
.....' 10

check abc318_d '5
9 8 7 6
7 10 1
1 1
1' 18

check abc332_f '4 3
2 4 6 8
1 2 8
2 4 0
3 3 10' '5 4 10 332748123'

check abc333_g '0.75
2' '1 2'

check abc339_e '6 2
1 3 9 3 5 7' 5

check abc340_f '9 -6' -1

check abc343_g '5
abc
bc
cde
bcd
abc' 5

check abc345_d '3 3 3
2 3
3 1
2 2' Yes

check abc347_b ababa 9

check abc348_b '3
0 0
1 0
-1 0' '2
3
2'

check abc348_e '5
1 2
2 3
3 4
4 5
1 2 10 3 1' 9

check abc352_d '6 3
1 4 2 6 3 5' 3

check abc356_d '14 10' 14

check abc357_d 11 33581770

check abc360_e '5 1' 399297743

check abc368_d '8 3
1 2
2 3
2 4
2 5
5 6
6 7
6 8
4 7 8' 6

check abc371_d '4
-1000000000 -7 1 1000000000
1000000000 80 30 1000000000
4
-1000000000 1000000000
-7 1
0 0
1 1000000000' '2000000110
110
0
1000000030'

check abc373_d '6 4
1 2 4
2 3 -7
1 3 -3
4 5 6' '0 4 -3 0 6 0'

check abc380_e '7 10
1 2 4
1 5 4
2 4
1 3 4
2 4
1 4 6
2 4
1 1 6
1 7 6
2 6' '3
4
0
7'

check abc389_d 3 21

check abc395_c '6
1 4 7 2 7 1' 3

check abc422_b '3 3
###
#.#
###' Yes

check abc242_g '6
1 1 2 1 2 2
4
1 6
2 5
4 4
3 6' '2
2
0
1'

check abc319_g '5 3
1 5
1 4
2 3' '2'

check abc351_g '5 3
1 1 2 2
2 3 4 5 6
4 1
3 0
1 7' '38
2
7'

check abc255_h '6 4
2 1 4
5 3 6
7 1 6
9 6 6' '20
76
51
12'

check abc274_f '3 2
100 1 2
20 4 1
40 2 3' '160'

check abc331_f '5 6
abcca
2 1 5
2 3 4
1 4 b
2 1 5
2 2 4
2 1 2' 'No
Yes
Yes
Yes
No'

check abc266_h '7
1 0 1 3
4 1 3 20
3 1 2 7
6 2 3 11
4 0 0 31
9 2 4 5
2 3 0 100' '46'

check abc386_f '2
abacabad
bacabade' 'Yes'

check abc464_f '3 4
1 2 5' '499122183'

check abc234_h '6 5
6 8
0 0
3 4
0 1
8 6
20 0' '5
1 3
1 5
2 3
2 4
3 4'

check abc349_f '8 12
1 3 4 6 6 5 9 12' '46'

check nikkei2019_2_qual_d '7 5
3 7 9
1 4 8
4 6 2
6 7 3
1 7 19' '13'

check abc214_e '2
3
2 2
1 2
1 3
3
8 9
8 9
8 9' 'Yes
No'

check abc325_d '6
1 1
1 1
1 1
2 1
9 1
9 1' '5'

check arc042_b '1 1
3
0 0
3 0
0 4' '1.000000000000000'

check abc314_f '3
1 2
1 3' '166374060 166374060 332748118'

check abc192_e '5 5 1 5
1 2 3 4
2 5 5 7
1 3 5 1
3 4 1 2
4 5 2 3' '11'

check abc477_g '6 4
3 1 1 1 2 2
1 2
1 3
2 4
2 5
3 6
4 6 1 1
4 6 2 3
4 5 1 2
1 6 2 6' '2
1
2
0'

check abc204_e '4 4
1 2 1 0
2 3 0 25
3 4 0 0
4 4 1 0' '9'

check abc367_f '2 4
1 2
2 1
1 1 1 1
1 1 2 2
1 2 1 2
2 2 1 2' 'No
Yes
Yes
No'

check abc420_e '4 12
3 3
2 1
1 2 4
1 1 2
3 4
1 1 4
2 1
3 2
2 3
3 3
2 3
3 3' 'No
Yes
No
Yes
No'

check abc294_e '1000000000000 3 3
4 3
8 5
4 999999999992
4 2
8 6
4 999999999992' '999999999999'

check abc433_b '6
5 3 3 1 4 5' '-1
1
1
3
1
-1'

check abc359_e '6
1000000000 3 3 1 4 1000000000' '1000000001 1000000004 1000000007 1000000008 1000000017 6000000001'

check abc482_e '10
1 2
1 3
1 4
1 5
2 6
2 7
3 8
3 9
4 10
10 10 10 10 10 10 10 10 2 10' '5'

check abc213_c '1000000000 1000000000 6
1000000000 8
2 999999999
72 8
2 1
72 999999999
72 20' '3 2
1 4
2 2
1 1
2 4
2 3'

check abc245_g '7 5 3 3
1 1 2 3 1 2 3
1 2 3
1 4 1
2 4 2
3 4 4
4 5 1
4 6 2' '5 6 5 1 5 3 -1'

check abc227_g '50 3' '45'

check abc366_d '3
0 1 2
10 11 12
20 21 22
100 101 102
110 111 112
120 121 122
200 201 202
210 211 212
220 221 999
8
1 3 1 3 1 3
2 2 2 2 2 2
1 2 2 3 3 3
1 3 1 1 2 3
2 3 1 2 1 3
2 3 2 3 2 3
3 3 3 3 3 3
1 1 1 1 1 1' '3774
111
268
609
1872
2109
999
0'

check abc478_e '4 4
0 2 4
0 4 2
1 3 2
1 4 1' 'Yes
3 2 1 2'

check typical90_059 '7 6 6
1 2
1 2
2 5
3 4
4 5
5 7
1 7
2 4
3 7
1 7
5 6
6 7' 'Yes
No
Yes
Yes
No
No'

check abc315_h '6
2 0 3 0 0 1' '2 0 27 0 0 171'

check abc462_g '4
1 1 2 3
1 2 2 3' '748683265'

check abc462_g '2
1 1
2 2' '1'

check abc467_g '4 6
5 5 5 5
2 5 1 4 10
1 9 2 4 15
4 2 1 4 20
3 5 2 3 11
2 1000000000 2 2 1000000000
3 1000000000 1 4 2000000010' '2
3
4
-1
1
4'

check abc473_g '4 5' '748683265'

check abc473_g '1 2' '0'

check abc445_g '3 1 1
.#.
#.#
.#.' 'o#o
#.#
o#o'

check abc447_g '6
1 1000000000
2 1000000000
3 1000000000
4 1000000000
1 1000000000
2 1000000000' '6000000000'

check abc447_g '6
1 3
2 4
3 5
3 6
4 7
5 8' '-1'

check abc345_e '5 2
1 4
1 20
2 8
1 6
2 2' '34'

check abc447_g '9
4 100000000
1 200000000
2 700000000
3 300000000
5 400000000
4 900000000
3 900000000
5 900000000
4 500000000' '3300000000'

check abc426_g '6
2 1000000000
3 800000000
1 900000000
4 1000000000
2 700000000
1 600000000
7
1 6 6
2 5 1
2 2 2
4 6 5
1 4 6
6 6 1
2 6 4' '3200000000
900000000
0
1600000000
2700000000
600000000
2200000000'

check abc453_g '2 3 9
2 1 1 1000000000
2 1 2 1000000000
2 1 3 1000000000
1 2 1
2 1 2 0
3 2 1 3
2 2 1 4
3 1 1 2
3 2 1 1' '3000000000
1000000000
4'

check abc436_g '2 1000000000000000000
20 20' '187761802'

check abc443_g '5
1 1 0 0
5 5 0 3
6 9 1 0
6 9 4 0
1000000000 1000000000 999999999 999999999' '0
3
0
3
500000000'

check abc439_g '4 2 3
1 3' '239812609
807174145
949501953'
check abc403_g '9
999999999
999999999
999999999
0
0
1
999999996
999999996
999999996' '1000000000
1000000000
2000000000
1000000001
2000000001
1000000004
2000000003
2000000003
3000000003'

check abc412_g '6 5
1 2 2 2 2 1
1 2
2 3
3 4
4 5
5 6' '5'

check abc422_g '24 3 4 7' '6
842403358'

check abc391_g '3 3
aba' '13824 3529 222 1'

check abc402_g '6
5 8 3 6 1
9 5 2 4 4
3 10 0 2 9
7 1 0 0 0
1000000 1000000 999999 0 1
1000000 1000000 0 999999 999999' '62
56
54
0
333332333334000000
999998000001000000'

check abc417_g '8
1 0 2
2 2 3
0 3 4
4 1 6
5 3 8
3 6 5
7 7 15
6 8 10' '0
1
1
1
0
0
1
0'

check abc364_g '5 5 3
1 2 2
2 3 3
3 4 5
4 5 7
1 5 20' '5
10
17'

check abc395_g '4 1
0 3 100 100
3 0 4 1
100 4 0 5
100 1 5 0
4
2 3
3 4
4 2
3 2' '7
8
4
7'

check abc364_g '7 8 4
1 5 1000000000
2 5 700000000
2 5 1000000000
3 5 1000000000
4 5 1000000000
5 6 9
6 7 13
4 7 1000000000' '3700000000
2700000000
2700000009
2700000022'

check abc376_g '3
1
0
100000000
3
0 0 1
1 6 20
4
0 1 2 3
4 2 5 1' '1
406692146
748683267'

check abc367_g '4 2 2
0 1 2 3' '28'

check abc368_g '6
65 32 12 5 8 312
4 1 3 15 16 2
6
3 2 6
3 1 5
1 5 6
2 4 9
3 2 6
3 3 5' '46080
69840
27648
1728'

check abc374_g '5
AC
BC
CD
DE
DF' '2'

check abc354_g '5
a
ab
c
ab
abc
5 7 6 8 12' '14'

check abc361_g '8
0 1
1 0
1 2
2 1
199998 199999
199999 199998
199999 200000
200000 199999' '2'

check abc383_g '6 2
-5 3 4 -1 6 -2' '7 12 5'

check abc383_g '18 2
-1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1 -1' '-2 -4 -6 -8 -10 -12 -14 -16 -18'

check abc361_g '0' '0'

check abc354_g '4
a
b
c
d
1000000000 1000000000 1000000000 1000000000' '4000000000'

check abc383_g '11 2
-4 7 1 2 3 4 5 6 7 8 9' '17 30 39 47 52'

check abc317_g '3 3
2 2 2
3 3 3
1 1 1' 'Yes
2 2 2
3 3 3
1 1 1'

check abc324_g '6
5 1 6 4 3 2
8
2 0 2
1 1 2
1 2 1
2 2 4
2 0 0
1 5 0
1 6 6
1 4 1' '4
2
1
0
2
2
0
0'

check abc326_g '2 4
10 6
6 7 1 10
2 1
2 1
1 1
3 2' '4'

check abc332_g '2 3
8 10
4 3 8' '14'

check abc345_g '4 3' '0
665496236
850356301
480636170'

check abc346_g '6
1 2 1 2 3 3' '18'

check abc286_g '7 8
1 2
2 3
4 5
1 3
1 4
2 5
1 6
3 7
5
4 5 6 7 8' 'Yes'

check abc286_g '4 3
1 2
1 3
1 4
3
1 2 3' 'No'

check abc293_g '8 5
1 1 1 1 200000 200000 200000 1
1 8
1 4
4 8
2 3
2 8' '11
4
1
0
5'

check abc307_g '4
-7 1 1 2' '12'

check abc314_g '4 3 5
5 1
1 2
4 3
8 2' '0 2 4 4'

check abc287_g '3
5 2
5 3
1 2
8
3 4
1 1 9
3 3
2 2 0
3 5
3 4
2 1 1
3 2' '20
23
-1
20
10'

check abc291_g '3
0 1 3
0 2 3' '8'

check abc306_g '4
3 3
1 2
2 3
3 2
3 3
1 2
2 3
3 1
5 5
1 2
2 3
3 4
4 5
5 1
4 4
1 2
2 3
3 4
4 1' 'No
No
Yes
Yes'

check abc310_g '5 2
3 1 4 1 5
1 1 2 3 5' '3 0 499122179 499122178 5'

check abc300_g '36 3' '14'

check abc336_g '0 0 0 0 0 2 0 0 0 0 2 0 0 0 0 0' '2'

check abc337_g '7
1 2
2 3
2 4
4 5
4 6
6 7' '0 1 3 4 8 9 15'

check abc340_g '3
1 2 1
1 2
2 3' '4'

check abc347_g '3
1 1 1
1 0 5
5 5 5' '1 1 1
1 3 5
5 5 5'

check abc348_g '3
4 1
5 6
3 2' '3
5
6'

check abc349_g '5
0 0 2 0 0' 'Yes
1 1 2 1 1'

check abc349_g '5
0 1 2 0 0' 'No'

check abc323_g '3
1 3 2' '1 2 0'

check abc300_g '10000000000000000 97' '2345134674'

check abc323_g '4
2 4 1 3' '1 7 7 1'

check abc460_f '4
1 2
2 3
3 4
5
1
4
1
4
2' '2
1
2
3
3'

check abc481_f '5 7
1 2 7
1 2 3
1 3 3
2 4 8
3 4 1
4 5 2
1 5 9' '3
3
31
9'

check abc475_e '3 2 2
oo
oo
ox
xx
4
3 1
2 2
1 2
3 2' 'No
Yes
No
Yes'

check abc479_e '5
1 2
2 3
3 4
4 5' '7 8 10 7 3'

check abc460_f '2
1 2
3
1
2
1' '0
-1
0'

check abc475_e '1 1 1
o
o
3
1 1
1 1
1 1' 'No
Yes
No'

check abc477_f '4 5 5
1 1
3 5
2 4
5 5
1 4 1 5
2 3 3 4
1 1 2 5
4 4 5 5
1 3 1 3' '8
4
0
1
4'

check abc472_e '2
4 4
1 2
2 3
3 4
2 4
4 4
1 3
3 2
2 4
4 1' '3
2 3 4
-1'

check abc476_f '2 5
2 4
3 2' '14'

check abc366_e '2 4
1 4
3 4' '11'

check abc476_e '6 4
5 2 1 6 3 4
1 6
3 4
2 5
4 6' '5 2 6 4 3 1'

check abc472_f '4 2
0 0
6 0
6 3
0 3
1 3
3 1' '4.000000000000000 1.000000000000000
2.000000000000000 2.000000000000000'

check abc474_f '5
1 4 5 6 4' '5'

check abc465_e '140' '53'

check abc465_f '4
000000 1000000000
012345 1000000000
022345 1000000000
999999 7
4
000000 999999
012345 022345
012345 012345
020000 019999' '3000000007
2000000000
1000000000
0'

check abc467_f '3 6
2 3 4
8 8 1
1 2 5
2 1 1
2 2 1
2 3 10
1 3 1
2 3 10' '15
13
12
14
11
11'

check abc196_e '4
3 1
-1 2
6 3
-2 1
5
-7 -4 -1 3 9' '-3
-3
0
4
4'

check abc461_e '3 8
2 2
1 1
1 3
2 1
2 1
1 3
2 3
1 1' '0
3
6
4
4
5
3
5'

check abc459_e '3
3 1
998244353 4 1
2 1 2' '24'

check abc459_f '3
1
9
3
3 2 1
4
0 0 0 0' '0
4
7'

check abc466_e '5 2
10 17
10 8
10 16
10 1
10 15' '66'

check abc449_f '5 7 2 3 3
1 3
2 4
5 7' '12'

check abc452_f '6 2
3 1 5 2 4 6' '4'

check abc455_f '3 4
1 3 2
2 2 5
2 3 1
1 3 1' '12
0
24
75'

check abc456_f '4
1 1
7
3 2
1 90 2
4 4
5 2 4 6
5 3
8 9 3 7 2' '7
3
13
5'

check abc458_e '2 2 2' '12'

check abc456_e '2
2 1
1 2
3
oox
xxo
3 2
1 2
2 3
3
oxx
xox
xxo' 'Yes
No'

check abc457_e '5 5
1 2
3 4
2 2
2 2
5 5
6
1 4
1 2
2 2
3 4
3 5
1 5' 'Yes
Yes
Yes
No
Yes
No'

check abc450_f '5 5
3 5
1 2
1 2
2 4
4 5' '9'

check abc451_f '7 9
1 2
1 3
4 5
4 6
4 7
1 4
2 5
2 3
2 7' '1
1
2
2
2
3
3
-1
-1'

check abc449_e '4 4
3 3 2 4
7
4
5
6
7
8
11
1000000000000000000' '4
1
1
2
4
3
4'

check abc453_e '5
1 4
1 4
2 3
2 2
3 3' '6'

check abc451_e '4
2 5 6
3 4
7' 'Yes'

check abc439_e '6
4 4
3 2
2 3
2 2
1 1
1 2' '3'

check abc441_e '6
ACBACA' '12'

check abc446_f '5 5
1 3
3 2
2 5
1 5
5 4' '2
-1
1
-1
0'

check abc444_e '6 4
2 6 10 6 3 7' '11'

check abc446_e '6 2 3' '23'

check abc445_f '2 2
7 1
2 9' '3
3'

check abc447_f '2
9
1 2
2 3
1 4
1 5
2 6
2 7
3 8
3 9
3
1 2
2 3' '3
1'

check abc448_e '3 9
5 2
0 2
7 4' '7705'

check abc441_f '4 3
2 8
1 3
1 3
2 5' 'ABBC'

check abc439_f '5
2 5 1 4 3' '7'
