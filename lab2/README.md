# Лабораторная работа №2 — Крупный ООП-проект

**Студент:** KotikHun  
**Предметная область:** Система управления отелем (Hotel Management System)

---

## 1. Описание предметной области

Проект моделирует объектно-ориентированную архитектуру информационной системы управления отелем и включает все основные подсистемы гостиничного бизнеса:
- **Базовые типы и утилиты (`core`):** уникальные идентификаторы (`Id`), календарные даты с арифметикой и валидацией (`Date`), денежные суммы и валюты (`Money`, `Currency`), адреса (`Address`), контактные данные (`ContactInfo`), логирование (`Logger`), перечисления пола и сезонности (`Gender`, `Season`).
- **Персонал и клиенты (`people`):** базовая модель человека (`Person`), иерархия гостей с виртуальным наследованием (`Guest`, `RegularGuest`, `VipGuest`, `CorporateGuest`), иерархия сотрудников с защищённым виртуальным наследованием (`Employee`, `Administrator`, `Manager`, `Maid`, `Chef`, `SecurityGuard`) и контактное лицо компании-партнёра (`ContactPerson`).
- **Номерной фонд и инфраструктура (`rooms`):** абстрактный номер (`Room`) и его специализации с полиморфным расчётом стоимости (`StandardRoom`, `LuxRoom`, `SuiteRoom`, `Apartment`), поэтажная организация (`Floor`, `Building`), категории и статусы комнат (`RoomCategory`, `RoomStatus`).
- **Бронирование и проживание (`booking`):** интерфейсы (`Bookable`, `Payable`), бронирование (`Reservation` с множественным наследованием интерфейсов), заезд и выезд (`CheckIn`, `CheckOut`), проживание (`Stay`), группы гостей (`GuestGroup`), компании-партнёры (`Company`), статусы брони (`BookingStatus`).
- **Дополнительные услуги (`services`):** абстрактная услуга (`Service`) и 6 специализированных сервисов (`CleaningService`, `FoodService`, `TransferService`, `ExcursionService`, `SpaService`, `LaundryService`), заказы на услуги (`ServiceOrder`), категории и статусы (`ServiceCategory`, `ServiceStatus`).
- **Финансы и платежи (`payments`):** абстрактный платёж (`Payment`) и способы оплаты (`CashPayment`, `CardPayment`, `OnlinePayment`), счета (`Invoice`), сезонные тарифы (`Tariff`), скидки (`Discount`), статусы платежей (`PaymentStatus`).
- **Документооборот (`documents`):** абстрактный документ с проверкой срока действия (`Document`) и конкретные документы (`Passport`, `Visa`, `Contract`, `Receipt`).
- **Отзывы и обращения (`reviews`):** оценки (`Rating`), комментарии (`Comment`), отзывы гостей (`Review`), обратная связь (`Feedback`), жалобы (`Complaint`).
- **Исключения предметной области (`exceptions`):** единая иерархия из 15 доменных исключений на базе `HotelException` (`std::runtime_error`), покрывающая ошибки бронирования, заселения, оплаты, валидации дат, документов и поиска сущностей.
- **Менеджеры и фасад (`managers`, `Hotel`):** сервисные менеджеры (`GuestManager`, `RoomManager`, `BookingManager`, `ServiceManager`, `PaymentManager`, `StaffManager`, `ReportManager`) на базе `std::unique_ptr` без срезки и утечек памяти с аккуратным русскоязычным форматированием списков и отчётов, а также фасадный класс `Hotel` (агрегация менеджеров и приватное наследование от `Logger` с `using`-директивой).
- **Консольное меню (`main.cpp`):** расширенный русскоязычный интерфейс (`[0]–[11]`, версия 3.1.0) со строгой валидацией всех полей, отменой ввода (`0`/`отмена`) и сквозной связкой сущностей: привязка платежей к броням (`Reservation::pay`, `confirm`, `Invoice`, начисление баллов) и услугам, честный возврат, непересекающиеся бронирования по датам с проверкой вместимости и сезонных тарифов (`Tariff`), управление заказами услуг, персоналом (`StaffManager`), отзывами и сводным отчётом.

---

## 2. Структура проекта

