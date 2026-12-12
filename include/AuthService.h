#ifndef AUTHSERVICE_H
#define AUTHSERVICE_H

#include "EmployeeService.h"
#include "Administrator.h"
#include <string_view>
#include <string>

class AuthService {
public:
	/**********************************************************
	 * @Description Nạp tài khoản quản trị và liên kết dịch vụ nhân viên.
	 **********************************************************/
	AuthService(FileManager& oFiles, EmployeeService& oEmployees);
	/**********************************************************
	 * @Description Xác thực tài khoản quản trị viên.
	 * @return true nếu đúng tên đăng nhập và mật khẩu quản trị.
	 **********************************************************/
	bool authenticateAdmin(std::string_view strUsername, std::string_view strPassword) const;
	/**********************************************************
	 * @Description Xác thực tài khoản nhân viên.
	 * @return Con trỏ nhân viên nếu hợp lệ; nullptr nếu thất bại.
	 **********************************************************/
	const Employee* authenticateEmployee(std::string_view strUsername, std::string_view strPassword) const;
	/**********************************************************
	 * @Description Kiểm tra và thay đổi mật khẩu nhân viên.
	 * @attention Ném ngoại lệ khi mật khẩu hiện tại, mật khẩu mới hoặc xác nhận không hợp lệ.
	 **********************************************************/
	void changePassword(std::string_view strUsername, std::string_view strCurrent,
		const std::string& strNext, std::string_view strConfirmation);

private:
	LinkedList<Administrator> _oAdmins;
	EmployeeService& _oEmployees;
};

#endif
