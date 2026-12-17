import random, subprocess, csv, os
import matplotlib.pyplot as plt

# 6 точек до 50 000 — как на скриншоте (и требование лабы >5 точек)
SIZES = [100, 500, 1000, 2000, 5000, 10000, 20000]
random.seed(1)

os.makedirs('results', exist_ok=True)

rows = []
for n in SIZES:
    seq = [random.uniform(-1e6, 1e6) for _ in range(n)]
    line = ' '.join(f'{x:.6f}' for x in seq) + '\n'
    out = subprocess.run(['./bench'], input=line, capture_output=True, text=True).stdout
    ts, tq = map(float, out.split())
    rows.append((n, ts, tq))
    print(f'n={n:6d}  select={ts:.4f}s  quick={tq:.6f}s')

with open('results/bench.csv', 'w', newline='') as f:
    w = csv.writer(f)
    w.writerow(['n', 'select', 'quick'])
    w.writerows(rows)

ns = [r[0] for r in rows]
sel = [r[1] for r in rows]
qck = [r[2] for r in rows]

fig, axes = plt.subplots(1, 3, figsize=(18, 5))
fig.suptitle('Сравнение сортировок очереди')

# Линейный масштаб
ax = axes[0]
ax.plot(ns, sel, 'o-', color='tab:red', label='Прямой выбор O(n^2)')
ax.plot(ns, qck, 's-', color='tab:blue', label='Быстрая сортировка Хоаром, O(n*log(n))')
ax.set_title('Линейный масштаб')
ax.set_xlabel('Количество элементов n')
ax.set_ylabel('Время в секундах')
ax.grid(True, alpha=0.4)
ax.legend()

# Логарифмический масштаб
ax = axes[1]
ax.loglog(ns, sel, 'o-', color='tab:red', label='Прямой выбор O(n^2)')
ax.loglog(ns, qck, 's-', color='tab:blue', label='Быстрая сортировка Хоаром, O(n*log(n))')
ax.set_title('Логарифмический масштаб')
ax.set_xlabel('Количество элементов n')
ax.set_ylabel('Время в секундах')
ax.grid(True, which='major', alpha=0.4)
ax.legend()

# только Хоар
ax = axes[2]
ax.plot(ns, qck, 's-', color='tab:blue')
ax.set_title('Только быстрая сортировка методом Хоара')
ax.set_xlabel('Количество элементов n')
ax.set_ylabel('Время в секундах')
ax.grid(True, alpha=0.4)

plt.tight_layout()
plt.savefig('results/bench.png', dpi=120)
print('готово: results/bench.csv, results/bench.png')