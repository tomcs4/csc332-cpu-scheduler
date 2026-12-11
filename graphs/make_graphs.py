# turns simulator's output.txt into charts for the presentation
# RUN: python3 graphs/make_graphs.py   
# (after ./cpusim input.txt has made output.txt)
import matplotlib.pyplot as plt

names = ["SJF", "SRTN", "FCFS"]
colors = ["#257de0", "#f47230", "#00b894"]

# read output.txt
# for each algorithm we keep its totals and a list of (service time, turnaround time)
results = []
for line in open("output.txt"):
    line = line.strip()
    if line.endswith(":") and not line.startswith("Process"):  # an algorithm heading
        results.append({"processes": []})
    elif line.startswith("Total Time:"):
        results[-1]["total"] = int(line.split()[2])
    elif line.startswith("Average Waiting Time:"):
        results[-1]["wait"] = float(line.split()[3])
    elif line.startswith("CPU Efficiency:"):
        results[-1]["efficiency"] = float(line.split()[2].replace("%", ""))
    elif line.startswith("Service time"):
        service = int(line.split("=")[1])
    elif line.startswith("Turnaround time"):
        turnaround = int(line.split("=")[1])
        results[-1]["processes"].append((service, turnaround))

# average turnaround = sum of every process's turnaround / number of processes
for r in results:
    r["avg_turnaround"] = sum(t for s, t in r["processes"]) / len(r["processes"])


# bar charts: one bar per algorithm
def bar_chart(key, title, ylabel, filename):
    values = [r[key] for r in results]
    plt.figure(figsize=(10, 6))
    bars = plt.bar(names, values, color=colors)
    plt.bar_label(bars, fmt="%.2f")  # print the number on top of each bar
    plt.title(title)
    plt.ylabel(ylabel)
    plt.savefig("graphs/" + filename, dpi=150)
    plt.close()


bar_chart("wait", "Average Waiting Time", "Time units", "1_average_waiting_time.png")
bar_chart("avg_turnaround", "Average Turnaround Time", "Time units", "2_average_turnaround_time.png")
bar_chart("total", "Total Time", "Time units", "3_total_time.png")
bar_chart("efficiency", "CPU Efficiency", "Percent", "4_cpu_efficiency.png")


# turnaround vs. service time: one small chart per algorithm
fig, axes = plt.subplots(1, 3, figsize=(15, 5), sharey=True)
for i in range(3):
    service = [s for s, t in results[i]["processes"]]
    turnaround = [t for s, t in results[i]["processes"]]
    axes[i].scatter(service, turnaround, color=colors[i])
    axes[i].set_title(names[i])
    axes[i].set_xlabel("Service time")
axes[0].set_ylabel("Turnaround time")
fig.suptitle("Turnaround Time vs. Service Time (each dot is one process)")
plt.savefig("graphs/5_turnaround_vs_service_time.png", dpi=150)
plt.close()

print("Save successful: 5 charts in graphs/ folder")
