import os
import re
import matplotlib.pyplot as plt

# -----------------------------------------------------------
# Configuration
# -----------------------------------------------------------
benchmark = "gcc"   # You are only using gcc trace for this part
m_values = range(7, 21)  # 7 ≤ m ≤ 20

# Dictionary to store misprediction rates per m
data = {m: [] for m in m_values}

# -----------------------------------------------------------
# Read data files and extract misprediction rates
# -----------------------------------------------------------
for m in m_values:
    for n in range(0, m + 1):
        filename = f"{benchmark}_m{m}_n{n}.txt"
        if not os.path.exists(filename):
            print(f"Warning: {filename} not found, skipping")
            continue

        # Read file content and extract misprediction rate
        with open(filename, "r") as file:
            content = file.read()

        match = re.search(r"misprediction rate:\s*([\d.]+)", content)
        if match:
            rate = float(match.group(1))
            data[m].append(rate)
        else:
            print(f"Warning: No misprediction rate found in {filename}")

# -----------------------------------------------------------
# Plot results
# -----------------------------------------------------------
plt.figure(figsize=(10, 6))

for m in m_values:
    n_points = list(range(0, len(data[m])))
    if not n_points:
        continue  # Skip if no data
    plt.plot(n_points, data[m], marker='o', label=f"m={m}")

plt.title("gcc, gshare")
plt.xlabel("Global History Length (n)")
plt.ylabel("Misprediction Rate (%)")
plt.legend(title="Predictor Size (m)", fontsize=8)
plt.grid(True, linestyle="--", alpha=0.6)
plt.tight_layout()

# Save and show the plot
plt.savefig("gcc_gshare.png")
plt.show()

print("\n=== Plot saved as gcc_gshare.png ===")
