import re
import csv
import os

output_file = "gshare_results.csv"
pattern_filename = re.compile(r"gcc_m(\d+)_n(\d+)")
pattern_rate = re.compile(r"misprediction rate:\s*([\d.]+)%")

results = []

# Loop through all files
for filename in os.listdir("."):
    if filename.startswith("gcc_m") and "_n" in filename:
        match_name = pattern_filename.search(filename)
        if not match_name:
            continue
        m = int(match_name.group(1))
        n = int(match_name.group(2))

        with open(filename, "r") as f:
            content = f.read()
            match_rate = pattern_rate.search(content)
            if match_rate:
                rate = float(match_rate.group(1))
                results.append((m, n, rate))
                print(f"✅ Parsed {filename}: m={m}, n={n}, rate={rate}")
            else:
                print(f"⚠️ No rate found in {filename}")

# Save to CSV
if results:
    results.sort(key=lambda x: (x[0], x[1]))  # sort by m then n
    with open(output_file, "w", newline="") as csvfile:
        writer = csv.writer(csvfile)
        writer.writerow(["m", "n", "misprediction_rate"])
        writer.writerows(results)
    print(f"\n✅ Done! Saved {len(results)} results to {output_file}")
else:
    print("❌ No valid results found.")
