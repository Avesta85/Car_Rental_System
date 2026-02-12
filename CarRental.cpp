#include "CarRental.h"
#include "TUI/menu.h"

// Simple end-to-end scenario to verify that
// - users can be created and logged in,
// - cars and schedules are created and registered,
// - reservations flow through Customer / CarService / Staff / Maintenance,
// - data can be persisted via FileManager::SaveFile().
//
// This is a debug harness; replace with real menu later.
static void run_integration_test() {
    std::cout << "=== CarRental integration test start ===\n";

    FileManager &fm = FileManager::getInstance();
    fm.LoadFile(); // load existing data (if any)

    // 1) Create users (customer, staff, maintenance)
    std::cout << "[1] Creating users...\n";
    User *uCustomer = fm.signUp_customer("cust_test", "1234");
    User *uStaff = fm.Add_staff("staff_test", "1234");
    User *uMaint = fm.Add_maintence("maint_test", "1234");
    if (!uCustomer || !uStaff || !uMaint) {
        std::cout << "User creation failed (maybe usernames already exist).\n";
    }

    // 2) Login checks
    std::cout << "[2] Login checks...\n";
    User *loginCustomer = fm.signIn("cust_test", "1234");
    User *loginStaff = fm.signIn("staff_test", "1234");
    User *loginMaint = fm.signIn("maint_test", "1234");
    std::cout << "  customer login: " << (loginCustomer ? "ok" : "FAIL") << '\n';
    std::cout << "  staff login   : " << (loginStaff ? "ok" : "FAIL") << '\n';
    std::cout << "  maint login   : " << (loginMaint ? "ok" : "FAIL") << '\n';

    auto *customer = dynamic_cast<Customer *>(loginCustomer);
    auto *staff = dynamic_cast<Staff *>(loginStaff);
    auto *maint = dynamic_cast<Maintenance *>(loginMaint);
    if (!customer || !staff || !maint) {
        std::cout << "Role casting failed, aborting test.\n";
        return;
    }

    // 3) Create a car and register it in CarService
    std::cout << "[3] Creating car and registering in CarService...\n";
    auto pairCar = fm.createCar();
    Car *car = pairCar.first;
    CarSchedule *sched = pairCar.second;
    car->_title = "TestCar";
    car->_brand = "BrandX";
    car->_type = "SUV";
    car->_price_per_day = 100.0;
    staff->add_car(car, sched);
    std::cout << "  created car id=" << car->_id << '\n';

    // 4) Customer creates a reservation for that car
    std::cout << "[4] Creating reservation for customer...\n";
    Date start(2026, 2, 15, 10, 0, 0);
    Date end(2026, 2, 20, 10, 0, 0);
    Date request(2026, 2, 10, 12, 0, 0);
    Reservation *r = fm.Create_Reservation(customer->get_username(), car->_id, start, end, request);
    bool added = customer->addReservation(r);
    if (added) fm.AddReservationToPool(r); else delete r;
    std::cout << "  reservation add to customer: " << (added ? "ok" : "FAIL") << '\n';

    // Test extension logic: check then apply
    Date extendedEnd(2026, 2, 22, 10, 0, 0);
    auto extInfo = customer->extension_check(r, extendedEnd);
    std::cout << "  extension possible: " << (extInfo.first ? "yes" : "no")
              << ", extra cost = " << extInfo.second << '\n';
    if (extInfo.first) {
        customer->extension_apply(r, extendedEnd);
    }

    // 5) Staff activates next reservation and marks car as rented
    std::cout << "[5] Activating reservation and renting car...\n";
    staff->Active_Next_Reservation(car);
    staff->change_car_status(car, scheduleStatus::Rented);

    // 6) Simulate debit calculation and payment
    std::cout << "[6] Calculating debit and paying...\n";
    Date today(2026, 2, 22, 12, 0, 0);
    customer->update_total_debit(today);
    double debit_before = customer->get_debit();
    std::cout << "  debit before pay: " << debit_before << '\n';
    customer->pay_debit(r);
    customer->update_total_debit(today);
    double debit_after = customer->get_debit();
    std::cout << "  debit after pay : " << debit_after << '\n';

    // 7) Maintenance marks car for repair and closes repair
    std::cout << "[7] Maintenance flow...\n";
    std::string log = "Test repair entry";
    maint->Mark4Repair(car);
    maint->addRepairRecord(log, today, 50.0, car);
    auto logs = maint->retrieveRepairRecords();
    std::cout << "  maintenance logs count: " << logs.size() << '\n';

    // 8) Persist everything
    std::cout << "[8] Saving database...\n";
    fm.SaveFile();

    // 9) Manager backup / restore via CSV
    std::cout << "[9] Backup & restore via CSV...\n";
    Manager mgr("mgr_test", "1234");
    mgr.save_backup("test_backup", "Backups");
    mgr.restore_backup("Backups/test_backup");

    std::cout << "=== CarRental integration test finished ===\n";
}

int main() {
    // Persist DB on exit (customer add/cancel reservation, etc.). Call before any pool free.
    std::atexit([]() { FileManager::getInstance().SaveFile(); });

    Menu::run();
    // run_integration_test();  // uncomment to run integration test instead of menu
}