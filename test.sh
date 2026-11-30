#!/bin/bash

echo -e "최신 코드 자동 병합 실행(bundle.sh)"
./bundle.sh
g++ -Wall -O2 -std=c++14 -DONLINE_JUDGE -DDOMJUDGE -o main src/submit.cc

if [ $? -ne 0 ]; then
  echo -e "컴파일 실패"
  exit 1
fi
echo -e "\n컴파일 성공\n"

mkdir -p test

TEST_PREFIXES=(
  "sample-1-Basic.1"
  "sample-1-Basic.2"
  "sample-1-Basic.3"
  "sample-2-Advanced.1"
  "sample-2-Advanced.2"
  "sample-2-Advanced.3"
)

PASSED=0
FAILED=0
TOTAL=${#TEST_PREFIXES[@]}

echo "테스트 케이스 실행 및 diff 검사 (총 ${TOTAL}개)"
echo "-----------------------------------------------"

for PREFIX in "${TEST_PREFIXES[@]}"; do
  IN="sample/${PREFIX}.in"
  ANS="sample/${PREFIX}.out"
  OUT="test/${PREFIX}.out"

  if [ ! -f "$IN" ] || [ ! -f "$ANS" ]; then
    echo -e "파일을 찾을 수 없습니다."
    continue
  fi

  ./main < "$IN" > "$OUT"

  if diff -q --strip-trailing-cr "$ANS" "$OUT" > /dev/null 2>&1; then
    echo -e "[${PREFIX}]: PASS"
    ((PASSED++))
  else
    echo -e "[${PREFIX}]: FAIL"
    echo "--- [비교: 정답(-) vs 출력(+)] ---"
    diff -u --strip-trailing-cr "$ANS" "$OUT" | head -n 8
    echo "-----------------------------------------------"
    ((FAILED++))
  fi
done

echo "-------------------------------------------------"
echo -e "최종 결과: 통과 ${PASSED} / 실패 ${FAILED} (총 ${TOTAL}개)"
