import csv

with open("favorites.csv","r") as file:
    reader = csv.DictReader(file)
    counts = {}
    for row in reader:
        favorite = row["problem"].lower()
        if favorite in counts:
            counts[favorite] += 1
        else:
            counts[favorite] = 1

search = input("Search: ").lower()

if search in counts:
    # 打印时把 "MARIO" 变回 "Mario"
    print(f"{search.capitalize()}: {counts[search]}") 
else:
    print("No found")


