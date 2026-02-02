#include "main_class/user.h"


inline User::User() : _username("empty"), _HashedPassword("none"), _blocked(true) { ; }

inline User::User(const std::string& username, const std::string& hashedpass)
	:_username(username), _HashedPassword(hashedpass), _blocked(false)
{
	;
}

inline std::string User::get_username() const
{
	return _username;
}

inline std::string User::get_hashedpass() const {
	return _HashedPassword;
}

inline bool User::is_blocked() const
{
	return _blocked;
}

// upd
inline void User::set_username(const std::string& new_uname) {
	_username = new_uname;
}

inline void User::set_hashedPassword(const std::string& new_hpass) {
	_HashedPassword = new_hpass;
}

inline void User::set_blocked_status(bool new_status) {
	_blocked = new_status;
}
