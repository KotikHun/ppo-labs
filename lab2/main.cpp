#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Apartment.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "CleaningService.h"
#include "ContactInfo.h"
#include "CorporateGuest.h"
#include "Currency.h"
#include "Date.h"
#include "ExcursionService.h"
#include "FoodService.h"
#include "Gender.h"
#include "Guest.h"
#include "Hotel.h"
#include "HotelException.h"
#include "LaundryService.h"
#include "LuxRoom.h"
#include "Money.h"
#include "OnlinePayment.h"
#include "RegularGuest.h"
#include "RoomStatus.h"
#include "ServiceOrder.h"
#include "SpaService.h"
#include "StandardRoom.h"
#include "SuiteRoom.h"
#include "TransferService.h"
#include "VipGuest.h"

namespace {

constexpr int HOTEL_STARS = 5;
constexpr int DEMO_ROOM_STD = 101;
constexpr int DEMO_ROOM_LUX = 201;
constexpr int DEMO_ROOM_SUITE = 301;
constexpr int DEMO_CAP_TWO = 2;
constexpr int DEMO_CAP_FOUR = 4;
constexpr double DEMO_PRICE_STD = 3500.0;
constexpr double DEMO_PRICE_LUX = 7500.0;
constexpr double DEMO_PRICE_SUITE = 15000.0;
constexpr int DEMO_VISITS = 3;
constexpr int DEMO_VIP_DISCOUNT = 15;
constexpr int MAX_ROOM_NUMBER = 9999;
constexpr int MAX_ROOM_CAPACITY = 20;
constexpr int MAX_PERCENT = 100;
constexpr int MAX_SERVICE_QTY = 50;
constexpr double SPA_PRICE = 2000.0;
constexpr double FOOD_PRICE = 900.0;
constexpr double CLEANING_PRICE = 750.0;
constexpr double LAUNDRY_PRICE = 300.0;
constexpr double EXCURSION_PRICE = 1500.0;
constexpr double TRANSFER_PRICE = 1200.0;
constexpr int DEFAULT_TODAY_DAY = 15;
constexpr int DEFAULT_TODAY_MONTH = 5;
constexpr int DEFAULT_TODAY_YEAR = 2026;

void initConsoleEncoding() {
#ifdef _WIN32
    constexpr UINT UTF8_CP = 65001;
    SetConsoleCP(UTF8_CP);
    SetConsoleOutputCP(UTF8_CP);
#endif
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    while (std::getline(std::cin, line)) {
        size_t first = line.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            size_t last = line.find_last_not_of(" \t\r\n");
            return line.substr(first, last - first + 1);
        }
    }
    return "";
}

Date inputDate(const std::string& prompt) {
    while (true) {
        std::cout << prompt << " (например, 15.05.2026): ";
        std::string raw;
        if (!std::getline(std::cin, raw)) {
            return Date();
        }
        for (char& c : raw) {
            if (c == '.' || c == '/' || c == '-') {
                c = ' ';
            }
        }
        std::stringstream ss(raw);
        int d = 0, m = 0, y = 0;
        if (ss >> d >> m >> y) {
            Date dt(d, m, y);
            if (dt.isValid()) {
                return dt;
            }
        }
        std::cout << ">> [Ошибка] Неверная дата.\n";
    }
}

int readInt(const std::string& prompt, int minVal = 0, int maxVal = 1000000) {
    while (true) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) {
            return minVal;
        }
        std::stringstream ss(s);
        int val = 0;
        if (ss >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        std::cout << ">> [Ошибка] Введите число от " << minVal << " до " << maxVal << ".\n";
    }
}

double readDouble(const std::string& prompt, double minVal = 0.0) {
    while (true) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) {
            return minVal;
        }
        std::stringstream ss(s);
        double val = 0.0;
        if (ss >> val && val >= minVal) {
            return val;
        }
        std::cout << ">> [Ошибка] Введите корректное число >= " << minVal << ".\n";
    }
}

Gender chooseGender() {
    int g = readInt("Пол (1 - Мужской, 2 - Женский, 3 - Другой): ", 1, 3);
    if (g == 1) return Gender::Male;
    if (g == 2) return Gender::Female;
    return Gender::Other;
}

bool askYesNo(const std::string& prompt) {
    std::string ans = readString(prompt);
    return ans == "y" || ans == "Y" || ans == "д" || ans == "Д";
}

