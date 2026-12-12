#ifndef APPLICATION_H
#define APPLICATION_H

#include "ConsoleUI.h"
#include "AuthService.h"
#include "EmployeeService.h"
#include "FileManager.h"
#include <filesystem>
#include <string>
#include <string_view>

class Application {
public:
	/**********************************************************
	 * @Description Kết nối giao diện, dữ liệu và các dịch vụ.
	 **********************************************************/
	Application(ConsoleUI& oUi, std::filesystem::path pathDirectory);
	/**********************************************************
	 * @Description Điều khiển vòng lặp chính của ứng dụng.
	 **********************************************************/
	void run();

private:
	/**********************************************************
	 * @Description Xác thực tài khoản theo vai trò.
	 * @return true để tiếp tục vòng lặp chính; false để kết thúc ứng dụng.
	 **********************************************************/
	bool login(const bool bAdministrator);
	/**********************************************************
	 * @Description Hoàn tất bước đổi mật khẩu khi đăng nhập lần đầu.
	 * @return true nếu có thể tiếp tục vào menu nhân viên; false nếu không.
	 **********************************************************/
	bool completeFirstLogin(const Employee& oEmployee);
	/**********************************************************
	 * @Description Xử lý menu quản trị viên.
	 **********************************************************/
	void adminMenu();
	/**********************************************************
	 * @Description Xử lý menu nhân viên.
	 **********************************************************/
	void employeeMenu(std::string strUsername);
	/**********************************************************
	 * @Description Nhập và lưu mật khẩu mới.
	 **********************************************************/
	void changePassword(std::string_view strUsername);
	/**********************************************************
	 * @Description Nhập và thêm một nhân viên.
	 **********************************************************/
	void addEmployee();
	/**********************************************************
	 * @Description Chọn trường hồ sơ và cập nhật nhân viên.
	 * @return true nếu cập nhật, false nếu người dùng chọn Quay lại.
	 **********************************************************/
	bool updateEmployee();
	/**********************************************************
	 * @Description Xác nhận và xóa một nhân viên.
	 **********************************************************/
	void deleteEmployee();
	/**********************************************************
	 * @Description Hiển thị hồ sơ nhân viên được tìm thấy.
	 **********************************************************/
	void showEmployee(const Employee* pEmployee) const;
	/**********************************************************
	 * @Description Hiển thị danh sách nhân viên.
	 **********************************************************/
	void listEmployees() const;
	ConsoleUI& _oUi;
	FileManager _oFiles;
	EmployeeService _oEmployees;
	AuthService _oAuth;
};

#endif
