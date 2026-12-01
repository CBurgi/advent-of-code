#! /usr/bin/bash
total=0

while read line; do
  echo $line
  max_first=0
  max_second=0
  digits=${#line}
  last_digit=$((digits-1))
  for ((pos=0; pos<digits; pos++)); do
    digit=${line:pos:1}
    if ((digit>max_first && pos<last_digit)); then
      max_first=$digit
      max_second=0
    elif ((digit>max_second)); then
      max_second=$digit
    fi
  done
  max=$((max_first*10 + max_second))
  echo "max = $max"
  ((total+=max))
done < ../batteries.txt

echo "total = $total"
