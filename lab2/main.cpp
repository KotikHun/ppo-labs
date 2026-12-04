#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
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
#include "Invoice.h"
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
constexpr int MIN_LOYALTY_BONUS = 10;
constexpr double LOYALTY_STEP = 100.0;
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
constexpr double MANAGER_SALARY = 95000.0;
constexpr double MIN_SALARY = 10000.0;

struct CancelInput {};

struct AppState {
    std::vector<Review> reviews;
    std::vector<Invoice> invoices;
    std::map<int, std::string> orderNames;
    std::set<int> paidOrderIds;
};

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

bool isCancelText(const std::string& text) {
    return text == "0" || text == "отмена" || text == "ОТМЕНА" || text == "cancel";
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
        if (isCancelText(line)) {
            throw CancelInput{};
        }
        if (utf8Length(line) >= minLen) {
            return line;
        }
        std::cout << ">> [Ошибка] Поле «" << label << "» должно содержать минимум "
                  << minLen << " симв. (или 0 для отмены).\n";
    }
    return "";
}

std::string readOptionalText(const std::string& prompt, const std::string& fallback = "") {
    std::string line;
    if (!readRawLine(prompt, line) || line.empty()) {
        return fallback;
    }
    if (line == "отмена" || line == "ОТМЕНА") {
        throw CancelInput{};
    }
    return line;
}

bool containsDigit(const std::string& text) {
    return std::any_of(text.begin(), text.end(), [](unsigned char c) { return std::isdigit(c) != 0; });
}

std::string readPersonName(const std::string& prompt, const std::string& label) {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (isCancelText(line)) {
            throw CancelInput{};
        }
        if (utf8Length(line) < 2) {
            std::cout << ">> [Ошибка] Поле «" << label << "» слишком короткое (минимум 2 буквы, 0 — отмена).\n";
            continue;
        }
        if (containsDigit(line)) {
            std::cout << ">> [Ошибка] Поле «" << label << "» не должно содержать цифры (0 — отмена).\n";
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
            reason = "Телефон содержит недопустимые символы. Разрешены цифры, +, -, (, ) и пробел.";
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
        if (isCancelText(line)) {
            throw CancelInput{};
        }
        std::string reason;
        if (isValidPhoneInput(line, reason)) {
            return line;
        }
        std::cout << ">> [Ошибка] " << reason << " (0 — отмена)\n";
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
        reason = "В email должен быть символ '@' и имя пользователя до него (user@mail.ru).";
        return false;
    }
    size_t dot = email.find('.', at + 1);
    if (dot == std::string::npos || dot <= at + 1 || dot + 2 >= email.size()) {
        reason = "После '@' должен быть домен с точкой и зоной минимум из 2 букв (mail.ru).";
        return false;
    }
    return true;
}

std::string readEmail(const std::string& prompt) {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (isCancelText(line)) {
            throw CancelInput{};
        }
        std::string reason;
        if (isValidEmailInput(line, reason)) {
            return line;
        }
        std::cout << ">> [Ошибка] " << reason << " (0 — отмена)\n";
    }
    return "";
}

