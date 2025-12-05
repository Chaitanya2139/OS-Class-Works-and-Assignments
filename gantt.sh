# Time Quantum input
echo -n "Enter Time Quantum: "
read ta
# Initialize variables
time=0
completed_count=0
total_wait=0
total_turnaround=0
echo I
echo "Gantt Chart (Order of Execution):"
echo -n "j"
# Round Robin Execution
while [ Scompleted.
_count -It $n ]
do
  for (( i=0; i<$n; i++ ))
  do
    if [ ${arrival[$i]} -le $time ] && [ ${completed[$i]} -eq 0 ]
    then
      if [ ${burst[$i]} -gt $ta ]
      then
        time=$((time + ta))
        burst[$i]=$((burst[$i] - ta))
        echo -n "P${pid[$i]} "
      else
        time=$((time + burst[$i]))
        waiting[$i]=$((time - arrival[$i] - burst[$i]))
        turnaround[$i]=$((time - arrival[$i]))
        total_wait=$((total_wait + waiting[$i]))
        total_turnaround=$((total_turnaround + turnaround[$i]))
        burst[$i]=0
        completed[$i]=1
        completed_count=$((completed_count + 1))
        echo -n "P${pid[$i]} "
      fi
    fi
  done
done