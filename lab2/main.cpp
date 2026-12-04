#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Administrator.h"
#include "Apartment.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "Chef.h"
#include "CleaningService.h"
#include "Comment.h"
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
#include "Maid.h"
#include "Manager.h"
#include "Money.h"
#include "OnlinePayment.h"
#include "Rating.h"
#include "RegularGuest.h"
#include "Review.h"
#include "RoomStatus.h"
#include "Season.h"
#include "SecurityGuard.h"
#include "ServiceOrder.h"
#include "SpaService.h"
#include "StandardRoom.h"
#include "SuiteRoom.h"
#include "Tariff.h"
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
constexpr int MAX_VIP_DISCOUNT = 50;
constexpr int MAX_SERVICE_QTY = 50;
constexpr int MAX_RATING = 5;
constexpr size_t MIN_PHONE_DIGITS = 7;
constexpr size_t CARD_DIGITS = 16;
constexpr double SPA_PRICE = 2000.0;
constexpr double FOOD_PRICE = 900.0;
constexpr double CLEANING_PRICE = 750.0;
constexpr double LAUNDRY_PRICE = 300.0;
constexpr double EXCURSION_PRICE = 1500.0;
constexpr double TRANSFER_PRICE = 1200.0;
constexpr double SUMMER_TARIFF = 1.25;
constexpr double WINTER_TARIFF = 1.15;
constexpr int TODAY_DAY = 5;
constexpr int TODAY_MONTH = 12;
constexpr int TODAY_YEAR = 2026;
constexpr double ADMIN_SALARY = 55000.0;
constexpr double MAID_SALARY = 42000.0;
constexpr double CHEF_SALARY = 75000.0;
constexpr double MIN_SALARY = 10000.0;

void initConsoleEncoding() {
#ifdef _WIN32
    constexpr UINT UTF8_CP = 65001;
    SetConsoleCP(UTF8_CP);
    SetConsoleOutputCP(UTF8_CP);
#endif
}

std::string trimCopy(const std::string& raw) {
    size_t first = raw.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = raw.find_last_not_of(" \t\r\n");
    return raw.substr(first, last - first + 1);
}

bool readRawLine(const std::string& prompt, std::string& outLine) {
    std::cout << prompt;
    if (!std::getline(std::cin, outLine)) {
        return false;
    }
    outLine = trimCopy(outLine);
    return true;
}

size_t utf8Length(const std::string& text) {
    size_t count = 0;
    for (unsigned char c : text) {
        if ((c & 0xC0) != 0x80) {
            count++;
        }
    }
    return count;
}

std::string readRequiredText(const std::string& prompt, const std::string& label, size_t minLen = 1) {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (utf8Length(line) >= minLen) {
            return line;
        }
        std::cout << ">> [Ошибка] Поле «" << label << "» должно содержать минимум "
                  << minLen << " симв. Попробуйте ещё раз.\n";
    }
    return "";
}

std::string readOptionalText(const std::string& prompt, const std::string& fallback = "") {
    std::string line;
    if (!readRawLine(prompt, line) || line.empty()) {
        return fallback;
    }
    return line;
}

bool containsDigit(const std::string& text) {
    return std::any_of(text.begin(), text.end(), [](unsigned char c) { return std::isdigit(c) != 0; });
}

std::string readPersonName(const std::string& prompt, const std::string& label) {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (utf8Length(line) < 2) {
            std::cout << ">> [Ошибка] Поле «" << label << "» слишком короткое (минимум 2 буквы).\n";
            continue;
        }
        if (containsDigit(line)) {
            std::cout << ">> [Ошибка] Поле «" << label << "» не должно содержать цифры. Повторите ввод.\n";
            continue;
        }
        return line;
    }
    return "";
}

bool isValidPhoneInput(const std::string& phone, std::string& reason) {
    if (phone.empty() || (!std::isdigit(static_cast<unsigned char>(phone[0])) && phone[0] != '+')) {
        reason = "Телефон должен начинаться с '+' или цифры (например: +375291234567).";
        return false;
    }
    size_t digits = 0;
    for (unsigned char c : phone) {
        if (std::isdigit(c)) {
            digits++;
        } else if (c != '+' && c != '-' && c != '(' && c != ')' && c != ' ') {
            reason = "Телефон содержит недопустимые символы. Разрешены только цифры, +, -, (, ) и пробел.";
            return false;
        }
    }
    if (digits < MIN_PHONE_DIGITS) {
        reason = "В номере телефона должно быть минимум 7 цифр.";
        return false;
    }
    return true;
}

