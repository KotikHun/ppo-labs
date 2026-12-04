#include <gtest/gtest.h>

#include "Address.h"
#include "Administrator.h"
#include "Apartment.h"
#include "BookingManager.h"
#include "Building.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "CheckIn.h"
#include "CheckOut.h"
#include "Chef.h"
#include "CleaningService.h"
#include "Comment.h"
#include "Company.h"
#include "Complaint.h"
#include "ContactInfo.h"
#include "ContactPerson.h"
#include "Contract.h"
#include "CorporateGuest.h"
#include "Discount.h"
#include "Feedback.h"
#include "Floor.h"
#include "GuestGroup.h"
#include "GuestManager.h"
#include "Id.h"
#include "Invoice.h"
#include "LuxRoom.h"
#include "Maid.h"
#include "Manager.h"
#include "Money.h"
#include "OnlinePayment.h"
#include "Passport.h"
#include "PaymentManager.h"
#include "Rating.h"
#include "Receipt.h"
#include "RegularGuest.h"
#include "ReportManager.h"
#include "Reservation.h"
#include "Review.h"
#include "RoomManager.h"
#include "SecurityGuard.h"
#include "ServiceManager.h"
#include "ServiceOrder.h"
#include "StaffManager.h"
#include "StandardRoom.h"
#include "Stay.h"
#include "SuiteRoom.h"
#include "Tariff.h"
#include "VipGuest.h"
#include "Visa.h"

TEST(DomainBehaviorsTest, CoreValueObjects) {
    Address addr("Belarus", "Minsk", "Nezavisimosti", "10");
    EXPECT_TRUE(addr.isComplete());
    EXPECT_TRUE(addr.matchesCity("Minsk"));
    EXPECT_FALSE(addr.matchesCity("Gomel"));

    ContactInfo ci("+375291234567", "user@example.com");
    EXPECT_TRUE(ci.hasPhone());
    EXPECT_TRUE(ci.hasEmail());
    EXPECT_EQ(ci.maskPhone(), "*********4567");
    EXPECT_EQ(ContactInfo("123", "").maskPhone(), "123");

    Id assigned(10);
    Id unassigned(0);
    EXPECT_TRUE(assigned.isAssigned());
    EXPECT_FALSE(unassigned.isAssigned());

    Money m(1000.0, Currency::RUB);
    EXPECT_TRUE(m.isPositive());
    EXPECT_FALSE(m.isZero());
    EXPECT_DOUBLE_EQ(m.applyDiscountPercent(20.0).getAmount(), 800.0);
    EXPECT_DOUBLE_EQ(m.applyDiscountPercent(-5.0).getAmount(), 1000.0);
    EXPECT_DOUBLE_EQ(m.applyDiscountPercent(150.0).getAmount(), 0.0);
}

