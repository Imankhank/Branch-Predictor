#!/usr/bin/env python3
import re
import matplotlib.pyplot as plt
import os

# Benchmarks
benchmarks = ["gcc", "jpeg", "perl"]

# Range of m values
m_values = list(range(7, 21))

# Folder containing simulator outputs
# Assumes files named like: gcc_m7.txt, jpeg_m10.txt, etc.
OUT_DIR = "./"

# Function to extract misprediction rate from a simulator output
def extract_mispred_rate(file_path):
    with open(file_path) as f:
        text = f.read()
    # Look for line like: "misprediction rate: 12.34%"
    # Adjust regex if your simulator prints differently
    m = re.search(r"misprediction rate:\s*([\d.]+)", text, re.IGNORECASE)
    if m:
        return float(m.group(1))
    else:
        raise ValueError(f"Misprediction rate not found in {file_path}")

# Store data
data = {b: [] for b in benchmarks}

# Read all files
for bench in benchmarks:
    for m in m_values:
        file_path = os.path.join(OUT_DIR, f"{bench}_m{m}.txt")
        if not os.path.exists(file_path):
            print(f"Warning: {file_path} not found, skipping")
            data[bench].append(None)
            continue
        rate = extract_mispred_rate(file_path)
        data[bench].append(rate)

# Plotting
for bench in benchmarks:
    plt.figure(figsize=(8,5))
    plt.plot(m_values, data[bench], marker='o', linestyle='-', color='b')
    plt.xticks(m_values)
    plt.xlabel("m (Bimodal Table Size)")
    plt.ylabel("Branch Misprediction Rate (%)")
    plt.title(f"{bench}, bimodal")
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(f"{bench}_bimodal.png", dpi=300)
    plt.show()

# Optional: print min misprediction info for analysis
print("\n=== Minimum misprediction rates ===")
for bench in benchmarks:
    rates = [r for r in data[bench] if r is not None]
    if rates:
        min_rate = min(rates)
        min_m = m_values[rates.index(min_rate)]
        print(f"{bench}: min misprediction rate = {min_rate:.2f}% at m = {min_m}")
