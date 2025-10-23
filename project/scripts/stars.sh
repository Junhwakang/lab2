#!/usr/bin/env bash
set -euo pipefail

rows=${1:-5}   # 파라미터로 줄 수 조절 가능 (기본 5)
for ((i=rows;i>=1;i--)); do
  # i개의 '*' 출력
  line=""
  for ((k=1;k<=i;k++)); do line="${line}*"; done
  echo "$line"
done