std::string readPhone(const std::string& prompt) {
    std::string line;
    while (readRawLine(prompt, line)) {
        std::string reason;
        if (isValidPhoneInput(line, reason)) {
            return line;
        }
        std::cout << ">> [Ошибка] " << reason << "\n";
    }
    return "";
}

bool isValidEmailInput(const std::string& email, std::string& reason) {
    if (email.find(' ') != std::string::npos) {
        reason = "Email не должен содержать пробелы.";
        return false;
    }
    size_t at = email.find('@');
    if (at == std::string::npos || at == 0) {
        reason = "В email должен быть символ '@' и имя пользователя до него (например: user@mail.ru).";
        return false;
    }
    size_t dot = email.find('.', at + 1);
    if (dot == std::string::npos || dot <= at + 1 || dot + 2 >= email.size()) {
        reason = "После '@' должен быть корректный домен и зона минимум из 2 букв (например: gmail.com, mail.ru).";
        return false;
    }
    return true;
}

std::string readEmail(const std::string& prompt) {
    std::string line;
    while (readRawLine(prompt, line)) {
        std::string reason;
        if (isValidEmailInput(line, reason)) {
            return line;
        }
        std::cout << ">> [Ошибка] " << reason << "\n";
    }
    return "";
}

std::string readCardNumber(const std::string& prompt) {
    std::string line;
    while (readRawLine(prompt, line)) {
        std::string digits;
        bool badChar = false;
        for (unsigned char c : line) {
            if (std::isdigit(c)) {
                digits.push_back(static_cast<char>(c));
            } else if (c != ' ' && c != '-') {
                badChar = true;
            }
        }
        if (!badChar && digits.size() == CARD_DIGITS) {
            return digits;
        }
        std::cout << ">> [Ошибка] Номер карты должен содержать ровно 16 цифр без букв "
                  << "(например: 4111 2222 3333 4444).\n";
    }
    return "";
}

bool parseStrictInt(const std::string& raw, int& outVal) {
    if (raw.empty()) {
        return false;
    }
    std::stringstream ss(raw);
    if (!(ss >> outVal)) {
        return false;
    }
    ss >> std::ws;
    return ss.eof();
}

int readInt(const std::string& prompt, int minVal = 0, int maxVal = 1000000) {
    std::string line;
    while (readRawLine(prompt, line)) {
        int val = 0;
        if (!parseStrictInt(line, val)) {
            std::cout << ">> [Ошибка] Нужно ввести целое число без букв и лишних символов (от "
                      << minVal << " до " << maxVal << ").\n";
            continue;
        }
        if (val < minVal || val > maxVal) {
            std::cout << ">> [Ошибка] Значение " << val << " вне допустимого диапазона ["
                      << minVal << " .. " << maxVal << "]. Попробуйте ещё раз.\n";
            continue;
        }
        return val;
    }
    return minVal;
}

double readDouble(const std::string& prompt, double minVal = 0.0, const std::string& minErr = "") {
    std::string line;
    while (readRawLine(prompt, line)) {
        for (char& c : line) {
            if (c == ',') {
                c = '.';
            }
        }
        std::stringstream ss(line);
        double val = 0.0;
        bool parsed = (ss >> val) && (ss >> std::ws).eof();
        if (!parsed) {
            std::cout << ">> [Ошибка] Введите корректное число (например: 1500 или 1500.50).\n";
            continue;
        }
        if (val < minVal) {
            if (!minErr.empty()) {
                std::cout << ">> [Ошибка] " << minErr << "\n";
            } else {
                std::cout << ">> [Ошибка] Число должно быть не меньше " << minVal << ".\n";
            }
            continue;
        }
        return val;
    }
    return minVal;
}

Date inputDate(const std::string& prompt, bool disallowFuture = false) {
    Date today(TODAY_DAY, TODAY_MONTH, TODAY_YEAR);
    std::string raw;
    while (readRawLine(prompt + " (ДД.ММ.ГГГГ, например 15.05.2026): ", raw)) {
        for (char& c : raw) {
            if (c == '.' || c == '/' || c == '-') {
                c = ' ';
            }
        }
        std::stringstream ss(raw);
        int d = 0, m = 0, y = 0;
        if (!(ss >> d >> m >> y) || !(ss >> std::ws).eof()) {
            std::cout << ">> [Ошибка] Неверный формат. Введите 3 числа: день, месяц и год "
                      << "(например: 15.05.2026).\n";
            continue;
        }
        Date dt(d, m, y);
        if (!dt.isValid()) {
            std::cout << ">> [Ошибка] Такой календарной даты не существует (проверьте день, месяц 1–12 и год >= 1900).\n";
            continue;
        }
        if (disallowFuture && dt > today) {
            std::cout << ">> [Ошибка] Дата рождения не может быть в будущем (позднее "
                      << today.toString() << ").\n";
            continue;
        }
        return dt;
    }
    return Date();
}

