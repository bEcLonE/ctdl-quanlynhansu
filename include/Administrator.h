#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include "User.h"
#include <utility>

class Administrator : public User {
public:
	/**********************************************************
	 * @Description Khởi tạo đối tượng quản trị viên mặc định.
	 **********************************************************/
	Administrator() = default;
	/**********************************************************
	 * @Description Khởi tạo quản trị viên với tên đăng nhập và mật khẩu.
	 **********************************************************/
	Administrator(std::string strUsername, std::string strPassword)
		: User(std::move(strUsername), std::move(strPassword)) {
	}
	/**********************************************************
	 * @Description Sao chép đối tượng quản trị viên.
	 **********************************************************/
	Administrator(const Administrator&) = default;
	/**********************************************************
	 * @Description Hủy đối tượng quản trị viên.
	 **********************************************************/
	~Administrator() = default;
	/**********************************************************
	 * @Description Gán dữ liệu từ đối tượng quản trị viên khác.
	 * @return Tham chiếu đến đối tượng hiện tại.
	 **********************************************************/
	Administrator& operator=(const Administrator&) = default;
};

#endif
