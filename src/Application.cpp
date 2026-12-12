#include "Application.h"
#include "Validation.h"

#include <optional>
#include <stdexcept>
#include <utility>

namespace {
	/**********************************************************
	 * @Description Hiển thị menu chọn trường hồ sơ cần cập nhật.
	 * @return Trường được chọn hoặc std::nullopt khi quay lại.
	 **********************************************************/
	std::optional<ProfileField> selectField(const ConsoleUI& oUi) {
		oUi.clearScreen();
		oUi.showMenu("CHỌN TRƯỜNG HỒ SƠ", {"[1] Họ tên", "[2] Địa chỉ", "[3] Số điện thoại",
			"[4] Email", "[0] Quay lại"});
		switch (oUi.readChoice(0, 4, false)) {
			case 1:
				return ProfileField::NAME;
			case 2:
				return ProfileField::ADDRESS;
			case 3:
				return ProfileField::PHONE;
			case 4:
				return ProfileField::EMAIL;
			default:
				return std::nullopt;
		}
	}
}

Application::Application(ConsoleUI& oUi, std::filesystem::path pathDirectory)
	: _oUi(oUi), _oFiles(std::move(pathDirectory)), _oEmployees(_oFiles), _oAuth(_oFiles, _oEmployees) {
}

void Application::run() {
	for (;;) {
		this->_oUi.showMainMenu();
		const auto iOption = this->_oUi.readChoice(0, 2);
		if (iOption == 0) {
			return;
		}
		if (!this->login(iOption == 1)) {
			return;
		}
	}
}

bool Application::login(const bool bAdministrator) {
	this->_oUi.showPage(bAdministrator ? "ĐĂNG NHẬP QUẢN TRỊ VIÊN" : "ĐĂNG NHẬP NHÂN VIÊN");
	this->_oUi.showMessage("Nhấn Enter ở Username để quay lại.");
	constexpr int MAX_ATTEMPTS = 3;
	for (int iAttempt = 1; iAttempt <= MAX_ATTEMPTS; ++iAttempt) {
		const auto strUsername = this->_oUi.readLine("Username");
		if (strUsername.empty()) {
			return true;
		}
		const auto strPassword = this->_oUi.readPassword("Mật khẩu");
		if (bAdministrator && this->_oAuth.authenticateAdmin(strUsername, strPassword)) {
			this->_oUi.showSuccess("Đăng nhập thành công.");
			this->_oUi.pauseScreen();
			this->adminMenu();
			return true;
		}
		const auto* pEmployee = bAdministrator ? nullptr : this->_oAuth.authenticateEmployee(strUsername, strPassword);
		if (pEmployee) {
			if (!this->completeFirstLogin(*pEmployee)) {
				return true;
			}
			this->employeeMenu(pEmployee->getUsername());
			return true;
		}
		this->_oUi.showError("Sai username hoặc mật khẩu. Số lần còn lại: "
			+ std::to_string(MAX_ATTEMPTS - iAttempt));
	}
	this->_oUi.showWarning(bAdministrator ? "Đã sai 3 lần. Kết thúc phiên đăng nhập quản trị."
			: "Đã sai 3 lần. Thoát chương trình.");
	this->_oUi.pauseScreen();
	return bAdministrator;
}

bool Application::completeFirstLogin(const Employee& oEmployee) {
	if (!oEmployee.matchesPassword(Employee::DEFAULT_PASSWORD)) {
		return true;
	}
	this->_oUi.showPage("ĐỔI MẬT KHẨU LẦN ĐẦU");
	this->_oUi.showWarning("Đăng nhập lần đầu. Cần đổi mật khẩu trước khi vào menu nhân viên.");
	for (;;) {
		try {
			this->changePassword(oEmployee.getUsername());
			this->_oUi.pauseScreen();
			return true;
		} 
		catch (const std::runtime_error& oError) {
			this->_oUi.showError(oError.what());
		} 
		catch (const std::invalid_argument& oError) {
			this->_oUi.showError(oError.what());
		}
		if (!this->_oUi.confirm("Thử lại (Y/N)")) {
			return false;
		}
	}
}

void Application::adminMenu() {
	for (;;) {
		this->_oUi.clearScreen();
		this->_oUi.showMenu("QUẢN TRỊ VIÊN",
			{"[1] Thêm nhân viên", "[2] Xóa nhân viên", "[3] Tìm kiếm nhân viên",
			"[4] Cập nhật nhân viên", "[5] Hiển thị danh sách", "[6] Đăng xuất"});
		try {
			switch (this->_oUi.readChoice(1, 6)) {
				case 1:
					this->addEmployee();
					break;
				case 2:
					this->deleteEmployee();
					break;
				case 3:
					this->_oUi.showPage("TÌM KIẾM NHÂN VIÊN");
					this->showEmployee(this->_oEmployees.findEmployee(this->_oUi.readLine("Username cần tìm")));
					break;
				case 4:
					if (!this->updateEmployee()) {
						continue;
					}
					break;
				case 5:
					this->listEmployees();
					break;
				case 6:
					return;
				default:
					throw std::invalid_argument("Lựa chọn quản trị không hợp lệ.");
			}
		} catch (const std::runtime_error& oError) {
			this->_oUi.showError(oError.what());
		} catch (const std::invalid_argument& oError) {
			this->_oUi.showError(oError.what());
		}
		this->_oUi.pauseScreen();
	}
}

