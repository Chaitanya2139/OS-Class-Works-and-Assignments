#!/bin/bash

echo "====================================================================="
echo "          round robin cpu scheduling                                 "
echo "====================================================================="
echo -n "Enter number of processes: "
read n
#Arrays for storing process data

declare -a pid burst arrival waiting turnaround completed

#Taking process details

  for ((i=0; i<$n; i++ ))

    do

    echo "Enter details for Process $((i+1))"
    pid[$i]=$((i+1))
    echo -n "Burst Time: "
    read burst[$i]
    echo -n "Arrival Time: "
    read arrival[$i]
    completed[$i]=0
    done