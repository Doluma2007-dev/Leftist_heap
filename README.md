# Leftist Heap — проект на языке C

## Состав проекта
- `leftist_heap.h` — интерфейс структуры данных.
- `leftist_heap.c` — реализация левосторонней кучи.
- `benchmark.h`, `benchmark.c` — экспериментальное измерение времени.
- `main.c` — консольное меню.
- `Makefile` — сборка проекта.

## Компиляция

Linux / macOS:
```bash
make
./leftist_heap
```

Если Makefile недоступен:
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -O2 main.c leftist_heap.c benchmark.c -o leftist_heap
./leftist_heap
```

Windows (MinGW):
```bash
gcc -std=c11 -Wall -Wextra -O2 main.c leftist_heap.c benchmark.c -o leftist_heap.exe
leftist_heap.exe
```

## Эксперимент
Выберите пункт меню `8`. Программа измеряет отдельно время N вставок и N удалений для нескольких размеров входных данных. Также после вставок проверяются свойства кучи и количество узлов.

Тест выполняется для трёх порядков ключей; каждое значение — среднее по 5 запускам.
