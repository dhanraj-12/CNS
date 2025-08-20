import random
import math
import matplotlib.pyplot as plt
import csv

# Euclid's Algorithm with iteration counter
def gcd_euclid(a, b):
    iterations = 0
    while b != 0:
        a, b = b, a % b
        iterations += 1
    return a, iterations

# Generate random integer with given digits
def random_with_digits(digits):
    lower = 10**(digits - 1)
    upper = 10**digits - 1
    return random.randint(lower, upper)

trials = 100
results = []

# Case (a): both numbers same digits
for digits in range(1, 7):  # 1 to 6 digits
    total_iter = 0
    for _ in range(trials):
        a = random_with_digits(digits)
        b = random_with_digits(digits)
        _, it = gcd_euclid(a, b)
        total_iter += it
    avg_iter = total_iter / trials
    results.append((digits, avg_iter))

# Save to CSV
with open("case_a_same_digits.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["Digits", "AvgIterations"])
    writer.writerows(results)

# Plot
digits, avg_iters = zip(*results)
plt.plot(digits, avg_iters, marker="o")
plt.xlabel("Number of digits (A = B)")
plt.ylabel("Average Iterations")
plt.title("Euclid's Algorithm - Case (a)")
plt.grid(True)
plt.show()