void seedDemoData(Hotel& hotel) {
    hotel.getRoomManager().addRoom(
        new StandardRoom(DEMO_ROOM_STD, DEMO_CAP_TWO, RoomStatus::Available,
                         Money(DEMO_PRICE_STD, Currency::RUB), true));
    hotel.getRoomManager().addRoom(
        new LuxRoom(DEMO_ROOM_LUX, DEMO_CAP_TWO, RoomStatus::Available,
                    Money(DEMO_PRICE_LUX, Currency::RUB), true));
    hotel.getRoomManager().addRoom(
        new SuiteRoom(DEMO_ROOM_SUITE, DEMO_CAP_FOUR, RoomStatus::Available,
                      Money(DEMO_PRICE_SUITE, Currency::RUB), true));

    auto g1 = std::make_unique<RegularGuest>(
        "Александр", "Пушкин", Date(6, 6, 1999),
        ContactInfo("+375291234567", "pushkin@mail.ru"), Gender::Male, "MP1234567");
    g1->setPreferredLanguage("ru");
    g1->setNotes("Вид на исторический центр");
    g1->setVisitCount(DEMO_VISITS);
    hotel.getGuestManager().addGuest(std::move(g1));

    auto g2 = std::make_unique<VipGuest>(
        "Елена", "Романова", Date(12, 4, 1995),
        ContactInfo("+375299876543", "romanova@vip.com"), Gender::Female,
        "KB7654321", DEMO_VIP_DISCOUNT);
    g2->setPreferredLanguage("ru");
    g2->setNotes("Постоянный почётный гость");
    hotel.getGuestManager().addGuest(std::move(g2));
}

void printMainMenu() {
    std::cout << "\n=======================================================\n";
    std::cout << "        СИСТЕМА УПРАВЛЕНИЯ ГОСТИНИЦЕЙ (версия 3.0.0)   \n";
    std::cout << "=======================================================\n";
    std::cout << " [1] Регистрация гостя (Обычный / VIP / Корпоративный)\n";
    std::cout << " [2] Список зарегистрированных гостей\n";
    std::cout << " [3] Добавить номер в фонд\n";
    std::cout << " [4] Состояние номерного фонда\n";
    std::cout << " [5] Оформление бронирования номера\n";
    std::cout << " [6] Журнал бронирований\n";
    std::cout << " [7] Заказ услуги\n";
    std::cout << " [8] Оплата счёта\n";
    std::cout << " [9] Сводный отчёт отеля\n";
    std::cout << " [0] Выход\n";
    std::cout << "=======================================================\n";
    std::cout << "Выберите действие: ";
}

std::unique_ptr<Guest> buildGuestByType(int gType) {
    std::string first = readString("Имя: ");
    std::string last = readString("Фамилия: ");
    Date birth = inputDate("Дата рождения");
    Gender gender = chooseGender();
    std::string passport = readString("Номер паспорта: ");
    ContactInfo contacts(readString("Телефон: "), readString("Email: "));
    std::string lang = readString("Язык (ru/en): ");
    std::string notes = readString("Примечания: ");

    std::unique_ptr<Guest> guest;
    if (gType == 2) {
        int disc = readInt("Скидка VIP (0-100%): ", 0, MAX_PERCENT);
        guest = std::make_unique<VipGuest>(first, last, birth, contacts, gender, passport, disc);
    } else if (gType == 3) {
        std::string comp = readString("Организация: ");
        guest = std::make_unique<CorporateGuest>(first, last, birth, contacts, gender, passport, comp);
    } else {
        guest = std::make_unique<RegularGuest>(first, last, birth, contacts, gender, passport);
    }
    guest->setPreferredLanguage(lang);
    guest->setNotes(notes);
    return guest;
}

void handleRegisterGuest(Hotel& hotel) {
    std::cout << "\n--- Регистрация гостя ---\n"
              << "1. Обычный гость\n2. VIP-гость\n3. Корпоративный гость\n";
    int gType = readInt("Категория (1-3): ", 1, 3);
    auto guest = buildGuestByType(gType);
    int assignedId = guest->getId().getValue();
    std::string fullName = guest->getFullName();
    hotel.getGuestManager().addGuest(std::move(guest));
    std::cout << ">> [УСПЕХ] Гость " << fullName << " зарегистрирован (ID-" << assignedId << ").\n";
}

