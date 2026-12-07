#!/bin/bash
# Chạy bộ test UPL.
#   ./run_tests.sh              mỗi test một dòng: PASS/FAIL + dòng lệnh
#   ./run_tests.sh -v           in đầy đủ: dòng lệnh, toàn bộ log (stdout+stderr), mã thoát, điều kiện, PASS/FAIL
#   ./run_tests.sh -v -s        như trên + in mã nguồn UPL có đánh số dòng
#   ./run_tests.sh -v ex2       chỉ chạy các test có tên chứa "ex2"
#   ./run_tests.sh -v > log.txt ghi toàn bộ vào file (không có mã màu khi chuyển hướng)
# Biến môi trường: BIN=đường_dẫn_tới_chương_trình (mặc định ./upl)
BIN=${BIN:-./upl}
mkdir -p build
VERBOSE=0; SHOWSRC=0; FILTER=""
for a in "$@"; do
    case "$a" in
        -v) VERBOSE=1 ;;
        -s) SHOWSRC=1 ;;
        -h|--help) sed -n '2,8p' "$0" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *)  FILTER="$a" ;;
    esac
done
if [ -t 1 ]; then G=$'\e[32m'; R=$'\e[31m'; B=$'\e[1m'; D=$'\e[2m'; N=$'\e[0m'; else G=; R=; B=; D=; N=; fi

TESTS=$(cat <<'TESTS'
ex1_valid.upl||0|chương trình hợp lệ
ex2_syntax_errors.upl||1|0 lỗi từ vựng, 7 lỗi cú pháp
ex3_lex_errors.upl||1|2 lỗi từ vựng, 1 lỗi cú pháp
ex4_missing_end.upl||1|1 lỗi cú pháp
ex5_semantic.upl||1|3 lỗi ngữ nghĩa
ex6_recovery_brace.upl||1|3 lỗi cú pháp
de_bai.upl||1|7 lỗi ngữ nghĩa/kiểu
ex7_types_valid.upl||0|chương trình hợp lệ
ex8_types_lex_errors.upl||1|4 lỗi từ vựng
ex9_types_syntax_errors.upl||1|6 lỗi cú pháp
ex10_type_errors.upl||1|14 lỗi ngữ nghĩa/kiểu
ex11_types_semantic_ok.upl||0|chương trình hợp lệ
ex1_valid.upl|--tac|0|ifFalse t4 goto L2
ex7_types_valid.upl|--tac|0|QUADRUPLES TABLE
ex12_codegen.upl|-j build/t.j|0|Đã sinh Jasmin
TESTS
)
TOTAL=$(echo "$TESTS" | grep -c "${FILTER:-.}")
pass=0; fail=0; n=0
while IFS='|' read -r file flags code expect; do
    [ -z "$file" ] && continue
    [ -n "$FILTER" ] && [[ "$file" != *"$FILTER"* ]] && continue
    n=$((n+1))
    cmd="$BIN${flags:+ $flags} tests/$file"
    out=$($cmd 2>&1); rc=$?
    ok=1; [ "$rc" = "$code" ] || ok=0
    echo "$out" | grep -qF -- "$expect" || ok=0
    [ $ok = 1 ] && { st="${G}PASS${N}"; pass=$((pass+1)); } || { st="${R}FAIL${N}"; fail=$((fail+1)); }

    if [ $VERBOSE = 0 ]; then
        echo "$st  $cmd"
        continue
    fi
    echo "${B}=== [$n/$TOTAL] $file${flags:+  ($flags)} ===${N}"
    if [ $SHOWSRC = 1 ]; then
        echo "${D}--- mã nguồn ---${N}"; cat -n "tests/$file"; echo "${D}--- kết quả ---${N}"
    fi
    echo "\$ $cmd"
    [ -n "$out" ] && echo "$out"
    echo "${D}--- mã thoát: $rc (mong đợi $code) | cần có: \"$expect\" ---${N}"
    echo "=> $st"
    echo
done <<< "$TESTS"

echo "${B}---- $pass đạt, $fail lỗi (tổng $((pass+fail)) test) ----${N}"
[ $fail -eq 0 ]
