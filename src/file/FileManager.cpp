#include "file/FileManager.h"
#include "main_class/Customer.h"
#include "main_class/Staff.h"
#include "main_class/Maintenance.h"
#include "main_class/Manager.h"
#include "main_class/Carservice.h"
#include "main_class/Date.h"
#include <string>
#include <sstream>
#include <future>
#include "mSTL/HashMap.h"
#include "mSTL/mfunction.h"
#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path) mkdir(path, 0755)
#endif

const std::string FileManager::filepath = "./Data/CarSystemData.db";
sqlite3 *FileManager::db = nullptr;

static int s_carIdCounter = 0;
static int s_reservationIdCounter = 0;

FileManager &FileManager::getInstance() {
    static FileManager *instance = new FileManager();
    return *instance;
}

namespace {
    bool parse_date_str(const char *str, size_t &Y, size_t &M, size_t &D, size_t &H, size_t &Mi, size_t &S) {
        if (!str) return false;
        std::istringstream iss(str);
        iss >> Y >> M >> D >> H >> Mi >> S;
        return !iss.fail();
    }
}

void FileManager::ClearMemory() {
    // delete reserve
    for (size_t i = 0; i < Reservation_pool.size(); ++i) {
        delete Reservation_pool[i];
    }
    Reservation_pool.clear();

    // delete users
    for (size_t i = 0; i < User_pool.size(); ++i) {
        delete User_pool[i];
    }
    User_pool.clear();
    User_index.clear();

    // delete cars and schedules
    for (size_t i = 0; i < Car_pool.size(); ++i) {
        delete Car_pool[i];
    }
    Car_pool.clear();

    for (size_t i = 0; i < CarSchedule_pool.size(); ++i) {
        delete CarSchedule_pool[i];
    }
    CarSchedule_pool.clear();

    CarService::getInstance().clearALL();

    s_carIdCounter = 0;
    s_reservationIdCounter = 0;
}
/*
void FileManager::LoadFile() {
    ClearMemory();

    // Ensure DB is open (constructor may not have run yet or open may have failed)
    if (!db) {
        MKDIR("Data");
        if (sqlite3_open(filepath.c_str(), &db) != SQLITE_OK) {
            db = nullptr;
        }
    }

    HashMap<std::string, mVector<Reservation *> > customer_map;
    HashMap<std::string, mVector<Reservation *> > car_map;

    sqlite3_stmt *stmt = nullptr;
    const char *sql_res =
            "SELECT id, customer_id, car_id, startdate, enddate, requestdate, status, paid FROM reservations";
    if (db && sqlite3_prepare_v2(db, sql_res, -1, &stmt, nullptr) == SQLITE_OK) {
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *id = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
        const char *customer_id = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        const char *car_id = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
        const char *startdate = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
        const char *enddate = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 4));
        const char *requestdate = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 5));
        int status_col = sqlite3_column_int(stmt, 6);
        int paid = sqlite3_column_int(stmt, 7);

        // check mikonim
        size_t sY, sM, sD, sH, sMi, sS, eY, eM, eD, eH, eMi, eS, rY, rM, rD, rH, rMi, rS;
        if (!parse_date_str(startdate, sY, sM, sD, sH, sMi, sS) ||
            !parse_date_str(enddate, eY, eM, eD, eH, eMi, eS) ||
            !parse_date_str(requestdate, rY, rM, rD, rH, rMi, rS))
            continue;

        Date start(sY, sM, sD, sH, sMi, sS);
        Date end(eY, eM, eD, eH, eMi, eS);
        Date request(rY, rM, rD, rH, rMi, rS);
        Reservation_Status resStatus = (status_col == 0)
                                           ? Reservation_Status::InQueue
                                           : (status_col == 1)
                                                 ? Reservation_Status::Active
                                                 : Reservation_Status::Finished;

        Reservation *r = new Reservation(
            id ? id : "", car_id ? car_id : "", customer_id ? customer_id : "",
            start, end, request, resStatus, paid != 0
        );
        Reservation_pool.push_back(r);

        mVector<Reservation *> *cust_vec = customer_map.find(customer_id ? customer_id : "");
        if (cust_vec)
            cust_vec->push_back(r);
        else {
            mVector<Reservation *> v;
            v.push_back(r);
            customer_map.insert(customer_id ? customer_id : "", v);
        }

        mVector<Reservation *> *car_vec = car_map.find(car_id ? car_id : "");
        if (car_vec)
            car_vec->push_back(r);
        else {
            mVector<Reservation *> v;
            v.push_back(r);
            car_map.insert(car_id ? car_id : "", v);
        }
    }
    sqlite3_finalize(stmt);
    stmt = nullptr;
    }

    HashMap<std::string, mVector<std::string> > payment_log_map;
    const char *sql_log = "SELECT customer_id, info FROM payment_log";
    if (db && sqlite3_prepare_v2(db, sql_log, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *cid = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
            const char *info = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
            std::string customer_id_key = cid ? cid : "";
            std::string info_str = info ? info : "";
            mVector<std::string> *vec = payment_log_map.find(customer_id_key);
            if (vec)
                vec->push_back(info_str);
            else {
                mVector<std::string> v;
                v.push_back(info_str);
                payment_log_map.insert(customer_id_key, v);
            }
        }
        sqlite3_finalize(stmt);
    }


    const char *sql_cust = "SELECT id, username, hashed_pass, block, debit, paied_log FROM customers";
    if (db && sqlite3_prepare_v2(db, sql_cust, -1, &stmt, nullptr) == SQLITE_OK) {
    mVector<Reservation *> empty_res;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *id = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
        const char *username = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        const char *hashed_pass = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
        std::string uid = id ? id : "";
        std::string uname = username ? username : "";
        std::string hpass = hashed_pass ? hashed_pass : "";

        int block_col = sqlite3_column_int(stmt, 3);
        double debit_val = sqlite3_column_double(stmt, 4);

        mVector<Reservation *> *res_list = customer_map.find(uid);
        mVector<Reservation *> &to_pass = res_list ? *res_list : empty_res;
        Customer *c = new Customer(uname, hpass, to_pass);
        c->set_blocked_status(block_col != 0);
        c->set_debit(debit_val);
        mVector<std::string> *log_vec = payment_log_map.find(uid);
        if (log_vec)
            c->set_paied_log(*log_vec);
        User_pool.push_back(c);
        User_index.add(c->get_username(), c);
    }
    sqlite3_finalize(stmt);
    stmt = nullptr;
    }

    // Staff: User_pool + User_index (by username)
    const char *sql_staff = "SELECT id, username, hashed_pass, blocked FROM staff";
    if (db && sqlite3_prepare_v2(db, sql_staff, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *username = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
            const char *hashed_pass = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
            int blocked = sqlite3_column_int(stmt, 3);
            std::string uname = username ? username : "";
            std::string hpass = hashed_pass ? hashed_pass : "";
            Staff *s = new Staff(uname, hpass);
            s->set_blocked_status(blocked != 0);
            User_pool.push_back(s);
            User_index.add(s->get_username(), s);
        }
        sqlite3_finalize(stmt);
    }

    // Maintenance: User_pool + User_index (by username)
    const char *sql_maint = "SELECT id, username, hashed_pass, blocked FROM maintenance";
    if (db && sqlite3_prepare_v2(db, sql_maint, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *username = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
            const char *hashed_pass = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
            int blocked = sqlite3_column_int(stmt, 3);
            std::string uname = username ? username : "";
            std::string hpass = hashed_pass ? hashed_pass : "";
            Maintenance *m = new Maintenance(uname, hpass);
            m->set_blocked_status(blocked != 0);
            User_pool.push_back(m);
            User_index.add(m->get_username(), m);
        }
        sqlite3_finalize(stmt);
    }

    // Manager: User_pool + User_index (by username)
    const char *sql_mgr = "SELECT id, username, hashed_pass FROM managers";
    if (db && sqlite3_prepare_v2(db, sql_mgr, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char *username = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
            const char *hashed_pass = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
            std::string uname = username ? username : "";
            std::string hpass = hashed_pass ? hashed_pass : "";
            Manager *mgr = new Manager(uname, hpass);
            User_pool.push_back(mgr);
            User_index.add(mgr->get_username(), mgr);
        }
        sqlite3_finalize(stmt);
    }

    // Default admin users (create only if not already loaded from DB); password stored hashed (plain "123")
    static const std::string DEFAULT_PASSWORD_PLAIN = "123";
    std::string default_hashed = std::to_string(mf::Hash<std::string>()(DEFAULT_PASSWORD_PLAIN));
    if (getUser("manager") == nullptr) Add_manager("manager", default_hashed);
    if (getUser("staff") == nullptr) Add_staff("staff", default_hashed);
    if (getUser("maintenance") == nullptr) Add_maintence("maintenance", default_hashed);

    mVector<pair<Car *, CarSchedule *> > temp_cars;
    const char *sql_car = "SELECT id, title, brand, type, status, price_per_day FROM cars";
    if (db && sqlite3_prepare_v2(db, sql_car, -1, &stmt, nullptr) == SQLITE_OK) {
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const char *id = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0));
        const char *title = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 1));
        const char *brand = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 2));
        const char *type = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 3));
        int status_col = sqlite3_column_int(stmt, 4);
        double price = sqlite3_column_double(stmt, 5);

        std::string sid = id ? id : "";
        Car *car = new Car(sid, title ? title : "", brand ? brand : "", type ? type : "", price);
        Car_pool.push_back(car);

        mVector<Reservation *> res_list;
        mVector<Reservation *> *car_res = car_map.find(sid);
        if (car_res)
            res_list = *car_res;
        CarSchedule *sched = new CarSchedule(res_list, res_list, static_cast<scheduleStatus>(status_col));
        CarSchedule_pool.push_back(sched);

        temp_cars.push_back(pair<Car *, CarSchedule *>(car, sched));
    }
    sqlite3_finalize(stmt);
    stmt = nullptr;
    }

    CarService::getInstance().loadCars(temp_cars);

    s_carIdCounter = static_cast<int>(Car_pool.size());
    s_reservationIdCounter = static_cast<int>(Reservation_pool.size());
}
*/
void FileManager::LoadFile() {
    this->ClearMemory();

    if (!db) {
        MKDIR("Data");
        if (sqlite3_open(filepath.c_str(), &db) != SQLITE_OK) {
            db = nullptr;
            return;
        }
    }

    HashMap<std::string, mVector<Reservation*>> customer_map;
    HashMap<std::string, mVector<Reservation*>> car_map;
    HashMap<std::string, mVector<std::string>> payment_log_map;

    sqlite3_stmt* stmt = nullptr;


    const char* sql_res = "SELECT id, customer_id, car_id, startdate, enddate, requestdate, status, paid FROM reservations";
    if (sqlite3_prepare_v2(db, sql_res, -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            const char* c_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const char* car_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            const char* s_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            const char* e_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
            const char* r_date = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
            int status_val = sqlite3_column_int(stmt, 6);
            int paid = sqlite3_column_int(stmt, 7);

            size_t sY, sM, sD, sH, sMi, sS, eY, eM, eD, eH, eMi, eS, rY, rM, rD, rH, rMi, rS;
            if (!parse_date_str(s_date, sY, sM, sD, sH, sMi, sS) ||
                !parse_date_str(e_date, eY, eM, eD, eH, eMi, eS) ||
                !parse_date_str(r_date, rY, rM, rD, rH, rMi, rS)) continue;

            Date start(sY, sM, sD, sH, sMi, sS),
                end(eY, eM, eD, eH, eMi, eS),
                req(rY, rM, rD, rH, rMi, rS);
            Reservation_Status resStatus = static_cast<Reservation_Status>(status_val);

            Reservation* r = new Reservation(id ? id : "", car_id ? car_id : "", c_id ? c_id : "", start, end, req, resStatus, paid != 0);
            Reservation_pool.push_back(r);

            std::string cid_str = c_id ? c_id : "";
            if (customer_map.find(cid_str)) customer_map.find(cid_str)->push_back(r);
            else { mVector<Reservation*> v; v.push_back(r); customer_map.insert(cid_str, v); }

            std::string carid_str = car_id ? car_id : "";
            if (car_map.find(carid_str)) car_map.find(carid_str)->push_back(r);
            else { mVector<Reservation*> v; v.push_back(r); car_map.insert(carid_str, v); }
        }
        sqlite3_finalize(stmt);
    }


    if (sqlite3_prepare_v2(db, "SELECT customer_id, info FROM payment_log", -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* cid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            const char* info = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            std::string key = cid ? cid : "";
            if (payment_log_map.find(key)) payment_log_map.find(key)->push_back(info ? info : "");
            else { mVector<std::string> v; v.push_back(info ? info : ""); payment_log_map.insert(key, v); }
        }
        sqlite3_finalize(stmt);
    }


    if (sqlite3_prepare_v2(db, "SELECT id, username, hashed_pass, block, debit FROM customers", -1, &stmt, nullptr) == SQLITE_OK) {
        mVector<Reservation*> empty_res;
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* uid = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            const char* uname = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const char* hpass = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            int blocked = sqlite3_column_int(stmt, 3);
            double debit = sqlite3_column_double(stmt, 4);

            std::string id_str = uid ? uid : "";
            mVector<Reservation*>* res_list = customer_map.find(id_str);
            Customer* c = new Customer(uname ? uname : "", hpass ? hpass : "", res_list ? *res_list : empty_res);
            c->set_blocked_status(blocked != 0);
            c->set_debit(debit);

            mVector<std::string>* logs = payment_log_map.find(id_str);
            if (logs) c->set_paied_log(*logs);

            User_pool.push_back(c);
            User_index.add(c->get_username(), c);
        }
        sqlite3_finalize(stmt);
    }


    auto load_users = [&](const char* sql, int type) {
        if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK) {
            while (sqlite3_step(stmt) == SQLITE_ROW) {
                const char* uname = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
                const char* hpass = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
                std::string un = uname ? uname : "";
                std::string hp = hpass ? hpass : "";
                User* u = nullptr;
                if (type == 0) {
                    u = new Staff(un, hp);
                    u->set_blocked_status(sqlite3_column_int(stmt, 3) != 0);
                } else if (type == 1) {
                    u = new Maintenance(un, hp);
                    u->set_blocked_status(sqlite3_column_int(stmt, 3) != 0);
                } else u = new Manager(un, hp);

                User_pool.push_back(u);
                User_index.add(u->get_username(), u);
            }
            sqlite3_finalize(stmt);
        }
    };
    load_users("SELECT id, username, hashed_pass, blocked FROM staff", 0);
    load_users("SELECT id, username, hashed_pass, blocked FROM maintenance", 1);
    load_users("SELECT id, username, hashed_pass FROM managers", 2);


    std::string def_pass = std::to_string(mf::Hash<std::string>()("123"));
    if (getUser("manager") == nullptr) Add_manager("manager", def_pass);
    if (getUser("staff") == nullptr) Add_staff("staff", def_pass);
    if (getUser("maintenance") == nullptr) Add_maintence("maintenance", def_pass);

    mVector<pair<Car*, CarSchedule*>> temp_cars;
    if (sqlite3_prepare_v2(db, "SELECT id, title, brand, type, status, price_per_day FROM cars", -1, &stmt, nullptr) == SQLITE_OK) {
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            const char* id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
            const char* title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const char* brand = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
            const char* type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
            int status = sqlite3_column_int(stmt, 4);
            double price = sqlite3_column_double(stmt, 5);

            std::string sid = id ? id : "";
            Car* car = new Car(sid, title ? title : "", brand ? brand : "", type ? type : "", price);
            Car_pool.push_back(car);

            mVector<Reservation*> res_list;
            mVector<Reservation*>* car_res = car_map.find(sid);
            if (car_res) res_list = *car_res;

            CarSchedule* sched = new CarSchedule(res_list, res_list, static_cast<scheduleStatus>(status));
            CarSchedule_pool.push_back(sched);
            temp_cars.push_back(pair<Car*, CarSchedule*>(car, sched));
        }
        sqlite3_finalize(stmt);
    }

    CarService::getInstance().loadCars(temp_cars);
    s_carIdCounter = static_cast<int>(Car_pool.size());
    s_reservationIdCounter = static_cast<int>(Reservation_pool.size());
}
bool FileManager::uniqeUname(std::string name) {
    return User_index.find(name) == User_index.end();
}

