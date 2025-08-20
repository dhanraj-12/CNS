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
fixed_digits = 4
results = []

# Case (b): Fix A's digits, vary B's digits
for digits in range(fixed_digits, 9):  # 4 to 8 digits
    total_iter = 0
    for _ in range(trials):
        a = random_with_digits(fixed_digits)
        b = random_with_digits(digits)
        _, it = gcd_euclid(a, b)
        total_iter += it
    avg_iter = total_iter / trials
    results.append((digits, avg_iter))

# Save to CSV
with open("case_b_fixed_digits.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["Digits_B", "AvgIterations"])
    writer.writerows(results)

# Plot
digits_b, avg_iters = zip(*results)
plt.plot(digits_b, avg_iters, marker="s", color="orange")
plt.xlabel("Digits of B (A fixed at 4 digits)")
plt.ylabel("Average Iterations")
plt.title("Euclid's Algorithm - Case (b)")
plt.grid(True)
plt.show()
