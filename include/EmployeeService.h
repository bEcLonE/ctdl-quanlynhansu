#ifndef EMPLOYEESERVICE_H
#define EMPLOYEESERVICE_H

#include "FileManager.h"
#include "AvlTree.h"
#include <string_view>

class EmployeeService {
public:
	/**********************************************************
	 * @Description Nạp danh sách nhân viên và tạo chỉ mục AVL.
	 **********************************************************/
	explicit EmployeeService(FileManager& oFiles);
	EmployeeService(const EmployeeService&) = delete;
	EmployeeService& operator=(const EmployeeService&) = delete;

	/**********************************************************
	 * @Description Tra cứu nhân viên bằng chỉ mục AVL.
	 * @return Con trỏ đến nhân viên, hoặc nullptr nếu không tìm thấy.
	 **********************************************************/
	const Employee* findEmployee(std::string_view strUsername) const;
	/**********************************************************
	 * @Description Tìm tuần tự nhân viên trong danh sách liên kết.
	 * @return Con trỏ đến nhân viên, hoặc nullptr nếu không tìm thấy.
	 **********************************************************/
	const Employee* linearSearch(std::string_view strUsername) const;
	/**********************************************************
	 * @Description Thêm nhân viên vào bộ nhớ và tệp.
	 **********************************************************/
	void addEmployee(const Employee& oEmployee);
	/**********************************************************
	 * @Description Xóa nhân viên khỏi bộ nhớ và tệp.
	 **********************************************************/
	void removeEmployee(std::string_view strUsername);
	/**********************************************************
	 * @Description Cập nhật một trường hồ sơ.
	 **********************************************************/
	void updateEmployee(std::string_view strUsername, const ProfileField eField, std::string strValue);
	/**********************************************************
	 * @Description Sắp xếp nhân viên theo họ tên.
	 **********************************************************/
	void sortByName();
	/**********************************************************
	 * @Description Đọc lại hồ sơ nhân viên từ tệp.
	 * @return Bản sao hồ sơ đã đọc và kiểm tra hợp lệ.
	 * @attention Ném ngoại lệ nếu hồ sơ không tồn tại hoặc dữ liệu sai.
	 **********************************************************/
	Employee readProfile(std::string_view strUsername) const;
	/**********************************************************
	 * @Description Lấy danh sách nhân viên.
	 * @return Tham chiếu const đến danh sách nhân viên.
	 **********************************************************/
	const LinkedList<Employee>& getEmployees() const noexcept {
		return this->_oEmployees;
	}

	/**********************************************************
	 * @Description Lấy chỉ mục AVL.
	 * @return Tham chiếu const đến cây chỉ mục AVL.
	 **********************************************************/
	const AvlTree<Employee*>& getIndex() const noexcept {
		return this->_oTreeIndex;
	}

private:
	friend class AuthService;
	/**********************************************************
	 * @Description Lấy nhân viên hoặc báo lỗi khi không có.
	 * @return Tham chiếu đến nhân viên đang được quản lý.
	 * @attention Ném invalid_argument nếu không tìm thấy tài khoản.
	 **********************************************************/
	Employee& requireEmployee(std::string_view strUsername);
	/**********************************************************
	 * @Description Lấy nhân viên ở chế độ chỉ đọc hoặc báo lỗi khi không có.
	 * @return Tham chiếu const đến nhân viên đang được quản lý.
	 * @attention Ném invalid_argument nếu không tìm thấy tài khoản.
	 **********************************************************/
	const Employee& requireEmployee(std::string_view strUsername) const;
	/**********************************************************
	 * @Description Ghi và cập nhật mật khẩu của nhân viên.
	 **********************************************************/
	void replacePassword(Employee& oEmployee, const std::string& strPassword);
	FileManager& _oFiles;
	LinkedList<Employee> _oEmployees;
	AvlTree<Employee*> _oTreeIndex;
};

#endif