```text
lab2/
├── include/                         # Заголовочные файлы (.h)
│   ├── Hotel.h                      # Фасадный класс системы отеля
│   ├── core/                        # Базовые типы: Id, Date, Money, Address, ContactInfo, Logger, enum-ы
│   ├── exceptions/                  # Иерархия исключений: HotelException и 14 дочерних исключений
│   ├── people/                      # Person, Guest (3 подкласса), Employee (5 подклассов), ContactPerson
│   ├── rooms/                       # Room (4 подкласса), Building, Floor, RoomCategory, RoomStatus
│   ├── booking/                     # Bookable, Payable, Reservation, Stay, CheckIn, CheckOut, Company, GuestGroup
│   ├── services/                    # Service (6 подклассов), ServiceOrder, ServiceCategory, ServiceStatus
│   ├── payments/                    # Payment (3 подкласса), Invoice, Tariff, Discount, PaymentStatus
│   ├── documents/                   # Document (Passport, Visa, Contract, Receipt)
│   ├── reviews/                     # Rating, Comment, Review, Feedback, Complaint
│   └── managers/                    # Менеджеры подсистем (GuestManager, RoomManager, BookingManager и др.)
├── src/                             # Реализации классов (.cpp) по соответствующим модулям
│   ├── Hotel.cpp
│   ├── core/
│   ├── people/
│   ├── rooms/
│   ├── booking/
│   ├── services/
│   ├── payments/
│   ├── documents/
│   ├── reviews/
│   └── managers/
├── tests/                           # Unit-тесты (GoogleTest) по модулям и доменным сценариям
│   ├── core/
│   ├── people/
│   ├── rooms/
│   ├── booking/
│   ├── services/
│   ├── payments/
│   ├── documents/
│   ├── reviews/
│   ├── managers/
│   └── test_*.cpp
├── main.cpp                         # Модульное русскоязычное интерактивное консольное меню (CLI v3.1.0)
├── CMakeLists.txt                   # Конфигурация сборки CMake
├── Doxyfile                         # Конфигурация Doxygen
└── README.md                        # Документация проекта
```

---

## 3. Таблица классов

> Помимо перечисленных ниже 81 класса (66 доменных классов/интерфейсов и 15 исключений), в проекте объявлено 9 строгих перечислений (`enum class`): `BookingStatus`, `Currency`, `Gender`, `Season`, `PaymentStatus`, `RoomCategory`, `RoomStatus`, `ServiceCategory`, `ServiceStatus`.

