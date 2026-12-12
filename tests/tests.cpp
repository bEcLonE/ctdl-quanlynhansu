#include "Personnel.h"
#include "Counted.h"
#include "TestDir.h"
#include "Queue.h"
#include "Stack.h"
#include "Utf8.h"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <filesystem>
#include <string>
#include <string_view>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace fs = std::filesystem;

namespace {
	/**********************************************************
	 * @Description Dừng phép thử khi điều kiện không thỏa.
	 **********************************************************/
	void check(bool bCondition, const char* szDescription) {
		if (!bCondition) {
			throw std::runtime_error(szDescription);
		}
	}

	/**********************************************************
	 * @Description Xác nhận một hành động phải ném std::exception.
	 **********************************************************/
	template<class Action>
	void expectFailure(Action fnAction, const char* szDescription) {
		try {
			fnAction();
		} catch (const std::exception&) {
			return;
		}
		throw std::runtime_error(szDescription);
	}

	/**********************************************************
	 * @Description Ghi dữ liệu mẫu cho phép thử tệp.
	 **********************************************************/
	void writeFixture(const fs::path& oPath, const std::string& strContent) {
		std::ofstream oFile(oPath, std::ios::binary);
		oFile << strContent;
		oFile.close();
		check(static_cast<bool>(oFile), "write fixture");
	}

	/**********************************************************
	 * @Description Tạo nhân viên có hồ sơ hợp lệ cho kiểm thử.
	 * @return Nhân viên có thông tin hồ sơ hợp lệ và mật khẩu mặc định.
	 **********************************************************/
	Employee createTestEmployee(const std::string& strUsername, const std::string& strName) {
		Employee oEmployee(strUsername, Employee::DEFAULT_PASSWORD);
		oEmployee.setField(ProfileField::NAME, strName);
		oEmployee.setField(ProfileField::ADDRESS, "Hà Nội");
		oEmployee.setField(ProfileField::PHONE, "0901234567");
		oEmployee.setField(ProfileField::EMAIL, "hr@example.com");
		return oEmployee;
	}

	/**********************************************************
	 * @Description Kiểm tra sao chép, tìm kiếm và sắp xếp LinkedList.
	 **********************************************************/
	void testLinkedListOperations() {
		LinkedList<int> oListValues;
		oListValues.insertTail(3);
		auto& oStable = oListValues.insertHead(2);
		oListValues.insertTail(1);
		LinkedList<int> oListCopy(oListValues);
		LinkedList<int> oListAssigned;
		oListAssigned = oListValues;
		const auto& oAlias = oListAssigned;
		oListAssigned = oAlias;
		oListValues.sort([](int iA, int iB) noexcept {
			return iA < iB;
		});
		check(*oListValues.getFront() == 1 && *oListCopy.getFront() == 2 && *oListAssigned.getFront() == 2,
			"deep copies and sort");
		check(oListValues.find([](int iValue) {
			return iValue == 2;
		}) == &oStable, "sort preserves nodes");
		check(oListValues.removeByKey([](int iValue) {
			return iValue == 3;
		}), "remove tail");
		oListValues.insertTail(4);
		int iOrder = 0;
		oListValues.traverse([&](int iValue) {
			iOrder = iOrder * 10 + iValue;
		});
		check(iOrder == 124 && oListValues.getSize() == 3, "tail maintained");
		oListValues.clear();
		check(oListValues.isEmpty() && !oListValues.removeHead(), "empty operations");
	}

	/**********************************************************
	 * @Description Kiểm tra LIFO và FIFO của Stack/Queue.
	 **********************************************************/
	void testStackAndQueue() {
		Stack<int> oStackValues;
		Queue<int> oQueueValues;
		for (int iValue : {1, 2, 3}) {
			oStackValues.push(iValue);
			oQueueValues.enqueue(iValue);
		}
		check(*oStackValues.peek() == 3 && oStackValues.pop() && *oStackValues.peek() == 2, "LIFO");
		oQueueValues.removeMatching([](int iValue) {
			return iValue == 2;
		});
		check(*oQueueValues.getFront() == 1 && oQueueValues.dequeue() && *oQueueValues.getFront() == 3, "FIFO");
		oStackValues.clear();
		oQueueValues.clear();
		check(oStackValues.isEmpty() && oQueueValues.isEmpty() && !oStackValues.pop() && !oQueueValues.dequeue(), "empty adapters");
	}

