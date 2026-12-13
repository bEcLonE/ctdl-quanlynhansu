#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "User.h"
#include "ProfileField.h"
#include <cstddef>
#include <iosfwd>
#include <string>
#include <utility>

class Employee : public User {
public:
	static constexpr const char* DEFAULT_PASSWORD = "111111";
	static constexpr std::size_t MIN_PASSWORD_LENGTH = 6;
	Employee() = default;
	Employee(std::string strUsername, std::string strPassword)
		: User(std::move(strUsername), std::move(strPassword)) {
	}
	Employee(const Employee&) = default;
	~Employee() = default;
	Employee& operator=(const Employee&) = default;

	/**********************************************************
	 * @Description Lấy họ tên.
	 **********************************************************/
	const std::string& getName() const noexcept {
		return this->_strName;
	}

	/**********************************************************
	 * @Description Lấy địa chỉ.
	 **********************************************************/
	const std::string& getAddress() const noexcept {
		return this->_strAddress;
	}

	/**********************************************************
	 * @Description Lấy số điện thoại.
	 **********************************************************/
	const std::string& getPhone() const noexcept {
		return this->_strPhone;
	}

	/**********************************************************
	 * @Description Lấy email.
	 **********************************************************/
	const std::string& getEmail() const noexcept {
		return this->_strEmail;
	}

	/**********************************************************
	 * @Description Cập nhật một trường hồ sơ sau khi kiểm tra hợp lệ.
	 **********************************************************/
	void setField(ProfileField eField, std::string strValue);
	/**********************************************************
	 * @Description Hoán đổi hai bản ghi nhân viên.
	 **********************************************************/
	void swap(Employee& oOther) noexcept;

	friend std::istream& operator>>(std::istream& oInput, Employee& oEmployee);
	friend std::ostream& operator<<(std::ostream& oOutput, const Employee& oEmployee);

private:
	std::string _strName;
	std::string _strAddress;
	std::string _strPhone;
	std::string _strEmail;
};

#endif
