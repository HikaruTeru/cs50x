scores = []

for i in range(3):
    while True:
        try:
            score = int(input("Score: "))
            scores += [score]
            break
        except ValueError:
            print("Not an integer")

average = sum(scores)/len(scores)
print(f"Average: {average:.2f}")

            
