#pragma once
#include <string>
#include "user.h"

class Manager final : public User {
public:
    Manager();
    Manager(const std::string& username, const std::string& hashedpass);

    std::string get_role() const override;

    void TotalReport();
    void save_backup(std::string name ,std::string path);
    void restore_backup(std::string path);
    void block_user(std::string uid);
    void unblock_user(std::string uid);
};