| № | Модуль | Класс | Поля | Методы | Ассоциации и наследование |
|---|---|---|---|---|---|
| — | `exceptions` | Исключения (15) | 0 | 1–2 | `HotelException` и 14 наследников (`CapacityExceededException`, `RoomNotFoundException` и др.) |
| 1 | `core` | `Id` | 2 | 15 | — |
| 2 | `core` | `Date` | 3 | 27 | — |
| 3 | `core` | `Money` | 2 | 22 | `Currency` |
| 4 | `core` | `Address` | 4 | 22 | — |
| 5 | `core` | `ContactInfo` | 2 | 20 | — |
| 6 | `core` | `Logger` | 0 | 2 | — |
| 7 | `people` | `Person` | 6 | 26 | `Id`, `Date`, `ContactInfo`, `Gender` |
| 8 | `people` | `Guest` | 4 | 23 | `Person`, `Date`, `ContactInfo`, `Gender` |
| 9 | `people` | `RegularGuest` | 1 | 15 | `Guest`, `Date`, `ContactInfo`, `Gender` |
| 10 | `people` | `VipGuest` | 1 | 14 | `Guest`, `Date`, `ContactInfo`, `Gender`, `Money` |
| 11 | `people` | `CorporateGuest` | 1 | 14 | `Guest`, `Date`, `ContactInfo`, `Gender` |
| 12 | `people` | `Employee` | 4 | 21 | `Person`, `Id`, `Date`, `ContactInfo`, `Gender` |
| 13 | `people` | `Administrator` | 1 | 11 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 14 | `people` | `Manager` | 1 | 11 | `Employee`, `Guest`, `Date`, `ContactInfo`, `Gender` |
| 15 | `people` | `Maid` | 1 | 13 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 16 | `people` | `Chef` | 1 | 11 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 17 | `people` | `SecurityGuard` | 1 | 11 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 18 | `people` | `ContactPerson` | 2 | 16 | `Person` |
| 19 | `rooms` | `Room` | 8 | 30 | `Id`, `Money`, `RoomCategory`, `RoomStatus` |
| 20 | `rooms` | `StandardRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 21 | `rooms` | `LuxRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 22 | `rooms` | `SuiteRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 23 | `rooms` | `Apartment` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 24 | `rooms` | `Floor` | 3 | 18 | — |
| 25 | `rooms` | `Building` | 6 | 24 | `Address` |
| 26 | `booking` | `Bookable` | 0 | 3 | `Date` |
| 27 | `booking` | `Payable` | 0 | 3 | `Money` |
| 28 | `booking` | `Reservation` | 9 | 27 | `Bookable`, `Payable`, `Id`, `Date`, `Money`, `BookingStatus` |
| 29 | `booking` | `Stay` | 4 | 17 | `Id`, `Date` |
| 30 | `booking` | `CheckIn` | 3 | 12 | `Id`, `Date` |
| 31 | `booking` | `CheckOut` | 3 | 12 | `Id`, `Date` |
| 32 | `booking` | `Company` | 3 | 18 | `Address` |
| 33 | `booking` | `GuestGroup` | 3 | 18 | `Id` |
| 34 | `services` | `Service` | 6 | 24 | `Id`, `Money`, `ServiceCategory` |
| 35 | `services` | `CleaningService` | 1 | 10 | `Service`, `Money` |
| 36 | `services` | `FoodService` | 1 | 10 | `Service`, `Money` |
| 37 | `services` | `TransferService` | 1 | 10 | `Service`, `Money` |
| 38 | `services` | `ExcursionService` | 1 | 10 | `Service`, `Money` |
| 39 | `services` | `SpaService` | 1 | 10 | `Service`, `Money` |
| 40 | `services` | `LaundryService` | 1 | 10 | `Service`, `Money` |
| 41 | `services` | `ServiceOrder` | 6 | 18 | `Id`, `Money`, `ServiceStatus` |
| 42 | `payments` | `Payment` | 5 | 20 | `Id`, `Money`, `Date`, `PaymentStatus` |
| 43 | `payments` | `CashPayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 44 | `payments` | `CardPayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 45 | `payments` | `OnlinePayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 46 | `payments` | `Invoice` | 5 | 15 | `Id`, `Date`, `Money` |
| 47 | `payments` | `Tariff` | 3 | 13 | `Money`, `Season` |
| 48 | `payments` | `Discount` | 2 | 12 | `Money` |
| 49 | `documents` | `Document` | 4 | 19 | `Id`, `Date` |
| 50 | `documents` | `Passport` | 1 | 11 | `Document`, `Date` |
| 51 | `documents` | `Visa` | 1 | 11 | `Document`, `Date` |
| 52 | `documents` | `Contract` | 1 | 11 | `Document`, `Id`, `Date` |
| 53 | `documents` | `Receipt` | 1 | 11 | `Document`, `Date`, `Money` |
| 54 | `reviews` | `Rating` | 1 | 13 | — |
| 55 | `reviews` | `Comment` | 2 | 15 | — |
| 56 | `reviews` | `Review` | 5 | 13 | `Id`, `Rating`, `Comment`, `Date` |
| 57 | `reviews` | `Feedback` | 3 | 11 | `Comment`, `Date` |
| 58 | `reviews` | `Complaint` | 5 | 15 | `Id`, `Comment` |
| 59 | `managers` | `GuestManager` | 1 | 12 | `Guest`, `Id` |
| 60 | `managers` | `RoomManager` | 1 | 12 | `Room`, `Id`, `RoomStatus` |
| 61 | `managers` | `BookingManager` | 1 | 10 | `Reservation`, `Id`, `Date`, `Money` |
| 62 | `managers` | `ServiceManager` | 1 | 8 | `ServiceOrder`, `Id` |
| 63 | `managers` | `PaymentManager` | 1 | 10 | `Payment`, `Id` |
| 64 | `managers` | `StaffManager` | 1 | 10 | `Employee`, `Id` |
| 65 | `managers` | `ReportManager` | 0 | 4 | `GuestManager`, `RoomManager`, `BookingManager`, `PaymentManager` |
| 66 | `(root)` | `Hotel` | 11 | 19 | `Logger`, `GuestManager`, `RoomManager`, `BookingManager`, `ServiceManager`, `PaymentManager`, `StaffManager`, `ReportManager` |

---

## 4. Исключения (15)

- `HotelException` *(базовое исключение, наследник `std::runtime_error`)*
- `CapacityExceededException`
- `CheckInNotAllowedException`
- `CheckOutNotAllowedException`
- `DocumentExpiredException`
- `GuestNotFoundException`
- `InvalidDateException`
- `InvalidGuestDataException`
- `InvalidPaymentException`
- `PaymentFailedException`
- `ReservationNotFoundException`
- `RoomAlreadyBookedException`
- `RoomNotAvailableException`
- `RoomNotFoundException`
- `ServiceNotAvailableException`

---

## 5. Итоговая статистика проекта

| Показатель | Значение |
|---|---|
| Классы (доменные, интерфейсы, менеджеры и исключения) | 81 |
| Перечисления (`enum class`) | 9 |
| Поля классов | 160 |
| Методы всего (включая конструкторы, операторы, геттеры/сеттеры) | 944 |
| Содержательные методы предметной области (без конструкторов, операторов, геттеров/сеттеров и `toString`) | 148 |
| Ассоциации и связи наследования | 181 |
| Классы исключений | 15 |
| Unit-тесты (GoogleTest) / покрытие строк `src/` | 94 / 92.88% |

