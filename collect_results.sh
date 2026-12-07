#!/bin/bash
# Sinh toàn bộ kết quả thực tế cho phần nộp:
#   tests/actual/cli/   stdout+stderr và mã thoát của từng ca kiểm thử
#   tests/actual/jvm/   kết quả biên dịch + chạy .class trên JVM
#   tests/actual/run_tests_verbose.txt  log đầy đủ của run_tests.sh -v
#   example/            TAC mẫu, .j, .class, javap và kết quả chạy mẫu
# Chạy: ./collect_results.sh
set -u
BIN=${BIN:-./upl}
JASMIN=${JASMIN:-jasmin}
cd "$(dirname "$0")" || exit 2

make >/dev/null || { echo "Build thất bại"; exit 2; }
rm -rf tests/actual
mkdir -p tests/actual/cli tests/actual/jvm example

echo "== 1. Thu kết quả từng ca kiểm thử CLI =="
: > tests/actual/SUMMARY.txt
while IFS='|' read -r file flags code expect; do
    [ -z "$file" ] && continue
    name=$(basename "$file" .upl)
    tag=$name
    cmd="$BIN"
    [ -n "$flags" ] && { cmd="$cmd $flags"; tag="${name}_$(echo "$flags" | tr -c 'A-Za-z0-9' '_')"; }
    out="tests/actual/cli/${tag}.out"
    $cmd "tests/$file" > "$out" 2>&1
    rc=$?
    status=FAIL
    [ "$rc" = "$code" ] && status=PASS
    echo "$status | exit=$rc (mong đợi $code) | $cmd tests/$file | cần có: $expect" >> tests/actual/SUMMARY.txt
    printf '%s\n' "$out"
done <<'TESTS'
ex1_valid.upl||0|chương trình hợp lệ
ex2_syntax_errors.upl||1|7 lỗi cú pháp
ex3_lex_errors.upl||1|2 lỗi từ vựng
ex4_missing_end.upl||1|1 lỗi cú pháp
ex5_semantic.upl||1|3 lỗi ngữ nghĩa
ex6_recovery_brace.upl||1|3 lỗi cú pháp
de_bai.upl||1|7 lỗi ngữ nghĩa/kiểu
ex7_types_valid.upl||0|chương trình hợp lệ
ex8_types_lex_errors.upl||1|4 lỗi từ vựng
ex9_types_syntax_errors.upl||1|6 lỗi cú pháp
ex10_type_errors.upl||1|14 lỗi ngữ nghĩa/kiểu
ex11_types_semantic_ok.upl||0|chương trình hợp lệ
ex1_valid.upl|--tac|0|QUADRUPLES TABLE
ex7_types_valid.upl|--tac|0|QUADRUPLES TABLE
ex12_codegen.upl|-j build/t.j|0|Đã sinh Jasmin
TESTS

echo "== 2. Chạy bộ kiểm thử đầy đủ =="
./run_tests.sh -v > tests/actual/run_tests_verbose.txt 2>&1
./run_jvm.sh > tests/actual/jvm/run_jvm_verbose.txt 2>&1

echo "== 3. Lưu kết quả JVM từng chương trình =="
for exp in tests/expected/*.out; do
    name=$(basename "$exp" .out)
    $BIN -j "tests/actual/jvm/$name.j" "tests/$name.upl" > "tests/actual/jvm/$name.compile.log" 2>&1
    if $JASMIN -d tests/actual/jvm "tests/actual/jvm/$name.j" > "tests/actual/jvm/$name.jasmin.log" 2>&1; then
        java -cp tests/actual/jvm "$name" > "tests/actual/jvm/$name.out" 2>&1
        if diff -q "tests/actual/jvm/$name.out" "$exp" >/dev/null; then
            echo "PASS | $name | output khớp $exp" >> tests/actual/SUMMARY.txt
        else
            echo "FAIL | $name | output khác $exp" >> tests/actual/SUMMARY.txt
        fi
    else
        echo "FAIL | $name | jasmin lỗi" >> tests/actual/SUMMARY.txt
    fi
done

echo "== 4. Sinh mẫu TAC / Jasmin / .class / javap =="
$BIN --tac tests/ex1_valid.upl > example/ex1_tac_output.txt 2>&1
$BIN --tac tests/ex12_codegen.upl > example/ex12_codegen.tac.txt 2>&1
$BIN -j example/ex12_codegen.j tests/ex12_codegen.upl > example/ex12_codegen.jasmin.log 2>&1
$JASMIN -d example example/ex12_codegen.j >/dev/null 2>&1
if command -v javap >/dev/null 2>&1; then
    javap -c -p example/ex12_codegen.class > example/ex12_codegen.javap.txt 2>&1
else
    echo "Không có javap (cài default-jdk để xem bytecode)." > example/ex12_codegen.javap.txt
fi
java -cp example ex12_codegen > example/ex12_codegen.run.txt 2>&1

$BIN -j example/slot_demo.j example/slot_demo.upl > example/slot_demo.jasmin.log 2>&1
$JASMIN -d example example/slot_demo.j >/dev/null 2>&1
if command -v javap >/dev/null 2>&1; then
    javap -c -p example/slot_demo.class > example/slot_demo.javap.txt 2>&1
else
    echo "Không có javap (cài default-jdk để xem bytecode)." > example/slot_demo.javap.txt
fi
java -cp example slot_demo > example/slot_demo.run.txt 2>&1

$BIN --tac example/slot_demo.upl > example/slot_demo.tac.txt 2>&1

echo "== Xong =="
cat tests/actual/SUMMARY.txt
