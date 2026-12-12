#include "FileManager.h"
#include "Validation.h"
#include "RecoveryError.h"
#include "AvlTree.h"
#include "TextIO.h"

#include <cstddef>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <utility>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace {
	constexpr const char* ADMIN_FILE = "Administrators.txt";
	constexpr const char* EMPLOYEE_FILE = "Employees.txt";
	constexpr std::size_t MIN_ADMINISTRATORS = 3;

	/**********************************************************
	 * @Description Tạo thông điệp lỗi kèm đường dẫn nguồn.
	 * @return Đối tượng runtime_error có đường dẫn phục vụ chẩn đoán.
	 **********************************************************/
	std::runtime_error fileError(const fs::path& pathFile, const char* szMessage) {
		return std::runtime_error(std::string(szMessage) + " [" + pathFile.u8string() + "]");
	}

	/**********************************************************
	 * @Description Xác minh đường dẫn trỏ tới tệp thường.
	 * @return true nếu là tệp thường; false nếu tệp chưa tồn tại.
	 * @attention Ném ngoại lệ nếu đường dẫn không phải tệp thường.
	 **********************************************************/
	bool isRegularFile(const fs::path& pathFile) {
		const auto oStatus = fs::symlink_status(pathFile);
		if (oStatus.type() == fs::file_type::not_found) {
			return false;
		}
		if (!fs::is_regular_file(oStatus)) {
			throw fileError(pathFile, "Đường dẫn phải là tệp thường");
		}
		return true;
	}

	/**********************************************************
	 * @Description Mở tệp đầu vào ở chế độ nhị phân.
	 * @return Luồng nhập đã mở ở chế độ nhị phân.
	 * @attention Ném ngoại lệ nếu thiếu tệp hoặc không mở được.
	 **********************************************************/
	std::ifstream openInput(const fs::path& pathFile) {
		if (!isRegularFile(pathFile)) {
			throw fileError(pathFile, "Thiếu tệp");
		}
		std::ifstream oInput(pathFile, std::ios::binary);
		if (!oInput) {
			throw fileError(pathFile, "Không mở được tệp");
		}
		return oInput;
	}

	/**********************************************************
	 * @Description Ghi toàn bộ nội dung và xác nhận thành công sau khi đóng.
	 * @attention Ném ngoại lệ khi thao tác ghi hoặc đóng thất bại.
	 **********************************************************/
	void writeFile(const fs::path& pathFile, const std::string& strContent) {
		std::ofstream oOutput(pathFile, std::ios::binary | std::ios::trunc);
		oOutput.write(strContent.data(), static_cast<std::streamsize>(strContent.size()));
		oOutput.close();
		if (!oOutput) {
			throw fileError(pathFile, "Không ghi được tệp");
		}
	}

	/**********************************************************
	 * @Description Đọc và kiểm tra từng tài khoản trong tệp, gọi visitor cho bản ghi hợp lệ.
	 * @attention Ném ngoại lệ nếu trùng username hoặc dữ liệu sai.
	 **********************************************************/
	template<class Visitor>
	void readAccounts(const fs::path& pathFile, Visitor fnVisit) {
		auto oInput = openInput(pathFile);
		AvlTree<bool> oSeen;
		std::string strLine;
		std::size_t nNumber = 0;
		while (readLine(oInput, strLine)) {
			if (++nNumber == 1 && strLine.compare(0, 3, "\xef\xbb\xbf") == 0) {
				strLine.erase(0, 3);
			}
			if (strLine.empty()) {
				continue;
			}
			std::istringstream oRow(strLine);
			std::string strUsername;
			std::string strPassword;
			std::string strExtra;
			if (!(oRow >> strUsername >> strPassword) || oRow >> strExtra || !Validation::isValidUsername(strUsername)
				|| !Validation::isValidPassword(strPassword)
				|| !oSeen.insert(Validation::normalizeAccountKey(strUsername), true)) {
				throw std::runtime_error(pathFile.u8string() + ": tài khoản sai hoặc trùng ở dòng "
					+ std::to_string(nNumber));
			}
			fnVisit(strUsername, strPassword);
		}
		if (oInput.bad() || !oInput.eof()) {
			throw fileError(pathFile, "Lỗi đọc tài khoản");
		}
	}

	/**********************************************************
	 * @Description Tạo nội dung bốn dòng để lưu hồ sơ nhân viên.
	 * @return Chuỗi UTF-8 gồm họ tên, địa chỉ, điện thoại và email.
	 **********************************************************/
	std::string buildProfileText(const Employee& oEmployee) {
		return oEmployee.getName() + '\n' + oEmployee.getAddress() + '\n'
		+ oEmployee.getPhone() + '\n' + oEmployee.getEmail() + '\n';
	}

	/**********************************************************
	 * @Description Yêu cầu tệp đích phải tồn tại và là tệp thường.
	 * @attention Ném ngoại lệ nếu không đáp ứng.
	 **********************************************************/
	void requireFile(const fs::path& pathFile, const char* szMessage) {
		if (!isRegularFile(pathFile)) {
			throw fileError(pathFile, szMessage);
		}
	}

	/**********************************************************
	 * @Description Ghi qua tệp tạm rồi thay thế tệp đích.
	 * @attention Xóa tệp tạm trong đường lỗi, giữ nguyên ngoại lệ.
	 **********************************************************/
	void saveFile(const fs::path& pathFile, const std::string& strContent) {
		auto oTemporaryPath = pathFile;
		oTemporaryPath += ".tmp";
		if (isRegularFile(oTemporaryPath)) {
			throw fileError(oTemporaryPath, "Còn tệp tạm từ lần ghi trước");
		}
		try {
			writeFile(oTemporaryPath, strContent);
			fs::rename(oTemporaryPath, pathFile);
		} catch (...) {
			std::error_code ecIgnored;
			fs::remove(oTemporaryPath, ecIgnored);
			throw;
		}
	}
}