---

## 6. Сборка и запуск

Проект собирается с использованием **CMake** ($\ge 3.20$) и компилятора с поддержкой **C++20** (MSVC / Visual Studio, MinGW GCC, GCC/Clang на Linux). Библиотека GoogleTest загружается автоматически через `FetchContent`.

### Способ 0: Готовая сборка для Windows (без компиляции)

Скачайте архив `hotel-system-v3.1.0-windows.zip` из раздела **Releases** на GitHub, распакуйте его и запустите `hotel_system.exe`.  
Исполняемый файл собран со статической линковкой библиотек (`-static`), поэтому работает на любом ПК с Windows без установленных Visual Studio, CLion, MinGW или VC++ Redistributable.  
Программа сама включает кодировку UTF-8 (`SetConsoleCP(65001)` / `SetConsoleOutputCP(65001)`), поэтому кириллица корректно отображается в Windows Terminal, PowerShell и `cmd.exe`.

### Сборка и запуск на Windows (PowerShell)

Перейдите в папку `lab2` (`cd D:\Study\Semestr_3\ppois\ppo-labs\lab2`) и выберите подходящий компилятор:

**Вариант A: Visual Studio / MSVC (multi-config генератор по умолчанию)**

```powershell
cmake -S . -B build
cmake --build build --config Release --parallel
.\build\Release\lab2_app.exe      # запуск консольного приложения
.\build\Release\lab2_tests.exe    # запуск 94 unit-тестов GoogleTest
```

*(Для отладочной сборки замените `Release` на `Debug`. Если CMake подвисает на скачивании GoogleTest, добавьте `-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST="D:/Study/Semestr_3/ppois/ppo-labs/lab2/build_release/_deps/googletest-src"`.)*

**Вариант B: MinGW (из комплекта CLion, single-config)**

```powershell
$env:PATH = "D:\Programs\IDE\CLion\CLion 2025.3.2\bin\mingw\bin;$env:PATH"
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
.\build\lab2_app.exe
.\build\lab2_tests.exe
```

### Сборка и запуск на Linux

```bash
cd lab2
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
./build/lab2_app                  # консольное приложение
./build/lab2_tests                # unit-тесты (GoogleTest)
```

### Измерение покрытия кода (`src/`)

**Windows (MinGW GCC + `gcovr` в PowerShell из папки `lab2`):**

```powershell
$env:PATH = "D:\Programs\IDE\CLion\CLion 2025.3.2\bin\mingw\bin;$env:PATH"
cmake -S . -B build_cov -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON "-DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=D:/Study/Semestr_3/ppois/ppo-labs/lab2/build_release/_deps/googletest-src"
cmake --build build_cov --target lab2_tests --parallel
.\build_cov\lab2_tests.exe --gtest_brief=1
python -m gcovr --root . --filter "src/" --exclude "tests/" --print-summary --txt-metric line
```

**Linux (GCC + `gcovr` из папки `lab2`):**

```bash
cd lab2
cmake -S . -B build_cov -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build build_cov --target lab2_tests --parallel
./build_cov/lab2_tests
gcovr --root . --filter 'src/' --exclude 'tests/' --fail-under-line 90 --print-summary
```

---

## 7. Документация

Для генерации HTML-документации нужен установленный **Doxygen**. Перейдите в папку `lab2` и выполните:

```powershell
# Windows (PowerShell)
cd lab2
doxygen Doxyfile
start .\html\index.html
```

```bash
# Linux
cd lab2 && doxygen Doxyfile
```

После генерации документация доступна по пути `lab2/html/index.html`.

---

## 8. CI/CD Pipeline

При каждом пуше в ветки `main`, `lab1`, `lab2`, тегах `v*`, а также при Pull Request в `main` автоматически запускается GitHub Actions workflow (`.github/workflows/ci.yml`), который для `lab2` выполняет:
1. Сборку проекта и тестов в Debug-режиме с включённым покрытием (`-DENABLE_COVERAGE=ON`).
2. Запуск всех unit-тестов (`lab2_tests`).
3. Контроль покрытия кода (`gcovr --fail-under-line 90` по каталогу `src/`).
4. Статический анализ кода (`cppcheck --enable=warning,performance,portability --error-exitcode=1`).
5. Сборку Release-артефакта (`lab2_app`) и публикацию в GitHub Releases (`hotel-system-v*-linux.zip`, актуальный релиз `v3.1.0` также включает готовый Windows-архив `hotel-system-v3.1.0-windows.zip`).