	/**********************************************************
	 * @Description Kiểm tra dọn dẹp bộ nhớ khi sao chép thất bại.
	 **********************************************************/
	void testLinkedListExceptionSafety() {
		{
			Counted oItem;
			LinkedList<Counted> oListSource;
			oListSource.insertTail(oItem);
			oListSource.insertTail(oItem);
			LinkedList<Counted> oListDestination;
			oListDestination.insertTail(oItem);
			Counted::_iCopiesBeforeFailure = 1;
			expectFailure([&] {
				LinkedList<Counted> oFailed(oListSource);
			}, "copy should throw");
			check(Counted::_iLive == 4, "copy constructor cleans partial allocation");
			Counted::_iCopiesBeforeFailure = 1;
			expectFailure([&] {
				oListDestination = oListSource;
			}, "assignment should throw");
			check(Counted::_iLive == 4 && oListDestination.getSize() == 1, "strong copy assignment");
		}
		check(Counted::_iLive == 0, "all tracked values destroyed");
	}

	/**********************************************************
	 * @Description Chạy nhóm kiểm thử cấu trúc dữ liệu tuyến tính.
	 **********************************************************/
	void testListAndAdapters() {
		testLinkedListOperations();
		testStackAndQueue();
		testLinkedListExceptionSafety();
	}

	/**********************************************************
	 * @Description Kiểm tra xoay AVL và ba thứ tự duyệt.
	 **********************************************************/
	void testAvlRotations() {
		AvlTree<int> oTreeValues;
		for (const auto* szSequence : {"321", "123", "312", "132"}) {
			oTreeValues.clear();
			for (const char cChar : std::string_view(szSequence)) {
				check(oTreeValues.insert(std::string(1, cChar), cChar - '0'), "unique AVL insert");
			}
			check(!oTreeValues.insert("2", 9) && *oTreeValues.search("2") == 2, "duplicate AVL insert");
			std::string strPre;
			std::string strIn;
			std::string strPost;
			oTreeValues.traversePreOrder([&](const auto& strKey, int) {
				strPre += strKey;
			});
			oTreeValues.traverseInOrder([&](const auto& strKey, int) {
				strIn += strKey;
			});
			oTreeValues.traversePostOrder([&](const auto& strKey, int) {
				strPost += strKey;
			});
			check(strPre == "213" && strIn == "123" && strPost == "132", "AVL rotation and traversal");
			check(oTreeValues.remove("2") && !oTreeValues.remove("2") && oTreeValues.search("1") && oTreeValues.search("3"),
				"remove node with two children");
		}
	}

	/**********************************************************
	 * @Description Kiểm tra cân bằng AVL khi thêm và xóa hàng loạt.
	 **********************************************************/
	void testAvlBulkOperations() {
		AvlTree<int> oTreeValues;
		for (int iIndex = 1000; iIndex < 1500; ++iIndex) {
			oTreeValues.insert(std::to_string(iIndex), iIndex);
		}
		for (int iIndex = 1000; iIndex < 1500; iIndex += 2) {
			check(oTreeValues.remove(std::to_string(iIndex)), "remove from large AVL");
		}
		int iExpected = 1001;
		oTreeValues.traverseInOrder([&](const auto&, int iValue) {
			check(iValue == iExpected, "AVL order after deletions");
			iExpected += 2;
		});
		check(iExpected == 1501, "remaining AVL nodes");
	}

	/**********************************************************
	 * @Description Kiểm tra ký tự Unicode, username và dữ liệu liên hệ.
	 **********************************************************/
	void testUnicodeAndValidation() {
		check(Validation::isValidText("Nguyễn") && Validation::isValidText("A\xcc\x81")
			&& !Validation::isValidText("\xc0\xaf"), "UTF-8 text validation");
		check(Utf8::getWidth(0x1ec5) == 1 && Utf8::getWidth(0x301) == 0
			&& Utf8::getWidth(0x754c) == 2, "Unicode column width");
		for (const auto* szUsername : {"", "../name", "CON", "lPt2", "Employees", "Administrators"}) {
			check(!Validation::isValidUsername(szUsername), "reject invalid username");
		}
		check(!Validation::isValidEmail("a@bad_.com") && !Validation::isValidEmail("a@foo..com")
			&& !Validation::isValidPhone("abcdefg"), "reject malformed contact details");
	}

	/**********************************************************
	 * @Description Chạy các kiểm thử cây AVL và UTF-8.
	 **********************************************************/
	void testTreeAndUnicode() {
		testAvlRotations();
		testAvlBulkOperations();
		testUnicodeAndValidation();
	}