TEST(DomainBehaviorsTest, PeopleVirtualInheritanceAndLogic) {
    ContactInfo ci("+375291112233", "person@hotel.by");
    Date bday(10, 5, 1990);
    Date today(10, 5, 2026);

    VipGuest vip("Alice", "Smith", bday, ci, Gender::Female, "P123", 15);
    VipGuest vipCopy(vip);
    EXPECT_EQ(vipCopy.getFullName(), "Alice Smith");
    EXPECT_EQ(vipCopy.calculateAge(today), 36);
    EXPECT_TRUE(vipCopy.isBirthday(today));
    EXPECT_TRUE(vipCopy.hasPassport());
    EXPECT_DOUBLE_EQ(vipCopy.applyDiscount(Money(200.0, Currency::RUB)).getAmount(), 170.0);
    vipCopy.upgradeDiscount(40);
    EXPECT_EQ(vipCopy.getDiscountPercent(), 50);

    vipCopy.addLoyaltyPoints(100);
    EXPECT_TRUE(vipCopy.redeemLoyaltyPoints(40));
    EXPECT_FALSE(vipCopy.redeemLoyaltyPoints(200));

    RegularGuest reg("Bob", "", bday, ci, Gender::Male, "P999");
    EXPECT_EQ(reg.getFullName(), "Bob");
    EXPECT_EQ(reg.getLoyaltyTier(), "Bronze");
    reg.setVisitCount(5);
    EXPECT_EQ(reg.getLoyaltyTier(), "Silver");
    EXPECT_TRUE(reg.qualifiesForFreeUpgrade());
    reg.setVisitCount(10);
    EXPECT_EQ(reg.getLoyaltyTier(), "Gold");

    CorporateGuest corp("Dan", "Brown", bday, ci, Gender::Male, "P777", "EPAM");
    EXPECT_TRUE(corp.belongsToCompany("EPAM"));
    EXPECT_EQ(corp.calculateCorporateDiscount(), 10);

    Employee emp("Eva", "Green", Date(1, 1, 1995), ci, Gender::Female, "Staff", 1000.0);
    emp.setHireDate(Date(1, 1, 2021));
    EXPECT_DOUBLE_EQ(emp.calculateAnnualSalary(), 12000.0);
    EXPECT_EQ(emp.getYearsOfService(today), 5);

    Administrator admin("A", "B", bday, ci, Gender::Male, "Admin", 1000.0, 2);
    Manager mgr("M", "N", bday, ci, Gender::Female, "Mgr", 2000.0, "P1", "Ops");
    Maid maid("C", "D", bday, ci, Gender::Female, "Maid", 800.0, 5);
    Chef chef("E", "F", bday, ci, Gender::Male, "Chef", 1500.0, "French");
    SecurityGuard guard("G", "H", bday, ci, Gender::Male, "Guard", 900.0, "Night");
    ContactPerson cp(vip, "Partner");
    cp.updateContactPhone("+375290000000");

    EXPECT_TRUE(admin.canProcessCheckIn());
    EXPECT_TRUE(mgr.canApproveDiscount(20));
    EXPECT_FALSE(mgr.canApproveDiscount(50));
    EXPECT_TRUE(maid.meetsDailyNorm(5));
    maid.resetShiftCounter();
    EXPECT_FALSE(maid.meetsDailyNorm(1));
    EXPECT_TRUE(chef.canPrepareSpecialty("French"));
    EXPECT_TRUE(guard.isNightShift());
    EXPECT_TRUE(cp.matchesCompany("Partner"));
}

TEST(DomainBehaviorsTest, RoomsAndBookingLogic) {
    Floor floor(2, 10, "Second");
    EXPECT_TRUE(floor.hasCapacityFor(5));
    EXPECT_DOUBLE_EQ(floor.estimateOccupancyRate(5), 50.0);

    Building bld(1, "Main", Address("BY", "Minsk", "Lenina", "1"), 5);
    EXPECT_TRUE(bld.isMultiStory());
    EXPECT_EQ(bld.estimateTotalCapacity(10), 50);

    Reservation res(Id(1), Id(2), Date(1, 6, 2026), Date(4, 6, 2026), Money(300, Currency::RUB));
    EXPECT_EQ(res.getNightsCount(), 3);
    EXPECT_TRUE(res.isActive());
    res.confirm();
    EXPECT_EQ(res.getStatus(), BookingStatus::Confirmed);
    res.cancel();
    EXPECT_FALSE(res.isActive());

    Stay stay(Id(1), Id(2), Date(1, 6, 2026), Date(3, 6, 2026));
    EXPECT_EQ(stay.getDurationDays(), 2);
    stay.extendStay(2);
    EXPECT_EQ(stay.getDurationDays(), 4);
    EXPECT_TRUE(stay.isCurrentlyActive(Date(3, 6, 2026)));

    CheckIn ci(res.getId(), Date(1, 6, 2026), "Anna");
    EXPECT_TRUE(ci.isOnScheduledDate(Date(1, 6, 2026)));
    EXPECT_TRUE(ci.hasAssignedEmployee());

    CheckOut co(res.getId(), Date(4, 6, 2026), false);
    EXPECT_FALSE(co.isReadyForNextGuest());
    co.markRoomCleaned();
    EXPECT_TRUE(co.isReadyForNextGuest());

    Company comp("HotelPartner", "123456", Address("BY", "Minsk", "S", "1"));
    EXPECT_TRUE(comp.hasTaxId());
    EXPECT_TRUE(comp.isInCity("Minsk"));

    GuestGroup grp("Tour");
    Id g1(11), g2(12);
    grp.addGuest(g1);
    grp.addGuest(g2);
    EXPECT_EQ(grp.getGroupSize(), 2u);
    EXPECT_TRUE(grp.containsGuest(g1));
    grp.clearGroup();
    EXPECT_EQ(grp.getGroupSize(), 0u);

    BookingManager bm;
    bm.makeReservation(Id(1), Id(2), Date(1, 7, 2026), Date(5, 7, 2026), Money(400, Currency::RUB));
    EXPECT_EQ(bm.getActiveReservationCount(), 1u);
    EXPECT_TRUE(bm.hasActiveReservationForRoom(Id(2)));
}