void handleAddRoom(Hotel& hotel) {
    std::cout << "\n--- Добавление номера ---\n"
              << "1. Стандарт\n2. Люкс\n3. Сьют\n4. Апартаменты\n";
    int rType = readInt("Тип (1-4): ", 1, 4);
    int num = readInt("Номер комнаты: ", 1, MAX_ROOM_NUMBER);
    int cap = readInt("Вместимость: ", 1, MAX_ROOM_CAPACITY);
    Money basePrice(readDouble("Базовая цена (RUB): ", 1.0), Currency::RUB);

    if (rType == 1) {
        hotel.getRoomManager().addRoom(
            new StandardRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Балкон? (д/н): ")));
    } else if (rType == 2) {
        hotel.getRoomManager().addRoom(
            new LuxRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Джакузи? (д/н): ")));
    } else if (rType == 3) {
        hotel.getRoomManager().addRoom(
            new SuiteRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Терраса/бассейн? (д/н): ")));
    } else {
        int rooms = readInt("Количество комнат в апартаментах: ", 1, MAX_ROOM_CAPACITY);
        hotel.getRoomManager().addRoom(
            new Apartment(num, cap, RoomStatus::Available, basePrice, rooms));
    }
    std::cout << ">> [УСПЕХ] Номер №" << num << " добавлен.\n";
}

void handleMakeReservation(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] Сначала зарегистрируйте гостя.\n";
        return;
    }
    hotel.getRoomManager().printAllRooms();
    int roomNum = readInt("Номер комнаты: ", 1, MAX_ROOM_NUMBER);
    Room* room = hotel.getRoomManager().findRoomByNumber(roomNum);
    if (!room->isAvailable()) {
        std::cout << ">> [Ошибка] Номер №" << roomNum << " сейчас недоступен.\n";
        return;
    }

    hotel.getGuestManager().printAllGuests();
    Guest* guest = hotel.getGuestManager().findGuestById(Id(readInt("Числовой ID гостя: ", 1)));
    Date startDate = inputDate("Дата заселения");
    Date endDate = inputDate("Дата выселения");
    if (!(startDate < endDate)) {
        std::cout << ">> [Ошибка] Дата выселения должна быть позже заселения.\n";
        return;
    }

    int nights = startDate.daysBetween(endDate);
    Money total = room->calculatePrice().multiply(nights);
    if (auto* vip = dynamic_cast<VipGuest*>(guest)) {
        total = vip->applyDiscount(total);
    }
    hotel.getBookingManager().makeReservation(guest->getId(), room->getId(), startDate, endDate, total);
    room->occupy();
    std::cout << ">> [УСПЕХ] Бронь подтверждена для " << guest->getFullName()
              << " (" << nights << " ночей, итого: " << total.toString() << ").\n";
}

std::unique_ptr<Service> buildServiceByType(int sType) {
    if (sType == 1) {
        int hours = readInt("Часов спа: ", 1, MAX_SERVICE_QTY);
        return std::make_unique<SpaService>("Спа-комплекс", Money(SPA_PRICE, Currency::RUB), hours);
    }
    if (sType == 2) {
        return std::make_unique<FoodService>(
            "Ресторанный сет", Money(FOOD_PRICE, Currency::RUB), askYesNo("Доставка в номер? (д/н): "));
    }
    if (sType == 3) {
        int cnt = readInt("Количество комнат: ", 1, MAX_SERVICE_QTY);
        return std::make_unique<CleaningService>("Уборка", Money(CLEANING_PRICE, Currency::RUB), cnt);
    }
    if (sType == 4) {
        int items = readInt("Количество вещей: ", 1, MAX_SERVICE_QTY);
        return std::make_unique<LaundryService>("Прачечная", Money(LAUNDRY_PRICE, Currency::RUB), items);
    }
    if (sType == 5) {
        int people = readInt("Участников: ", 1, MAX_SERVICE_QTY);
        return std::make_unique<ExcursionService>("Экскурсия", Money(EXCURSION_PRICE, Currency::RUB), people);
    }
    int km = readInt("Расстояние (км): ", 1, MAX_ROOM_NUMBER);
    return std::make_unique<TransferService>("Трансфер", Money(TRANSFER_PRICE, Currency::RUB), km);
}

void handleOrderService(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] В базе нет гостей.\n";
        return;
    }
    std::cout << "\n--- Каталог услуг ---\n"
              << "1. Спа-комплекс\n2. Еда\n3. Уборка\n4. Прачечная\n5. Экскурсия\n6. Трансфер\n";
    int sType = readInt("Выберите услугу (1-6): ", 1, 6);
    std::unique_ptr<Service> service = buildServiceByType(sType);

    hotel.getGuestManager().printAllGuests();
    Guest* guest = hotel.getGuestManager().findGuestById(Id(readInt("Числовой ID гостя: ", 1)));
    Money cost = service->calculateCost();
    hotel.getServiceManager().addOrder(ServiceOrder(guest->getId(), service->getId(), 1, cost));
    std::cout << ">> [УСПЕХ] Услуга \"" << service->getName()
              << "\" оформлена (" << cost.toString() << ").\n";
}

