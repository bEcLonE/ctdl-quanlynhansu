#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include "Employee.h"
#include "LinkedList.h"
#include <initializer_list>
#include <string>
#include <string_view>

class ConsoleUI {
public:
	/**********************************************************
	 * @Description Ghi nhớ cấu hình console ban đầu.
	 **********************************************************/
	ConsoleUI();
	/**********************************************************
	 * @Description Khôi phục cấu hình console khi kết thúc.
	 **********************************************************/
	~ConsoleUI();
	ConsoleUI(const ConsoleUI&) = delete;
	ConsoleUI& operator=(const ConsoleUI&) = delete;

	/**********************************************************
	 * @Description Vẽ menu với tiêu đề và các lựa chọn.
	 **********************************************************/
	void showMenu(std::string_view strTitle, std::initializer_list<std::string_view> arrOptions) const;
	/**********************************************************
	 * @Description Vẽ màn hình chính.
	 **********************************************************/
	void showMainMenu() const;
	/**********************************************************
	 * @Description Vẽ trang có tiêu đề.
	 **********************************************************/
	void showPage(std::string_view strTitle) const;
	/**********************************************************
	 * @Description Xóa màn hình console.
	 **********************************************************/
	void clearScreen() const;
	/**********************************************************
	 * @Description Chờ người dùng quay lại menu.
	 **********************************************************/
	void pauseScreen() const;
	/**********************************************************
	 * @Description Hiển thị danh sách nhân viên dưới dạng bảng.
	 **********************************************************/
	void showEmployeeTable(const LinkedList<Employee>& lstEmployees) const;
	/**********************************************************
	 * @Description Đọc lựa chọn trong khoảng hợp lệ.
	 * @return Số nguyên nằm trong [iMinimum, iMaximum].
	 * @attention Ném invalid_argument nếu bRetry = false và nhập sai.
	 **********************************************************/
	int readChoice(const int iMinimum, const int iMaximum, const bool bRetry = true) const;
	/**********************************************************
	 * @Description Đọc một dòng văn bản.
	 * @return Chuỗi UTF-8 được nhập, có thể rỗng.
	 * @attention Ném EndOfInput khi hết luồng đầu vào.
	 **********************************************************/
	std::string readLine(std::string_view strPrompt) const;
	/**********************************************************
	 * @Description Đọc mật khẩu và che ký tự khi nhập tương tác.
	 * @return Chuỗi mật khẩu vừa được nhập.
	 **********************************************************/
	std::string readPassword(std::string_view strPrompt) const;
	/**********************************************************
	 * @Description Đọc câu trả lời xác nhận.
	 * @return true nếu người dùng đồng ý, false nếu từ chối.
	 **********************************************************/
	bool confirm(std::string_view strPrompt, const bool bRetry = true) const;
	/**********************************************************
	 * @Description Hiển thị chi tiết nhân viên.
	 **********************************************************/
	void show(const Employee& oEmployee) const;
	/**********************************************************
	 * @Description In thông báo thông thường.
	 **********************************************************/
	void showMessage(std::string_view strMessage) const;
	/**********************************************************
	 * @Description In thông báo thành công.
	 **********************************************************/
	void showSuccess(std::string_view strMessage) const;
	/**********************************************************
	 * @Description In thông báo lỗi.
	 **********************************************************/
	void showError(std::string_view strMessage) const;
	/**********************************************************
	 * @Description In cảnh báo.
	 **********************************************************/
	void showWarning(std::string_view strMessage) const;

private:
	enum class Tone {
		DEFAULT,
		BLUE,
		CYAN,
		WHITE,
		GREEN,
		YELLOW,
		RED
	};
	/**********************************************************
	 * @Description Lấy chiều rộng console.
	 * @return Chiều rộng console tính theo số cột.
	 **********************************************************/
	int getColumns() const noexcept;
	/**********************************************************
	 * @Description Kiểm tra console tương tác.
	 * @return true nếu console hỗ trợ nhập xuất tương tác.
	 **********************************************************/
	bool isInteractive() const noexcept;
	/**********************************************************
	 * @Description In trạng thái theo màu.
	 **********************************************************/
	void showStatus(const Tone eTone, std::string_view strLabel, std::string_view strMessage) const;
	/**********************************************************
	 * @Description Đặt màu chữ console.
	 **********************************************************/
	void setColor(const Tone eTone) const;
#ifdef _WIN32
	void* _pInput = nullptr;
	void* _pOutput = nullptr;
	unsigned short _wOriginalColor = 0;
	unsigned int _uOriginalOutputEncoding = 0;
	unsigned long _ulOriginalOutputMode = 0;
	bool _bVirtualTerminal = false;
	bool _bInteractiveInput = false;
	bool _bInteractiveOutput = false;
#endif
};

#endif