Gender chooseGender() {
    int g = readInt("Пол (1 - Мужской, 2 - Женский, 3 - Другой): ", 1, 3);
    if (g == 1) return Gender::Male;
    if (g == 2) return Gender::Female;
    return Gender::Other;
}

Currency chooseCurrency() {
    int c = readInt("Валюта (1 - RUB, 2 - USD, 3 - EUR): ", 1, 3);
    if (c == 2) return Currency::USD;
    if (c == 3) return Currency::EUR;
    return Currency::RUB;
}

std::string readLanguageCode() {
    std::string line;
    while (readRawLine("Предпочитаемый язык (ru / en, Enter = ru): ", line)) {
        if (line.empty()) {
            return "ru";
        }
        std::string low = line;
        std::transform(low.begin(), low.end(), low.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (low == "ru" || low == "en") {
            return low;
        }
        std::cout << ">> [Ошибка] Укажите 'ru' или 'en' (или нажмите Enter для 'ru').\n";
    }
    return "ru";
}

bool askYesNo(const std::string& prompt) {
    std::string ans;
    while (readRawLine(prompt, ans)) {
        if (ans == "д" || ans == "Д" || ans == "да" || ans == "ДА"
            || ans == "y" || ans == "Y" || ans == "yes" || ans == "YES") {
            return true;
        }
        if (ans == "н" || ans == "Н" || ans == "нет" || ans == "НЕТ"
            || ans == "n" || ans == "N" || ans == "no" || ans == "NO") {
            return false;
        }
        std::cout << ">> [Ошибка] Введите «д» (да) или «н» (нет).\n";
    }
    return false;
}

void seedDemoData(Hotel& hotel, std::vector<Review>& reviews) {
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
    Id g1Id = g1->getId();
    hotel.getGuestManager().addGuest(std::move(g1));

    auto g2 = std::make_unique<VipGuest>(
        "Елена", "Романова", Date(12, 4, 1995),
        ContactInfo("+375299876543", "romanova@vip.com"), Gender::Female,
        "KB7654321", DEMO_VIP_DISCOUNT);
    g2->setPreferredLanguage("ru");
    g2->setNotes("Постоянный почётный гость");
    hotel.getGuestManager().addGuest(std::move(g2));

    hotel.getStaffManager().addEmployee(new Administrator(
        "Ольга", "Соколова", Date(14, 3, 1994),
        ContactInfo("+375291010101", "admin@grandroyal.by"), Gender::Female,
        "Администратор", ADMIN_SALARY, 1));
    hotel.getStaffManager().addEmployee(new Maid(
        "Мария", "Петрова", Date(20, 8, 1988),
        ContactInfo("+375292020202", "maid@grandroyal.by"), Gender::Female,
        "Горничная", MAID_SALARY, 4));
    hotel.getStaffManager().addEmployee(new Chef(
        "Дмитрий", "Волков", Date(5, 11, 1985),
        ContactInfo("+375293030303", "chef@grandroyal.by"), Gender::Male,
        "Шеф-повар", CHEF_SALARY, "Европейская кухня"));

    reviews.emplace_back(
        g1Id, Rating(MAX_RATING),
        Comment("Отличный сервис, чистый номер и вежливый персонал!", "Александр Пушкин"),
        Date(1, TODAY_MONTH, TODAY_YEAR));
}

void printMainMenu() {
    std::cout << "\n==========================================================\n";
    std::cout << "         СИСТЕМА УПРАВЛЕНИЯ ГОСТИНИЦЕЙ (версия 3.1.0)     \n";
    std::cout << "==========================================================\n";
    std::cout << " [1]  Регистрация гостя (Обычный / VIP / Корпоративный)\n";
    std::cout << " [2]  Гости (список / начисление баллов / VIP-скидка)\n";
    std::cout << " [3]  Добавить номер в фонд\n";
    std::cout << " [4]  Номерной фонд (все / свободные / сменить статус)\n";
    std::cout << " [5]  Оформление бронирования номера\n";
    std::cout << " [6]  Бронирования (журнал / выселение / отмена)\n";
    std::cout << " [7]  Услуги (заказ / журнал заказов / выполнение)\n";
    std::cout << " [8]  Финансы и оплата (оплатить / журнал / возврат)\n";
    std::cout << " [9]  Персонал отеля (список / наём / фонд зарплат)\n";
    std::cout << " [10] Отзывы гостей (просмотр / добавить отзыв)\n";
    std::cout << " [11] Сводный отчёт отеля\n";
    std::cout << " [0]  Выход\n";
    std::cout << "==========================================================\n";
}

Guest* selectGuestWithRetry(Hotel& hotel, const std::string& prompt) {
    while (true) {
        int rawId = readInt(prompt + " (или 0 для отмены): ", 0);
        if (rawId == 0) {
            return nullptr;
        }
        try {
            return hotel.getGuestManager().findGuestById(Id(rawId));
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Гость с ID-" << rawId
                      << " не найден. Сверьтесь со списком выше и введите верный номер.\n";
        }
    }
}

Room* selectRoomByNumberWithRetry(Hotel& hotel, const std::string& prompt) {
    while (true) {
        int num = readInt(prompt + " (или 0 для отмены): ", 0, MAX_ROOM_NUMBER);
        if (num == 0) {
            return nullptr;
        }
        try {
            return hotel.getRoomManager().findRoomByNumber(num);
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Номер №" << num
                      << " не найден в базе. Введите существующий номер.\n";
        }
    }
}

int readUniqueRoomNumber(Hotel& hotel) {
    while (true) {
        int num = readInt("Номер комнаты (1–9999): ", 1, MAX_ROOM_NUMBER);
        try {
            hotel.getRoomManager().findRoomByNumber(num);
            std::cout << ">> [Ошибка] Комната №" << num
                      << " уже зарегистрирована! Придумайте другой номер.\n";
        } catch (const HotelException&) {
            return num;
        }
    }
}

std::unique_ptr<Guest> buildGuestByType(int gType) {
    std::string first = readPersonName("Имя: ", "Имя");
    std::string last = readPersonName("Фамилия: ", "Фамилия");
    Date birth = inputDate("Дата рождения", true);
    Gender gender = chooseGender();
    std::string passport = readRequiredText("Номер паспорта: ", "Номер паспорта", 4);
    std::string phone = readPhone("Телефон (например +375291234567): ");
    std::string email = readEmail("Email (например user@mail.ru): ");
    ContactInfo contacts(phone, email);
    std::string lang = readLanguageCode();
    std::string notes = readOptionalText("Примечания (Enter — пропустить): ", "");

    std::unique_ptr<Guest> guest;
    if (gType == 2) {
        int disc = readInt("Скидка VIP (0–50%): ", 0, MAX_VIP_DISCOUNT);
        guest = std::make_unique<VipGuest>(first, last, birth, contacts, gender, passport, disc);
    } else if (gType == 3) {
        std::string comp = readRequiredText("Организация: ", "Организация", 2);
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
              << "1. Обычный гость\n2. VIP-гость\n3. Корпоративный гость\n0. Отмена\n";
    int gType = readInt("Категория (0–3): ", 0, 3);
    if (gType == 0) {
        return;
    }
    auto guest = buildGuestByType(gType);
    int assignedId = guest->getId().getValue();
    std::string fullName = guest->getFullName();
    hotel.getGuestManager().addGuest(std::move(guest));
    std::cout << ">> [УСПЕХ] Гость " << fullName << " зарегистрирован (ID-" << assignedId << ").\n";
}

void handleGuestsMenu(Hotel& hotel) {
    hotel.getGuestManager().printAllGuests();
    if (hotel.getGuestManager().getGuestCount() == 0) {
        return;
    }
    std::cout << "1. Начислить бонусные баллы гостю\n2. Повысить скидку VIP-гостю\n0. Назад в меню\n";
    int action = readInt("Действие (0–2): ", 0, 2);
    if (action == 0) {
        return;
    }
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    if (action == 1) {
        int pts = readInt("Сколько баллов начислить (1–10000): ", 1, 10000);
        guest->addLoyaltyPoints(pts);
        std::cout << ">> [УСПЕХ] Гостю " << guest->getFullName()
                  << " начислено " << pts << " баллов (всего: " << guest->getLoyaltyPoints() << ").\n";
        return;
    }
    if (auto* vip = dynamic_cast<VipGuest*>(guest)) {
        int delta = readInt("На сколько % повысить скидку (1–50): ", 1, MAX_VIP_DISCOUNT);
        vip->upgradeDiscount(delta);
        std::cout << ">> [УСПЕХ] Новая скидка VIP-гостя: " << vip->getDiscountPercent() << "%.\n";
    } else {
        std::cout << ">> [ВНИМАНИЕ] Выбранный гость не является VIP-гостем.\n";
    }
}

void handleAddRoom(Hotel& hotel) {
    std::cout << "\n--- Добавление номера ---\n"
              << "1. Стандарт\n2. Люкс\n3. Сьют\n4. Апартаменты\n0. Отмена\n";
    int rType = readInt("Тип (0–4): ", 0, 4);
    if (rType == 0) {
        return;
    }
    int num = readUniqueRoomNumber(hotel);
    int cap = readInt("Вместимость (1–20 чел.): ", 1, MAX_ROOM_CAPACITY);
    Currency curr = chooseCurrency();
    Money basePrice(readDouble("Базовая цена за сутки: ", 1.0, "Цена должна быть больше 0."), curr);

    if (rType == 1) {
        hotel.getRoomManager().addRoom(
            new StandardRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть балкон? (д/н): ")));
    } else if (rType == 2) {
        hotel.getRoomManager().addRoom(
            new LuxRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть джакузи? (д/н): ")));
    } else if (rType == 3) {
        hotel.getRoomManager().addRoom(
            new SuiteRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть терраса/бассейн? (д/н): ")));
    } else {
        int rooms = readInt("Количество комнат в апартаментах (1–20): ", 1, MAX_ROOM_CAPACITY);
        hotel.getRoomManager().addRoom(new Apartment(num, cap, RoomStatus::Available, basePrice, rooms));
    }
    std::cout << ">> [УСПЕХ] Номер №" << num << " добавлен.\n";
}

RoomStatus chooseRoomStatus() {
    std::cout << "Новый статус:\n1. Свободен\n2. Занят\n3. На уборке\n4. На ремонте\n";
    int st = readInt("Статус (1–4): ", 1, 4);
    if (st == 1) return RoomStatus::Available;
    if (st == 2) return RoomStatus::Occupied;
    if (st == 3) return RoomStatus::Cleaning;
    return RoomStatus::Maintenance;
}

void handleRoomsMenu(Hotel& hotel) {
    hotel.getRoomManager().printAllRooms();
    if (hotel.getRoomManager().getRoomCount() == 0) {
        return;
    }
    std::cout << "1. Показать только свободные номера\n2. Изменить статус номера\n0. Назад в меню\n";
    int action = readInt("Действие (0–2): ", 0, 2);
    if (action == 1) {
        hotel.getRoomManager().printAvailableRooms();
    } else if (action == 2) {
        Room* room = selectRoomByNumberWithRetry(hotel, "Введите номер комнаты");
        if (room != nullptr) {
            room->setStatus(chooseRoomStatus());
            std::cout << ">> [УСПЕХ] Статус номера №" << room->getRoomNumber() << " обновлён.\n";
        }
    }
}

Money applyReservationTariffAndDiscounts(const Money& baseTotal, Guest* guest) {
    std::cout << "Сезонный тариф:\n1. Стандартный (x1.0)\n2. Летний (x1.25)\n3. Зимний (x1.15)\n";
    int tChoice = readInt("Выберите тариф (1–3): ", 1, 3);
    Money total = baseTotal;
    if (tChoice == 2) {
        total = Tariff("Летний", Season::Summer, SUMMER_TARIFF).apply(total);
    } else if (tChoice == 3) {
        total = Tariff("Зимний", Season::Winter, WINTER_TARIFF).apply(total);
    }
    if (auto* vip = dynamic_cast<VipGuest*>(guest)) {
        total = vip->applyDiscount(total);
    } else if (auto* corp = dynamic_cast<CorporateGuest*>(guest)) {
        total = total.applyDiscountPercent(corp->calculateCorporateDiscount());
    }
    return total;
}

Date inputCheckOutDateAfter(const Date& startDate) {
    while (true) {
        Date endDate = inputDate("Дата выселения");
        if (startDate < endDate) {
            return endDate;
        }
        std::cout << ">> [Ошибка] Дата выселения (" << endDate.toString()
                  << ") должна быть строго позже даты заселения (" << startDate.toString() << ").\n";
    }
}

void handleMakeReservation(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] Сначала зарегистрируйте хотя бы одного гостя (пункт 1).\n";
        return;
    }
    hotel.getRoomManager().printAvailableRooms();
    Room* room = selectRoomByNumberWithRetry(hotel, "Введите номер свободной комнаты");
    if (room == nullptr) {
        return;
    }
    if (!room->isAvailable()) {
        std::cout << ">> [Ошибка] Номер №" << room->getRoomNumber()
                  << " сейчас недоступен для заселения (сначала освободите его в пункте 4).\n";
        return;
    }
    hotel.getGuestManager().printAllGuests();
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    Date startDate = inputDate("Дата заселения");
    Date endDate = inputCheckOutDateAfter(startDate);
    int nights = startDate.daysBetween(endDate);
    Money total = applyReservationTariffAndDiscounts(room->calculatePrice().multiply(nights), guest);
    hotel.getBookingManager().makeReservation(guest->getId(), room->getId(), startDate, endDate, total);
    room->occupy();
    std::cout << ">> [УСПЕХ] Бронь подтверждена для " << guest->getFullName()
              << " (" << nights << " ноч., итого: " << total.toString() << ").\n";
}

Reservation* selectReservationWithRetry(Hotel& hotel) {
    while (true) {
        int rawId = readInt("Введите числовой ID бронирования (или 0 для отмены): ", 0);
        if (rawId == 0) {
            return nullptr;
        }
        try {
            return hotel.getBookingManager().findReservationById(Id(rawId));
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Бронирование с ID-" << rawId << " не найдено.\n";
        }
    }
}

void handleBookingsMenu(Hotel& hotel) {
    hotel.getBookingManager().printAllReservations();
    if (hotel.getBookingManager().getReservationCount() == 0) {
        return;
    }
    std::cout << "1. Завершить проживание (выселить и освободить номер)\n2. Отменить бронь\n0. Назад в меню\n";
    int action = readInt("Действие (0–2): ", 0, 2);
    if (action == 0) {
        return;
    }
    Reservation* res = selectReservationWithRetry(hotel);
    if (res == nullptr) {
        return;
    }
    if (action == 1) {
        res->setStatus(BookingStatus::Completed);
        hotel.getRoomManager().findRoomById(res->getRoomId())->release();
        std::cout << ">> [УСПЕХ] Проживание завершено, номер освобождён.\n";
    } else {
        hotel.getBookingManager().cancelReservation(res->getId());
        hotel.getRoomManager().findRoomById(res->getRoomId())->release();
        std::cout << ">> [УСПЕХ] Бронь отменена, номер снова свободен.\n";
    }
}

std::unique_ptr<Service> buildServiceByType(int sType) {
    if (sType == 1) {
        int hours = readInt("Часов спа (1–50): ", 1, MAX_SERVICE_QTY);
        return std::make_unique<SpaService>("Спа-комплекс", Money(SPA_PRICE, Currency::RUB), hours);
    }
    if (sType == 2) {
        return std::make_unique<FoodService>(
            "Ресторанный сет", Money(FOOD_PRICE, Currency::RUB), askYesNo("Доставка в номер? (д/н): "));
    }
    if (sType == 3) {
        int cnt = readInt("Количество комнат (1–50): ", 1, MAX_SERVICE_QTY);
        return std::make_unique<CleaningService>("Уборка", Money(CLEANING_PRICE, Currency::RUB), cnt);
    }
    if (sType == 4) {
        int items = readInt("Количество вещей (1–50): ", 1, MAX_SERVICE_QTY);
        return std::make_unique<LaundryService>("Прачечная", Money(LAUNDRY_PRICE, Currency::RUB), items);
    }
    if (sType == 5) {
        int people = readInt("Участников (1–50): ", 1, MAX_SERVICE_QTY);
        return std::make_unique<ExcursionService>("Экскурсия", Money(EXCURSION_PRICE, Currency::RUB), people);
    }
    int km = readInt("Расстояние в км (1–9999): ", 1, MAX_ROOM_NUMBER);
    return std::make_unique<TransferService>("Трансфер", Money(TRANSFER_PRICE, Currency::RUB), km);
}

void createServiceOrder(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] В базе нет гостей для оформления заказа.\n";
        return;
    }
    std::cout << "\n--- Каталог услуг ---\n"
              << "1. Спа-комплекс\n2. Еда\n3. Уборка\n4. Прачечная\n5. Экскурсия\n6. Трансфер\n0. Отмена\n";
    int sType = readInt("Выберите услугу (0–6): ", 0, 6);
    if (sType == 0) {
        return;
    }
    std::unique_ptr<Service> service = buildServiceByType(sType);
    hotel.getGuestManager().printAllGuests();
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    Money cost = service->calculateCost();
    hotel.getServiceManager().addOrder(ServiceOrder(guest->getId(), service->getId(), 1, cost));
    std::cout << ">> [УСПЕХ] Услуга «" << service->getName()
              << "» оформлена (" << cost.toString() << ").\n";
}

void completeServiceOrder(Hotel& hotel) {
    while (true) {
        int rawId = readInt("Введите числовой ID заказа (или 0 для отмены): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            hotel.getServiceManager().completeOrder(Id(rawId));
            std::cout << ">> [УСПЕХ] Заказ ID-" << rawId << " отмечен выполненным.\n";
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Заказ с ID-" << rawId << " не найден.\n";
        }
    }
}

void handleServicesMenu(Hotel& hotel) {
    std::cout << "\n--- Услуги отеля ---\n1. Заказать услугу\n2. Журнал заказов\n3. Отметить выполненной\n0. Назад\n";
    int action = readInt("Действие (0–3): ", 0, 3);
    if (action == 1) {
        createServiceOrder(hotel);
    } else if (action == 2) {
        hotel.getServiceManager().printAllOrders();
    } else if (action == 3) {
        hotel.getServiceManager().printAllOrders();
        if (hotel.getServiceManager().getOrderCount() > 0) {
            completeServiceOrder(hotel);
        }
    }
}

void makePaymentFlow(Hotel& hotel) {
    std::cout << "\n--- Оплата счёта ---\n1. Наличные\n2. Карта\n3. Онлайн\n0. Отмена\n";
    int pType = readInt("Способ оплаты (0–3): ", 0, 3);
    if (pType == 0) {
        return;
    }
    Money total(readDouble("Сумма к оплате (RUB): ", 1.0, "Сумма оплаты должна быть не меньше 1.00."), Currency::RUB);
    Date today(TODAY_DAY, TODAY_MONTH, TODAY_YEAR);
    Payment* payment = nullptr;
    if (pType == 1) {
        std::string err = "Внесённая сумма меньше суммы к оплате (" + total.toString() + ").";
        Money tendered(readDouble("Внесено наличными (RUB): ", total.getAmount(), err), Currency::RUB);
        Money change(tendered.getAmount() - total.getAmount(), Currency::RUB);
        payment = new CashPayment(total, today, change);
    } else if (pType == 2) {
        payment = new CardPayment(total, today, readCardNumber("16 цифр карты: "));
    } else {
        payment = new OnlinePayment(total, today, readEmail("Email для чека: "));
    }
    bool ok = payment->processPayment();
    std::string payId = payment->getId().toString();
    hotel.getPaymentManager().addPayment(payment);
    std::cout << (ok ? ">> [УСПЕХ] Платёж проведён" : ">> [ОТКЛОНЕНО] Платёж отклонён")
              << " [" << payId << ", сумма: " << total.toString() << "]\n";
}

void refundPaymentFlow(Hotel& hotel) {
    hotel.getPaymentManager().printAllPayments();
    if (hotel.getPaymentManager().getPaymentCount() == 0) {
        return;
    }
    while (true) {
        int rawId = readInt("Введите числовой ID платежа для возврата (или 0 для отмены): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            hotel.getPaymentManager().findPaymentById(Id(rawId))->refund();
            std::cout << ">> [УСПЕХ] По платежу ID-" << rawId << " оформлен возврат.\n";
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Платёж с ID-" << rawId << " не найден.\n";
        }
    }
}

void handlePaymentsMenu(Hotel& hotel) {
    std::cout << "\n--- Финансы и оплата ---\n1. Оплатить счёт\n2. Журнал платежей\n3. Оформить возврат\n0. Назад\n";
    int action = readInt("Действие (0–3): ", 0, 3);
    if (action == 1) {
        makePaymentFlow(hotel);
    } else if (action == 2) {
        hotel.getPaymentManager().printAllPayments();
    } else if (action == 3) {
        refundPaymentFlow(hotel);
    }
}

void hireEmployeeFlow(Hotel& hotel) {
    std::cout << "\n--- Наём сотрудника ---\n"
              << "1. Администратор\n2. Горничная\n3. Повар\n4. Охранник\n0. Отмена\n";
    int eType = readInt("Должность (0–4): ", 0, 4);
    if (eType == 0) {
        return;
    }
    std::string first = readPersonName("Имя: ", "Имя");
    std::string last = readPersonName("Фамилия: ", "Фамилия");
    Date birth = inputDate("Дата рождения", true);
    Gender gender = chooseGender();
    std::string phone = readPhone("Телефон: ");
    std::string email = readEmail("Email: ");
    ContactInfo ci(phone, email);
    double salary = readDouble("Оклад (RUB): ", MIN_SALARY, "Минимальный оклад — 10000 RUB.");

    if (eType == 1) {
        hotel.getStaffManager().addEmployee(new Administrator(
            first, last, birth, ci, gender, "Администратор", salary, readInt("Номер стойки (1–20): ", 1, 20)));
    } else if (eType == 2) {
        hotel.getStaffManager().addEmployee(
            new Maid(first, last, birth, ci, gender, "Горничная", salary, 0));
    } else if (eType == 3) {
        hotel.getStaffManager().addEmployee(new Chef(
            first, last, birth, ci, gender, "Повар", salary, readRequiredText("Кухня/специализация: ", "Специализация", 2)));
    } else {
        hotel.getStaffManager().addEmployee(new SecurityGuard(
            first, last, birth, ci, gender, "Охранник", salary, askYesNo("Ночная смена? (д/н): ") ? "Night" : "Day"));
    }
    std::cout << ">> [УСПЕХ] Сотрудник " << first << " " << last << " принят в штат.\n";
}

void handleStaffMenu(Hotel& hotel) {
    hotel.getStaffManager().printAllEmployees();
    std::cout << std::fixed << std::setprecision(2)
              << "Фонд оплаты труда (в месяц): " << hotel.getStaffManager().calculateTotalPayroll() << " RUB\n"
              << "1. Нанять нового сотрудника\n0. Назад в меню\n";
    if (readInt("Действие (0–1): ", 0, 1) == 1) {
        hireEmployeeFlow(hotel);
    }
}

void handleReviewsMenu(Hotel& hotel, std::vector<Review>& reviews) {
    std::cout << "\n--- Отзывы гостей (" << reviews.size() << ") ---\n";
    for (const auto& rev : reviews) {
        std::cout << "  [" << rev.getId().toString() << "] Гость: " << rev.getGuestId().toString()
                  << " | Оценка: " << rev.getRating().toString()
                  << " | " << rev.getComment().getAuthor()
                  << ": «" << rev.getComment().getText() << "» ("
                  << rev.getReviewDate().toString() << ")\n";
    }
    std::cout << "1. Оставить новый отзыв\n0. Назад в меню\n";
    if (readInt("Действие (0–1): ", 0, 1) != 1 || hotel.getGuestManager().getGuestCount() == 0) {
        return;
    }
    hotel.getGuestManager().printAllGuests();
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    int score = readInt("Оценка (1–5): ", 1, MAX_RATING);
    std::string text = readRequiredText("Текст отзыва: ", "Текст отзыва", 3);
    reviews.emplace_back(guest->getId(), Rating(score), Comment(text, guest->getFullName()),
                         Date(TODAY_DAY, TODAY_MONTH, TODAY_YEAR));
    std::cout << ">> [УСПЕХ] Отзыв сохранён. Спасибо!\n";
}

void handleSummaryReport(Hotel& hotel) {
    std::cout << "\nОтель: " << hotel.getHotelName()
              << " (" << hotel.getStarRating() << "★)\n";
    hotel.getReportManager().printSummaryReport(
        hotel.getGuestManager(), hotel.getRoomManager(),
        hotel.getBookingManager(), hotel.getPaymentManager());
    std::cout << "  Сотрудников в штате:   " << hotel.getStaffManager().getEmployeeCount() << "\n";
    std::cout << "  Заказов доп. услуг:    " << hotel.getServiceManager().getOrderCount() << "\n";
    std::cout << "==========================================================\n";
    hotel.getReportManager().printFreeRoomsReport(hotel.getRoomManager());
}

void dispatchMenuAction(Hotel& hotel, std::vector<Review>& reviews, int choice) {
    switch (choice) {
    case 1: handleRegisterGuest(hotel); break;
    case 2: handleGuestsMenu(hotel); break;
    case 3: handleAddRoom(hotel); break;
    case 4: handleRoomsMenu(hotel); break;
    case 5: handleMakeReservation(hotel); break;
    case 6: handleBookingsMenu(hotel); break;
    case 7: handleServicesMenu(hotel); break;
    case 8: handlePaymentsMenu(hotel); break;
    case 9: handleStaffMenu(hotel); break;
    case 10: handleReviewsMenu(hotel, reviews); break;
    case 11: handleSummaryReport(hotel); break;
    case 0: std::cout << "Работа системы гостиницы завершена. До свидания!\n"; break;
    default: std::cout << ">> [Ошибка] Пункта " << choice << " нет в меню. Введите от 0 до 11.\n"; break;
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

    std::vector<Review> reviews;
    seedDemoData(hotel, reviews);

    int choice = -1;
    while (choice != 0) {
        printMainMenu();
        std::string line;
        if (!readRawLine("Выберите действие (0–11): ", line)) {
            break;
        }
        if (!parseStrictInt(line, choice)) {
            std::cout << ">> [Ошибка] Введите номер пункта меню (целое число от 0 до 11).\n";
            choice = -1;
            continue;
        }
        try {
            dispatchMenuAction(hotel, reviews, choice);
        } catch (const HotelException& e) {
            std::cout << ">> [ОШИБКА БИЗНЕС-ЛОГИКИ] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << ">> [СИСТЕМНАЯ ОШИБКА] " << e.what() << "\n";
        }
    }
    return 0;
}
