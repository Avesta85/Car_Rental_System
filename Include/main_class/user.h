#pragma once
#include <string>


class User {

public:
	
	// create and delete
	User();
	User(const std::string& username, const std::string& hashedpass);
	virtual ~User() = 0;

	// getter

	std::string get_username() const;
	std::string get_hashedpass() const;
	bool is_blocked() const;

	virtual std::string get_role() const = 0;

	// upd
	void set_username(const std::string& new_uname);
	void set_hashedPassword(const std::string& new_hpass);
	void set_blocked_status(bool new_status);

private:

	std::string _username;
	std::string _HashedPassword;
	bool _blocked;

};