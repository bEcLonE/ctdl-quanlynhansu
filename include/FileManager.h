#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "Employee.h"
#include "Administrator.h"
#include "LinkedList.h"
#include <filesystem>
#include <string>
#include <string_view>

class FileManager {
public:
	/**********************************************************
	 * @Description Mở và khóa thư mục dữ liệu.
	 **********************************************************/
	explicit FileManager(std::filesystem::path pathDirectory);
	/**********************************************************
	 * @Description Giải phóng khóa thư mục dữ liệu.
	 **********************************************************/
	~FileManager();
	FileManager(const FileManager&) = delete;
	FileManager& operator=(const FileManager&) = delete;

private:
	friend class EmployeeService;
	friend class AuthService;

	/**********************************************************
	 * @Description Nạp tài khoản quản trị từ tệp.
	 **********************************************************/
	void loadAdministrators(LinkedList<Administrator>& oAccounts) const;
	/**********************************************************
	 * @Description Nạp tài khoản và hồ sơ nhân viên từ tệp.
	 **********************************************************/
	void loadEmployees(LinkedList<Employee>& oEmployees) const;
	/**********************************************************
	 * @Description Đọc hồ sơ của một nhân viên.
	 * @return Bản sao nhân viên với hồ sơ được đọc từ tệp.
	 **********************************************************/
	Employee readProfile(const Employee& oEmployee) const;
	/**********************************************************
	 * @Description Lưu tài khoản và hồ sơ nhân viên mới.
	 **********************************************************/
	void addEmployee(const LinkedList<Employee>& oEmployees, const Employee& oEmployee);
	/**********************************************************
	 * @Description Xóa tài khoản và hồ sơ nhân viên.
	 **********************************************************/
	void deleteEmployee(const LinkedList<Employee>& oEmployees, const Employee& oEmployee);
	/**********************************************************
	 * @Description Ghi lại hồ sơ nhân viên.
	 **********************************************************/
	void updateProfile(const Employee& oEmployee);
	/**********************************************************
	 * @Description Ghi lại danh sách tài khoản sau khi đổi mật khẩu.
	 **********************************************************/
	void updatePassword(const LinkedList<Employee>& oEmployees, const Employee& pReplacement);

	/**********************************************************
	 * @Description Tạo nội dung tệp tài khoản nhân viên.
	 * @return Chuỗi nội dung danh sách tài khoản nhân viên.
	 **********************************************************/
	static std::string buildCredentials(const LinkedList<Employee>& oEmployees,
		const Employee* pReplacement, std::string_view strSkip);
	std::filesystem::path _oDirectory;
#ifdef _WIN32
	void* _hLock = nullptr;
#else
	int _hLock = -1;
#endif
};

#endif
