import csv
import matplotlib.pyplot as plt

sizes = []
bubble = []
heap = []

with open("results.csv", "r", encoding="utf-8") as f:
    reader = csv.DictReader(f)
    for row in reader:
        sizes.append(int(row["n"]))
        bubble.append(float(row["bubble_ms"]))
        heap.append(float(row["heap_ms"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(12, 5))

ax1.plot(sizes, bubble, marker="o", label="Пузырёк O(n²)")
ax1.plot(sizes, heap, marker="s", label="Пирамидальная O(n log n)")
ax1.set_title("Сравнение скорости (линейная шкала)")
ax1.set_xlabel("Количество элементов (n)")
ax1.set_ylabel("Время (мс)")
ax1.grid(True)
ax1.legend()

ax2.plot(sizes, bubble, marker="o", label="Пузырёк O(n²)")
ax2.plot(sizes, heap, marker="s", label="Пирамидальная O(n log n)")
ax2.set_yscale("log")
ax2.set_title("Сравнение скорости (логарифмическая шкала)")
ax2.set_xlabel("Количество элементов (n)")
ax2.set_ylabel("Время (мс, log)")
ax2.grid(True)
ax2.legend()

plt.tight_layout()
plt.savefig("benchmark.png", dpi=150)
print("График сохранен в benchmark.png")