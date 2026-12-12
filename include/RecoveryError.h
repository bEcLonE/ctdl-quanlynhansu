#ifndef RECOVERYERROR_H
#define RECOVERYERROR_H

#include <exception>

class RecoveryError : public std::exception {
public:
	/**********************************************************
	 * @Description Cung cấp thông báo lỗi khi không thể hoàn tác thay đổi tệp.
	 * @return Con trỏ đến chuỗi thông báo lỗi.
	 **********************************************************/
	const char* what() const noexcept override {
		return "Không hoàn tác được thay đổi tệp. Hãy kiểm tra quyền và các tệp .bak.";
	}
};

#endif
