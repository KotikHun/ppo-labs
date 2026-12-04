#pragma once

#include "Payable.h"
#include "Bookable.h"
#include "Id.h"
#include "Date.h"
#include "Money.h"
#include "BookingStatus.h"
#include <string>
#include <iostream>

/**
 * @brief Represents a room reservation.
 *
 * Inherits from Payable and Bookable interfaces.
 */
class Reservation : public Payable, public Bookable {
protected:
    Id id;
    Id guestId;
    Id roomId;
    Date startDate;
    Date endDate;
    Money totalAmount;
    BookingStatus status;
    std::string specialNotes;
    int guestCount;

public:
    Reservation();
    Reservation(const Id& guestId, const Id& roomId, const Date& startDate, const Date& endDate, const Money& totalAmount);
    Reservation(const Reservation& other);
    Reservation& operator=(const Reservation& other);
    virtual ~Reservation();

    Id getId() const;
    Id getGuestId() const;
    Id getRoomId() const;
    BookingStatus getStatus() const;
    std::string getSpecialNotes() const;
    int getGuestCount() const;

    void setStatus(BookingStatus status);
    void setSpecialNotes(const std::string& notes);
    void setGuestCount(int count);

    // Реализация методов интерфейса Bookable
    Date getStartDate() const override;
    Date getEndDate() const override;

    // Реализация методов интерфейса Payable
    Money getTotalAmount() const override;
    void pay(const Money& amount) override;

    void confirm();
    void cancel();
    bool isActive() const;
    int getNightsCount() const;

    virtual std::string toString() const;

    bool operator==(const Reservation& other) const;
    bool operator!=(const Reservation& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Reservation& r);
    friend std::istream& operator>>(std::istream& is, Reservation& r);
};
