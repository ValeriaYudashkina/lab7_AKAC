import time
N = 5000
runs = 10

a = [[0] * N for _ in range(N)]

# обход по столбцам
print("Обход по столбцам:")
sum_col = 0.0
for run in range(runs):
    start = time.perf_counter()
    for j in range(N):
        for i in range(N):
            a[i][j] = i + j
    elapsed = time.perf_counter() - start
    print(f"Эксперимент {run + 1:2d}: {elapsed:.6f} секунд")
    sum_col += elapsed
avg_col = sum_col / runs
print(f"Среднее значение по столбцам: {avg_col:.6f} секунд\n")

# обход по строкам
print("Обход по строкам:")
sum_row = 0.0
for run in range(runs):
    start = time.perf_counter()
    for i in range(N):
        for j in range(N):
            a[i][j] = i + j
    elapsed = time.perf_counter() - start
    print(f"Эксперимент {run + 1:2d}: {elapsed:.6f} секунд")
    sum_row += elapsed
avg_row = sum_row / runs
print(f"Среднее значение по строкам: {avg_row:.6f} секунд\n")

checksum = 0
for i in range(N):
    for j in range(N):
        checksum += a[i][j]
print(f"Сумма: {checksum}")
print(f"Отношение столбцов к строкам: {avg_col / avg_row:.3f}")
