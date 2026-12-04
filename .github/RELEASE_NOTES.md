## Релиз v2.2.0 — Lab 1 (Markov, Rubik) и Lab 2 (Hotel Management System)

Финальный релиз лабораторных работ №1 и №2 по курсу **«Проектирование программного обеспечения интеллектуальных систем» (PPOIS)** с полным прохождением CI/CD (`build`, `GoogleTest`, `gcovr >= 90%`, `cppcheck`).

---

### Лабораторная работа №1 (`lab1`)

* **Нормальные алгорифмы Маркова (`lab1/markov`)**
  * Классы: `Alphabet`, `Rule`, `MarkovAlgorithm`, `ConsoleMenu`.
  * Поддержка интерактивного режима, чтения программ из файла и пошагового логирования (`-log`).
  * Добавлены unit-тесты для `ConsoleMenu`, декомпозиция `main.cpp`, возврат полей по `const&`.
  * **Тесты и покрытие:** `60/60` тестов GoogleTest, покрытие `src/` **97.88%**, `cppcheck` без предупреждений.

* **Кубик Рубика (`lab1/rubik`)**
  * Классы: `Color`, `Face`, `Cube`, `ConsoleMenu`.
  * Исправлен поворот передней грани `F` (`faceIndex == 4`), проведена декомпозиция `Cube::rotateFace` и `ConsoleMenu`.
  * Добавлены unit-тесты для `ConsoleMenu`, возврат полей по `const&`.
  * **Тесты и покрытие:** `44/44` теста GoogleTest, покрытие `src/` **98.11%**, `cppcheck` без предупреждений.

---

### Лабораторная работа №2 — Система управления отелем (`lab2`)

* **Архитектура:** `10` модулей (`core`, `people`, `rooms`, `booking`, `services`, `payments`, `documents`, `reviews`, `exceptions`, `managers`) и фасад `Hotel`.
* **Масштаб модели:** `81` класс (включая `15` классов исключений на базе `HotelException`), `9` перечислений (`enum class`), `160` полей, `148` содержательных методов предметной области.
* **Ключевые улучшения:**
  * Исправлена инициализация виртуального базового класса `Person` во всех дочерних классах.
  * Менеджеры (`GuestManager`, `RoomManager`, `PaymentManager`, `StaffManager`) переведены на `std::unique_ptr` без срезки объектов и утечек памяти.
  * Декомпозировано консольное меню (`main.cpp`) с кроссплатформенной поддержкой UTF-8 и демо-данными.
  * Убраны временные скрипты, обновлены `CMakeLists.txt`, `Doxyfile`, `.gitignore`, `README.md`.
* **Тесты и покрытие:** `93/93` теста GoogleTest, покрытие `src/` **92.49%**, `cppcheck` и компиляция с `-Wall -Wextra -Wpedantic` без ошибок.

---

### Артефакты сборки (Assets)

* **Linux (собраны автоматически в GitHub Actions Release):**
  * `markov-v2.2.0-linux.zip` — бинарник `markov` (`Release`) + `README.md`
  * `rubik-v2.2.0-linux.zip` — бинарник `rubik` (`Release`) + `README.md`
  * `hotel-system-v2.2.0-linux.zip` — бинарник `hotel_system` (`Release`) + `README.md`
  * `lab1-artifacts.tar.gz` — общий архив бинарников `lab1`
* **Windows (отдельные Release-сборки):**
  * `markov-v2.2.0-windows.zip` — статический `markov.exe` + `README.md`
  * `rubik-v2.2.0-windows.zip` — статический `rubik.exe` + `README.md`
  * `hotel-system-v2.2.0-windows.zip` — `hotel_system.exe` + `README.md`
