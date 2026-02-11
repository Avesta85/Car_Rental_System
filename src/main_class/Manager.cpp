#include "../../Include/main_class/Manager.h"
#include "../../Include/file/FileManager.h"
#include <filesystem>
#include <fstream>
#include <vector>

namespace {
    using std::string;
    using std::vector;

    // Very simple CSV split: only handles comma separator, no quoting.
    vector<string> split_csv_simple(const string& line) {
        vector<string> fields;
        string cur;
        for (char c : line) {
            if (c == ',') {
                fields.push_back(cur);
                cur.clear();
            } else {
                cur.push_back(c);
            }
        }
        fields.push_back(cur);
        return fields;
    }

    int csv_callback(void* ctx, int col_count, char** col_values, char**) {
        auto* out = static_cast<std::ofstream*>(ctx);
        for (int i = 0; i < col_count; ++i) {
            if (i) *out << ',';
            const char* v = col_values[i];
            if (v) *out << v;
        }
        *out << '\n';
        return 0;
    }

    bool export_table(sqlite3* conn,
                      const string& header,
                      const string& sql,
                      const std::filesystem::path& filePath) {
        std::ofstream out(filePath);
        if (!out.is_open()) return false;
        out << header << '\n';
        char* errMsg = nullptr;
        int rc = sqlite3_exec(conn, sql.c_str(), csv_callback, &out, &errMsg);
        if (errMsg) sqlite3_free(errMsg);
        return rc == SQLITE_OK;
    }
}

Manager::Manager() : User() {}

Manager::Manager(const std::string& username, const std::string& hashedpass)
    : User(username, hashedpass) {}

std::string Manager::get_role() const {
    return "Manager";
}

void Manager::block_user(std::string uid) {
    User* u = FileManager::getInstance().getUser(uid);
    if (u) u->set_blocked_status(true);
}

void Manager::unblock_user(std::string uid) {
    User* u = FileManager::getInstance().getUser(uid);
    if (u) u->set_blocked_status(false);
}

void Manager::TotalReport() {}

void Manager::save_backup(std::string name, std::string path) {
    namespace fs = std::filesystem;

    FileManager::getInstance().SaveFile();

    fs::path root(path);
    fs::path dir = root / name;
    fs::create_directories(dir);

    sqlite3* conn = nullptr;
    const char* dbPath = "./Data/CarSystemData.db";
    if (sqlite3_open(dbPath, &conn) != SQLITE_OK) {
        if (conn) sqlite3_close(conn);
        return;
    }

    export_table(conn,
                 "id,title,brand,type,status,price_per_day",
                 "SELECT id,title,brand,type,status,price_per_day FROM cars",
                 dir / "cars.csv");

    export_table(conn,
                 "id,username,hashed_pass,block,debit,paied_log",
                 "SELECT id,username,hashed_pass,block,debit,paied_log FROM customers",
                 dir / "customers.csv");

    export_table(conn,
                 "id,username,hashed_pass,blocked",
                 "SELECT id,username,hashed_pass,blocked FROM staff",
                 dir / "staff.csv");

    export_table(conn,
                 "id,username,hashed_pass,blocked",
                 "SELECT id,username,hashed_pass,blocked FROM maintenance",
                 dir / "maintenance.csv");

    export_table(conn,
                 "id,username,hashed_pass",
                 "SELECT id,username,hashed_pass FROM managers",
                 dir / "managers.csv");

    export_table(conn,
                 "id,customer_id,car_id,startdate,enddate,requestdate,status,paid",
                 "SELECT id,customer_id,car_id,startdate,enddate,requestdate,status,paid FROM reservations",
                 dir / "reservations.csv");

    export_table(conn,
                 "customer_id,info",
                 "SELECT customer_id,info FROM payment_log",
                 dir / "payment_log.csv");

    sqlite3_close(conn);
}

void Manager::restore_backup(std::string path) {
    namespace fs = std::filesystem;
    fs::path dir(path);

    sqlite3* conn = nullptr;
    const char* dbPath = "./Data/CarSystemData.db";
    if (sqlite3_open(dbPath, &conn) != SQLITE_OK) {
        if (conn) sqlite3_close(conn);
        return;
    }

    char* errMsg = nullptr;
    sqlite3_exec(conn, "DELETE FROM payment_log", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM reservations", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM customers", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM cars", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM staff", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM maintenance", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }
    sqlite3_exec(conn, "DELETE FROM managers", nullptr, nullptr, &errMsg);
    if (errMsg) { sqlite3_free(errMsg); errMsg = nullptr; }

    auto import_table = [&](const fs::path& file,
                            const std::string& insertSql,
                            auto binder) {
        std::ifstream in(file);
        if (!in.is_open()) return;
        std::string line;
        if (!std::getline(in, line)) return; // skip header
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            auto fields = split_csv_simple(line);
            sqlite3_stmt* stmt = nullptr;
            if (sqlite3_prepare_v2(conn, insertSql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
                if (stmt) sqlite3_finalize(stmt);
                continue;
            }
            binder(stmt, fields);
            sqlite3_step(stmt);
            sqlite3_finalize(stmt);
        }
    };

    import_table(dir / "cars.csv",
                 "INSERT INTO cars (id,title,brand,type,status,price_per_day) VALUES (?,?,?,?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 6) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 4, f[3].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_int(stmt, 5, std::stoi(f[4]));
                     sqlite3_bind_double(stmt, 6, std::stod(f[5]));
                 });

    import_table(dir / "customers.csv",
                 "INSERT INTO customers (id,username,hashed_pass,block,debit,paied_log) VALUES (?,?,?,?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 6) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_int(stmt, 4, std::stoi(f[3]));
                     sqlite3_bind_double(stmt, 5, std::stod(f[4]));
                     sqlite3_bind_text(stmt, 6, f[5].c_str(), -1, SQLITE_TRANSIENT);
                 });

    import_table(dir / "staff.csv",
                 "INSERT INTO staff (id,username,hashed_pass,blocked) VALUES (?,?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 4) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_int(stmt, 4, std::stoi(f[3]));
                 });

    import_table(dir / "maintenance.csv",
                 "INSERT INTO maintenance (id,username,hashed_pass,blocked) VALUES (?,?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 4) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_int(stmt, 4, std::stoi(f[3]));
                 });

    import_table(dir / "managers.csv",
                 "INSERT INTO managers (id,username,hashed_pass) VALUES (?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 3) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                 });

    import_table(dir / "reservations.csv",
                 "INSERT INTO reservations (id,customer_id,car_id,startdate,enddate,requestdate,status,paid) "
                 "VALUES (?,?,?,?,?,?,?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 8) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 3, f[2].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 4, f[3].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 5, f[4].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 6, f[5].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_int(stmt, 7, std::stoi(f[6]));
                     sqlite3_bind_int(stmt, 8, std::stoi(f[7]));
                 });

    import_table(dir / "payment_log.csv",
                 "INSERT INTO payment_log (customer_id,info) VALUES (?,?)",
                 [](sqlite3_stmt* stmt, const std::vector<std::string>& f) {
                     if (f.size() < 2) return;
                     sqlite3_bind_text(stmt, 1, f[0].c_str(), -1, SQLITE_TRANSIENT);
                     sqlite3_bind_text(stmt, 2, f[1].c_str(), -1, SQLITE_TRANSIENT);
                 });

    sqlite3_close(conn);

    // بعد از ری‌استور، رم را با فایل منیجر خالی و دوباره لود می‌کنیم.
    FileManager &fm = FileManager::getInstance();
    fm.ClearMemory();
    fm.LoadFile();
}