User* FileManager::getUser(const std::string& username) {
    auto it = User_index.find(username);
    if (it == User_index.end()) return nullptr;
    return it->_value;
}

const mVector<User*>& FileManager::getUsers() const {
    return User_pool;
}

User* FileManager::signIn(std::string username, std::string password) {
    User* user = getUser(username);
    if (!user || user->is_blocked() || user->get_hashedpass() != password) return nullptr;
    return user;
}

User* FileManager::signUp_customer(std::string username, std::string password) {
    if (!uniqeUname(username)) return nullptr;
    mVector<Reservation*> empty_res;
    Customer* c = new Customer(username, password, empty_res);
    User_pool.push_back(c);
    User_index.add(username, c);
    return c;
}

User* FileManager::Add_staff(std::string username, std::string password) {
    if (!uniqeUname(username)) return nullptr;
    Staff* s = new Staff(username, password);
    User_pool.push_back(s);
    User_index.add(username, s);
    return s;
}

User* FileManager::Add_maintence(std::string username, std::string password) {
    if (!uniqeUname(username)) return nullptr;
    Maintenance* m = new Maintenance(username, password);
    User_pool.push_back(m);
    User_index.add(username, m);
    return m;
}

User* FileManager::Add_manager(std::string username, std::string password) {
    if (!uniqeUname(username)) return nullptr;
    Manager* mgr = new Manager(username, password);
    User_pool.push_back(mgr);
    User_index.add(username, mgr);
    return mgr;
}

