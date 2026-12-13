#ifndef RECOVERYERROR_H
#define RECOVERYERROR_H

#include <exception>

class RecoveryError : public std::exception {
public:
	const char* what() const noexcept override {
		return "Không hoàn tác được thay đổi tệp. Hãy kiểm tra quyền và các tệp .bak.";
	}
};

#endif
