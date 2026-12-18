#!/bin/bash
# Bien dich va chay tat ca cac bai; dau ra man hinh luu vao dau_ra_man_hinh.txt
cd "$(dirname "$0")"
for d in bai*/ de*/; do
  d=${d%/}
  ( cd "$d" && gcc -Wall -o "$d" "$d.c" -lm && ./"$d" < dau_vao_ban_phim.txt > dau_ra_man_hinh.txt; echo "$d: exit $?" )
done
