#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include <string_view>

class Validation {
public:
	/**********************************************************
	 * @Description Chuẩn hóa tên đăng nhập để so sánh.
	 * @return Tên đăng nhập đã chuyển chữ hoa ASCII thành chữ thường.
	 **********************************************************/
	static std::string normalizeAccountKey(std::string_view strUsername);
	/**********************************************************
	 * @Description Kiểm tra định dạng tên đăng nhập.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidUsername(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra định dạng mật khẩu.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidPassword(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra văn bản UTF-8.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidText(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra họ tên.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidName(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra số điện thoại.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidPhone(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra địa chỉ email.
	 * @return true nếu dữ liệu hợp lệ; false nếu không.
	 **********************************************************/
	static bool isValidEmail(std::string_view strValue);
};

#endif