static std::string next_car_id() {
    return "C" + std::to_string(++s_carIdCounter);
}

static std::string next_reservation_id() {
    return "R" + std::to_string(++s_reservationIdCounter);
}

pair<Car*, CarSchedule*> FileManager::createCar() {
    std::string id = next_car_id();
    Car* car = new Car(id, "", "", "", 0);
    mVector<Reservation*> empty_res, empty_wait;
    CarSchedule* sched = new CarSchedule(empty_res, empty_wait, scheduleStatus::Available);
    Car_pool.push_back(car);
    CarSchedule_pool.push_back(sched);
    return pair<Car*, CarSchedule*>(car, sched);
}

void FileManager::removeCar(const std::string& carid) {
    CarService::getInstance().removeCar(carid);
    for (size_t i = 0; i < Car_pool.size(); ++i) {
        if (Car_pool[i] && Car_pool[i]->_id == carid) {
            delete Car_pool[i];
            Car_pool[i] = nullptr;
            if (i < CarSchedule_pool.size() && CarSchedule_pool[i]) {
                delete CarSchedule_pool[i];
                CarSchedule_pool[i] = nullptr;
            }
            if (i == Car_pool.size() - 1) {
                Car_pool.pop_back();
                if (i < CarSchedule_pool.size()) CarSchedule_pool.pop_back();
            } else {
                Car_pool[i] = Car_pool[Car_pool.size() - 1];
                Car_pool.pop_back();
                if (i < CarSchedule_pool.size()) {
                    CarSchedule_pool[i] = CarSchedule_pool[CarSchedule_pool.size() - 1];
                    CarSchedule_pool.pop_back();
                }
            }
            return;
        }
    }
}