std::string readCardNumber(const std::string& prompt) {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (isCancelText(line)) {
            throw CancelInput{};
        }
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
                  << "(например: 4111 2222 3333 4444; 0 — отмена).\n";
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
        if (line == "отмена" || line == "ОТМЕНА") {
            throw CancelInput{};
        }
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

double readDouble(const std::string& prompt, double minVal = 0.0,
                  double maxVal = 1e9, const std::string& minErr = "") {
    std::string line;
    while (readRawLine(prompt, line)) {
        if (isCancelText(line)) {
            throw CancelInput{};
        }
        for (char& c : line) {
            if (c == ',') {
                c = '.';
            }
        }
        std::stringstream ss(line);
        double val = 0.0;
        if (!(ss >> val) || !(ss >> std::ws).eof()) {
            std::cout << ">> [Ошибка] Введите корректное число (например: 1500 или 1500.50; 0 — отмена).\n";
            continue;
        }
        if (val < minVal) {
            std::cout << ">> [Ошибка] "
                      << (minErr.empty() ? "Число меньше допустимого минимума." : minErr) << "\n";
            continue;
        }
        if (val > maxVal) {
            std::cout << ">> [Ошибка] Введённая сумма превышает максимум (" << maxVal << ").\n";
            continue;
        }
        return val;
    }
    return minVal;
}

Date inputDate(const std::string& prompt, bool disallowFuture = false, bool disallowPast = false) {
    Date today(TODAY_DAY, TODAY_MONTH, TODAY_YEAR);
    std::string raw;
    while (readRawLine(prompt + " (ДД.ММ.ГГГГ, 0 — отмена): ", raw)) {
        if (isCancelText(raw)) {
            throw CancelInput{};
        }
        for (char& c : raw) {
            if (c == '.' || c == '/' || c == '-') {
                c = ' ';
            }
        }
        std::stringstream ss(raw);
        int d = 0, m = 0, y = 0;
        if (!(ss >> d >> m >> y) || !(ss >> std::ws).eof()) {
            std::cout << ">> [Ошибка] Неверный формат. Введите 3 числа: день, месяц и год (15.05.2026).\n";
            continue;
        }
        Date dt(d, m, y);
        if (!dt.isValid()) {
            std::cout << ">> [Ошибка] Такой календарной даты не существует (день, месяц 1–12, год >= 1900).\n";
            continue;
        }
        if (disallowFuture && dt > today) {
            std::cout << ">> [Ошибка] Дата рождения не может быть в будущем (> " << today.toString() << ").\n";
            continue;
        }
        if (disallowPast && dt < today) {
            std::cout << ">> [Ошибка] Нельзя указать прошедшую дату (< " << today.toString() << ").\n";
            continue;
        }
        return dt;
    }
    return Date();
}

const char* currencyStr(Currency curr) {
    if (curr == Currency::USD) return "USD";
    if (curr == Currency::EUR) return "EUR";
    return "RUB";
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
        if (line == "0" || line == "отмена" || line == "ОТМЕНА") {
            throw CancelInput{};
        }
        if (line.empty()) {
            return "ru";
        }
        std::string low = line;
        std::transform(low.begin(), low.end(), low.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (low == "ru" || low == "en") {
            return low;
        }
        std::cout << ">> [Ошибка] Укажите 'ru' или 'en' (или Enter для 'ru').\n";
    }
    return "ru";
}

bool askYesNo(const std::string& prompt) {
    std::string ans;
    while (readRawLine(prompt, ans)) {
        if (ans == "отмена" || ans == "ОТМЕНА") {
            throw CancelInput{};
        }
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

void seedDemoData(Hotel& hotel, AppState& state) {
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

    auto* admin = new Administrator(
        "Ольга", "Соколова", Date(14, 3, 1994),
        ContactInfo("+375291010101", "admin@grandroyal.by"), Gender::Female,
        "Администратор", ADMIN_SALARY, 1);
    admin->setDepartment("Ресепшн");
    hotel.getStaffManager().addEmployee(admin);

    auto* maid = new Maid(
        "Мария", "Петрова", Date(20, 8, 1988),
        ContactInfo("+375292020202", "maid@grandroyal.by"), Gender::Female,
        "Горничная", MAID_SALARY, 4);
    maid->setDepartment("Хозяйственная служба");
    hotel.getStaffManager().addEmployee(maid);

    auto* chef = new Chef(
        "Дмитрий", "Волков", Date(5, 11, 1985),
        ContactInfo("+375293030303", "chef@grandroyal.by"), Gender::Male,
        "Шеф-повар", CHEF_SALARY, "Европейская кухня");
    chef->setDepartment("Ресторан");
    hotel.getStaffManager().addEmployee(chef);

    hotel.getStaffManager().addEmployee(new Manager(
        "Сергей", "Морозов", Date(18, 7, 1982),
        ContactInfo("+375294040404", "manager@grandroyal.by"), Gender::Male,
        "Руководитель смены", MANAGER_SALARY, "MGR-100", "Управление"));

    state.reviews.emplace_back(
        g1Id, Rating(MAX_RATING),
        Comment("Отличный сервис, чистый номер и вежливый персонал!", "Александр Пушкин"),
        Date(1, TODAY_MONTH, TODAY_YEAR));
}

void printMainMenu() {
    std::cout << "\n==========================================================\n";
    std::cout << "         СИСТЕМА УПРАВЛЕНИЯ ГОСТИНИЦЕЙ (версия 3.1.0)     \n";
    std::cout << "==========================================================\n";
    std::cout << " [1]  Регистрация гостя (Обычный / VIP / Корпоративный)\n";
    std::cout << " [2]  Гости (список / баллы / VIP-скидка / удаление)\n";
    std::cout << " [3]  Добавить номер в фонд\n";
    std::cout << " [4]  Номерной фонд (все / свободные / сменить статус)\n";
    std::cout << " [5]  Оформление бронирования номера\n";
    std::cout << " [6]  Бронирования (журнал / выселение / отмена)\n";
    std::cout << " [7]  Услуги (заказ / журнал / выполнение / отмена)\n";
    std::cout << " [8]  Финансы и оплата (оплата броней, услуг / возврат)\n";
    std::cout << " [9]  Персонал отеля (список / уборка / наём / увольнение)\n";
    std::cout << " [10] Отзывы гостей (просмотр / добавить отзыв)\n";
    std::cout << " [11] Сводный отчёт отеля\n";
    std::cout << " [0]  Выход\n";
    std::cout << "==========================================================\n";
}

Guest* selectGuestWithRetry(Hotel& hotel, const std::string& prompt) {
    while (true) {
        int rawId = readInt(prompt + " (0 — отмена): ", 0);
        if (rawId == 0) {
            return nullptr;
        }
        try {
            return hotel.getGuestManager().findGuestById(Id(rawId));
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Гость с ID-" << rawId << " не найден.\n";
        }
    }
}

Room* selectRoomByNumberWithRetry(Hotel& hotel, const std::string& prompt) {
    while (true) {
        int num = readInt(prompt + " (0 — отмена): ", 0, MAX_ROOM_NUMBER);
        if (num == 0) {
            return nullptr;
        }
        try {
            return hotel.getRoomManager().findRoomByNumber(num);
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Номер №" << num << " не найден.\n";
        }
    }
}

int readUniqueRoomNumber(Hotel& hotel) {
    while (true) {
        int num = readInt("Номер комнаты (1–9999, 0 — отмена): ", 0, MAX_ROOM_NUMBER);
        if (num == 0) {
            throw CancelInput{};
        }
        try {
            hotel.getRoomManager().findRoomByNumber(num);
            std::cout << ">> [Ошибка] Комната №" << num << " уже есть! Введите другой номер.\n";
        } catch (const HotelException&) {
            return num;
        }
    }
}

bool guestHasActiveBooking(Hotel& hotel, const Id& guestId) {
    for (const auto& res : hotel.getBookingManager().getReservations()) {
        if (res.getGuestId() == guestId && res.isActive()) {
            return true;
        }
    }
    return false;
}

std::string resolveGuestName(Hotel& hotel, const Id& guestId) {
    try {
        return hotel.getGuestManager().findGuestById(guestId)->getFullName();
    } catch (const HotelException&) {
        return guestId.toString();
    }
}

std::unique_ptr<Guest> buildGuestByType(int gType) {
    std::string first = readPersonName("Имя: ", "Имя");
    std::string last = readPersonName("Фамилия: ", "Фамилия");
    Date birth = inputDate("Дата рождения", true, false);
    Gender gender = chooseGender();
    std::string passport = readRequiredText("Номер паспорта: ", "Номер паспорта", 4);
    std::string phone = readPhone("Телефон (+375291234567): ");
    std::string email = readEmail("Email (user@mail.ru): ");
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

void handleGuestPointsAndRemoval(Hotel& hotel, Guest* guest, int action) {
    if (action == 1) {
        int pts = readInt("Сколько баллов начислить (1–10000): ", 1, 10000);
        guest->addLoyaltyPoints(pts);
        std::cout << ">> [УСПЕХ] Начислено " << pts << " б. (баланс: " << guest->getLoyaltyPoints() << ").\n";
    } else if (action == 2) {
        if (guest->getLoyaltyPoints() == 0) {
            std::cout << ">> [ВНИМАНИЕ] У гостя 0 бонусных баллов.\n";
            return;
        }
        int pts = readInt("Сколько списать (1–" + std::to_string(guest->getLoyaltyPoints()) + "): ",
                          1, guest->getLoyaltyPoints());
        if (guest->redeemLoyaltyPoints(pts)) {
            std::cout << ">> [УСПЕХ] Списано " << pts << " б. (остаток: " << guest->getLoyaltyPoints() << ").\n";
        }
    } else if (action == 3) {
        if (auto* vip = dynamic_cast<VipGuest*>(guest)) {
            int delta = readInt("На сколько % повысить скидку (1–50): ", 1, MAX_VIP_DISCOUNT);
            vip->upgradeDiscount(delta);
            std::cout << ">> [УСПЕХ] Новая VIP-скидка: " << vip->getDiscountPercent() << "%.\n";
        } else {
            std::cout << ">> [ВНИМАНИЕ] Выбранный гость не является VIP-гостем.\n";
        }
    } else if (guestHasActiveBooking(hotel, guest->getId())) {
        std::cout << ">> [Ошибка] Нельзя удалить гостя с активным бронированием.\n";
    } else {
        std::string name = guest->getFullName();
        hotel.getGuestManager().removeGuest(guest->getId());
        std::cout << ">> [УСПЕХ] Гость " << name << " удалён из базы.\n";
    }
}

void handleGuestsMenu(Hotel& hotel) {
    hotel.getGuestManager().printAllGuests();
    if (hotel.getGuestManager().getGuestCount() == 0) {
        return;
    }
    std::cout << "1. Начислить баллы\n2. Списать баллы\n3. Повысить VIP-скидку\n"
              << "4. Удалить гостя\n0. Назад в меню\n";
    int action = readInt("Действие (0–4): ", 0, 4);
    if (action == 0) {
        return;
    }
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest != nullptr) {
        handleGuestPointsAndRemoval(hotel, guest, action);
    }
}

void handleAddRoom(Hotel& hotel) {
    std::cout << "\n--- Добавление номера ---\n"
              << "1. Стандарт (x1.0)\n2. Люкс (x1.5)\n3. Сьют (x3.0)\n4. Апартаменты (x2.0)\n0. Отмена\n";
    int rType = readInt("Тип (0–4): ", 0, 4);
    if (rType == 0) {
        return;
    }
    int num = readUniqueRoomNumber(hotel);
    int cap = readInt("Вместимость (1–20 чел.): ", 1, MAX_ROOM_CAPACITY);
    Currency curr = chooseCurrency();
    Money basePrice(readDouble("Базовая цена за сутки: ", 1.0, 1e9, "Цена должна быть больше 0."), curr);

    Room* created = nullptr;
    if (rType == 1) {
        created = new StandardRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть балкон? (д/н): "));
    } else if (rType == 2) {
        created = new LuxRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть джакузи? (д/н): "));
    } else if (rType == 3) {
        created = new SuiteRoom(num, cap, RoomStatus::Available, basePrice, askYesNo("Есть терраса/бассейн? (д/н): "));
    } else {
        int rooms = readInt("Количество комнат (1–20): ", 1, MAX_ROOM_CAPACITY);
        created = new Apartment(num, cap, RoomStatus::Available, basePrice, rooms);
    }
    Money finalNight = created->calculatePrice();
    hotel.getRoomManager().addRoom(created);
    std::cout << ">> [УСПЕХ] Номер №" << num << " добавлен (итого за сутки с учётом класса: "
              << finalNight.toString() << ").\n";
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
        return;
    }
    if (action == 2) {
        Room* room = selectRoomByNumberWithRetry(hotel, "Введите номер комнаты");
        if (room == nullptr) {
            return;
        }
        RoomStatus nextStatus = chooseRoomStatus();
        if (nextStatus == RoomStatus::Available
            && hotel.getBookingManager().hasActiveReservationForRoom(room->getId())) {
            std::cout << ">> [Ошибка] На номере №" << room->getRoomNumber()
                      << " есть активная бронь. Завершите или отмените её в пункте [6].\n";
            return;
        }
        room->setStatus(nextStatus);
        std::cout << ">> [УСПЕХ] Статус номера №" << room->getRoomNumber() << " обновлён.\n";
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
        Date endDate = inputDate("Дата выселения", false, true);
        if (startDate < endDate) {
            return endDate;
        }
        std::cout << ">> [Ошибка] Дата выселения (" << endDate.toString()
                  << ") должна быть позже даты заселения (" << startDate.toString() << ").\n";
    }
}

Room* selectBookableRoom(Hotel& hotel) {
    while (true) {
        Room* room = selectRoomByNumberWithRetry(hotel, "Введите номер комнаты");
        if (room == nullptr) {
            return nullptr;
        }
        if (room->getStatus() == RoomStatus::Cleaning || room->getStatus() == RoomStatus::Maintenance) {
            std::cout << ">> [Ошибка] Номер №" << room->getRoomNumber()
                      << " на уборке или ремонте. Выберите другой или смените статус в пункте [4].\n";
            continue;
        }
        return room;
    }
}

int readGuestCountForRoom(const Room& room) {
    while (true) {
        int cnt = readInt("Количество гостей (1–" + std::to_string(room.getCapacity()) + "): ", 1, MAX_ROOM_CAPACITY);
        if (room.canAccommodate(cnt)) {
            return cnt;
        }
        std::cout << ">> [Ошибка] Номер №" << room.getRoomNumber()
                  << " вмещает максимум " << room.getCapacity() << " чел.\n";
    }
}

void handleMakeReservation(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] Сначала зарегистрируйте хотя бы одного гостя (пункт 1).\n";
        return;
    }
    hotel.getRoomManager().printAllRooms();
    Room* room = selectBookableRoom(hotel);
    if (room == nullptr) {
        return;
    }
    int guestCount = readGuestCountForRoom(*room);
    hotel.getGuestManager().printAllGuests();
    Guest* guest = selectGuestWithRetry(hotel, "Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    while (true) {
        Date startDate = inputDate("Дата заселения", false, true);
        Date endDate = inputCheckOutDateAfter(startDate);
        int nights = startDate.daysBetween(endDate);
        Money total = applyReservationTariffAndDiscounts(room->calculatePrice().multiply(nights), guest);
        try {
            hotel.getBookingManager().makeReservation(guest->getId(), room->getId(), startDate, endDate, total);
            const auto& list = hotel.getBookingManager().getReservations();
            Reservation* created = hotel.getBookingManager().findReservationById(list.back().getId());
            created->setGuestCount(guestCount);
            room->occupy();
            std::cout << ">> [УСПЕХ] Бронь " << created->getId().toString() << " создана для "
                      << guest->getFullName() << " (" << nights << " ноч., к оплате: "
                      << total.toString() << ", статус: Ожидает оплаты в пункте [8]).\n";
            return;
        } catch (const RoomAlreadyBookedException&) {
            std::cout << ">> [Ошибка] Номер №" << room->getRoomNumber()
                      << " уже занят на выбранные даты. Укажите другие даты (или 0 для отмены).\n";
        }
    }
}

