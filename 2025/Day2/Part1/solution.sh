#! /usr/bin/bash

repeats=0
repeats_sum=0

read ids < ../input.txt
IFS=',' read -ra ranges <<< "$ids"
for range in "${ranges[@]}"; do
  IFS='-' read -r start end <<< "$range"
  for ((i=start; i<=end; i++)); do
    digits=${#i}
    if (($digits%2 != 0)); then
      continue
    fi
    split=$((digits/2))
    if [[ ${i:0:$split} == ${i:$(($split))} ]]; then
      ((repeats++))
      ((repeats_sum+=i))
      echo "Repeat: $i - total:$repeats - sum:$repeats_sum"
    fi
  done
done
