# Лабораторная работа №1 — Основы ООП на C++

**Студент:** KotikHun  

## Варианты
- **1.8.3 Нормальные алгорифмы Маркова** (`lab1/markov`) — интерпретатор нормальных алгорифмов Маркова с поддержкой загрузки из файла и режима пошагового логирования (`-log`).
- **1.5.3 Кубик Рубика** (`lab1/rubik`) — модель кубика Рубика 3×3×3 со случайной расстановкой, загрузкой из файла, поворотами граней и проверкой собранности.

---

## Структура проектов

```text
lab1/
├── markov/
│   ├── include/          # Заголовочные файлы: Alphabet.h, Rule.h, MarkovAlgorithm.h, ConsoleMenu.h
│   ├── src/              # Реализации и точка входа main.cpp (CLI + аргумент файла и флаг -log)
│   ├── tests/            # Unit-тесты (GoogleTest): 60 тестов (включая ConsoleMenu)
│   ├── CMakeLists.txt
│   └── Doxyfile
├── rubik/
│   ├── include/          # Заголовочные файлы: Color.h, Face.h, Cube.h, ConsoleMenu.h
│   ├── src/              # Реализации и точка входа main.cpp (консольное меню игры)
│   ├── tests/            # Unit-тесты (GoogleTest): 44 теста (включая ConsoleMenu)
│   ├── CMakeLists.txt
│   └── Doxyfile
└── README.md             # Документация лабораторной работы №1
```

---

## Возможности классов

### Markov (`lab1/markov`)
- `Alphabet` — множество допустимых символов алфавита (`==`, `!=`, `<<`, `>>`).
- `Rule` — правило подстановки (левая/правая части, признак заключительного правила).
- `MarkovAlgorithm` — композиция алфавита, списка правил и ленты: добавление/удаление правил, пошаговое выполнение (`step()`), полный прогон (`run()`), потоковый ввод/вывод (`<<`, `>>`), копирование и сравнение (`==`, `!=`).
- `ConsoleMenu` — консольное меню, отделённое от доменной логики; поддерживает передачу пути к файлу в аргументах командной строки и флаг `-log`.

### Rubik (`lab1/rubik`)
- `Color` — перечисление цветов граней кубика.
- `Face` — грань 3×3 с поворотами на 90° по/против часовой стрелки, потоковым вводом/выводом и сравнением.
- `Cube` — 6 граней (`U, D, L, R, F, B`), поворот любой грани (`rotateFace`), случайное размещение (`randomize`), проверка собранности (`isSolved`), загрузка/сохранение в поток (`<<`, `>>`), конструктор копирования и присваивание.
- `ConsoleMenu` — интерактивное консольное меню для управления кубиком.

---

## Сборка и запуск из консоли

Проекты собираются с использованием **CMake** ($\ge 3.20$) и компилятора с поддержкой **C++17**. Библиотека GoogleTest загружается автоматически через `FetchContent`.

### Нормальные алгорифмы Маркова (`lab1/markov`)

```powershell
# Windows (PowerShell, MinGW)
cmake -S lab1/markov -B lab1/markov/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/markov/build
.\lab1\markov\build\markov.exe               # интерактивный режим
.\lab1\markov\build\markov.exe input.txt -log # запуск из файла с логированием
.\lab1\markov\build\markov_tests.exe         # 60 unit-тестов (покрытие src/: 97.88%)
```

```bash
# Linux
cmake -S lab1/markov -B lab1/markov/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/markov/build
./lab1/markov/build/markov
./lab1/markov/build/markov input.txt -log
./lab1/markov/build/markov_tests
```

### Кубик Рубика (`lab1/rubik`)

```powershell
# Windows (PowerShell, MinGW)
cmake -S lab1/rubik -B lab1/rubik/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/rubik/build
.\lab1\rubik\build\rubik.exe                 # интерактивный режим
.\lab1\rubik\build\rubik_tests.exe           # 44 unit-теста (покрытие src/: 98.11%)
```

```bash
# Linux
cmake -S lab1/rubik -B lab1/rubik/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/rubik/build
./lab1/rubik/build/rubik
./lab1/rubik/build/rubik_tests
```

---

## Документация

Для генерации HTML-документации Doxygen выполните в нужной подпапке:

```bash
cd lab1/markov && doxygen Doxyfile   # результат в lab1/markov/docs/html/index.html
cd lab1/rubik  && doxygen Doxyfile   # результат в lab1/rubik/docs/html/index.html
```

---

## CI/CD Pipeline

В `.github/workflows/ci.yml` для обоих проектов `lab1` настроены автоматические jobs:
1. Сборка в Debug с `--coverage` и запуск unit-тестов (`markov_tests`, `rubik_tests`).
2. Контроль покрытия кода `gcovr --fail-under-line 90`.
3. Статический анализ кода `cppcheck --error-exitcode=1`.
4. Упаковка Release-бинарников в отдельные архивы (`markov-v*-linux.zip`, `rubik-v*-linux.zip`) и общий `lab1-artifacts.tar.gz` при пуше тега `v*` (актуальный релиз — `v3.1.0`).
