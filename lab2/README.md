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
- **Исключения предметной области (`exceptions`):** единая иерархия доменных исключений на базе `HotelException` (`std::runtime_error`), покрывающая ошибки бронирования, заселения, оплаты, валидации дат, документов и поиска сущностей.
- **Менеджеры и фасад (`managers`, `Hotel`):** сервисные менеджеры (`GuestManager`, `RoomManager`, `BookingManager`, `ServiceManager`, `PaymentManager`, `StaffManager`, `ReportManager`) и фасадный класс `Hotel` (агрегация менеджеров и приватное наследование от `Logger` с `using`-директивой).

---

## 2. Структура проекта

```text
lab2/
├── include/                         # Заголовочные файлы (.h)
│   ├── Hotel.h                      # Фасадный класс системы отеля
│   ├── core/                        # Базовые типы: Id, Date, Money, Address, ContactInfo, Logger, enum-ы
│   ├── exceptions/                  # Иерархия исключений: HotelException и 13 дочерних исключений
│   ├── people/                      # Person, Guest (3 подкласса), Employee (5 подклассов), ContactPerson
│   ├── rooms/                       # Room (4 подкласса), Building, Floor, RoomCategory, RoomStatus
│   ├── booking/                     # Bookable, Payable, Reservation, Stay, CheckIn, CheckOut, Company, GuestGroup
│   ├── services/                    # Service (6 подклассов), ServiceOrder, ServiceCategory, ServiceStatus
│   ├── payments/                    # Payment (3 подкласса), Invoice, Tariff, Discount, PaymentStatus
│   ├── documents/                   # Document (Passport, Visa, Contract, Receipt)
│   ├── reviews/                     # Rating, Comment, Review, Feedback, Complaint
│   └── managers/                    # Менеджеры подсистем и RoomNotFoundException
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
├── tests/                           # Unit-тесты (GoogleTest) по модулям и интеграционные наборы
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
├── main.cpp                         # Интерактивное консольное меню (CLI)
├── CMakeLists.txt                   # Конфигурация сборки CMake
├── Doxyfile                         # Конфигурация Doxygen
└── README.md                        # Документация проекта
```

---

## 3. Таблица классов

> Помимо перечисленных ниже 81 класса (66 доменных классов/интерфейсов и 15 исключений), в проекте объявлено 9 строгих перечислений (`enum class`): `BookingStatus`, `Currency`, `Gender`, `Season`, `PaymentStatus`, `RoomCategory`, `RoomStatus`, `ServiceCategory`, `ServiceStatus`.

