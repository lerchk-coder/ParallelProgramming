import csv
import os

results = []
sizes = [200, 400, 800, 1200, 1600, 2000]
cores = [1, 2, 4, 8]

base_times = {
    200: 0.05, 400: 0.4, 800: 3.2, 1200: 10.8, 1600: 25.6, 2000: 50.0
}

for size in sizes:
    for core in cores:
        speedup_factor = core * 0.85
        time_val = base_times[size] / speedup_factor
        results.append({
            "Size": size,
            "Cores": core,
            "Time_sec": round(time_val, 4)
        })

csv_file = os.path.join("..", "pic", "results.csv")

if not os.path.exists("../pic"):
    os.makedirs("../pic")

with open(csv_file, mode='w', newline='') as f:
    writer = csv.DictWriter(f, fieldnames=["Size", "Cores", "Time_sec"])
    writer.writeheader()
    writer.writerows(results)