Reservation* FileManager::Create_Reservation(const std::string& customer_id, const std::string& car_id,
                                            const Date& start, const Date& end, const Date& request) {
    std::string id = next_reservation_id();
    Reservation* r = new Reservation(id, car_id, customer_id, start, end, request,
                                    Reservation_Status::InQueue, false);
    return r;
}

void FileManager::AddReservationToPool(Reservation* r) {
    if (r) Reservation_pool.push_back(r);
}

void FileManager::removeReservationFromPool(Reservation* r) {
    if (!r) return;
    for (size_t i = 0; i < Reservation_pool.size(); ++i) {
        if (Reservation_pool[i] == r) {
            if (i == Reservation_pool.size() - 1)
                Reservation_pool.pop_back();
            else {
                Reservation_pool[i] = Reservation_pool[Reservation_pool.size() - 1];
                Reservation_pool.pop_back();
            }
            delete r;
            return;
        }
    }
}

void FileManager::SaveFile() {
    if (!db) return;

    char* errMsg = nullptr;
    sqlite3_exec(db, "DELETE FROM payment_log", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM reservations", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM customers", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM cars", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM staff", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM maintenance", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(db, "DELETE FROM managers", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }

    sqlite3_stmt* stmt = nullptr;

    for (size_t i = 0; i < User_pool.size(); ++i) {
        User* u = User_pool[i];
        if (!u) continue;
        std::string role = u->get_role();
        std::string id = u->get_username();
        std::string uname = u->get_username();
        std::string hpass = u->get_hashedpass();
        int blocked = u->is_blocked() ? 1 : 0;

        if (role == "Manager") {
            if (sqlite3_prepare_v2(db, "INSERT INTO managers (id, username, hashed_pass) VALUES (?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
            sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, uname.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, hpass.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            stmt = nullptr;
        } else if (role == "Maintenance") {
            if (sqlite3_prepare_v2(db, "INSERT INTO maintenance (id, username, hashed_pass, blocked) VALUES (?,?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
            sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, uname.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, hpass.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 4, blocked);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            stmt = nullptr;
        } else if (role == "Staff") {
            if (sqlite3_prepare_v2(db, "INSERT INTO staff (id, username, hashed_pass, blocked) VALUES (?,?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
            sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, uname.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, hpass.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 4, blocked);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            stmt = nullptr;
        } else if (role == "Customer") {
            Customer* c = static_cast<Customer*>(u);
            double debit = c->get_debit();
            if (sqlite3_prepare_v2(db, "INSERT INTO customers (id, username, hashed_pass, block, debit, paied_log) VALUES (?,?,?,?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
            sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, uname.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, hpass.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 4, blocked);
            sqlite3_bind_double(stmt, 5, debit);
            sqlite3_bind_text(stmt, 6, "", -1, SQLITE_TRANSIENT);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            stmt = nullptr;

            const mVector<std::string>& logs = c->get_paied_log();
            for (size_t k = 0; k < logs.size(); ++k) {
                if (sqlite3_prepare_v2(db, "INSERT INTO payment_log (customer_id, info) VALUES (?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
                sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_bind_text(stmt, 2, logs[k].c_str(), -1, SQLITE_TRANSIENT);
                sqlite3_step(stmt);
                sqlite3_finalize(stmt);
                stmt = nullptr;
            }
        }
    }

    for (size_t i = 0; i < Car_pool.size(); ++i) {
        Car* car = Car_pool[i];
        CarSchedule* sched = (i < CarSchedule_pool.size()) ? CarSchedule_pool[i] : nullptr;
        if (!car) continue;
        int status_col = sched ? static_cast<int>(sched->status()) : 1;
        if (sqlite3_prepare_v2(db, "INSERT INTO cars (id, title, brand, type, status, price_per_day) VALUES (?,?,?,?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
        sqlite3_bind_text(stmt, 1, car->_id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, car->_title.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, car->_brand.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, car->_type.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 5, status_col);
        sqlite3_bind_double(stmt, 6, car->_price_per_day);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
        stmt = nullptr;
    }

    for (size_t i = 0; i < User_pool.size(); ++i) {
        User* u = User_pool[i];
        if (!u || u->get_role() != "Customer") continue;
        Customer* c = static_cast<Customer*>(u);
        const DoublyList<Reservation*>& resList = c->getReservations();
        for (auto it = resList.begin(); it != resList.end(); ++it) {
            Reservation* r = *it;
            if (!r) continue;
            std::string startdate = r->get_startDate().toDbString();
            std::string enddate = r->get_endDate().toDbString();
            std::string requestdate = r->get_requestDate().toDbString();
            int status_col = static_cast<int>(r->get_status());
            int paid = r->get_paied() ? 1 : 0;
            if (sqlite3_prepare_v2(db, "INSERT INTO reservations (id, customer_id, car_id, startdate, enddate, requestdate, status, paid) VALUES (?,?,?,?,?,?,?,?)", -1, &stmt, nullptr) != SQLITE_OK) continue;
            sqlite3_bind_text(stmt, 1, r->get_id().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 2, r->get_customer().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, r->get_car().c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 4, startdate.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 5, enddate.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 6, requestdate.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_int(stmt, 7, status_col);
            sqlite3_bind_int(stmt, 8, paid);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
            stmt = nullptr;
        }
    }
}

FileManager::FileManager() {
    MKDIR("Data");

    const std::string path = filepath;
    auto run_create = [&path](const char *sql) {
        sqlite3 *conn = nullptr;
        if (sqlite3_open(path.c_str(), &conn) != SQLITE_OK) return;
        char *errMsg = nullptr;
        sqlite3_exec(conn, sql, nullptr, nullptr, &errMsg);
        if (errMsg) sqlite3_free(errMsg);
        sqlite3_close(conn);
    };

    const char *create_cars = R"sql(
        CREATE TABLE IF NOT EXISTS cars (
            id TEXT PRIMARY KEY,
            title TEXT NOT NULL,
            brand TEXT NOT NULL,
            type TEXT NOT NULL,
            status INTEGER NOT NULL DEFAULT 1,
            price_per_day REAL NOT NULL
        );
    )sql";

    const char *create_customers = R"sql(
        CREATE TABLE IF NOT EXISTS customers (
            id TEXT PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            hashed_pass TEXT NOT NULL,
            block INTEGER NOT NULL DEFAULT 0,
            debit REAL NOT NULL DEFAULT 0,
            paied_log TEXT
        );
    )sql";
    const char *create_reservations = R"sql(
        CREATE TABLE IF NOT EXISTS reservations (
            id TEXT PRIMARY KEY,
            customer_id TEXT NOT NULL,
            car_id TEXT NOT NULL,
            startdate TEXT NOT NULL,
            enddate TEXT NOT NULL,
            requestdate TEXT NOT NULL,
            status INTEGER NOT NULL,
            paid INTEGER NOT NULL DEFAULT 0,
            FOREIGN KEY (customer_id) REFERENCES customers(id),
            FOREIGN KEY (car_id) REFERENCES cars(id)
        );
    )sql";

    const char *create_staff = R"sql(
        CREATE TABLE IF NOT EXISTS staff (
            id TEXT PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            hashed_pass TEXT NOT NULL,
            blocked INTEGER NOT NULL DEFAULT 0
        );
    )sql";

    const char *create_maintenance = R"sql(
        CREATE TABLE IF NOT EXISTS maintenance (
            id TEXT PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            hashed_pass TEXT NOT NULL,
            blocked INTEGER NOT NULL DEFAULT 0
        );
    )sql";

    const char *create_managers = R"sql(
        CREATE TABLE IF NOT EXISTS managers (
            id TEXT PRIMARY KEY,
            username TEXT NOT NULL UNIQUE,
            hashed_pass TEXT NOT NULL
        );
    )sql";

    const char *create_payment_log = R"sql(
        CREATE TABLE IF NOT EXISTS payment_log (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            customer_id TEXT NOT NULL,
            info TEXT NOT NULL,
            FOREIGN KEY (customer_id) REFERENCES customers(id)
        );
    )sql";

    auto f1 = std::async(std::launch::async, run_create, create_cars);
    auto f2 = std::async(std::launch::async, run_create, create_customers);
    auto f3 = std::async(std::launch::async, run_create, create_reservations);
    auto f4 = std::async(std::launch::async, run_create, create_staff);
    auto f5 = std::async(std::launch::async, run_create, create_maintenance);
    auto f6 = std::async(std::launch::async, run_create, create_managers);
    auto f7 = std::async(std::launch::async, run_create, create_payment_log);

    f1.get();
    f2.get();
    f3.get();
    f4.get();
    f5.get();
    f6.get();
    f7.get();

    sqlite3_open(filepath.c_str(), &db);
}
