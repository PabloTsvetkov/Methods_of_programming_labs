# ЛР3 - запуск

## Сборка и запуск C++

Код теперь сделан в стиле `lab1` и `lab2`: вся программа находится в одном файле `main.cpp`.

Из папки `lab3` (перед запуском должна существовать папка `out/` — в репозитории она уже есть):

```bash
g++ -std=c++17 -O2 main.cpp -o lab3
./lab3
```

Если используется MSYS2 UCRT64 на Windows:

```bash
C:\msys64\usr\bin\bash.exe -lc "export PATH=/ucrt64/bin:/usr/bin:$PATH; cd /c/Users/pcvet/cpp_projects/programming_methods/lab3; /ucrt64/bin/g++ -std=c++17 -O2 main.cpp -o lab3.exe; ./lab3.exe"
```

Через MSVC:

```bat
cd C:\Users\pcvet\cpp_projects\programming_methods\lab3
cl /EHsc /std:c++17 /O2 main.cpp /Fe:lab3.exe
lab3.exe
```

## Построение графиков

После запуска C++ программы появятся CSV-файлы в `out/`. Чтобы построить картинки:

```bash
python plot_graphs.py
```

Или откройте `graphs.ipynb` и запустите единственную ячейку.

Картинки сохраняются в папку `out/graphs/`:

- `performance.png` - скорость всех генераторов.
- `performance_fast_generators.png` - скорость без медленного квадратичного генератора, чтобы лучше видеть быстрые методы.
- `chi2_passed.png` - сколько выборок прошло критерий Пирсона.
- `nist_passed.png` - сколько NIST-like тестов прошло.
- `observed_span.png` - фактический размах значений, с линией требования `5000`.

## Файлы результата

- `sample_stats.csv` - среднее, стандартное отклонение, коэффициент вариации, `observed_min`, `observed_max`, `observed_span`.
- `chi2_results.csv` - проверка равномерности критерием Пирсона.
- `nist_diehard_results.csv` - 7 упрощенных NIST-like тестов по битовому потоку.
- `performance.csv` - время генерации от `1000` до `1000000`.
- `summary_results.csv` - короткая сводка по генераторам.

## Что говорить на защите

В программе три собственных генератора:

- `LCG_modified_XOR` - линейный конгруэнтный генератор, где два соседних значения дополнительно смешиваются через XOR и сдвиг.
- `Quadratic_congruential` - квадратичный конгруэнтный генератор по формуле `x(n+1) = (a*x(n)^2 + b*x(n) + c) mod m`.
- `MWC_custom` - multiply-with-carry: два состояния обновляются с переносом и объединяются в одно 32-битное число.

Функция `mixBits()` находится после основной формулы генератора. Она не является отдельным генератором, а только лучше перемешивает биты перед переводом числа в диапазон `0..5999`.