Reservation* selectActiveReservationWithRetry(Hotel& hotel) {
    while (true) {
        int rawId = readInt("Введите числовой ID активной брони (0 — отмена): ", 0);
        if (rawId == 0) {
            return nullptr;
        }
        try {
            Reservation* res = hotel.getBookingManager().findReservationById(Id(rawId));
            if (!res->isActive()) {
                std::cout << ">> [Ошибка] Бронь ID-" << rawId
                          << " уже закрыта (Завершена или Отменена). Выберите активную.\n";
                continue;
            }
            return res;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Бронирование с ID-" << rawId << " не найдено.\n";
        }
    }
}

void releaseRoomIfNoActiveBookings(Hotel& hotel, const Id& roomId) {
    if (!hotel.getBookingManager().hasActiveReservationForRoom(roomId)) {
        hotel.getRoomManager().findRoomById(roomId)->release();
    }
}

void handleBookingsMenu(Hotel& hotel) {
    hotel.getBookingManager().printAllReservations();
    if (hotel.getBookingManager().getActiveReservationCount() == 0) {
        std::cout << "Активных бронирований сейчас нет.\n";
        return;
    }
    std::cout << "1. Завершить проживание (выселить и освободить номер)\n2. Отменить бронь\n0. Назад в меню\n";
    int action = readInt("Действие (0–2): ", 0, 2);
    if (action == 0) {
        return;
    }
    Reservation* res = selectActiveReservationWithRetry(hotel);
    if (res == nullptr) {
        return;
    }
    if (action == 1) {
        if (res->getTotalAmount().isPositive()) {
            std::cout << ">> [ВНИМАНИЕ] По брони остался неоплаченный долг: "
                      << res->getTotalAmount().toString() << ".\n";
            if (!askYesNo("Всё равно завершить проживание? (д/н): ")) {
                return;
            }
        }
        res->setStatus(BookingStatus::Completed);
        try {
            Guest* g = hotel.getGuestManager().findGuestById(res->getGuestId());
            if (auto* reg = dynamic_cast<RegularGuest*>(g)) {
                reg->incrementVisitCount();
            }
        } catch (const HotelException&) {
        }
        releaseRoomIfNoActiveBookings(hotel, res->getRoomId());
        std::cout << ">> [УСПЕХ] Проживание завершено.\n";
    } else {
        hotel.getBookingManager().cancelReservation(res->getId());
        releaseRoomIfNoActiveBookings(hotel, res->getRoomId());
        std::cout << ">> [УСПЕХ] Бронь отменена.\n";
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

void printOrdersWithNames(Hotel& hotel, const AppState& state) {
    const auto& orders = hotel.getServiceManager().getOrders();
    std::cout << "\n--- Заказы услуг (" << orders.size() << ") ---\n";
    if (orders.empty()) {
        std::cout << "  Заказов пока нет.\n--------------------------------\n";
        return;
    }
    for (const auto& ord : orders) {
        auto it = state.orderNames.find(ord.getId().getValue());
        std::string sName = (it != state.orderNames.end()) ? it->second : "Услуга";
        const char* st = ord.getStatus() == ServiceStatus::Completed
                             ? "Выполнена"
                             : (ord.getStatus() == ServiceStatus::Cancelled ? "Отменена" : "Заказана");
        bool paid = state.paidOrderIds.count(ord.getId().getValue()) > 0;
        std::cout << "  [" << ord.getId().toString() << "] " << sName
                  << " | Гость: " << resolveGuestName(hotel, ord.getGuestId())
                  << " | Сумма: " << ord.getTotalCost().toString()
                  << " | Статус: " << st << (paid ? " (Оплачен)" : " (Не оплачен)") << "\n";
    }
    std::cout << "--------------------------------\n";
}

void createServiceOrder(Hotel& hotel, AppState& state) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] В базе нет гостей.\n";
        return;
    }
    std::cout << "\n--- Каталог услуг ---\n"
              << "1. Спа-комплекс (2000 RUB/ч, коэф. x1.5)\n"
              << "2. Еда (900 RUB, доставка в номер x1.2)\n"
              << "3. Уборка (750 RUB/комн.)\n"
              << "4. Прачечная (300 RUB/вещь, >10 шт. скидка 10%)\n"
              << "5. Экскурсия (1500 RUB/чел.)\n"
              << "6. Трансфер (1200 RUB/км)\n0. Отмена\n";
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
    ServiceOrder order(guest->getId(), service->getId(), 1, cost);
    state.orderNames[order.getId().getValue()] = service->getName();
    hotel.getServiceManager().addOrder(order);
    std::cout << ">> [УСПЕХ] Услуга «" << service->getName() << "» (" << order.getId().toString()
              << ") оформлена (" << cost.toString() << "). Оплатить можно в пункте [8].\n";
}

