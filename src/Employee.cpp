#include "Employee.h"
#include "Validation.h"
#include "TextIO.h"

#include <initializer_list>
#include <ostream>
#include <stdexcept>

void Employee::setField(const ProfileField eField, std::string strValue) {
	switch (eField) {
		case ProfileField::NAME:
			if (!Validation::isValidName(strValue)) {
				throw std::invalid_argument("Họ tên chỉ được chứa chữ cái và dấu cách.");
			}
			this->_strName = std::move(strValue);
			return;
		case ProfileField::ADDRESS:
			if (!Validation::isValidText(strValue)) {
				throw std::invalid_argument("Địa chỉ không hợp lệ.");
			}
			this->_strAddress = std::move(strValue);
			return;
		case ProfileField::PHONE:
			if (!Validation::isValidPhone(strValue)) {
				throw std::invalid_argument("Số điện thoại phải có đúng 10 chữ số.");
			}
			this->_strPhone = std::move(strValue);
			return;
		case ProfileField::EMAIL:
			if (!Validation::isValidEmail(strValue)) {
				throw std::invalid_argument("Email không hợp lệ.");
			}
			this->_strEmail = std::move(strValue);
			return;
		default:
			throw std::invalid_argument("Trường hồ sơ không hợp lệ.");
	}
}

void Employee::swap(Employee& oOther) noexcept {
	this->swapAccount(oOther);
	this->_strName.swap(oOther._strName);
	this->_strAddress.swap(oOther._strAddress);
	this->_strPhone.swap(oOther._strPhone);
	this->_strEmail.swap(oOther._strEmail);
}

std::istream& operator>>(std::istream& oInput, Employee& oEmployee) {
	Employee oCandidate(oEmployee);
	for (const auto eField : {
		ProfileField::NAME,
		ProfileField::ADDRESS,
		ProfileField::PHONE,
		ProfileField::EMAIL
	}) {
		std::string strLine;
		if (!readLine(oInput, strLine)) {
			oInput.setstate(std::ios::failbit);
			return oInput;
		}
		if (eField == ProfileField::NAME && strLine.compare(0, 3, "\xef\xbb\xbf") == 0) {
			strLine.erase(0, 3);
		}
		try {
			oCandidate.setField(eField, std::move(strLine));
		} catch (const std::invalid_argument&) {
			oInput.setstate(std::ios::failbit);
			return oInput;
		}
	}
	oEmployee.swap(oCandidate);
	return oInput;
}

std::ostream& operator<<(std::ostream& oOutput, const Employee& oEmployee) {
	return oOutput << "Username: " << oEmployee.getUsername() << '\n'
		<< "Họ tên: " << oEmployee.getName() << '\n'
		<< "Địa chỉ: " << oEmployee.getAddress() << '\n'
		<< "Điện thoại: " << oEmployee.getPhone() << '\n'
		<< "Email: " << oEmployee.getEmail() << '\n';
}
