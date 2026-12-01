#! /usr/bin/bash

pos=50
zeros=0
echo "$pos | $zeros zeros"
while read line; do
  direction="${line:0:1}"
  distance="${line:1}"

  if [[ $direction == "L" ]]; then
    pos=$((pos-distance))
  else
    pos=$((pos+distance))
  fi

  while ((pos > 99)); do
    ((pos-=100))
  done
  while ((pos < 0)); do
    ((pos+=100))
  done

  if ((pos==0)); then
    ((zeros++))
  fi

  echo "$line -> $pos | $zeros zeros"
  # read -r key </dev/tty
done < ../input.txt
