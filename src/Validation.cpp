#include "Validation.h"
#include "Utf8.h"

#include <cstddef>
#include <cstdint>

namespace {
	constexpr std::size_t MAX_USERNAME_LENGTH = 48;
	constexpr std::size_t MAX_PASSWORD_LENGTH = 128;
	constexpr std::size_t MAX_TEXT_LENGTH = 512;
	constexpr std::size_t PHONE_DIGITS = 10;
	constexpr std::size_t MAX_EMAIL_LENGTH = 254;
	constexpr std::size_t MAX_EMAIL_LOCAL_LENGTH = 64;
	constexpr std::size_t MAX_DOMAIN_LABEL_LENGTH = 63;
	/**********************************************************
	 * @Description Kiểm tra chữ cái ASCII hoặc chữ số ASCII.
	 * @return true nếu ký tự thuộc một trong hai nhóm trên.
	 **********************************************************/
	bool isAlnum(const char cValue) noexcept {
		return (cValue >= 'A' && cValue <= 'Z') 
			|| (cValue >= 'a' && cValue <= 'z')
			|| (cValue >= '0' && cValue <= '9');
	}

	/**********************************************************
	 * @Description Kiểm tra mã Unicode thuộc các khoảng chữ Latin được hỗ trợ.
	 * @return true nếu mã thuộc một trong các khoảng được kiểm tra.
	 **********************************************************/
	bool isLatinLetter(const std::uint32_t uCode) noexcept {
		return (uCode >= 'A' && uCode <= 'Z') || (uCode >= 'a' && uCode <= 'z')
			|| (uCode >= 0xc0 && uCode <= 0xd6) || (uCode >= 0xd8 && uCode <= 0xf6)
			|| (uCode >= 0xf8 && uCode <= 0x24f) || (uCode >= 0x1e00 && uCode <= 0x1eff);
	}

	/**********************************************************
	 * @Description Kiểm tra dấu kết hợp Unicode dùng trong tiếng Việt.
	 * @return true nếu mã là một trong các dấu được hỗ trợ.
	 **********************************************************/
	bool isVietnameseMark(const std::uint32_t uCode) noexcept {
		return uCode == 0x300 || uCode == 0x301 || uCode == 0x302 || uCode == 0x303
			|| uCode == 0x306 || uCode == 0x309 || uCode == 0x31b || uCode == 0x323;
	}
}

std::string Validation::normalizeAccountKey(std::string_view strUsername) {
	std::string strResult(strUsername);
	for (auto& cLetter : strResult) {
		if (cLetter >= 'A' && cLetter <= 'Z') {
			cLetter = static_cast<char>(cLetter + ('a' - 'A'));
		}
	}
	return strResult;
}

bool Validation::isValidUsername(std::string_view strValue) {
	if (strValue.empty() || strValue.size() > MAX_USERNAME_LENGTH) {
		return false;
	}
	for (const auto cChar : strValue) {
		if (!isAlnum(cChar) && cChar != '_' && cChar != '-') {
			return false;
		}
	}
	const auto strKey = Validation::normalizeAccountKey(strValue);
	if (strKey == "administrators" || strKey == "employees" || strKey == "con"
	 	|| strKey == "prn" || strKey == "aux" || strKey == "nul") {
		return false;
	}
	return !(strKey.size() == 4 && (strKey.compare(0, 3, "com") == 0
		|| strKey.compare(0, 3, "lpt") == 0) && strKey[3] >= '0' && strKey[3] <= '9');
}

bool Validation::isValidPassword(std::string_view strValue) {
	if (strValue.empty() || strValue.size() > MAX_PASSWORD_LENGTH) {
		return false;
	}
	for (const auto cChar : strValue) {
		if (cChar < '!' || cChar > '~') {
			return false;
		}
	}
	return true;
}

bool Validation::isValidText(std::string_view strValue) {
	if (strValue.empty() || strValue.size() > MAX_TEXT_LENGTH) {
		return false;
	}
	bool bNonSpace = false;
	std::size_t nOffset = 0;
	while (nOffset < strValue.size()) {
		std::uint32_t uCode = 0;
		if (!Utf8::readNext(strValue, nOffset, uCode) || uCode < 0x20 || (uCode >= 0x7f && uCode <= 0x9f)) {
			return false;
		}
		bNonSpace = bNonSpace || (uCode != ' ' && uCode != 0xa0 && uCode != 0x3000);
	}
	return bNonSpace;
}

bool Validation::isValidName(std::string_view strValue) {
	if (strValue.empty() || strValue.size() > MAX_TEXT_LENGTH) {
		return false;
	}
	bool bHasLetter = false;
	bool bCanAttachMark = false;
	std::size_t nOffset = 0;
	while (nOffset < strValue.size()) {
		std::uint32_t uCode = 0;
		if (!Utf8::readNext(strValue, nOffset, uCode)) {
			return false;
		}
		if (isLatinLetter(uCode)) {
			bHasLetter = true;
			bCanAttachMark = true;
		} else if (uCode == ' ') {
			bCanAttachMark = false;
		} else if (!bCanAttachMark || !isVietnameseMark(uCode)) {
			return false;
		}
	}
	return bHasLetter;
}

bool Validation::isValidPhone(std::string_view strValue) {
	return strValue.size() == PHONE_DIGITS && strValue.find_first_not_of("0123456789") == std::string_view::npos;
}

bool Validation::isValidEmail(std::string_view strValue) {
	const auto nAt = strValue.find('@');
	if (strValue.empty()
		||strValue.size() > MAX_EMAIL_LENGTH 
		|| nAt == std::string_view::npos 
		|| nAt == 0 
		|| nAt > MAX_EMAIL_LOCAL_LENGTH
		|| strValue.back() == '.' 
		|| strValue[nAt - 1] == '.' 
		|| strValue.front() == '.'
		|| strValue.find("..") != std::string_view::npos) {
		return false;
	}
	for (const auto cChar : strValue.substr(0, nAt)) {
		if (!isAlnum(cChar) && cChar != '.' && cChar != '_' && cChar != '+' && cChar != '-') {
			return false;
		}
	}
	auto strDomain = strValue.substr(nAt + 1);
	if (strDomain.find('.') == std::string_view::npos) {
		return false;
	}
	while (!strDomain.empty()) {
		const auto nDot = strDomain.find('.');
		const auto strLabel = strDomain.substr(0, nDot);
		if (strLabel.empty() || strLabel.size() > MAX_DOMAIN_LABEL_LENGTH || !isAlnum(strLabel.front()) || !isAlnum(strLabel.back())) {
			return false;
		}
		for (const auto cChar : strLabel) {
			if (!isAlnum(cChar) && cChar != '-') {
				return false;
			}
		}
		if (nDot == std::string_view::npos) {
			return true;
		}
		strDomain.remove_prefix(nDot + 1);
	}
	return false;
}
