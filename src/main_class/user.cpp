#include "../../Include/main_class/user.h"

User::User()
    : _username(), _HashedPassword(), _blocked(false) {
}

User::User(const std::string& username, const std::string& hashedpass)
    : _username(username), _HashedPassword(hashedpass), _blocked(false) {
}

User::~User() = default;

std::string User::get_username() const {
    return _username;
}

std::string User::get_hashedpass() const {
    return _HashedPassword;
}

bool User::is_blocked() const {
    return _blocked;
}

void User::set_username(const std::string& new_uname) {
    _username = new_uname;
}

void User::set_hashedPassword(const std::string& new_hpass) {
    _HashedPassword = new_hpass;
}

void User::set_blocked_status(bool new_status) {
    _blocked = new_status;
}