void Application::employeeMenu(std::string strUsername) {
	for (;;) {
		this->_oUi.clearScreen();
		this->_oUi.showMenu("NHÂN VIÊN", {"[1] Xem thông tin cá nhân", "[2] Đổi mật khẩu", "[3] Đăng xuất"});
		try {
			switch (this->_oUi.readChoice(1, 3)) {
				case 1:
					this->_oUi.showPage("HỒ SƠ CÁ NHÂN");
					this->_oUi.show(this->_oEmployees.readProfile(strUsername));
					break;
				case 2:
					this->_oUi.showPage("ĐỔI MẬT KHẨU");
					this->changePassword(strUsername);
					break;
				case 3:
					return;
				default:
					throw std::invalid_argument("Lựa chọn nhân viên không hợp lệ.");
			}
		} catch (const std::runtime_error& oError) {
			this->_oUi.showError(oError.what());
		} catch (const std::invalid_argument& oError) {
			this->_oUi.showError(oError.what());
		}
		this->_oUi.pauseScreen();
	}
}

void Application::changePassword(std::string_view strUsername) {
	const auto strCurrent = this->_oUi.readPassword("Mật khẩu hiện tại");
	this->_oUi.showMessage("Mật khẩu từ 6 ký tự.");
	auto strNext = this->_oUi.readPassword("Mật khẩu mới");
	while (strNext.size() < Employee::MIN_PASSWORD_LENGTH) {
		this->_oUi.showError("Mật khẩu mới phải có ít nhất 6 ký tự.");
		strNext = this->_oUi.readPassword("Mật khẩu mới");
	}
	const auto strConfirmation = this->_oUi.readPassword("Nhập lại mật khẩu mới");
	this->_oAuth.changePassword(strUsername, strCurrent, strNext, strConfirmation);
	this->_oUi.showSuccess("Đã đổi mật khẩu.");
}

void Application::addEmployee() {
	this->_oUi.showPage("THÊM NHÂN VIÊN");
	const auto strUsername = this->_oUi.readLine("Username");
	if (!Validation::isValidUsername(strUsername)) {
		throw std::invalid_argument("Username không hợp lệ. Dùng 1–48 chữ cái ASCII, số, _ hoặc -.");
	}
	if (this->_oEmployees.findEmployee(strUsername)) {
		throw std::invalid_argument("Username đã tồn tại.");
	}
	Employee oEmployee(strUsername, Employee::DEFAULT_PASSWORD);
	oEmployee.setField(ProfileField::NAME, this->_oUi.readLine("Họ và tên"));
	oEmployee.setField(ProfileField::ADDRESS, this->_oUi.readLine("Địa chỉ"));
	oEmployee.setField(ProfileField::PHONE, this->_oUi.readLine("Số điện thoại"));
	oEmployee.setField(ProfileField::EMAIL, this->_oUi.readLine("Email"));
	this->_oEmployees.addEmployee(oEmployee);
	this->_oUi.showSuccess("Đã thêm nhân viên.");
	this->_oUi.showMessage(std::string("Mật khẩu mặc định: ") + Employee::DEFAULT_PASSWORD);
}

bool Application::updateEmployee() {
	this->_oUi.showPage("CẬP NHẬT NHÂN VIÊN");
	const auto strUsername = this->_oUi.readLine("Username cần cập nhật");
	if (!this->_oEmployees.findEmployee(strUsername)) {
		throw std::invalid_argument("Không tìm thấy nhân viên.");
	}
	const auto eField = selectField(this->_oUi);
	if (!eField) {
		return false;
	}
	const auto strValue = this->_oUi.readLine("Giá trị mới");
	this->_oEmployees.updateEmployee(strUsername, *eField, strValue);
	this->_oUi.showSuccess("Đã cập nhật hồ sơ.");
	return true;
}

void Application::deleteEmployee() {
	this->_oUi.showPage("XÓA NHÂN VIÊN");
	const auto strUsername = this->_oUi.readLine("Username cần xóa");
	const auto* pEmployee = this->_oEmployees.findEmployee(strUsername);
	if (!pEmployee) {
		throw std::invalid_argument("Không tìm thấy nhân viên.");
	}
	this->_oUi.show(*pEmployee);
	if (!this->_oUi.confirm("Xác nhận xóa (Y/N)", false)) {
		this->_oUi.showWarning("Đã hủy xóa.");
		return;
	}
	this->_oEmployees.removeEmployee(pEmployee->getUsername());
	this->_oUi.showSuccess("Đã xóa nhân viên.");
}

void Application::showEmployee(const Employee* pEmployee) const {
	if (pEmployee) {
		this->_oUi.show(*pEmployee);
	} else {
		this->_oUi.showWarning("Không tìm thấy nhân viên.");
	}
}

void Application::listEmployees() const {
	this->_oUi.showPage("DANH SÁCH NHÂN VIÊN");
	this->_oUi.showEmployeeTable(this->_oEmployees.getEmployees());
}