| № | Модуль | Класс | Поля | Методы | Ассоциации и наследование |
|---|---|---|---|---|---|
| — | `exceptions` / `managers` | Исключения (15) | 0 | 1–2 | `HotelException` и 14 наследников (`CapacityExceededException`, `RoomNotFoundException` и др.) |
| 1 | `core` | `Id` | 2 | 14 | — |
| 2 | `core` | `Date` | 3 | 27 | — |
| 3 | `core` | `Money` | 2 | 19 | `Currency` |
| 4 | `core` | `Address` | 4 | 20 | — |
| 5 | `core` | `ContactInfo` | 2 | 17 | — |
| 6 | `core` | `Logger` | 0 | 2 | — |
| 7 | `people` | `Person` | 6 | 23 | `Id`, `Date`, `ContactInfo`, `Gender` |
| 8 | `people` | `Guest` | 4 | 21 | `Person`, `Date`, `ContactInfo`, `Gender` |
| 9 | `people` | `RegularGuest` | 1 | 13 | `Guest`, `Date`, `ContactInfo`, `Gender` |
| 10 | `people` | `VipGuest` | 1 | 12 | `Guest`, `Date`, `ContactInfo`, `Gender` |
| 11 | `people` | `CorporateGuest` | 1 | 12 | `Guest`, `Date`, `ContactInfo`, `Gender` |
| 12 | `people` | `Employee` | 4 | 19 | `Person`, `Id`, `Date`, `ContactInfo`, `Gender` |
| 13 | `people` | `Administrator` | 1 | 10 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 14 | `people` | `Manager` | 1 | 10 | `Employee`, `Guest`, `Date`, `ContactInfo`, `Gender` |
| 15 | `people` | `Maid` | 1 | 11 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 16 | `people` | `Chef` | 1 | 10 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 17 | `people` | `SecurityGuard` | 1 | 10 | `Employee`, `Date`, `ContactInfo`, `Gender` |
| 18 | `people` | `ContactPerson` | 2 | 14 | `Person` |
| 19 | `rooms` | `Room` | 8 | 26 | `Id`, `Money`, `RoomCategory`, `RoomStatus` |
| 20 | `rooms` | `StandardRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 21 | `rooms` | `LuxRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 22 | `rooms` | `SuiteRoom` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 23 | `rooms` | `Apartment` | 1 | 11 | `Room`, `Money`, `RoomStatus` |
| 24 | `rooms` | `Floor` | 3 | 16 | — |
| 25 | `rooms` | `Building` | 6 | 22 | `Address` |
| 26 | `booking` | `Bookable` | 0 | 3 | `Date` |
| 27 | `booking` | `Payable` | 0 | 3 | `Money` |
| 28 | `booking` | `Reservation` | 9 | 23 | `Bookable`, `Payable`, `Id`, `Date`, `Money`, `BookingStatus` |
| 29 | `booking` | `Stay` | 4 | 14 | `Id`, `Date` |
| 30 | `booking` | `CheckIn` | 3 | 10 | `Id`, `Date` |
| 31 | `booking` | `CheckOut` | 3 | 10 | `Id`, `Date` |
| 32 | `booking` | `Company` | 3 | 16 | `Address` |
| 33 | `booking` | `GuestGroup` | 3 | 15 | `Id` |
| 34 | `services` | `Service` | 6 | 21 | `Id`, `Money`, `ServiceCategory` |
| 35 | `services` | `CleaningService` | 1 | 10 | `Service`, `Money` |
| 36 | `services` | `FoodService` | 1 | 10 | `Service`, `Money` |
| 37 | `services` | `TransferService` | 1 | 10 | `Service`, `Money` |
| 38 | `services` | `ExcursionService` | 1 | 10 | `Service`, `Money` |
| 39 | `services` | `SpaService` | 1 | 10 | `Service`, `Money` |
| 40 | `services` | `LaundryService` | 1 | 10 | `Service`, `Money` |
| 41 | `services` | `ServiceOrder` | 6 | 16 | `Id`, `Money`, `ServiceStatus` |
| 42 | `payments` | `Payment` | 5 | 17 | `Id`, `Money`, `Date`, `PaymentStatus` |
| 43 | `payments` | `CashPayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 44 | `payments` | `CardPayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 45 | `payments` | `OnlinePayment` | 1 | 10 | `Payment`, `Money`, `Date` |
| 46 | `payments` | `Invoice` | 5 | 13 | `Id`, `Date`, `Money` |
| 47 | `payments` | `Tariff` | 3 | 11 | `Money`, `Season` |
| 48 | `payments` | `Discount` | 2 | 10 | `Money` |
| 49 | `documents` | `Document` | 4 | 17 | `Id`, `Date` |
| 50 | `documents` | `Passport` | 1 | 10 | `Document`, `Date` |
| 51 | `documents` | `Visa` | 1 | 10 | `Document`, `Date` |
| 52 | `documents` | `Contract` | 1 | 10 | `Document`, `Id`, `Date` |
| 53 | `documents` | `Receipt` | 1 | 10 | `Document`, `Date`, `Money` |
| 54 | `reviews` | `Rating` | 1 | 11 | — |
| 55 | `reviews` | `Comment` | 2 | 13 | — |
| 56 | `reviews` | `Review` | 5 | 12 | `Id`, `Rating`, `Comment`, `Date` |
| 57 | `reviews` | `Feedback` | 3 | 10 | `Comment`, `Date` |
| 58 | `reviews` | `Complaint` | 5 | 13 | `Id`, `Comment` |
| 59 | `managers` | `GuestManager` | 1 | 7 | `Guest`, `Id` |
| 60 | `managers` | `RoomManager` | 1 | 8 | `Room`, `Id`, `RoomStatus` |
| 61 | `managers` | `BookingManager` | 1 | 7 | `Reservation`, `Id`, `Date`, `Money` |
| 62 | `managers` | `ServiceManager` | 1 | 7 | `ServiceOrder`, `Id` |
| 63 | `managers` | `PaymentManager` | 1 | 7 | `Payment`, `Id` |
| 64 | `managers` | `StaffManager` | 1 | 7 | `Employee`, `Id` |
| 65 | `managers` | `ReportManager` | 0 | 4 | `GuestManager`, `RoomManager`, `BookingManager`, `PaymentManager` |
| 66 | `(root)` | `Hotel` | 11 | 17 | `Logger`, `GuestManager`, `RoomManager`, `BookingManager`, `ServiceManager`, `PaymentManager`, `StaffManager`, `ReportManager` |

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
| Методы (включая конструкторы и операторы) | 841 |
| Ассоциации и связи наследования | 180 |
| Классы исключений | 15 |

---

## 6. Сборка и запуск

Проект собирается с использованием **CMake** ($\ge 3.20$) и компилятора с поддержкой **C++20**. Библиотека GoogleTest загружается автоматически через `FetchContent`.

### Сборка через CMake

```bash
cmake -S lab2 -B lab2/build -DCMAKE_BUILD_TYPE=Debug
cmake --build lab2/build --parallel
```

### Запуск консольного меню (CLI)

```bash
# Windows (MinGW / Ninja / single-config)
.\lab2\build\lab2_app.exe

# Linux
./lab2/build/lab2_app
```

### Запуск unit-тестов (GoogleTest)

**Способ 1: Прямой запуск**

```bash
# Windows
.\lab2\build\lab2_tests.exe

# Linux
./lab2/build/lab2_tests
```

**Способ 2: С измерением покрытия (Linux / GCC + `gcovr`)**

```bash
cmake -S lab2 -B lab2/build_cov -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON
cmake --build lab2/build_cov --target lab2_tests --parallel
./lab2/build_cov/lab2_tests
cd lab2 && gcovr --root . --filter 'src/' --exclude 'tests/' --fail-under-line 90 --print-summary
```

---

## 7. Документация

Для генерации HTML-документации нужно перейти в папку `lab2` и выполнить:

```bash
cd lab2
doxygen Doxyfile
```

После генерации документация будет доступна по пути `lab2/html/index.html`.

---

## 8. CI/CD Pipeline

При каждом пуше в ветки `main`, `lab1`, `lab2`, тегах `v*`, а также при Pull Request в `main` автоматически запускается GitHub Actions workflow (`.github/workflows/ci.yml`), который для `lab2` выполняет:
1. Сборку проекта и тестов в Debug-режиме с включённым покрытием (`-DENABLE_COVERAGE=ON`).
2. Запуск всех unit-тестов (`lab2_tests`).
3. Контроль покрытия кода (`gcovr --fail-under-line 90` по каталогу `src/`).
4. Статический анализ кода (`cppcheck --enable=warning,performance,portability`).
5. Сборку Release-артефакта (`lab2_app`) и публикацию в GitHub Releases при пуше тега `v*`.