	/**********************************************************
	 * @Description Kiểm tra xác thực quản trị, tạo, sửa, sắp xếp và tìm nhân viên.
	 * @return Con trỏ nhân viên 'lan' để kiểm tra dữ liệu ổn định qua các thao tác.
	 **********************************************************/
	const Employee* testServiceCrud(EmployeeService& oEmployeeService, AuthService& oAuth) {
		check(oAuth.authenticateAdmin("ADMIN2", "P2") && !oAuth.authenticateAdmin("admin2", "P1"),
			"admin authentication");
		oEmployeeService.addEmployee(createTestEmployee("lan", "Lan"));
		oEmployeeService.addEmployee(createTestEmployee("anh", "Anh"));
		const auto* pLan = oEmployeeService.findEmployee("LAN");
		check(pLan && pLan == oEmployeeService.linearSearch("lan"), "AVL and linear agree");
		expectFailure([&] {
			oEmployeeService.addEmployee(createTestEmployee("LAN", "Khác"));
		}, "reject case duplicate");
		expectFailure([&] {
			oEmployeeService.removeEmployee("missing");
		}, "reject missing removal");
		oEmployeeService.sortByName();
		check(oEmployeeService.getEmployees().getFront()->getUsername() == "anh" && oEmployeeService.findEmployee("lan") == pLan,
			"list sort preserves AVL pointers");
		oEmployeeService.updateEmployee("lan", ProfileField::NAME, "Nguyễn Lan");
		oEmployeeService.updateEmployee("lan", ProfileField::ADDRESS, "Đà Nẵng");
		oEmployeeService.updateEmployee("lan", ProfileField::PHONE, "0912345678");
		oEmployeeService.updateEmployee("lan", ProfileField::EMAIL, "lan@example.vn");
		const auto oSaved = oEmployeeService.readProfile("lan");
		check(oSaved.getName() == "Nguyễn Lan" && oSaved.getAddress() == "Đà Nẵng"
			&& oSaved.getPhone() == "0912345678" && oSaved.getEmail() == "lan@example.vn", "saved fields");
		expectFailure([&] {
			oEmployeeService.updateEmployee("lan", ProfileField::EMAIL, "bad");
		}, "reject bad update");
		check(oEmployeeService.readProfile("lan").getEmail() == "lan@example.vn", "invalid update keeps file");
		check(oAuth.authenticateEmployee("lan", "111111") == pLan
			&& !oAuth.authenticateEmployee("lan", "wrong") && !oAuth.authenticateEmployee("admin2", "P2")
			&& !oAuth.authenticateAdmin("lan", "111111"), "role and employee authentication");
		return pLan;
	}

