#!/usr/bin/env bash
set -euo pipefail

# 사용: ./fibonacci.sh [개수]
n=${1:-10}
if ! [[ $n =~ ^[0-9]+$ ]] || [ "$n" -lt 1 ]; then
  echo "Usage: $0 <positive-integer>"; exit 1
fi

a=0; b=1
echo -n "Fibonacci($n): "
for ((k=1;k<=n;k++)); do
  echo -n "$a "
  let "c=a+b"   # <- let 사용 (expr 쓰려면: c=$(expr $a + $b))
  a=$b; b=$c
done
echo