void handlePayment(Hotel& hotel) {
    std::cout << "\n--- Оплата счёта ---\n1. Наличные\n2. Карта\n3. Онлайн\n";
    int pType = readInt("Способ оплаты (1-3): ", 1, 3);
    Money total(readDouble("Сумма (RUB): ", 1.0), Currency::RUB);
    Date today(DEFAULT_TODAY_DAY, DEFAULT_TODAY_MONTH, DEFAULT_TODAY_YEAR);

    Payment* payment = nullptr;
    if (pType == 1) {
        Money tendered(readDouble("Внесено (RUB): ", total.getAmount()), Currency::RUB);
        Money change(tendered.getAmount() - total.getAmount(), Currency::RUB);
        payment = new CashPayment(total, today, change);
    } else if (pType == 2) {
        payment = new CardPayment(total, today, readString("16 цифр карты: "));
    } else {
        payment = new OnlinePayment(total, today, readString("Email для чека: "));
    }

    bool ok = payment->processPayment();
    std::string payId = payment->getId().toString();
    hotel.getPaymentManager().addPayment(payment);
    std::cout << (ok ? ">> [УСПЕХ] Платёж проведён" : ">> [ОТКЛОНЕНО] Платёж не выполнен")
              << " [" << payId << ", сумма: " << total.toString() << "]\n";
}

void handleSummaryReport(Hotel& hotel) {
    std::cout << "\nОтель: " << hotel.getHotelName()
              << " (" << hotel.getStarRating() << "★)\n";
    hotel.getReportManager().printSummaryReport(
        hotel.getGuestManager(), hotel.getRoomManager(),
        hotel.getBookingManager(), hotel.getPaymentManager());
    hotel.getReportManager().printFreeRoomsReport(hotel.getRoomManager());
}

void dispatchMenuAction(Hotel& hotel, int choice) {
    switch (choice) {
    case 1: handleRegisterGuest(hotel); break;
    case 2: hotel.getGuestManager().printAllGuests(); break;
    case 3: handleAddRoom(hotel); break;
    case 4: hotel.getRoomManager().printAllRooms(); break;
    case 5: handleMakeReservation(hotel); break;
    case 6: hotel.getBookingManager().printAllReservations(); break;
    case 7: handleOrderService(hotel); break;
    case 8: handlePayment(hotel); break;
    case 9: handleSummaryReport(hotel); break;
    case 0: std::cout << "Работа системы гостиницы завершена. До свидания!\n"; break;
    default: std::cout << "Неизвестный пункт меню.\n"; break;
    }
}

} // namespace

int main() {
    initConsoleEncoding();
    Hotel hotel;
    hotel.setHotelName("Гранд Роял Палас");
    hotel.setStarRating(HOTEL_STARS);
    hotel.setContactPhone("+375 (29) 111-22-33");
    hotel.setContactEmail("info@grandroyal.by");
    seedDemoData(hotel);

    int choice = -1;
    while (choice != 0) {
        printMainMenu();
        std::string choiceStr;
        if (!std::getline(std::cin, choiceStr)) {
            break;
        }
        std::stringstream ss(choiceStr);
        if (!(ss >> choice)) {
            continue;
        }
        try {
            dispatchMenuAction(hotel, choice);
        } catch (const HotelException& e) {
            std::cout << ">> [ОШИБКА БИЗНЕС-ЛОГИКИ] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << ">> [СИСТЕМНАЯ ОШИБКА] " << e.what() << "\n";
        }
    }
    return 0;
}
