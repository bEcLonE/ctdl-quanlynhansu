#ifndef UTF8_H
#define UTF8_H

#include <cstdint>
#include <string_view>
#include <cstddef>

class Utf8 {
public:
	/**********************************************************
	 * @Description Đọc và kiểm tra ký tự UTF-8 kế tiếp.
	 * @return true nếu giải mã được một ký tự hợp lệ.
	 **********************************************************/
	static bool readNext(std::string_view strValue, std::size_t& nOffset, std::uint32_t& uCode) noexcept {
		if (nOffset >= strValue.size()) {
			return false;
		}
		const auto cFirst = static_cast<unsigned char>(strValue[nOffset++]);
		if (cFirst < 0x80) {
			uCode = cFirst;
			return true;
		}
		if (cFirst < 0xc2 || cFirst > 0xf4) {
			return false;
		}
		// Byte đầu xác định số byte tiếp nối của ký tự UTF-8.
		const int iCount = cFirst < 0xe0 ? 1 : cFirst < 0xf0 ? 2 : 3;
		uCode = cFirst & (0x7f >> (iCount + 1));
		for (int i = 0; i < iCount; ++i) {
			if (nOffset >= strValue.size()) {
				return false;
			}
			const auto cByte = static_cast<unsigned char>(strValue[nOffset++]);
			if ((cByte & 0xc0) != 0x80) {
				return false;
			}
			// Ghép sáu bit dữ liệu từ mỗi byte tiếp nối vào mã Unicode.
			uCode = (uCode << 6) | (cByte & 0x3f);
		}
		// Loại mã hóa dài hơn cần thiết, mã surrogate và mã ngoài giới hạn Unicode.
		return (iCount == 1 || uCode >= (iCount == 2 ? 0x800u : 0x10000u))
		&& uCode <= 0x10ffff && (uCode < 0xd800 || uCode > 0xdfff);
	}

	/**********************************************************
	 * @Description Tính độ rộng hiển thị của ký tự Unicode.
	 * @return Số ô hiển thị trong terminal (0, 1 hoặc 2).
	 **********************************************************/
	static int getWidth(const std::uint32_t uCode) noexcept {
		// Dấu kết hợp, bộ chọn biến thể và ZWJ không chiếm ô riêng.
		if ((uCode >= 0x300 && uCode <= 0x36f) || (uCode >= 0xfe00 && uCode <= 0xfe0f)
			|| uCode == 0x200d) {
			return 0;
		}
		// Các khoảng ký tự rộng được hỗ trợ thường chiếm hai ô terminal.
		if ((uCode >= 0x1100 && uCode <= 0x115f) || (uCode >= 0x2e80 && uCode <= 0xa4cf)
			|| (uCode >= 0xac00 && uCode <= 0xd7a3) || (uCode >= 0xf900 && uCode <= 0xfaff)
			|| (uCode >= 0xff01 && uCode <= 0xff60) || (uCode >= 0x1f300 && uCode <= 0x1faff)
			|| (uCode >= 0x20000 && uCode <= 0x3fffd)) {
			return 2;
		}
		return 1;
	}
};

#endif
