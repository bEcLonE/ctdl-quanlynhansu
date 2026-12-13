#ifndef USER_H
#define USER_H

#include <string>
#include <string_view>
#include <utility>

class User {
public:
	User() = default;
	User(std::string strUsername, std::string strPassword)
		: _strUsername(std::move(strUsername)), _strPassword(std::move(strPassword)) {
	}
	User(const User&) = default;
	~User() = default;
	User& operator=(const User&) = default;

	/**********************************************************
	 * @Description Lấy tên đăng nhập.
	 **********************************************************/
	const std::string& getUsername() const noexcept {
		return this->_strUsername;
	}

	/**********************************************************
	 * @Description So khớp mật khẩu.
	 **********************************************************/
	bool matchesPassword(std::string_view strValue) const noexcept {
		return this->_strPassword == strValue;
	}

protected:
	/**********************************************************
	 * @Description Hoán đổi thông tin tài khoản.
	 **********************************************************/
	void swapAccount(User& oOther) noexcept;

private:
	friend class FileManager;
	friend class EmployeeService;
	std::string _strUsername;
	std::string _strPassword;
};

#endif
