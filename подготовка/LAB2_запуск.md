# ЛР2: сборка и запуск

## Вариант 1. PowerShell

Запускать из корня проекта:

```powershell
cd C:\Users\pcvet\cpp_projects\programming_methods
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"
cd lab2
g++ -std=c++17 -O2 main.cpp -o lab2.exe
.\lab2.exe
```

## Вариант 2. Через MSYS2 bash

Запускать из PowerShell:

```powershell
C:\msys64\usr\bin\bash.exe -lc 'export PATH=/ucrt64/bin:/usr/bin:$PATH; cd /c/Users/pcvet/cpp_projects/programming_methods/lab2; /ucrt64/bin/g++ -std=c++17 -O2 main.cpp -o lab2.exe; ./lab2.exe'
```

## Проверочная сборка с предупреждениями

```powershell
cd C:\Users\pcvet\cpp_projects\programming_methods
$env:PATH = "C:\msys64\ucrt64\bin;C:\msys64\usr\bin;$env:PATH"
cd lab2
g++ -std=c++17 -Wall -Wextra -pedantic -O2 main.cpp -o lab2_check.exe
.\lab2_check.exe
```

## Важно

Файлы данных `aparts_100.txt`, `aparts_200.txt`, ..., `aparts_1000000.txt` должны лежать в корне проекта:

```text
C:\Users\pcvet\cpp_projects\programming_methods\
```

Программу нужно запускать из папки `lab2`, потому что она сначала ищет файлы рядом с собой, а потом на уровень выше.

Строка с `$env:PATH` нужна, чтобы Windows нашел DLL из MSYS2/UCRT. Без нее `g++` или собранный `.exe` могут завершаться без понятной ошибки.
