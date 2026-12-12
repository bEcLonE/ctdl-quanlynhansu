#ifndef USER_H
#define USER_H

#include <string>
#include <string_view>
#include <utility>

class User {
public:
	/**********************************************************
	 * @Description Khởi tạo đối tượng người dùng mặc định.
	 **********************************************************/
	User() = default;
	/**********************************************************
	 * @Description Khởi tạo người dùng với tên đăng nhập và mật khẩu.
	 **********************************************************/
	User(std::string strUsername, std::string strPassword)
		: _strUsername(std::move(strUsername)), _strPassword(std::move(strPassword)) {
	}
	/**********************************************************
	 * @Description Sao chép đối tượng người dùng.
	 **********************************************************/
	User(const User&) = default;
	/**********************************************************
	 * @Description Hủy đối tượng người dùng.
	 **********************************************************/
	~User() = default;
	/**********************************************************
	 * @Description Gán dữ liệu từ đối tượng người dùng khác.
	 * @return Tham chiếu đến đối tượng hiện tại.
	 **********************************************************/
	User& operator=(const User&) = default;

	/**********************************************************
	 * @Description Lấy tên đăng nhập.
	 * @return Tham chiếu const đến tên đăng nhập.
	 **********************************************************/
	const std::string& getUsername() const noexcept {
		return this->_strUsername;
	}

	/**********************************************************
	 * @Description So khớp mật khẩu.
	 * @return true nếu mật khẩu trùng khớp; false nếu không.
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