void updateServiceOrderStatus(Hotel& hotel, bool markDone) {
    while (true) {
        int rawId = readInt("Введите числовой ID заказа (0 — отмена): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            ServiceOrder* ord = hotel.getServiceManager().findOrderById(Id(rawId));
            if (ord->getStatus() != ServiceStatus::Ordered) {
                std::cout << ">> [Ошибка] Заказ ID-" << rawId
                          << " уже закрыт (Выполнен или Отменён).\n";
                continue;
            }
            if (markDone) {
                ord->setStatus(ServiceStatus::Completed);
                std::cout << ">> [УСПЕХ] Заказ ID-" << rawId << " отмечен выполненным.\n";
            } else {
                ord->cancelOrder();
                std::cout << ">> [УСПЕХ] Заказ ID-" << rawId << " отменён.\n";
            }
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Заказ с ID-" << rawId << " не найден.\n";
        }
    }
}

void handleServicesMenu(Hotel& hotel, AppState& state) {
    std::cout << "\n--- Услуги отеля ---\n1. Заказать услугу\n2. Журнал заказов\n"
              << "3. Отметить выполненной\n4. Отменить заказ\n0. Назад\n";
    int action = readInt("Действие (0–4): ", 0, 4);
    if (action == 1) {
        createServiceOrder(hotel, state);
    } else if (action == 2) {
        printOrdersWithNames(hotel, state);
    } else if (action == 3 || action == 4) {
        printOrdersWithNames(hotel, state);
        if (hotel.getServiceManager().getOrderCount() > 0) {
            updateServiceOrderStatus(hotel, action == 3);
        }
    }
}

