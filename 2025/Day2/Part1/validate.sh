#! /usr/bin/bash

read ids < ../ids.txt
IFS=',' read -ra ranges <<< "$ids"
for range in "${ranges[@]}"; do
  echo $range
done
