#include "User.h"

void User::swapAccount(User& oOther) noexcept {
	this->_strUsername.swap(oOther._strUsername);
	this->_strPassword.swap(oOther._strPassword);
}
