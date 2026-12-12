#include "Application.h"
#include "EndOfInput.h"

#include <exception>
#include <new>
#include <filesystem>

/**********************************************************
 * @Description Khởi động ứng dụng quản lý nhân sự và xử lý ngoại lệ ở mức cao nhất.
 * @return 0 khi kết thúc bình thường; 1 khi gặp lỗi được xử lý.
 **********************************************************/
int main(int iArgc, char* pszArgv[]) {
	ConsoleUI oUi;
	try {
		if (iArgc > 2) {
			oUi.showMessage("Cách dùng: personnel [thư_mục_dữ_liệu]");
			return 1;
		}
		Application oApp(oUi, iArgc == 2 ? std::filesystem::u8path(pszArgv[1]) : "data");
		oApp.run();
	} catch (const EndOfInput&) {
		oUi.showMessage("\nĐã kết thúc nhập liệu.");
	} catch (const std::bad_alloc&) {
		oUi.showMessage("Không đủ bộ nhớ để tiếp tục.");
		return 1;
	} catch (const std::exception& refError) {
		oUi.showMessage(refError.what());
		return 1;
	}
}
