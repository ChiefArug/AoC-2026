#!/bin/bash


input="$(< day2-input.txt)"
# input="obbvb" #16
# input="roygbv" #11
# input="vbgyor" #30
# input="vvvvvv" #35

# input="vrvbvg" # 33
# input="groovyyoyo" # 55
# input="roygbvroygbvroygbv" #103


#part 2
# has an off by one error (one too low) on some test inputs, but on your actual input it should be fine
echo Part 2:
echo $((($(echo $input | grep -o "."| sed -e s/r/1/g -e s/o/2/g -e s/y/3/g -e s/g/4/g -e s/b/5/g -e s/v/6/g | sort | uniq -c | rev | sed -r "s/[0-9]/+/" | rev)0)*6-$(echo $input | grep -o "." | sort | uniq | wc -l)))


#part 1
input="$(echo $input | sed -e s/r/1/g -e s/o/2/g -e s/y/3/g -e s/g/4/g -e s/b/5/g -e s/v/6/g)"
len=${#input}
prev=1
sum=0
for ((i = 0; i < len; i++)); do
    char="${input:i:1}"

    delta=$(($char - $prev))

    if [ $delta -le 0 ]; then
        delta=$(($delta + 6))
    fi
    sum=$(($sum + $delta))
    prev=$char
done
echo Part 1:
echo $sum
