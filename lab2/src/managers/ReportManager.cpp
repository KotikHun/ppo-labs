#include "ReportManager.h"

using namespace std;

ReportManager::ReportManager() = default;
ReportManager::~ReportManager() = default;

void ReportManager::printSummaryReport(GuestManager& gm, RoomManager& rm,
                                       BookingManager& bm, PaymentManager& pm) const {
    cout << "=======================================================\n";
    cout << "                  СВОДНЫЙ ОТЧЁТ ОТЕЛЯ                  \n";
    cout << "=======================================================\n";
    cout << "  Всего гостей:          " << gm.getGuestCount() << "\n";
    cout << "  Всего номеров:         " << rm.getRoomCount() << "\n";
    cout << "  Активных бронирований: " << bm.getActiveReservationCount() << "\n";
    cout << "  Проведено платежей:    " << pm.getPaymentCount() << "\n";
    cout << "=======================================================\n";
}

void ReportManager::printFreeRoomsReport(RoomManager& rm) const {
    cout << "\n--- Отчёт по свободным номерам (доступно: "
         << rm.getAvailableRoomCount() << ") ---\n";
    rm.printAvailableRooms();
}
