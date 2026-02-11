#pragma once
#include "user.h"
#include "mSTL/mVector.h"
#include "reservation.h"
#include "mSTL/DoublyList.h"
#include "mSTL/pair.h"


class Customer final : public User {
public:
    // create and delete
    Customer();
    Customer(const std::string& username, const std::string& hashedpass , mVector<Reservation*>& reservations);

    std::string get_role() const override;

    bool addReservation(Reservation* r);
    bool cancelReservation(const std::string& resID);
    pair<bool , double> extension_check(Reservation* r , Date new_end); // mondeh
    void  extension_apply(Reservation* r , Date new_end); // mondeh

    const mVector<Reservation*> get_active_reservations() const;
    const DoublyList<Reservation*>& getReservations() const;
    void update_total_debit(Date today);

    void pay_debit(Reservation* r);

    void set_paied_log(const mVector<std::string>& logs);
    const mVector<std::string>& get_paied_log() const;
    double get_debit() const;
    void set_debit(double d);

private:
    DoublyList<Reservation*> _reservations;
    mVector<std::string> paied_log;
    double debit;
};
