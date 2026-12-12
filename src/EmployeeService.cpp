#include "EmployeeService.h"
#include "Validation.h"

#include <stdexcept>
#include <utility>

EmployeeService::EmployeeService(FileManager& oFiles) : _oFiles(oFiles) {
	this->_oFiles.loadEmployees(this->_oEmployees);
	this->_oEmployees.traverseMutable([&](Employee& oEmployee) {
		this->_oTreeIndex.insert(Validation::normalizeAccountKey(oEmployee.getUsername()), &oEmployee);
	});
}

const Employee* EmployeeService::findEmployee(std::string_view strUsername) const {
	const auto pItem = this->_oTreeIndex.search(Validation::normalizeAccountKey(strUsername));
	return pItem ? *pItem : nullptr;
}

const Employee* EmployeeService::linearSearch(std::string_view strUsername) const {
	const auto strKey = Validation::normalizeAccountKey(strUsername);
	return this->_oEmployees.find([&](const Employee& oEmployee) {
		return Validation::normalizeAccountKey(oEmployee.getUsername()) == strKey;
	});
}

void EmployeeService::addEmployee(const Employee& oEmployee) {
	if (!Validation::isValidUsername(oEmployee.getUsername()) 
		|| !oEmployee.matchesPassword(Employee::DEFAULT_PASSWORD)
		|| !Validation::isValidName(oEmployee.getName()) 
		|| !Validation::isValidText(oEmployee.getAddress())
		|| !Validation::isValidPhone(oEmployee.getPhone()) 
		|| !Validation::isValidEmail(oEmployee.getEmail())) {
		throw std::invalid_argument("Thông tin nhân viên mới không hợp lệ.");
	}
	const auto strKey = Validation::normalizeAccountKey(oEmployee.getUsername());
	if (this->_oTreeIndex.search(strKey)) {
		throw std::invalid_argument("Username đã tồn tại.");
	}
	auto& oInserted = this->_oEmployees.insertTail(oEmployee);
	try {
		this->_oTreeIndex.insert(strKey, &oInserted);
		this->_oFiles.addEmployee(this->_oEmployees, oInserted);
	} catch (...) {
		this->_oTreeIndex.remove(strKey);
		this->_oEmployees.removeByKey([&](const Employee& oEntry) {
			return &oEntry == &oInserted;
		});
		throw;
	}
}

void EmployeeService::removeEmployee(std::string_view strUsername) {
	auto& oEmployee = this->requireEmployee(strUsername);
	const auto strKey = Validation::normalizeAccountKey(oEmployee.getUsername());
	this->_oFiles.deleteEmployee(this->_oEmployees, oEmployee);
	this->_oTreeIndex.remove(strKey);
	this->_oEmployees.removeByKey([&](const Employee& oEntry) {
		return &oEntry == &oEmployee;
	});
}

void EmployeeService::updateEmployee(
	std::string_view strUsername,
	const ProfileField eField,
	std::string strValue) {
	auto& oEmployee = this->requireEmployee(strUsername);
	auto oReplacement = oEmployee;
	oReplacement.setField(eField, std::move(strValue));
	if (oReplacement.getName() == oEmployee.getName() && oReplacement.getAddress() == oEmployee.getAddress()
		&& oReplacement.getPhone() == oEmployee.getPhone() && oReplacement.getEmail() == oEmployee.getEmail()) {
		throw std::invalid_argument("Giá trị mới phải khác giá trị hiện tại.");
	}
	this->_oFiles.updateProfile(oReplacement);
	oEmployee.swap(oReplacement);
}

void EmployeeService::sortByName() {
	this->_oEmployees.sort([](const Employee& oFirst, const Employee& oSecond) noexcept {
		return oFirst.getName() < oSecond.getName();
	});
}

Employee EmployeeService::readProfile(std::string_view strUsername) const {
	return this->_oFiles.readProfile(this->requireEmployee(strUsername));
}

Employee& EmployeeService::requireEmployee(std::string_view strUsername) {
	const auto pItem = this->_oTreeIndex.search(Validation::normalizeAccountKey(strUsername));
	if (!pItem) {
		throw std::invalid_argument("Không tìm thấy nhân viên.");
	}
	return **pItem;
}

const Employee& EmployeeService::requireEmployee(std::string_view strUsername) const {
	const auto pItem = this->_oTreeIndex.search(Validation::normalizeAccountKey(strUsername));
	if (!pItem) {
		throw std::invalid_argument("Không tìm thấy nhân viên.");
	}
	return **pItem;
}

void EmployeeService::replacePassword(Employee& oEmployee, const std::string& strPassword) {
	auto oReplacement = oEmployee;
	oReplacement._strPassword = strPassword;
	this->_oFiles.updatePassword(this->_oEmployees, oReplacement);
	oEmployee.swap(oReplacement);
}
