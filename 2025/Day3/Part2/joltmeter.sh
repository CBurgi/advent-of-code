#! /usr/bin/bash
total=0

while read line; do
  echo $line
  maxes=(0 0 0 0 0 0 0 0 0 0 0 0)
  digits=${#line}
  for ((pos=0; pos<digits; pos++)); do
    digit=${line:pos:1}
    for ((n=0; n<12; n++)); do
      max_n=${maxes[n]}
      if ((digit>max_n && pos<digits-(11-n))); then
        maxes[n]=$digit
        for ((i=n+1; i<12; i++)); do
          maxes[i]=0
        done
        break
      fi
    done
  done
  max=0
  for ((i=0; i<12; i++)); do
    d=${maxes[i]}
    ((max+=d*(10**(11-i))))
  done
  echo "max = $max"
  ((total+=max))
done < ../batteries.txt

echo "total = $total"
