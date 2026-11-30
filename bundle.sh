#!/bin/bash

OUTPUT_FILE="src/submit.cc"

echo "채점 서버 제출용 파일 자동 병합"

> "$OUTPUT_FILE"

cat << 'EOF' >> "$OUTPUT_FILE"

EOF

append_file() {
  local file="$1"

  if [ ! -f "$file" ]; then
    echo -e "파일을 찾을 수 없습니다: $file"
    return
  fi

  echo -e "병합 중: $desc ($file)"
  
  grep -v '^#include "' "$file" | \
  grep -v '_H_' | \
  grep -v '^using namespace std;' >> "$OUTPUT_FILE"

  echo -e "\n" >> "$OUTPUT_FILE"
}

append_file "include/node.h"
append_file "src/node.cc"

append_file "include/avl_tree.h"
append_file "src/avl_tree.cc"

append_file "include/avl_set.h"
append_file "src/avl_set.cc"

append_file "src/main.cc"

echo "병합 완료" 
