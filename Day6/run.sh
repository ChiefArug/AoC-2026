#!/bin/bash
gcc -g -Wall -lm main.c && ./a.out
err=$?
echo
echo
echo "Exited with code $err"
