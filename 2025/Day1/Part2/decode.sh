#! /usr/bin/bash

pos=50
last_pos=50
zeros=0
echo "$pos | $zeros zeros"
while read line; do
  last_pos=$pos
  direction="${line:0:1}"
  distance="${line:1}"

  while ((distance > 99)); do
    ((distance-=100))
    ((zeros++))
  done

  if [[ $direction == "L" ]]; then
    pos=$((pos-distance))
  else
    pos=$((pos+distance))
  fi

  if ((pos==0)); then
    ((zeros++))
  elif ((pos<0)); then
    if ((last_pos!=0)); then
      ((zeros++))
    fi
    ((pos+=100))
  elif ((pos>99)); then
    ((zeros++))
    ((pos-=100))
  fi

  echo "$line -> $pos | $zeros zeros"
  # read -r key </dev/tty
done < ../codes.txt
