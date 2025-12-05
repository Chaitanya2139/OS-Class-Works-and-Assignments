echo "===== Railway Reservation System (FCFS Scheduling) ====="

# Total seats in the train
read -p "Enter total number of seats available: " total_seats

# Number of booking requests (passengers)
read -p "Enter number of booking requests (passengers): " n

if [ "$n" -le 0 ]; then
    echo "No booking requests. Exiting."
    exit 0
fi

# Arrays to store passenger names and tickets requested
declare -a names
declare -a tickets

echo ""
echo "Enter passenger details in order of arrival (this is FCFS order):"

for ((i=0; i<n; i++)); do
    echo "---- Passenger $((i+1)) ----"
    read -p "Name: " names[i]
    read -p "Number of tickets required: " tickets[i]
done

echo ""
echo "===== Processing bookings using FCFS ====="

remaining_seats=$total_seats

printf "\n%-5s %-15s %-10s %-15s\n" "No." "Name" "Tickets" "Status"
echo "--------------------------------------------------------"

for ((i=0; i<n; i++)); do
    name=${names[i]}
    req=${tickets[i]}

    if [ "$req" -le "$remaining_seats" ] && [ "$req" -gt 0 ]; then
        status="CONFIRMED"
        remaining_seats=$((remaining_seats - req))
    else
        status="WAITING LIST"
    fi

    printf "%-5s %-15s %-10s %-15s\n" "$((i+1))" "$name" "$req" "$status"
done

echo "--------------------------------------------------------"
echo "Total seats originally : $total_seats"
echo "Seats remaining        : $remaining_seats"
echo "Seats allocated        : $((total_seats - remaining_seats))"