TEST(DomainBehaviorsTest, ServicesPaymentsDocumentsAndReviews) {
    CleaningService cs("Clean", Money(100, Currency::RUB), 2);
    EXPECT_DOUBLE_EQ(cs.calculateTotalForQuantity(3).getAmount(), 600.0);
    cs.disable();
    EXPECT_DOUBLE_EQ(cs.calculateTotalForQuantity(3).getAmount(), 0.0);
    cs.enable();

    ServiceOrder order(Id(1), cs.getId(), 1, Money(200, Currency::RUB));
    order.cancelOrder();
    EXPECT_EQ(order.getStatus(), ServiceStatus::Cancelled);

    CashPayment cp(Money(100, Currency::RUB), Date(1, 5, 2026), Money(100, Currency::RUB));
    EXPECT_TRUE(cp.processPayment());
    EXPECT_TRUE(cp.isCompleted());
    cp.refund();
    EXPECT_EQ(cp.getStatus(), PaymentStatus::Refunded);
    cp.failPayment();
    EXPECT_EQ(cp.getStatus(), PaymentStatus::Failed);

    Invoice inv(Id(1), Money(100, Currency::RUB), Date(1, 5, 2026));
    inv.addCharge(Money(50, Currency::RUB));
    EXPECT_DOUBLE_EQ(inv.getAmount().getAmount(), 150.0);
    EXPECT_TRUE(inv.isOverdue(Date(10, 5, 2026), 5));

    Tariff tariff("High", Season::Summer, 1.5);
    EXPECT_TRUE(tariff.isApplicableForSeason(Season::Summer));
    EXPECT_DOUBLE_EQ(tariff.calculateStayCost(Money(100, Currency::RUB), 2).getAmount(), 300.0);

    Discount disc("Promo", 10);
    EXPECT_TRUE(disc.isValidDiscount());
    EXPECT_DOUBLE_EQ(disc.calculateSavings(Money(200, Currency::RUB)).getAmount(), 20.0);

    Date today(10, 5, 2026);
    Passport pass("MP1", Date(1, 1, 2020), Date(20, 5, 2026), "BY");
    Visa visa("V1", Date(1, 1, 2026), Date(20, 5, 2026), "Tourist");
    Contract contract("C1", Date(1, 1, 2026), Date(20, 5, 2026), Id(42));
    Receipt receipt("R1", Date(1, 1, 2026), Date(20, 5, 2026), Money(500, Currency::RUB));
    EXPECT_FALSE(pass.isExpired(today));
    EXPECT_EQ(pass.daysUntilExpiry(today), 10);
    EXPECT_TRUE(pass.matchesNumber("MP1"));
    EXPECT_TRUE(visa.isTouristVisa());
    EXPECT_TRUE(contract.belongsToGuest(Id(42)));
    EXPECT_TRUE(receipt.exceedsAmount(Money(400, Currency::RUB)));

    Rating rating(5);
    EXPECT_TRUE(rating.isPositive());
    EXPECT_TRUE(rating.isValidScore());
    Comment comment("Great clean room", "Alex");
    EXPECT_FALSE(comment.isEmpty());
    EXPECT_EQ(comment.wordCount(), 3);
    Review review(Id(1), rating, comment, today);
    EXPECT_TRUE(review.isPositiveReview());
    Feedback fb(comment, Date(8, 5, 2026), "Email");
    EXPECT_TRUE(fb.isRecent(today, 5));
    Complaint comp(Id(1), comment, 1);
    comp.escalate();
    EXPECT_EQ(comp.getPriority(), 2);
    comp.resolve();
    comp.reopen();
    EXPECT_FALSE(comp.getIsResolved());
}

