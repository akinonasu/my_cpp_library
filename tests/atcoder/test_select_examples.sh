#!/usr/bin/env bash
set -euo pipefail
selector=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)/select_examples.pl
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
unset GIT_DIR GIT_WORK_TREE GIT_COMMON_DIR GIT_INDEX_FILE GIT_OBJECT_DIRECTORY GIT_ALTERNATE_OBJECT_DIRECTORIES
export LC_ALL=C GIT_CONFIG_NOSYSTEM=1 GIT_CONFIG_GLOBAL=/dev/null
git init -q --template= "$tmp/repo"
cd "$tmp/repo"
git config user.name test
git config user.email test@example.invalid

commit() { git add -A && git commit -qm fixture; }
check_plan() {
    local name=$1 diagnostic=$2
    shift 2
    perl "$selector" "$(git rev-parse HEAD^)" "$(git rev-parse HEAD)" > "$tmp/plan" 2> "$tmp/log"
    if ! grep -Fq "$diagnostic" "$tmp/log" || ! diff -u <(for item in "$@"; do echo "$item"; done) "$tmp/plan"; then
        echo "FAILED: $name" >&2
        cat "$tmp/log" >&2
        exit 1
    fi
    echo "$name: OK"
}

runner=tests/atcoder/run_examples.sh
smoke=(abc256_e abc272_f abc293_e abc294_g abc383_c abc442_d)
mkdir -p tests/{atcoder,algorithm} algorithm utility
touch utility/debug.hpp
printf '%s\n' '#include <utility/debug.hpp>' '#include <sys/resource.h>' '#include <sys/wait.h>' > template.cpp
for name in "${smoke[@]}" sample; do touch "tests/atcoder/$name.cpp"; done
echo "check sample '0' '0'" > "$runner"
commit
base=$(git rev-parse HEAD)

# 新例と、既存例向けのリテラル入力追加を両方選ぶ。
touch tests/atcoder/new.cpp
printf "%s\n" "check new '2' '2'" "check sample '1' '1'" >> "$runner"
commit
check_plan examples '8 selected' "${smoke[@]}" new sample

# 新ヘッダは直接テストを別途実行。同名ヘッダの追加なら全例に戻す。
for header in fresh debug; do
    git switch -q --detach "$base"
    mkdir -p algorithm tests/algorithm
    touch "algorithm/$header.hpp"
    test_path="tests/algorithm/${header}_test.cpp"
    echo "#include \"algorithm/$header.hpp\"" > "$test_path"
    cp "$test_path" tests/atcoder/new.cpp
    commit
    if [[ $header == fresh ]]; then
        check_plan independent-header '7 selected' "$test_path" "${smoke[@]}" new
    else
        check_plan shadowing 'possible include shadowing' "$test_path"
    fi
done

# 基点から存在する未知の include を、無関係な例を追加しただけだからと見逃さない。
for directive in '#include <vendor/unknown.hpp>' '#include HEADER'; do
    git switch -q --detach "$base"
    echo "$directive" >> template.cpp
    commit
    touch tests/atcoder/new.cpp
    commit
    check_plan "$directive" 'ambiguous include'
done

git switch -q --detach "$base"
echo '// change' >> utility/debug.hpp
commit
check_plan shared-header 'shared or unknown change'

git switch -q --detach "$base"
echo "check sample '1' '1'" > "$runner"
commit
check_plan rewritten-runner 'runner changed'

git switch -q --detach "$base"
echo 'true' >> "$runner"
commit
check_plan nonliteral-runner-append 'runner changed'

# 手動などで比較元/先が渡らなければ、名前を出力せず全例を選ぶ。
perl "$selector" > "$tmp/plan" 2> "$tmp/log"
grep -Fq 'missing SHA' "$tmp/log" && [[ ! -s "$tmp/plan" ]] || { cat "$tmp/log" >&2; exit 1; }
echo 'missing-sha: OK'
