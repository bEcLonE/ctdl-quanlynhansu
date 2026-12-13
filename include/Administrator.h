#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include "User.h"
#include <utility>

class Administrator : public User {
public:
	Administrator() = default;
	Administrator(std::string strUsername, std::string strPassword)
		: User(std::move(strUsername), std::move(strPassword)) {
	}
	Administrator(const Administrator&) = default;
	~Administrator() = default;
	Administrator& operator=(const Administrator&) = default;
};

#endif