TEST(DomainBehaviorsTest, ManagersPrintRussianCoverage) {
    GuestManager gm;
    gm.printAllGuests();
    gm.addGuest(std::make_unique<RegularGuest>("A", "B", Date(1, 1, 2000), ContactInfo(), Gender::Male, "P1"));
    gm.addGuest(std::make_unique<VipGuest>("C", "D", Date(2, 2, 2000), ContactInfo(), Gender::Female, "P2", 15));
    gm.addGuest(std::make_unique<CorporateGuest>("E", "F", Date(3, 3, 2000), ContactInfo(), Gender::Other, "P3", "Corp"));
    gm.printAllGuests();

    RoomManager rm;
    rm.printAllRooms();
    rm.printAvailableRooms();
    rm.addRoom(new StandardRoom(101, 2, RoomStatus::Available, Money(100, Currency::RUB), true));
    rm.addRoom(new LuxRoom(201, 2, RoomStatus::Occupied, Money(200, Currency::RUB), false));
    rm.addRoom(new SuiteRoom(301, 4, RoomStatus::Cleaning, Money(300, Currency::RUB), true));
    rm.addRoom(new Apartment(401, 4, RoomStatus::Maintenance, Money(400, Currency::RUB), 3));
    rm.printAllRooms();
    rm.printAvailableRooms();

    BookingManager bm;
    bm.printAllReservations();
    Id before1;
    bm.makeReservation(Id(1), Id(10), Date(1, 5, 2026), Date(3, 5, 2026), Money(200, Currency::RUB));
    bm.findReservationById(Id(before1.getValue() + 1))->confirm();
    Id before2;
    bm.makeReservation(Id(2), Id(11), Date(1, 5, 2026), Date(2, 5, 2026), Money(200, Currency::RUB));
    bm.findReservationById(Id(before2.getValue() + 1))->cancel();
    bm.printAllReservations();
    EXPECT_EQ(bm.getReservations().size(), 2u);

    PaymentManager pm;
    pm.printAllPayments();
    auto* c = new CashPayment(Money(100, Currency::RUB), Date(1, 5, 2026), Money(10, Currency::RUB));
    c->setTransactionCode("Res ID-1");
    c->processPayment();
    auto* card = new CardPayment(Money(100, Currency::RUB), Date(1, 5, 2026), "");
    card->processPayment();
    auto* onl = new OnlinePayment(Money(100, Currency::RUB), Date(1, 5, 2026), "a@b.ru");
    onl->refund();
    pm.addPayment(c);
    pm.addPayment(card);
    pm.addPayment(onl);
    pm.printAllPayments();

    ServiceManager sm;
    ServiceOrder ord1(Id(1), Id(2), 1, Money(100, Currency::RUB));
    ServiceOrder ord2(Id(1), Id(3), 1, Money(100, Currency::RUB));
    ord2.setStatus(ServiceStatus::Completed);
    ServiceOrder ord3(Id(1), Id(4), 1, Money(100, Currency::RUB));
    ord3.cancelOrder();
    sm.addOrder(ord1);
    sm.addOrder(ord2);
    sm.addOrder(ord3);
    sm.printAllOrders();
    EXPECT_EQ(sm.getOrders().size(), 3u);

    ReportManager rep;
    rep.printSummaryReport(gm, rm, bm, pm);
    rep.printFreeRoomsReport(rm);
}