Payment* buildAndProcessPayment(const Money& amount, const std::string& purpose, bool& outOk) {
    std::cout << "\n--- Способ оплаты (" << amount.toString() << ") ---\n"
              << "1. Наличные\n2. Карта\n3. Онлайн\n0. Отмена\n";
    int pType = readInt("Способ (0–3): ", 0, 3);
    if (pType == 0) {
        throw CancelInput{};
    }
    Date today(TODAY_DAY, TODAY_MONTH, TODAY_YEAR);
    Payment* payment = nullptr;
    if (pType == 1) {
        std::string err = "Внесённая сумма меньше суммы к оплате (" + amount.toString() + ").";
        Money tendered(readDouble("Внесено наличными (" + std::string(currencyStr(amount.getCurrency())) + "): ",
                                  amount.getAmount(), 1e9, err),
                       amount.getCurrency());
        Money change(tendered.getAmount() - amount.getAmount(), amount.getCurrency());
        payment = new CashPayment(amount, today, change);
    } else if (pType == 2) {
        payment = new CardPayment(amount, today, readCardNumber("16 цифр карты: "));
    } else {
        payment = new OnlinePayment(amount, today, readEmail("Email для чека: "));
    }
    payment->setTransactionCode(purpose);
    outOk = payment->processPayment();
    return payment;
}

