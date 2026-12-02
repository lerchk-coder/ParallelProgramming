import csv
import matplotlib.pyplot as plt

csv_file = "../pic/results.csv"
data = {1: {"threads": [], "times": []}, 2: {"threads": [], "times": []}}

try:
    with open(csv_file, mode='r') as f:
        reader = csv.DictReader(f)
        for row in reader:
            view = int(row["View"])
            data[view]["threads"].append(int(row["Threads"]))
            data[view]["times"].append(float(row["Time_ms"]))
except FileNotFoundError:
    exit(1)

plt.style.use('default')
fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

ax1.plot(data[1]["threads"], data[1]["times"], marker='o', label='--view 1', linewidth=2)
ax1.plot(data[2]["threads"], data[2]["times"], marker='s', label='--view 2', linewidth=2)
ax1.set_title('Время генерации фрактала Мандельброта от числа потоков')
ax1.set_xlabel('Число потоков (std::thread)')
ax1.set_ylabel('Время выполнения (мс)')
ax1.set_xticks(data[1]["threads"])
ax1.grid(True, linestyle='--', alpha=0.7)
ax1.legend()

speedup_1 = [data[1]["times"][0] / t for t in data[1]["times"]]
speedup_2 = [data[2]["times"][0] / t for t in data[2]["times"]]

ax2.plot(data[1]["threads"], speedup_1, marker='o', label='--view 1', linewidth=2)
ax2.plot(data[2]["threads"], speedup_2, marker='s', label='--view 2', linewidth=2)
ax2.set_title('Ускорение параллельной версии относительно последовательной')
ax2.set_xlabel('Число потоков (std::thread)')
ax2.set_ylabel('Ускорение (S = T_seq / T_thread)')
ax2.set_xticks(data[1]["threads"])
ax2.grid(True, linestyle='--', alpha=0.7)
ax2.legend()

plt.tight_layout()
output_file = "../pic/mandelbrot_performance.png"
plt.savefig(output_file, dpi=300)