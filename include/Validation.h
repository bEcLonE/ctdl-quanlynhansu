#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include <string_view>

class Validation {
public:
	/**********************************************************
	 * @Description Chuẩn hóa tên đăng nhập để so sánh.
	 **********************************************************/
	static std::string normalizeAccountKey(std::string_view strUsername);
	/**********************************************************
	 * @Description Kiểm tra định dạng tên đăng nhập.
	 **********************************************************/
	static bool isValidUsername(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra định dạng mật khẩu.
	 **********************************************************/
	static bool isValidPassword(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra văn bản UTF-8.
	 **********************************************************/
	static bool isValidText(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra họ tên.
	 **********************************************************/
	static bool isValidName(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra số điện thoại.
	 **********************************************************/
	static bool isValidPhone(std::string_view strValue);
	/**********************************************************
	 * @Description Kiểm tra địa chỉ email.
	 **********************************************************/
	static bool isValidEmail(std::string_view strValue);
};

#endif