void payReservationFlow(Hotel& hotel, AppState& state) {
    std::vector<Id> unpaidIds;
    std::cout << "\n--- Неоплаченные бронирования ---\n";
    for (const auto& res : hotel.getBookingManager().getReservations()) {
        if (res.isActive() && res.getTotalAmount().isPositive()) {
            unpaidIds.push_back(res.getId());
            std::cout << "  [" << res.getId().toString() << "] Гость: "
                      << resolveGuestName(hotel, res.getGuestId())
                      << " | Даты: " << res.getStartDate().toString() << " - " << res.getEndDate().toString()
                      << " | Остаток к оплате: " << res.getTotalAmount().toString() << "\n";
        }
    }
    if (unpaidIds.empty()) {
        std::cout << ">> [ВНИМАНИЕ] Неоплаченных активных броней нет.\n";
        return;
    }
    Reservation* res = selectActiveReservationWithRetry(hotel);
    if (res == nullptr || !res->getTotalAmount().isPositive()) {
        return;
    }
    Money due = res->getTotalAmount();
    double toPay = readDouble("Сколько оплатить (до " + due.toString() + "): ", 1.0, due.getAmount(),
                              "Сумма должна быть от 1.00.");
    Money payAmt(toPay, due.getCurrency());
    std::string guestName = resolveGuestName(hotel, res->getGuestId());
    bool ok = false;
    Payment* p = buildAndProcessPayment(payAmt, "Бронь " + res->getId().toString() + " (" + guestName + ")", ok);
    hotel.getPaymentManager().addPayment(p);
    if (!ok) {
        std::cout << ">> [ОТКЛОНЕНО] Платёж не прошёл.\n";
        return;
    }
    res->pay(payAmt);
    if (res->getTotalAmount().isZero()) {
        res->confirm();
        Invoice inv(res->getId(), payAmt, Date(TODAY_DAY, TODAY_MONTH, TODAY_YEAR));
        inv.markAsPaid();
        state.invoices.push_back(inv);
        try {
            Guest* g = hotel.getGuestManager().findGuestById(res->getGuestId());
            int bonus = std::max(MIN_LOYALTY_BONUS, static_cast<int>(payAmt.getAmount() / LOYALTY_STEP));
            g->addLoyaltyPoints(bonus);
            std::cout << ">> [УСПЕХ] Бронь " << res->getId().toString() << " полностью оплачена и подтверждена! "
                      << "Начислено баллов: " << bonus << ".\n";
            return;
        } catch (const HotelException&) {
        }
    }
    std::cout << ">> [УСПЕХ] Оплата " << payAmt.toString() << " зачтена. Остаток по брони: "
              << res->getTotalAmount().toString() << ".\n";
}