FileManager::FileManager(fs::path pathDirectory)
	: _oDirectory(std::move(pathDirectory)) {
	if (!fs::is_directory(this->_oDirectory)) {
		throw fileError(this->_oDirectory, "Không tìm thấy thư mục dữ liệu");
	}
	if (fs::symlink_status(this->_oDirectory / ".transaction").type() != fs::file_type::not_found) {
		throw fileError(this->_oDirectory / ".transaction", "Còn nhật ký cũ. Hãy khôi phục bằng bản trước");
	}
	const auto oLockPath = this->_oDirectory / ".lock";
	isRegularFile(oLockPath);
#ifdef _WIN32
	this->_hLock = CreateFileW(oLockPath.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
		OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
	if (this->_hLock == INVALID_HANDLE_VALUE) {
		throw fileError(oLockPath, "Không khóa được thư mục dữ liệu");
	}
#else
	this->_hLock = open(oLockPath.c_str(), O_CREAT | O_RDWR | O_NOFOLLOW, 0600);
	if (this->_hLock < 0 || flock(this->_hLock, LOCK_EX | LOCK_NB) != 0) {
		if (this->_hLock >= 0) {
			close(this->_hLock);
		}
		throw fileError(oLockPath, "Không khóa được thư mục dữ liệu");
	}
#endif
}

FileManager::~FileManager() {
#ifdef _WIN32
	CloseHandle(this->_hLock);
#else
	close(this->_hLock);
#endif
}

void FileManager::loadAdministrators(LinkedList<Administrator>& oAccounts) const {
	readAccounts(this->_oDirectory / ADMIN_FILE, [&](const auto& strUsername, const auto& strPassword) {
		oAccounts.insertTail(Administrator(strUsername, strPassword));
	});
	if (oAccounts.getSize() < MIN_ADMINISTRATORS) {
		throw fileError(this->_oDirectory / ADMIN_FILE, "Cần ít nhất ba tài khoản quản trị");
	}
}

void FileManager::loadEmployees(LinkedList<Employee>& oEmployees) const {
	readAccounts(this->_oDirectory / EMPLOYEE_FILE, [&](const auto& strUsername, const auto& strPassword) {
		oEmployees.insertTail(this->readProfile(Employee(strUsername, strPassword)));
	});
}

Employee FileManager::readProfile(const Employee& oEmployee) const {
	const auto oProfilePath = this->_oDirectory / (oEmployee.getUsername() + ".txt");
	auto oInput = openInput(oProfilePath);
	Employee oProfile(oEmployee);
	std::string strExtra;
	if (!(oInput >> oProfile) || readLine(oInput, strExtra) || oInput.bad() || !oInput.eof()) {
		throw fileError(oProfilePath, "Hồ sơ phải có đúng bốn dòng hợp lệ");
	}
	return oProfile;
}

void FileManager::addEmployee(const LinkedList<Employee>& oEmployees, const Employee& oEmployee) {
	const auto oProfilePath = this->_oDirectory / (oEmployee.getUsername() + ".txt");
	const auto oAccountsPath = this->_oDirectory / EMPLOYEE_FILE;
	if (isRegularFile(oProfilePath)) {
		throw fileError(oProfilePath, "Hồ sơ đã tồn tại");
	}
	requireFile(oAccountsPath, "Thiếu tệp tài khoản nhân viên");
	const auto strContent = FileManager::buildCredentials(oEmployees, nullptr, {});
	saveFile(oProfilePath, buildProfileText(oEmployee));
	try {
		saveFile(oAccountsPath, strContent);
	} catch (...) {
		std::error_code ecError;
		fs::remove(oProfilePath, ecError);
		if (ecError) {
			throw RecoveryError{};
		}
		throw;
	}
}

void FileManager::deleteEmployee(const LinkedList<Employee>& oEmployees, const Employee& oEmployee) {
	const auto oProfilePath = this->_oDirectory / (oEmployee.getUsername() + ".txt");
	const auto oAccountsPath = this->_oDirectory / EMPLOYEE_FILE;
	auto oBackupPath = oProfilePath;
	oBackupPath += ".bak";
	requireFile(oProfilePath, "Thiếu hồ sơ cần xóa");
	requireFile(oAccountsPath, "Thiếu tệp tài khoản nhân viên");
	if (isRegularFile(oBackupPath)) {
		throw fileError(oBackupPath, "Còn bản sao hồ sơ từ lần xóa trước");
	}
	const auto strContent = FileManager::buildCredentials(oEmployees, nullptr, oEmployee.getUsername());
	fs::rename(oProfilePath, oBackupPath);
	try {
		saveFile(oAccountsPath, strContent);
	} catch (...) {
		std::error_code ecError;
		fs::rename(oBackupPath, oProfilePath, ecError);
		if (ecError) {
			throw RecoveryError{};
		}
		throw;
	}
	std::error_code ecIgnored;
	fs::remove(oBackupPath, ecIgnored);
}

void FileManager::updateProfile(const Employee& oEmployee) {
	const auto oProfilePath = this->_oDirectory / (oEmployee.getUsername() + ".txt");
	requireFile(oProfilePath, "Thiếu hồ sơ cần cập nhật");
	saveFile(oProfilePath, buildProfileText(oEmployee));
}

void FileManager::updatePassword(const LinkedList<Employee>& oEmployees, const Employee& oReplacement) {
	const auto oAccountsPath = this->_oDirectory / EMPLOYEE_FILE;
	requireFile(oAccountsPath, "Thiếu tệp tài khoản nhân viên");
	saveFile(oAccountsPath, FileManager::buildCredentials(oEmployees, &oReplacement, {}));
}

std::string FileManager::buildCredentials(const LinkedList<Employee>& oEmployees,
	const Employee* pReplacement, std::string_view strSkip) {
	std::string strResult;
	oEmployees.traverse([&](const Employee& oEmployee) {
		if (oEmployee.getUsername() != strSkip) {
			const auto& oAccount = pReplacement && pReplacement->getUsername() == oEmployee.getUsername()
			? *pReplacement : oEmployee;
			strResult += oAccount.getUsername() + ' ' + oAccount._strPassword + '\n';
		}
	});
	return strResult;
}
