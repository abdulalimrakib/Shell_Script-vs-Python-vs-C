#!/bin/bash

FILE="./dataset.csv"

# ---------------- Load CSV ----------------
START=$(date +%s%3N)  # milliseconds
# No explicit loading needed, we'll process with awk/grep
END=$(date +%s%3N)
echo "CSV loaded for shell script: $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Search by Country ----------------
read -p "Enter country name to search: " COUNTRY
START=$(date +%s%3N)
grep -i "^$COUNTRY" "$FILE" | awk -F',' '{print $0}'
if [ $? -ne 0 ]; then
    echo "No data found for country: $COUNTRY"
fi
END=$(date +%s%3N)
echo "Search by country for shell script: $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Total GDP ----------------
START=$(date +%s%3N)
awk -F',' 'NR>1 {sum += $7} END {printf "Total GDP: %.2f\n", sum}' "$FILE"
END=$(date +%s%3N)
echo "Total GDP computed for shell script in $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Average GDP ----------------
START=$(date +%s%3N)
awk -F',' 'NR>1 {sum += $7; count++} END {if(count>0) printf "Average GDP: %.2f\n", sum/count; else print 0}' "$FILE"
END=$(date +%s%3N)
echo "Average GDP computed for shell script in $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Sort by GDP ascending ----------------
START=$(date +%s%3N)
echo -e "\nData sorted by GDP (ascending):"
(head -n 1 "$FILE" && tail -n +2 "$FILE" | sort -t',' -k7,7n) 
END=$(date +%s%3N)
echo "Sorting by GDP for shell script: $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Year Range Search ----------------
read -p "Enter year range to search (start end): " YEAR_START YEAR_END
START=$(date +%s%3N)
awk -F',' -v start=$YEAR_START -v end=$YEAR_END 'NR>1 && $2>=start && $2<=end {print $0}' "$FILE"
END=$(date +%s%3N)
echo "Search by year range for shell script: $((END-START)) ms"
read -p "Press Enter to continue..."

# ---------------- Top CO2 Emitters ----------------
read -p "Enter year to find top CO2 emitters: " YEAR
START=$(date +%s%3N)
echo -e "\nTop 10 CO2 emitters in $YEAR:"
awk -F',' -v year="$YEAR" 'NR>1 && $2==year {print $0}' "$FILE" | sort -t',' -k4,4nr | head -n 10
END=$(date +%s%3N)
echo "Top CO2 emitters for shell script: $((END-START)) ms"
