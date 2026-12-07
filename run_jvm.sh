#!/bin/bash
# Req 3: UPL -> TAC -> Jasmin (.j) -> .class -> chạy trên JVM, so sánh với tests/expected/<tên>.out
# Yêu cầu: java và jasmin (Ubuntu: sudo apt install default-jre jasmin-sable) hoặc JASMIN="java -jar jasmin.jar"
#   ./run_jvm.sh                chạy mọi test có tệp expected
#   ./run_jvm.sh tests/x.upl    biên dịch + chạy một chương trình UPL (in kết quả)
BIN=${BIN:-./upl}
JASMIN=${JASMIN:-jasmin}
OUT=${OUT:-build}
mkdir -p "$OUT"

compile_run() {  # $1 = tệp .upl ; in output của chương trình Java ra stdout
    local name; name=$(basename "$1" .upl)
    $BIN -j "$OUT/$name.j" "$1" > "$OUT/$name.log" 2>&1 || { cat "$OUT/$name.log"; return 1; }
    $JASMIN -d "$OUT" "$OUT/$name.j" > /dev/null || return 1
    java -cp "$OUT" "$name"
}

if [ -n "$1" ]; then compile_run "$1"; exit $?; fi

pass=0; fail=0
for exp in tests/expected/*.out; do
    name=$(basename "$exp" .out)
    if diff <(compile_run "tests/$name.upl" 2>&1) "$exp" > /dev/null; then
        echo "PASS  $name"; pass=$((pass+1))
    else
        echo "FAIL  $name"; fail=$((fail+1))
    fi
done
echo "---- $pass đạt, $fail lỗi ----"
[ $fail -eq 0 ]