void payServiceOrderFlow(Hotel& hotel, AppState& state) {
    printOrdersWithNames(hotel, state);
    if (hotel.getServiceManager().getOrderCount() == 0) {
        return;
    }
    while (true) {
        int rawId = readInt("Введите числовой ID заказа для оплаты (0 — отмена): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            ServiceOrder* ord = hotel.getServiceManager().findOrderById(Id(rawId));
            if (ord->getStatus() == ServiceStatus::Cancelled || state.paidOrderIds.count(rawId) > 0) {
                std::cout << ">> [Ошибка] Этот заказ отменён или уже оплачен.\n";
                continue;
            }
            auto it = state.orderNames.find(rawId);
            std::string sName = (it != state.orderNames.end()) ? it->second : "Услуга";
            std::string purpose = "Услуга: " + sName + " (" + ord->getId().toString()
                                + ", " + resolveGuestName(hotel, ord->getGuestId()) + ")";
            bool ok = false;
            Payment* p = buildAndProcessPayment(ord->getTotalCost(), purpose, ok);
            hotel.getPaymentManager().addPayment(p);
            if (ok) {
                state.paidOrderIds.insert(rawId);
                ord->setStatus(ServiceStatus::Completed);
                std::cout << ">> [УСПЕХ] Заказ " << ord->getId().toString() << " оплачен и выполнен.\n";
            } else {
                std::cout << ">> [ОТКЛОНЕНО] Платёж отклонён.\n";
            }
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Заказ с ID-" << rawId << " не найден.\n";
        }
    }
}

void payArbitraryFlow(Hotel& hotel) {
    if (hotel.getGuestManager().getGuestCount() == 0) {
        std::cout << ">> [ВНИМАНИЕ] Сначала зарегистрируйте гостя.\n";
        return;
    }
    hotel.getGuestManager().printAllGuests();
    Guest* guest = selectGuestWithRetry(hotel, "Кто платит? Введите числовой ID гостя");
    if (guest == nullptr) {
        return;
    }
    Currency curr = chooseCurrency();
    Money total(readDouble("Сумма (" + std::string(currencyStr(curr)) + "): ", 1.0, 1e9,
                           "Сумма должна быть не меньше 1.00."),
                curr);
    std::string note = readOptionalText("За что платёж (Enter — Депозит/Прочее): ", "Депозит/Прочее");
    bool ok = false;
    Payment* p = buildAndProcessPayment(total, guest->getFullName() + " — " + note, ok);
    std::string payId = p->getId().toString();
    hotel.getPaymentManager().addPayment(p);
    std::cout << (ok ? ">> [УСПЕХ] Платёж проведён" : ">> [ОТКЛОНЕНО] Платёж отклонён")
              << " [" << payId << ", " << total.toString() << "]\n";
}

void makePaymentFlow(Hotel& hotel, AppState& state) {
    std::cout << "\n--- Что оплачиваем? ---\n"
              << "1. Оплата бронирования\n2. Оплата заказа услуги\n3. Произвольный платёж (от гостя)\n0. Отмена\n";
    int target = readInt("Выбор (0–3): ", 0, 3);
    if (target == 1) {
        payReservationFlow(hotel, state);
    } else if (target == 2) {
        payServiceOrderFlow(hotel, state);
    } else if (target == 3) {
        payArbitraryFlow(hotel);
    }
}

void refundPaymentFlow(Hotel& hotel) {
    hotel.getPaymentManager().printAllPayments();
    if (hotel.getPaymentManager().getPaymentCount() == 0) {
        return;
    }
    while (true) {
        int rawId = readInt("Введите числовой ID платежа для возврата (0 — отмена): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            Payment* p = hotel.getPaymentManager().findPaymentById(Id(rawId));
            if (p->getStatus() == PaymentStatus::Refunded) {
                std::cout << ">> [Ошибка] Возврат по платежу ID-" << rawId << " уже оформлен ранее.\n";
                continue;
            }
            if (p->getStatus() != PaymentStatus::Success) {
                std::cout << ">> [Ошибка] Нельзя вернуть отклонённый или незавершённый платёж.\n";
                continue;
            }
            p->refund();
            std::cout << ">> [УСПЕХ] По платежу ID-" << rawId << " оформлен возврат.\n";
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Платёж с ID-" << rawId << " не найден.\n";
        }
    }
}

