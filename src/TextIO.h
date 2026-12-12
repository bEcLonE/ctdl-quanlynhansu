#ifndef TEXT_IO_H
#define TEXT_IO_H

#include <istream>
#include <string>

/**********************************************************
 * @Description Đọc một dòng, bỏ ký tự CR nếu tệp dùng CRLF.
 * @return true nếu đọc thành công;
 *         false khi hết đầu vào.
 **********************************************************/
inline bool readLine(std::istream& oInput, std::string& strLine) {
	if (!std::getline(oInput, strLine)) {
		return false;
	}
	if (!strLine.empty() && strLine.back() == '\r') {
		strLine.pop_back();
	}
	return true;
}

#endif
