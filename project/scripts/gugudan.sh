#!/usr/bin/env bash
set -euo pipefail

# for 중첩
echo "=== for 구구단(2~9) ==="
for ((i=2;i<=9;i++)); do
  for ((j=1;j<=9;j++)); do
    printf "%d x %d = %2d%s" "$i" "$j" "$((i*j))" $([ $j -eq 9 ] && echo "" || echo "  ")
  done
done

# while 버전(예시)
echo -e "\n=== while 구구단(2~9) ==="
i=2
while [ $i -le 9 ]; do
  j=1
  while [ $j -le 9 ]; do
    printf "%d x %d = %2d%s" "$i" "$j" "$((i*j))" $([ $j -eq 9 ] && echo "" || echo "  ")
    j=$((j+1))
  done
  i=$((i+1))
done

# until 버전(예시)
echo -e "\n=== until 구구단(2~9) ==="
i=2
until [ $i -gt 9 ]; do
  j=1
  until [ $j -gt 9 ]; do
    printf "%d x %d = %2d%s" "$i" "$j" "$((i*j))" $([ $j -eq 9 ] && echo "" || echo "  ")
    j=$((j+1))
  done
  i=$((i+1))
done