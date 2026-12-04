import csv
import matplotlib.pyplot as plt
import os

csv_file = "../pic/results.csv"
data = {1: {"sizes": [], "times": []}, 2: {"sizes": [], "times": []}, 
        4: {"sizes": [], "times": []}, 8: {"sizes": [], "times": []}}

with open(csv_file, mode='r') as f:
    reader = csv.DictReader(f)
    for row in reader:
        cores = int(row["Cores"])
        data[cores]["sizes"].append(int(row["Size"]))
        data[cores]["times"].append(float(row["Time_sec"]))

plt.style.use('default')
fig, ax = plt.subplots(figsize=(10, 6))

markers = ['o', 's', '^', 'D']
colors = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728']

for i, cores in enumerate([1, 2, 4, 8]):
    ax.plot(data[cores]["sizes"], data[cores]["times"], marker=markers[i], 
            label=f'{cores} ядер', linewidth=2, color=colors[i])

ax.set_title('Зависимость времени умножения матриц от размера (MPI)')
ax.set_xlabel('Размер матрицы (N x N)')
ax.set_ylabel('Время выполнения (сек)')
ax.set_xticks(data[1]["sizes"])
ax.grid(True, linestyle='--', alpha=0.7)
ax.legend()

plt.tight_layout()
output_file = "../pic/mpi_matrix_performance.png"
plt.savefig(output_file, dpi=300)
plt.show()