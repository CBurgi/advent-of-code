#! /usr/bin/bash

repeats=0
repeats_sum=0

read ids < ../input.txt
IFS=',' read -ra ranges <<< "$ids"
for range in "${ranges[@]}"; do
  IFS='-' read -r start end <<< "$range"
  for ((number=start; number<=end; number++)); do
    digit_total=${#number}
    for ((digit=1; digit<=digit_total/2; digit++)); do
      if ((digit_total%digit != 0)); then
        continue
      fi
      split=$((digit_total/digit))
      repeat=1
      for ((s = 1; s < split; s++)); do
        # echo "$number : $digit_total : $digit : ${number:0:digit} : ${number:digit*s:digit*s}"
        if [[ ${number:0:digit} != ${number:digit*s:digit*1} ]]; then
          repeat=0
          break
        fi
      done
      if ((repeat == 1)); then
        ((repeats++))
        ((repeats_sum+=number))
        echo "Repeat: $number - total:$repeats - sum:$repeats_sum"
        break
      fi
    done
  done
done
