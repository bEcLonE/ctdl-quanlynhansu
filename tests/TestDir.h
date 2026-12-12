#ifndef TEST_DIR_H
#define TEST_DIR_H

#include <filesystem>

class TestDir {
public:
	/**********************************************************
	 * @Description Tạo thư mục dữ liệu tạm cho kiểm thử.
	 **********************************************************/
	TestDir();
	/**********************************************************
	 * @Description Xóa thư mục dữ liệu tạm sau kiểm thử.
	 **********************************************************/
	~TestDir();
	std::filesystem::path _oDirectory;
};

#endif
