#!/usr/bin/env bash
set -euo pipefail

# A) ls 기반: 현재 디렉터리 항목 수(숨김 포함, . .. 제외)
count_all=$(ls -1A | wc -l)

# B) 파일만(디렉터리 제외) 수: ls -lp 로 디렉터리는 슬래시(/)가 뒤에 붙음
count_files=$(ls -lp | grep -v '/$' | grep -v '^total ' | wc -l)

echo "Entries (ls -1A): ${count_all}"
echo "Files only (ls -lp, exclude dirs): ${count_files}"