import subprocess
import csv
import os

exe_path = os.path.join("..", "build", "mandelbrotThread.exe")
threads = [1, 2, 4, 8]
views = [1, 2]
results = []

for view in views:
    for t in threads:
        cmd = [exe_path, "--view", str(view), "--threads", str(t), "--maxiters", "256"]
        times = []
        
        for _ in range(3):
            result = subprocess.run(cmd, capture_output=True, text=True)
            for line in result.stdout.split('\n'):
                if "ms" in line and "[mandelbrot" in line:
                    try:
                        time_val = float(line.split('[')[-1].split(']')[0].replace(',', '.'))
                        times.append(time_val)
                    except:
                        pass
                        
        if times:
            avg_time = sum(times) / len(times)
            results.append({
                "View": view,
                "Threads": t,
                "Time_ms": round(avg_time, 2)
            })

csv_file = "../pic/results.csv"
with open(csv_file, mode='w', newline='') as f:
    writer = csv.DictWriter(f, fieldnames=["View", "Threads", "Time_ms"])
    writer.writeheader()
    writer.writerows(results)