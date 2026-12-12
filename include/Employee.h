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
	/**********************************************************
	 * @Description Khởi tạo đối tượng nhân viên mặc định.
	 **********************************************************/
	Employee() = default;
	/**********************************************************
	 * @Description Khởi tạo nhân viên với tên đăng nhập và mật khẩu.
	 **********************************************************/
	Employee(std::string strUsername, std::string strPassword)
		: User(std::move(strUsername), std::move(strPassword)) {
	}
	/**********************************************************
	 * @Description Sao chép đối tượng nhân viên.
	 **********************************************************/
	Employee(const Employee&) = default;
	/**********************************************************
	 * @Description Hủy đối tượng nhân viên.
	 **********************************************************/
	~Employee() = default;
	/**********************************************************
	 * @Description Gán dữ liệu từ đối tượng nhân viên khác.
	 * @return Tham chiếu đến đối tượng hiện tại.
	 **********************************************************/
	Employee& operator=(const Employee&) = default;

	/**********************************************************
	 * @Description Lấy họ tên.
	 * @return Tham chiếu const đến họ tên của nhân viên.
	 **********************************************************/
	const std::string& getName() const noexcept {
		return this->_strName;
	}

	/**********************************************************
	 * @Description Lấy địa chỉ.
	 * @return Tham chiếu const đến địa chỉ của nhân viên.
	 **********************************************************/
	const std::string& getAddress() const noexcept {
		return this->_strAddress;
	}

	/**********************************************************
	 * @Description Lấy số điện thoại.
	 * @return Tham chiếu const đến số điện thoại của nhân viên.
	 **********************************************************/
	const std::string& getPhone() const noexcept {
		return this->_strPhone;
	}

	/**********************************************************
	 * @Description Lấy email.
	 * @return Tham chiếu const đến email của nhân viên.
	 **********************************************************/
	const std::string& getEmail() const noexcept {
		return this->_strEmail;
	}

	/**********************************************************
	 * @Description Cập nhật một trường hồ sơ sau khi kiểm tra hợp lệ.
	 **********************************************************/
	void setField(const ProfileField eField, std::string strValue);
	/**********************************************************
	 * @Description Hoán đổi hai bản ghi nhân viên.
	 **********************************************************/
	void swap(Employee& oOther) noexcept;

	/**********************************************************
	 * @Description Đọc và kiểm tra bốn trường hồ sơ trước khi cập nhật nhân viên.
	 * @return Luồng nhập; đặt failbit nếu không đọc được hồ sơ hợp lệ.
	 **********************************************************/
	friend std::istream& operator>>(std::istream& oInput, Employee& oEmployee);
	/**********************************************************
	 * @Description Xuất thông tin hồ sơ nhân viên.
	 * @return Tham chiếu đến luồng xuất.
	 **********************************************************/
	friend std::ostream& operator<<(std::ostream& oOutput, const Employee& oEmployee);

private:
	std::string _strName;
	std::string _strAddress;
	std::string _strPhone;
	std::string _strEmail;
};

#endif
