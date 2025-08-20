import csv
import time

# ==================== Global Variables ====================
records = []  # Store each CSV row as a list
filename = "./dataset.csv"

# ==================== CSV Loading ====================
def load_csv(file_path):
    global records
    start = time.time()
    with open(file_path, newline='', encoding='utf-8') as csvfile:
        reader = csv.reader(csvfile)
        next(reader)  # Skip header
        for row in reader:
            records.append(row)
    end = time.time()
    print(f"CSV loaded for python: {(end - start) * 1000:.2f} ms")

# ==================== Helper Functions ====================
def get_gdp(row):
    try:
        return float(row[6])  # 7th column
    except:
        return 0.0

def get_co2(row):
    try:
        return float(row[3])  # 4th column
    except:
        return 0.0

def get_year(row):
    try:
        return int(row[1])  # 2nd column
    except:
        return 0

# ==================== Country Search ====================
def search_by_country(country):
    start = time.time()
    found = False
    for row in records:
        if country.lower() in row[0].lower():  # assuming country is 1st column
            print(",".join(row))
            found = True
    if not found:
        print(f"No data found for country: {country}")
    end = time.time()
    print(f"Search by country for python: {(end - start) * 1000:.2f} ms")

# ==================== GDP Calculations ====================
def calculate_total_gdp():
    start = time.time()
    total = sum(get_gdp(row) for row in records)
    end = time.time()
    print(f"Total GDP for python: {total:.2f} (computed in {(end - start) * 1000:.2f} ms)")
    return total

def calculate_average_gdp():
    start = time.time()
    gdp_values = [get_gdp(row) for row in records]
    avg = sum(gdp_values) / len(gdp_values) if gdp_values else 0.0
    end = time.time()
    print(f"Average GDP for python: {avg:.2f} (computed in {(end - start) * 1000:.2f} ms)")
    return avg

# ==================== Sorting by GDP ====================
def sort_by_gdp_ascending():
    start = time.time()
    records.sort(key=get_gdp)
    end = time.time()
    print("\nData sorted by GDP (ascending):")
    for row in records:
        print(",".join(row))
    print(f"Sorting by GDP for python: {(end - start) * 1000:.2f} ms")

# ==================== Year Range Search ====================
def search_by_range(year_start, year_end):
    start = time.time()
    found = False
    print(f"\nData between years {year_start} and {year_end}:")
    for row in records:
        year = get_year(row)
        if year_start <= year <= year_end:
            print(",".join(row))
            found = True
    if not found:
        print(f"No data found in the range {year_start}-{year_end}")
    end = time.time()
    print(f"Search by year range for python: {(end - start) * 1000:.2f} ms")

# ==================== Top CO2 Emitters ====================
def top_co2_emitters(year, top_n):
    start = time.time()
    year_records = [row for row in records if get_year(row) == year]
    if not year_records:
        print(f"\nNo records found for year {year}")
        return
    year_records.sort(key=get_co2, reverse=True)
    print(f"\nTop {top_n} CO2 emitters in {year}:")
    for row in year_records[:top_n]:
        print(",".join(row))
    end = time.time()
    print(f"Top CO2 emitters for python: {(end - start) * 1000:.2f} ms")

# ==================== Main Function ====================
if __name__ == "__main__":
    # Load CSV
    load_csv(filename)
    input("Press Enter to continue...")

    # Search by country
    country = input("Enter country name to search: ")
    search_by_country(country)
    input("Press Enter to continue...")

    # Total and Average GDP
    calculate_total_gdp()
    input("Press Enter to continue...")
    
    calculate_average_gdp()
    input("Press Enter to continue...")

    # Sort by GDP
    sort_by_gdp_ascending()
    input("Press Enter to continue...")

    # Year range search
    year_start, year_end = map(int, input("\nEnter year range to search (start end): ").split())
    search_by_range(year_start, year_end)
    input("Press Enter to continue...")

    # Top CO2 emitters
    year = int(input("\nEnter year to find top CO2 emitters: "))
    top_co2_emitters(year, 10)  # Top 10
