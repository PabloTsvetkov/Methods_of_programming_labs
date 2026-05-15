# ЛР3 — запуск

## Сборка (MinGW / g++)

Из папки `lab3`:

```bash
g++ -std=c++17 -O2 main.cpp generators.cpp stats.cpp nist_diehard.cpp -o lab3
```

Запуск:

```bash
./lab3
```

На Windows:

```bash
lab3.exe
```

## Сборка (MSVC, Developer Command Prompt)

```bat
cd lab3
cl /EHsc /std:c++17 /O2 main.cpp generators.cpp stats.cpp nist_diehard.cpp /Fe:lab3.exe
```

## Результат

В подпапке `out/` появятся файлы:

- `sample_stats.csv` — среднее, stddev, CV по каждой из 20 выборок на каждый генератор
- `chi2_results.csv` — χ² на равномерность по корзинам
- `nist_diehard_results.csv` — 5 тестов в духе NIST STS по битовому потоку
- `performance.csv` — время генерации (мс) для размеров 1000 … 1 000 000 для трех своих генераторов и `std::mt19937`

Графики в Excel строите по `performance.csv` (ось X — `n`, ось Y — `time_ms`, серии по `generator_id`).

## Примечание

Запускайте программу из каталога `lab3`, чтобы относительный путь `out/` создавался рядом с исполняемым файлом (или укажите рабочую папку в IDE на `lab3`).