void handlePaymentsMenu(Hotel& hotel, AppState& state) {
    std::cout << "\n--- Финансы и оплата ---\n1. Оплатить счёт (бронь / услуга / депозит)\n"
              << "2. Журнал платежей и счетов\n3. Оформить возврат\n0. Назад\n";
    int action = readInt("Действие (0–3): ", 0, 3);
    if (action == 1) {
        makePaymentFlow(hotel, state);
    } else if (action == 2) {
        hotel.getPaymentManager().printAllPayments();
        if (!state.invoices.empty()) {
            std::cout << "--- Закрытые счета (" << state.invoices.size() << ") ---\n";
            for (const auto& inv : state.invoices) {
                std::cout << "  [" << inv.getId().toString() << "] Бронь: " << inv.getReservationId().toString()
                          << " | Сумма: " << inv.getAmount().toString() << " | Оплачен\n";
            }
        }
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
    Date birth = inputDate("Дата рождения", true, false);
    Gender gender = chooseGender();
    std::string phone = readPhone("Телефон: ");
    std::string email = readEmail("Email: ");
    ContactInfo ci(phone, email);
    std::string dept = readOptionalText("Отдел (Enter — Общий): ", "Общий");
    double salary = readDouble("Оклад (RUB): ", MIN_SALARY, 1e9, "Минимальный оклад — 10000 RUB.");

    Employee* emp = nullptr;
    if (eType == 1) {
        emp = new Administrator(first, last, birth, ci, gender, "Администратор", salary,
                                readInt("Номер стойки (1–20): ", 1, 20));
    } else if (eType == 2) {
        emp = new Maid(first, last, birth, ci, gender, "Горничная", salary, 0);
    } else if (eType == 3) {
        emp = new Chef(first, last, birth, ci, gender, "Повар", salary,
                       readRequiredText("Кухня/специализация: ", "Специализация", 2));
    } else {
        emp = new SecurityGuard(first, last, birth, ci, gender, "Охранник", salary,
                                askYesNo("Ночная смена? (д/н): ") ? "Night" : "Day");
    }
    emp->setDepartment(dept);
    hotel.getStaffManager().addEmployee(emp);
    std::cout << ">> [УСПЕХ] Сотрудник " << first << " " << last << " принят в штат.\n";
}

void handleStaffAction(Hotel& hotel, int action) {
    if (action == 1) {
        hireEmployeeFlow(hotel);
        return;
    }
    while (true) {
        int rawId = readInt("Введите числовой ID сотрудника (0 — отмена): ", 0);
        if (rawId == 0) {
            return;
        }
        try {
            Employee* emp = hotel.getStaffManager().findEmployeeById(Id(rawId));
            if (action == 2) {
                if (auto* maid = dynamic_cast<Maid*>(emp)) {
                    maid->cleanRoom();
                    std::cout << ">> [УСПЕХ] Уборка учтена (всего убрано: "
                              << maid->getCleanedRoomsCount() << ").\n";
                } else {
                    std::cout << ">> [Ошибка] Выбранный сотрудник не является горничной.\n";
                }
            } else {
                hotel.getStaffManager().removeEmployee(Id(rawId));
                std::cout << ">> [УСПЕХ] Сотрудник ID-" << rawId << " уволен.\n";
            }
            return;
        } catch (const HotelException&) {
            std::cout << ">> [Ошибка] Сотрудник с ID-" << rawId << " не найден.\n";
        }
    }
}

void handleStaffMenu(Hotel& hotel) {
    hotel.getStaffManager().printAllEmployees();
    std::cout << std::fixed << std::setprecision(2)
              << "Фонд оплаты труда (в месяц): " << hotel.getStaffManager().calculateTotalPayroll() << " RUB\n"
              << "1. Нанять сотрудника\n2. Отметить уборку (горничная)\n3. Уволить сотрудника\n0. Назад\n";
    int action = readInt("Действие (0–3): ", 0, 3);
    if (action > 0) {
        handleStaffAction(hotel, action);
    }
}

void handleReviewsMenu(Hotel& hotel, AppState& state) {
    std::cout << "\n--- Отзывы гостей (" << state.reviews.size() << ") ---\n";
    for (const auto& rev : state.reviews) {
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
    state.reviews.emplace_back(guest->getId(), Rating(score), Comment(text, guest->getFullName()),
                               Date(TODAY_DAY, TODAY_MONTH, TODAY_YEAR));
    std::cout << ">> [УСПЕХ] Отзыв сохранён. Спасибо!\n";
}

void handleSummaryReport(Hotel& hotel, const AppState& state) {
    std::cout << "\nОтель: " << hotel.getHotelName()
              << " (" << hotel.getStarRating() << "★)\n";
    hotel.getReportManager().printSummaryReport(
        hotel.getGuestManager(), hotel.getRoomManager(),
        hotel.getBookingManager(), hotel.getPaymentManager());
    std::cout << "  Сотрудников в штате:   " << hotel.getStaffManager().getEmployeeCount() << "\n";
    std::cout << "  Заказов доп. услуг:    " << hotel.getServiceManager().getOrderCount() << "\n";
    std::cout << "  Отзывов гостей:        " << state.reviews.size() << "\n";
    std::cout << "==========================================================\n";
    hotel.getReportManager().printFreeRoomsReport(hotel.getRoomManager());
}

void dispatchMenuAction(Hotel& hotel, AppState& state, int choice) {
    switch (choice) {
    case 1: handleRegisterGuest(hotel); break;
    case 2: handleGuestsMenu(hotel); break;
    case 3: handleAddRoom(hotel); break;
    case 4: handleRoomsMenu(hotel); break;
    case 5: handleMakeReservation(hotel); break;
    case 6: handleBookingsMenu(hotel); break;
    case 7: handleServicesMenu(hotel, state); break;
    case 8: handlePaymentsMenu(hotel, state); break;
    case 9: handleStaffMenu(hotel); break;
    case 10: handleReviewsMenu(hotel, state); break;
    case 11: handleSummaryReport(hotel, state); break;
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

    AppState state;
    seedDemoData(hotel, state);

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
            dispatchMenuAction(hotel, state, choice);
        } catch (const CancelInput&) {
            std::cout << ">> [ОТМЕНА] Операция отменена, возврат в главное меню.\n";
        } catch (const HotelException& e) {
            std::cout << ">> [ОШИБКА БИЗНЕС-ЛОГИКИ] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << ">> [СИСТЕМНАЯ ОШИБКА] " << e.what() << "\n";
        }
    }
    return 0;
}
