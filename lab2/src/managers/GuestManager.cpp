#include "GuestManager.h"
#include "CorporateGuest.h"
#include "RegularGuest.h"
#include "VipGuest.h"
#include <iostream>
#include <string>

using namespace std;

namespace {

const char* genderToRu(Gender gender) {
    if (gender == Gender::Male) return "Мужской";
    if (gender == Gender::Female) return "Женский";
    return "Другой";
}

string formatGuestCategory(const Guest& guest) {
    if (const auto* vip = dynamic_cast<const VipGuest*>(&guest)) {
        return "VIP (скидка " + to_string(vip->getDiscountPercent()) + "%)";
    }
    if (const auto* corp = dynamic_cast<const CorporateGuest*>(&guest)) {
        return "Корпоративный (" + corp->getCompanyName() + ")";
    }
    if (const auto* reg = dynamic_cast<const RegularGuest*>(&guest)) {
        return "Обычный (визитов: " + to_string(reg->getVisitCount()) + ")";
    }
    return "Гость";
}

void printGuestRow(const Guest& guest) {
    cout << "  [" << guest.getId().toString() << "] "
         << formatGuestCategory(guest) << " | " << guest.getFullName()
         << " | ДР: " << guest.getBirthDate().toString()
         << " | Пол: " << genderToRu(guest.getGender())
         << " | Паспорт: " << guest.getPassportNumber()
         << " | Баллы: " << guest.getLoyaltyPoints() << "\n";
}

} // namespace

GuestManager::GuestManager() = default;
GuestManager::~GuestManager() = default;

void GuestManager::addGuest(std::unique_ptr<Guest> guest) {
    if (guest) {
        guests.push_back(std::move(guest));
    }
}

void GuestManager::addGuest(const Guest& guest) {
    guests.push_back(std::make_unique<Guest>(guest));
}

Guest* GuestManager::findGuestById(const Id& id) {
    for (const auto& guest : guests) {
        if (guest->getId() == id) {
            return guest.get();
        }
    }
    throw GuestNotFoundException("Гость с указанным ID не найден.");
}

void GuestManager::removeGuest(const Id& id) {
    for (size_t i = 0; i < guests.size(); ++i) {
        if (guests[i]->getId() == id) {
            guests.erase(guests.begin() + i);
            return;
        }
    }
    throw GuestNotFoundException("Гость с указанным ID не найден.");
}

bool GuestManager::hasGuest(const Id& id) const {
    for (const auto& guest : guests) {
        if (guest->getId() == id) {
            return true;
        }
    }
    return false;
}

size_t GuestManager::countVipGuests() const {
    size_t count = 0;
    for (const auto& guest : guests) {
        if (dynamic_cast<const VipGuest*>(guest.get()) != nullptr) {
            count++;
        }
    }
    return count;
}

void GuestManager::printAllGuests() const {
    cout << "\n--- Зарегистрированные гости (" << guests.size() << ") ---\n";
    if (guests.empty()) {
        cout << "  Список гостей пуст.\n";
    } else {
        for (const auto& guest : guests) {
            printGuestRow(*guest);
        }
    }
    cout << "------------------------------------------\n";
}

size_t GuestManager::getGuestCount() const {
    return guests.size();
}
