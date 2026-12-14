# PPOIS — лабораторные работы

Репозиторий с лабораторными работами по курсу
«Проектирование программного обеспечения интеллектуальных систем».

**Студент:** KotikHun  

## Лабораторные работы

| № | Тема | Статус |
|---|------|--------|
| 1 | Основы ООП: Нормальные алгорифмы Маркова и Кубик Рубика | ✅ |
| 2 | Крупный ООП-проект: Система управления отелем | ✅ |
| 3 | Ещё один крупный ООП-проект | ⏳ |
| 4 | Обобщённое программирование | ⏳ |

## Структура репозитория

```text
.
├── lab1/
│   ├── markov/     # Лабораторная работа №1: Нормальные алгорифмы Маркова
│   └── rubik/      # Лабораторная работа №1: Кубик Рубика
├── lab2/           # Лабораторная работа №2: Крупный ООП-проект (Система управления отелем)
├── lab3/           # Лабораторная работа №3 (заготовка)
├── lab4/           # Лабораторная работа №4 (заготовка)
├── .github/        # GitHub Actions CI/CD workflows и описание релизов
├── .gitignore
└── README.md       # Документация репозитория
```

## Обзор выполненных работ

### Lab 1: Нормальные алгорифмы Маркова (`lab1/markov`)
- **Классы:** `Alphabet`, `Rule`, `MarkovAlgorithm`, `ConsoleMenu`.
- **Тесты и покрытие:** 60 unit-тестов (GoogleTest), покрытие `src/` 97.88% (`gcovr >= 90%`).
- **Документация:** Doxygen (`lab1/markov/docs/html/index.html`).

### Lab 1: Кубик Рубика (`lab1/rubik`)
- **Классы:** `Color`, `Face`, `Cube`, `ConsoleMenu`.
- **Тесты и покрытие:** 44 unit-теста (GoogleTest), покрытие `src/` 98.11% (`gcovr >= 90%`).
- **Документация:** Doxygen (`lab1/rubik/docs/html/index.html`).
- Подробное описание вариантов, структуры и запуска для обоих проектов см. в [`lab1/README.md`](lab1/README.md).

### Lab 2: Система управления отелем (`lab2`)
- **Архитектура:** 10 модулей (`core`, `people`, `rooms`, `booking`, `services`, `payments`, `documents`, `reviews`, `exceptions`, `managers`) и фасад `Hotel`, 81 класс (включая 15 классов исключений) и 9 перечислений (`enum class`), 148 содержательных доменных методов, русскоязычное консольное меню (`[0]–[11]`, версия 3.1.0) со сквозной оплатой броней/услуг, строгой валидацией ввода и табличным выводом менеджеров (`main.cpp`).
- **Тесты и покрытие:** 94 unit-теста (GoogleTest), покрытие строк `lab2/src/` 92.88% (контроль `gcovr >= 90%`).
- Подробное описание предметной области, таблица классов и инструкции по запуску вынесены в [`lab2/README.md`](lab2/README.md).

## Сборка, тесты и CI/CD

Каждая лабораторная работа собирается автономно из консоли через **CMake** (C++17 для `lab1`, C++20 для `lab2`) и сопровождается unit-тестами на **GoogleTest**, генерацией документации через **Doxygen** и автоматической проверкой в **GitHub Actions** (`.github/workflows/ci.yml`: сборка, тесты, контроль покрытия `gcovr >= 90%`, статический анализ `cppcheck` и публикация релизных артефактов по тегам `v*`, актуальный релиз — `v3.1.0`).

### Быстрый старт на Windows (PowerShell)

Готовые `.exe`-файлы (`markov-v3.1.0-windows.zip`, `rubik-v3.1.0-windows.zip`, `hotel-system-v3.1.0-windows.zip`) можно сразу скачать на странице **Releases**. Для самостоятельной сборки из корня репозитория:

```powershell
# Lab 1 — Алгоритмы Маркова (MinGW)
cmake -S lab1/markov -B lab1/markov/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build lab1/markov/build --parallel
.\lab1\markov\build\markov.exe

# Lab 1 — Кубик Рубика (MinGW)
cmake -S lab1/rubik -B lab1/rubik/build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build lab1/rubik/build --parallel
.\lab1\rubik\build\rubik.exe

# Lab 2 — Система управления отелем (Visual Studio / MSVC)
cmake -S lab2 -B lab2/build
cmake --build lab2/build --config Release --parallel
.\lab2\build\Release\lab2_app.exe      # консольное приложение
.\lab2\build\Release\lab2_tests.exe    # 94 unit-теста GoogleTest
```

### Быстрый старт на Linux

```bash
# Lab 1 (Алгоритмы Маркова / Кубик Рубика)
cmake -S lab1/markov -B lab1/markov/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/markov/build && ./lab1/markov/build/markov

cmake -S lab1/rubik -B lab1/rubik/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab1/rubik/build && ./lab1/rubik/build/rubik

# Lab 2 (Система управления отелем)
cmake -S lab2 -B lab2/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab2/build --parallel
./lab2/build/lab2_app
./lab2/build/lab2_tests
```