	/**********************************************************
	 * @Description Kiểm tra thay đổi mật khẩu, tệp tạm và hoàn tác khi I/O thất bại.
	 **********************************************************/
	void testServiceRecovery(EmployeeService& oEmployeeService, AuthService& oAuth,
		const TestDir& oDir, [[maybe_unused]] const fs::path& oCredentialsPath, const Employee* pLan) {
		expectFailure([&] {
			oAuth.changePassword("lan", "bad", "First!", "First!");
		}, "current required");
		expectFailure([&] {
			oAuth.changePassword("lan", "111111", "First!", "Other!");
		}, "confirm required");
		oAuth.changePassword("lan", "111111", "First!", "First!");
		expectFailure([&] {
			oAuth.changePassword("lan", "First!", "111111", "111111");
		}, "default reserved");
		oAuth.changePassword("lan", "First!", "Second!", "Second!");

		const auto oPendingProfilePath = oDir._oDirectory / "lan.txt.tmp";
		writeFixture(oPendingProfilePath, "unfinished write");
		expectFailure([&] {
			oEmployeeService.updateEmployee("lan", ProfileField::EMAIL, "new@example.vn");
		},
			"do not overwrite a pending profile");
		check(fs::exists(oPendingProfilePath) && pLan->getEmail() == "lan@example.vn"
			&& oEmployeeService.readProfile("lan").getEmail() == "lan@example.vn",
			"failed profile save preserves memory and both files");
		fs::remove(oPendingProfilePath);

#ifdef _WIN32
		const HANDLE hHold = CreateFileW(oCredentialsPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
			OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
		check(hHold != INVALID_HANDLE_VALUE, "fixture lock on second target");
		try {
			expectFailure([&] {
				oEmployeeService.addEmployee(createTestEmployee("blocked", "Blocked"));
			}, "second rename must fail");
			expectFailure([&] {
				oEmployeeService.removeEmployee("lan");
			}, "delete second rename must fail");
			expectFailure([&] {
				oAuth.changePassword("lan", "Second!", "Third!", "Third!");
			},
				"password rename must fail");
		} catch (...) {
			CloseHandle(hHold);
			throw;
		}
		CloseHandle(hHold);
		check(!fs::exists(oDir._oDirectory / "blocked.txt") && !oEmployeeService.findEmployee("blocked")
			&& oEmployeeService.findEmployee("lan") == pLan && fs::exists(oDir._oDirectory / "lan.txt")
			&& oAuth.authenticateEmployee("lan", "Second!") == pLan
			&& !fs::exists(oDir._oDirectory / "lan.txt.bak") && !fs::exists(oDir._oDirectory / "Employees.txt.tmp"),
			"rollback restores both RAM indexes and profiles");
#endif
		oEmployeeService.removeEmployee("anh");
		check(!oEmployeeService.findEmployee("anh") && !oEmployeeService.linearSearch("anh")
			&& !fs::exists(oDir._oDirectory / "anh.txt"), "delete updates list, index, and disk");
	}

	/**********************************************************
	 * @Description Kiểm tra khởi động lại và từ chối dữ liệu tệp sai định dạng.
	 **********************************************************/
	void testServicePersistenceAndInvalidFiles(const TestDir& oDir, const fs::path& oCredentialsPath) {
		const auto oJournalPath = oDir._oDirectory / ".transaction";
		fs::create_directory(oJournalPath);
		writeFixture(oJournalPath / "prepared", "");
		expectFailure([&] {
			FileManager oFiles(oDir._oDirectory);
		}, "old journal requires recovery using old version");
		check(fs::exists(oJournalPath / "prepared"), "old journal is preserved");
		fs::remove(oJournalPath / "prepared");
		fs::remove(oJournalPath);
		{
			FileManager oFiles(oDir._oDirectory);
			EmployeeService oEmployees(oFiles);
			AuthService oAuth(oFiles, oEmployees);
			check(oAuth.authenticateEmployee("lan", "Second!") && !oAuth.authenticateEmployee("lan", "111111"),
				"password survives restart");
			check(!oEmployees.findEmployee("anh") && !oEmployees.findEmployee("blocked")
				&& oEmployees.readProfile("lan").getEmail() == "lan@example.vn",
				"restart sees saved data including the restored profile");
		}
		writeFixture(oCredentialsPath, "lan 123456 extra\n");
		FileManager oFiles(oDir._oDirectory);
		expectFailure([&] {
			EmployeeService oEmployees(oFiles);
		}, "reject malformed credentials");
		writeFixture(oCredentialsPath, "ghost 111111\n");
		expectFailure([&] {
			EmployeeService oEmployees(oFiles);
		}, "reject missing profile");
		writeFixture(oDir._oDirectory / "ghost.txt", "");
		expectFailure([&] {
			EmployeeService oEmployees(oFiles);
		}, "reject empty profile");
		fs::remove(oCredentialsPath);
		expectFailure([&] {
			EmployeeService oEmployees(oFiles);
		}, "reject missing credentials");
	}

	/**********************************************************
	 * @Description Kiểm tra dịch vụ bằng các tệp độc lập trong thư mục tạm.
	 **********************************************************/
	void testServices() {
		TestDir oDir;
		const auto oCredentialsPath = oDir._oDirectory / "Employees.txt";
		writeFixture(oDir._oDirectory / "Administrators.txt", "admin1 P1\r\nadmin2 P2\r\nadmin3 P3\r\n");
		writeFixture(oCredentialsPath, "");
		{
			FileManager oFiles(oDir._oDirectory);
			expectFailure([&] {
				FileManager oSecond(oDir._oDirectory);
			}, "data lock must exclude writers");
			EmployeeService oEmployees(oFiles);
			AuthService oAuth(oFiles, oEmployees);
			const Employee* pLan = testServiceCrud(oEmployees, oAuth);
			testServiceRecovery(oEmployees, oAuth, oDir, oCredentialsPath, pLan);
		}
		testServicePersistenceAndInvalidFiles(oDir, oCredentialsPath);
	}
}

/**********************************************************
 * @Description Chạy các nhóm kiểm thử cấu trúc dữ liệu và dịch vụ.
 * @return 0 nếu tất cả kiểm thử thành công; 1 nếu có ngoại lệ.
 **********************************************************/
int main() {
	try {
		testListAndAdapters();
		testTreeAndUnicode();
		testServices();
		std::cout << "Linked list, stack, queue, AVL, Unicode, CRUD, authentication and recovery passed.\n";
	} catch (const std::exception& oError) {
		std::cerr << oError.what() << '\n';
		return 1;
	}
}
