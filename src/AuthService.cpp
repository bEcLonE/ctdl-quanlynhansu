#include "AuthService.h"
#include "Validation.h"

#include <stdexcept>

AuthService::AuthService(FileManager& oFiles, EmployeeService& oEmployees)
	: _oEmployees(oEmployees) {
	oFiles.loadAdministrators(this->_oAdmins);
}

bool AuthService::authenticateAdmin(
	std::string_view strUsername, 
	std::string_view strPassword
) const {
	const auto strKey = Validation::normalizeAccountKey(strUsername);
	return this->_oAdmins.find([&](const Administrator& oAccount) {
		return Validation::normalizeAccountKey(oAccount.getUsername()) == strKey && oAccount.matchesPassword(strPassword);
	}) != nullptr;
}

const Employee* AuthService::authenticateEmployee(
	std::string_view strUsername,
	std::string_view strPassword
) const {
	const auto* pEmployee = this->_oEmployees.findEmployee(strUsername);
	return pEmployee && pEmployee->matchesPassword(strPassword) ? pEmployee : nullptr;
}

void AuthService::changePassword(
	std::string_view strUsername,
	std::string_view strCurrent,
	const std::string& strNext,
	std::string_view strConfirmation) {
	auto& oEmployee = this->_oEmployees.requireEmployee(strUsername);
	if (!oEmployee.matchesPassword(strCurrent)) {
		throw std::invalid_argument("Mật khẩu hiện tại không đúng.");
	}
	if (strNext != strConfirmation) {
		throw std::invalid_argument("Mật khẩu xác nhận không khớp.");
	}
	if (!Validation::isValidPassword(strNext) || strNext.size() < Employee::MIN_PASSWORD_LENGTH || strNext == Employee::DEFAULT_PASSWORD
		|| strNext == strCurrent) {
		throw std::invalid_argument("Mật khẩu mới phải có 6–128 ký tự ASCII in được, không có "
			"khoảng trắng và khác mật khẩu hiện tại hoặc mặc định.");
	}
	this->_oEmployees.replacePassword(oEmployee, strNext);
}
