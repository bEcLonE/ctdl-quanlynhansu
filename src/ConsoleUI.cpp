#include "ConsoleUI.h"
#include "EndOfInput.h"
#include "Utf8.h"
#include "TerminalMode.h"

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <string_view>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {
	constexpr std::size_t MAX_PASSWORD_LENGTH = 128;
	constexpr std::size_t PASSWORD_BUFFER_CAPACITY = MAX_PASSWORD_LENGTH + 1;
	constexpr std::size_t CONSOLE_READ_BUFFER_CAPACITY = 256;
	constexpr int MENU_INNER_WIDTH = 52;
	constexpr int TABLE_MIN_WIDTH = 61;
	constexpr int TABLE_MAX_WIDTH = 110;
	constexpr int PROFILE_MAX_WIDTH = 68;
	constexpr int TRUNCATION_DOTS = 3;
	constexpr int KEY_END_OF_TRANSMISSION = 4;
	constexpr int KEY_SUBSTITUTE = 26;
	constexpr int KEY_BACKSPACE = 8;
	constexpr int KEY_DELETE = 127;
	constexpr int FIRST_PRINTABLE_ASCII = 32;
	constexpr int LAST_PRINTABLE_ASCII = 126;
	constexpr int PROMPT_MARGIN = 5;
	constexpr int PROMPT_MIN_WIDTH = 1;
	constexpr int PROMPT_MAX_WIDTH = 22;
	constexpr int TABLE_BORDER_WIDTH = 3;
	constexpr int TABLE_CELL_PADDING = 2;
	constexpr int TABLE_COMPACT_MAX_LABEL_WIDTH = 12;
	constexpr int TABLE_MIN_INNER_WIDTH = 8;
	constexpr int DEFAULT_CONSOLE_WIDTH = 100;
	constexpr int PROFILE_MARGIN = 5;
	constexpr int PROFILE_BORDER_PADDING = 2;
	constexpr int MIN_SINGLE_LINE_TITLE_WIDTH = 16;
	constexpr std::array<int, 6> TABLE_BASE_SIZES{3, 8, 9, 7, 10, 5};
	constexpr std::array<int, 12> TABLE_GROWTH_ORDER{5, 2, 3, 1, 4, 5, 2, 3, 5, 2, 3, 5};

	/**********************************************************
	 * @Description Đọc từng phím, che mật khẩu và nhận biết tổ hợp kết thúc đầu vào.
	 * @return Chuỗi mật khẩu thu được.
	 * @attention Ném EndOfInput khi người dùng kết thúc luồng.
	 **********************************************************/
	template<class ReadKey>
	std::string masked(ReadKey fnReadKey) {
		std::string strResult;
		strResult.reserve(PASSWORD_BUFFER_CAPACITY);
		std::size_t nOverflow = 0;
		for (;;) {
			const int iKey = fnReadKey();
			if (iKey < 0 || iKey == KEY_END_OF_TRANSMISSION || iKey == KEY_SUBSTITUTE) {
				std::cout << '\n';
				throw EndOfInput{};
			}
			if (iKey == '\r' || iKey == '\n') {
				std::cout << '\n';
				if (nOverflow) {
					strResult.push_back('\x01');
				}
				return strResult;
			}
			if (iKey == KEY_BACKSPACE || iKey == KEY_DELETE) {
				if (nOverflow || !strResult.empty()) {
					if (nOverflow) {
						--nOverflow;
					} else {
						strResult.pop_back();
					}
					std::cout << "\b \b" << std::flush;
				}
			} else if (iKey >= FIRST_PRINTABLE_ASCII) {
				if (strResult.size() == MAX_PASSWORD_LENGTH) {
					++nOverflow;
				} else {
					strResult.push_back(iKey <= LAST_PRINTABLE_ASCII ? static_cast<char>(iKey) : '\x01');
				}
				std::cout << '*' << std::flush;
			}
		}
	}

	/**********************************************************
	 * @Description Tính số ô ký tự console của chuỗi UTF-8.
	 * @return Chiều rộng hiển thị, không phải số byte.
	 **********************************************************/
	int cellWidth(std::string_view strValue) {
		int iWidth = 0;
		std::size_t nOffset = 0;
		while (nOffset < strValue.size()) {
			std::uint32_t uCode = 0;
			Utf8::readNext(strValue, nOffset, uCode);
			iWidth += Utf8::getWidth(uCode);
		}
		return iWidth;
	}

	/**********************************************************
	 * @Description Cắt ngắn và căn lề chuỗi để vừa số ô ký tự yêu cầu.
	 * @return Chuỗi được đệm khoảng trắng, thêm dấu chấm khi bị cắt.
	 **********************************************************/
	std::string fit(std::string_view strValue, const int iLimit, const bool bCenter = false) {
		const bool bShortened = cellWidth(strValue) > iLimit;
		const int iDots = bShortened ? std::min(TRUNCATION_DOTS, iLimit) : 0;
		std::size_t nOffset = 0;
		std::size_t nEnd = 0;
		int iUsed = 0;
		while (nOffset < strValue.size()) {
			std::uint32_t uCode = 0;
			Utf8::readNext(strValue, nOffset, uCode);
			if (iUsed + Utf8::getWidth(uCode) > iLimit - iDots) {
				break;
			}
			iUsed += Utf8::getWidth(uCode);
			nEnd = nOffset;
		}
		const int iPadding = iLimit - iUsed - iDots;
		const int iLeft = bCenter ? iPadding / 2 : 0;
		return std::string(iLeft, ' ') + std::string(strValue.substr(0, nEnd))
		+ std::string(iDots, '.') + std::string(iPadding - iLeft, ' ');
	}

	/**********************************************************
	 * @Description In một đường viền ngang có hai đầu tùy chọn.
	 * @attention Các tham số biên là ký tự khung Unicode.
	 **********************************************************/
	void rule(const int iWidth, std::string_view strLeft, std::string_view strRight) {
		std::cout << strLeft;
		for (int iColumnIndex = 0; iColumnIndex < iWidth; ++iColumnIndex) {
			std::cout << "═";
		}
		std::cout << strRight << '\n';
	}

	/**********************************************************
	 * @Description Căn lề nhãn nhập theo chiều rộng terminal.
	 * @return Chuỗi nhắc nhập có dấu hai chấm.
	 **********************************************************/
	std::string promptFor(std::string_view strLabel, int iColumns) {
		return "  " + fit(strLabel, std::clamp(iColumns - PROMPT_MARGIN, PROMPT_MIN_WIDTH, PROMPT_MAX_WIDTH)) + ": ";
	}

	/**********************************************************
	 * @Description Phân bổ chiều rộng cột cho bảng đủ hoặc thiếu không gian.
	 * @return Sáu độ rộng cột;
	 *         Ở chế độ hẹp chỉ sử dụng hai cột đầu.
	 **********************************************************/
	std::array<int, 6> calculateTableSizes(int iWidth) {
		std::array<int, 6> arrSizes = TABLE_BASE_SIZES;
		if (iWidth < TABLE_MIN_WIDTH) {
			arrSizes[0] = std::min(TABLE_COMPACT_MAX_LABEL_WIDTH, (iWidth - TABLE_BORDER_WIDTH) / 2);
			arrSizes[1] = iWidth - TABLE_BORDER_WIDTH - arrSizes[0];
		} else {
			for (int iExtraWidth = 0;
				 iExtraWidth < iWidth - TABLE_MIN_WIDTH;
				 ++iExtraWidth) {
				++arrSizes[TABLE_GROWTH_ORDER[iExtraWidth % TABLE_GROWTH_ORDER.size()]];
			}
		}
		return arrSizes;
	}

	/**********************************************************
	 * @Description Chia một dòng UTF-8 thành các phần không vượt quá chiều rộng console.
	 * @attention Giữ nguyên ranh giới ký tự UTF-8 và gọi fnWriteRow theo đúng thứ tự.
	 **********************************************************/
	template<class WriteRow>
	void forEachWrappedLine(std::string_view strValue, int iWidth, WriteRow fnWriteRow) {
		std::size_t nStart = 0;
		std::size_t nOffset = 0;
		int iUsed = 0;
		while (nOffset < strValue.size()) {
			const auto nPrevious = nOffset;
			std::uint32_t uCode = 0;
			Utf8::readNext(strValue, nOffset, uCode);
			const int iCells = Utf8::getWidth(uCode);
			if (iUsed + iCells > iWidth) {
				fnWriteRow(strValue.substr(nStart, nPrevious - nStart));
				nStart = nPrevious;
				iUsed = 0;
			}
			iUsed += iCells;
		}
		fnWriteRow(strValue.substr(nStart));
	}

	constexpr std::string_view LOGO[] = {
		"++====================================================================================++",
		"||  ▄█████▄ ▄▄ ▄▄  ▄▄▄  ▄▄  ▄▄   ▄▄  ▄▄ ▄▄   ▄▄  ▄▄ ▄▄ ▄▄  ▄▄▄  ▄▄  ▄▄    ▄▄▄▄ ▄▄ ▄▄  ||",
		"||  ██ ▄ ██ ██ ██ ██▀██ ███▄██   ██  ▀███▀   ███▄██ ██▄██ ██▀██ ███▄██   ███▄▄ ██ ██  ||",
		"||  ▀█████▀ ▀███▀ ██▀██ ██ ▀██   ██▄▄▄ █     ██ ▀██ ██ ██ ██▀██ ██ ▀██   ▄▄██▀ ▀███▀  ||",
		"||     ▀▀                                                                             ||",
		"++====================================================================================++",
	};
	constexpr int LOGO_WIDTH = 88;
}

ConsoleUI::ConsoleUI() {
#ifdef _WIN32
	this->_pInput = GetStdHandle(STD_INPUT_HANDLE);
	this->_pOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	DWORD dwMode = 0;
	this->_bInteractiveInput = GetConsoleMode(this->_pInput, &dwMode) != 0;
	CONSOLE_SCREEN_BUFFER_INFO oInfo{};
	this->_bInteractiveOutput = GetConsoleScreenBufferInfo(this->_pOutput, &oInfo) != 0;
	if (this->_bInteractiveOutput) {
		this->_wOriginalColor = oInfo.wAttributes;
		this->_uOriginalOutputEncoding = GetConsoleOutputCP();
		SetConsoleOutputCP(CP_UTF8);
		if (GetConsoleMode(this->_pOutput, &this->_ulOriginalOutputMode)) {
			this->_bVirtualTerminal = SetConsoleMode(this->_pOutput,
				this->_ulOriginalOutputMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
		}
	}
#endif
}

ConsoleUI::~ConsoleUI() {
#ifdef _WIN32
	if (this->_bInteractiveOutput) {
		std::cout.flush();
		if (this->_bVirtualTerminal) {
			SetConsoleMode(this->_pOutput, this->_ulOriginalOutputMode);
		}
		SetConsoleTextAttribute(this->_pOutput, this->_wOriginalColor);
		SetConsoleOutputCP(this->_uOriginalOutputEncoding);
	}
#endif
}

void ConsoleUI::showMenu(std::string_view strTitle,
	std::initializer_list<std::string_view> arrOptions) const {
	constexpr int MENU_MIN_INNER_WIDTH = 1;
	constexpr int MENU_BORDER_WIDTH = 3;
	const int iInner = std::max(
		MENU_MIN_INNER_WIDTH,
		std::min(
			MENU_INNER_WIDTH,
			this->getColumns() - MENU_BORDER_WIDTH
		)
	);
	constexpr int MENU_TOTAL_HORIZONTAL_PADDING = 3;
	const std::string strMargin(std::max(0, (this->getColumns() - iInner - MENU_TOTAL_HORIZONTAL_PADDING) / 2), ' ');
	this->setColor(Tone::CYAN);
	std::cout << strMargin;
	rule(iInner, "╔", "╗");
	std::cout << strMargin << "║" << fit(strTitle, iInner, true) << "║\n";
	if (arrOptions.size()) {
		std::cout << strMargin;
		rule(iInner, "╠", "╣");
		for (const auto strOption : arrOptions) {
			std::cout << strMargin << "║";
			this->setColor(Tone::WHITE);
			std::cout << fit("  " + std::string(strOption), iInner);
			this->setColor(Tone::CYAN);
			std::cout << "║\n";
		}
	}
	std::cout << strMargin;
	rule(iInner, "╚", "╝");
	this->setColor(Tone::DEFAULT);
	std::cout << '\n';
}

void ConsoleUI::showMainMenu() const {
	this->clearScreen();
	constexpr int CONSOLE_RIGHT_MARGIN = 1;
	const int iAvailable = this->getColumns() - CONSOLE_RIGHT_MARGIN;
	if (iAvailable >= LOGO_WIDTH) {
		const std::string strMargin((iAvailable + CONSOLE_RIGHT_MARGIN - LOGO_WIDTH) / 2, ' ');
		this->setColor(Tone::CYAN);
		for (const auto strRow : LOGO) {
			std::cout << strMargin << strRow << '\n';
		}
	} else if (iAvailable >= MIN_SINGLE_LINE_TITLE_WIDTH) {
		this->setColor(Tone::BLUE);
		std::cout << fit("QUẢN LÝ NHÂN SỰ", iAvailable, true) << '\n';
	} else {
		this->setColor(Tone::BLUE);
		const int iWidth = std::max(1, iAvailable);
		std::cout << fit("QUẢN LÝ", iWidth, true) << '\n'
		<< fit("NHÂN SỰ", iWidth, true) << '\n';
	}
	std::cout << '\n';
	this->setColor(Tone::DEFAULT);
	this->showMenu("ĐĂNG NHẬP", {"[1] Quản trị viên", "[2] Nhân viên", "[0] Thoát chương trình"});
}

void ConsoleUI::showPage(std::string_view strTitle) const {
	this->clearScreen();
	this->showMenu(strTitle, {});
}

void ConsoleUI::clearScreen() const {
#ifdef _WIN32
	if (!this->_bInteractiveOutput) {
		std::cout << '\n';
		return;
	}
	if (!this->_bVirtualTerminal) {
		std::cout.flush();
		CONSOLE_SCREEN_BUFFER_INFO oInfo{};
		if (GetConsoleScreenBufferInfo(this->_pOutput, &oInfo)) {
			const COORD coordOrigin{0, oInfo.srWindow.Top};
			const DWORD dwCells = oInfo.dwSize.X * (oInfo.srWindow.Bottom - oInfo.srWindow.Top + 1);
			DWORD dwWritten = 0;
			FillConsoleOutputCharacterW(this->_pOutput, L' ', dwCells, coordOrigin, &dwWritten);
			FillConsoleOutputAttribute(this->_pOutput, this->_wOriginalColor, dwCells, coordOrigin, &dwWritten);
			SetConsoleCursorPosition(this->_pOutput, coordOrigin);
		}
		return;
	}
#else
	if (!isatty(STDOUT_FILENO)) {
		std::cout << '\n';
		return;
	}
#endif
	std::cout << "\x1b[2J\x1b[H" << std::flush;
}

void ConsoleUI::pauseScreen() const {
	if (this->isInteractive()) {
		this->readLine("Nhấn Enter để quay lại");
	}
}

void ConsoleUI::showEmployeeTable(const LinkedList<Employee>& lstEmployees) const {
	if (lstEmployees.isEmpty()) {
		this->showWarning("Danh sách nhân viên đang rỗng.");
		return;
	}
	const int iWidth = std::max(TABLE_MIN_INNER_WIDTH, std::min(TABLE_MAX_WIDTH, this->getColumns() - 1));
	const std::array<std::string_view, 6> arrLabels{
		"STT", "Username", "Họ và tên", "Địa chỉ", "Điện thoại", "Email"
	};
	const bool bCompact = iWidth < TABLE_MIN_WIDTH;
	const auto arrSizes = calculateTableSizes(iWidth);
	const std::size_t nCount = bCompact ? 2 : arrSizes.size();
	const auto fnDrawBorder = [&](
		std::string_view strLeft,
		std::string_view strMiddle,
		std::string_view strRight) {
		this->setColor(Tone::CYAN);
		std::cout << strLeft;
		for (std::size_t nColumnIndex = 0;
			nColumnIndex < nCount;
			++nColumnIndex) {
			for (int iCellIndex = 0;
				 iCellIndex < arrSizes[nColumnIndex] + (bCompact ? 0 : TABLE_CELL_PADDING); ++iCellIndex) {
				std::cout << "═";
			}
			std::cout << (nColumnIndex + 1 == nCount ? strRight : strMiddle);
		}
		std::cout << '\n';
	};
	const auto fnDrawRow = [&](
		const auto& arrValues,
		Tone eTextTone) {
		this->setColor(Tone::CYAN);
		std::cout << "║";
		for (std::size_t nColumnIndex = 0; nColumnIndex < nCount; ++nColumnIndex) {
			this->setColor(eTextTone);
			const auto szSpace = bCompact ? "" : " ";
			std::cout << szSpace << fit(arrValues[nColumnIndex], arrSizes[nColumnIndex], !bCompact && nColumnIndex == 0) << szSpace;
			this->setColor(Tone::CYAN);
			std::cout << "║";
		}
		std::cout << '\n';
	};

	this->showMessage("Số nhân viên: " + std::to_string(lstEmployees.getSize()));
	fnDrawBorder("╔", "╦", "╗");
	if (bCompact) {
		fnDrawRow(std::array<std::string_view, 2>{"Trường", "Thông tin"}, Tone::CYAN);
	} else {
		fnDrawRow(arrLabels, Tone::CYAN);
	}
	std::size_t nNumber = 0;
	lstEmployees.traverse([&](const Employee& oEmployee) {
		fnDrawBorder("╠", "╬", "╣");
		const auto strOrdinal = std::to_string(++nNumber);
		const std::array<std::string_view, 6> arrValues{strOrdinal, oEmployee.getUsername(), oEmployee.getName(),
			oEmployee.getAddress(), oEmployee.getPhone(), oEmployee.getEmail()};
		if (bCompact) {
			for (std::size_t nLabelIndex = 0; nLabelIndex < arrLabels.size(); ++nLabelIndex) {
				fnDrawRow(std::array<std::string_view, 2>{arrLabels[nLabelIndex], arrValues[nLabelIndex]}, Tone::WHITE);
			}
		} else {
			fnDrawRow(arrValues, Tone::WHITE);
		}
	});
	fnDrawBorder("╚", "╩", "╝");
	this->setColor(Tone::DEFAULT);
}

int ConsoleUI::readChoice(const int iMinimum, const int iMaximum, const bool bRetry) const {
	for (;;) {
		const auto strInput = this->readLine("Nhập lựa chọn");
		int iValue = 0;
		const auto* pEnd = strInput.data() + strInput.size();
		const auto oParsed = std::from_chars(strInput.data(), pEnd, iValue);
		if (oParsed.ec == std::errc{} && oParsed.ptr == pEnd && iValue >= iMinimum && iValue <= iMaximum) {
			return iValue;
		}
		if (!bRetry) {
			throw std::invalid_argument("Lựa chọn không hợp lệ.");
		}
		this->showError("Lựa chọn không hợp lệ. Vui lòng nhập một số trong menu.");
	}
}

std::string ConsoleUI::readLine(std::string_view strPrompt) const {
	std::cout << promptFor(strPrompt, this->getColumns()) << std::flush;
#ifdef _WIN32
	if (this->_bInteractiveInput) {
		std::wstring wstrInput;
		wchar_t wszBuffer[CONSOLE_READ_BUFFER_CAPACITY];
		DWORD dwCount = 0;
		do {
			if (!ReadConsoleW(this->_pInput, wszBuffer, CONSOLE_READ_BUFFER_CAPACITY, &dwCount, nullptr) || dwCount == 0) {
				throw EndOfInput{};
			}
			wstrInput.append(wszBuffer, dwCount);
		} while (wstrInput.back() != L'\n');
		if (wstrInput.front() == L'\x1a') {
			throw EndOfInput{};
		}
		wstrInput.pop_back();
		if (!wstrInput.empty() && wstrInput.back() == L'\r') {
			wstrInput.pop_back();
		}
		if (wstrInput.empty()) {
			return {};
		}
		const int iLength = static_cast<int>(wstrInput.size());
		const int iBytes = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wstrInput.data(),
			iLength, nullptr, 0, nullptr, nullptr);
		if (iBytes <= 0) {
			throw std::invalid_argument("Dữ liệu Unicode không hợp lệ.");
		}
		std::string strResult(iBytes, '\0');
		WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wstrInput.data(), iLength,
			strResult.data(), iBytes, nullptr, nullptr);
		return strResult;
	}
#endif
	std::string strResult;
	if (!std::getline(std::cin, strResult)) {
		throw EndOfInput{};
	}
	if (!strResult.empty() && strResult.back() == '\r') {
		strResult.pop_back();
	}
	return strResult;
}

std::string ConsoleUI::readPassword(std::string_view strPrompt) const {
#ifdef _WIN32
	if (this->_bInteractiveInput) {
		std::cout << promptFor(strPrompt, this->getColumns()) << std::flush;
		WORD wRepeats = 0;
		int iKey = 0;
		return masked([&] {
			while (wRepeats == 0) {
				INPUT_RECORD oEvent{};
				DWORD dwCount = 0;
				if (!ReadConsoleInputW(this->_pInput, &oEvent, 1, &dwCount) || dwCount == 0) {
					return -1;
				}
				if (oEvent.EventType == KEY_EVENT && oEvent.Event.KeyEvent.bKeyDown
					&& oEvent.Event.KeyEvent.uChar.UnicodeChar != 0) {
					iKey = oEvent.Event.KeyEvent.uChar.UnicodeChar;
					wRepeats = oEvent.Event.KeyEvent.wRepeatCount;
				}
			}
			--wRepeats;
			return iKey;
		});
	}
#else
	if (isatty(STDIN_FILENO)) {
		TerminalMode oTerminal;
		std::cout << promptFor(strPrompt, this->getColumns()) << std::flush;
		return masked([] {
			return std::cin.get();
		});
	}
#endif
	auto strResult = this->readLine(strPrompt);
	std::cout << std::string(std::min(strResult.size(), MAX_PASSWORD_LENGTH), '*') << '\n';
	return strResult;
}

bool ConsoleUI::confirm(std::string_view strPrompt, const bool bRetry) const {
	for (;;) {
		this->setColor(Tone::YELLOW);
		const auto strResult = this->readLine(strPrompt);
		this->setColor(Tone::DEFAULT);
		if (strResult == "c" || strResult == "C" || strResult == "y" || strResult == "Y") {
			return true;
		}
		if (strResult == "k" || strResult == "K" || strResult == "n" || strResult == "N" || strResult.empty()) {
			return false;
		}
		if (!bRetry) {
			throw std::invalid_argument("Xác nhận không hợp lệ.");
		}
		this->showWarning("Nhập Y để xác nhận hoặc N để hủy.");
	}
}

void ConsoleUI::show(const Employee& oEmployee) const {
	std::cout << '\n';
	constexpr int PROFILE_MIN_WIDTH = 2;
	const int iWidth = std::max(
		PROFILE_MIN_WIDTH,
		std::min(
			PROFILE_MAX_WIDTH,
			this->getColumns() - PROFILE_MARGIN
		)
	);
	const auto fnRow = [&](
		std::string_view strValue,
		bool bTitle = false) {
		this->setColor(Tone::CYAN);
		std::cout << "║ ";
		this->setColor(bTitle ? Tone::CYAN : Tone::WHITE);
		std::cout << fit(strValue, iWidth, bTitle);
		this->setColor(Tone::CYAN);
		std::cout << " ║\n";
	};

	this->setColor(Tone::CYAN);
	rule(iWidth + PROFILE_BORDER_PADDING, "╔", "╗");
	fnRow("THÔNG TIN NHÂN VIÊN", true);
	rule(iWidth + PROFILE_BORDER_PADDING, "╠", "╣");

	std::ostringstream oProfile;
	oProfile << oEmployee;
	std::istringstream oLines(oProfile.str());
	std::string strLine;
	while (std::getline(oLines, strLine)) {
		forEachWrappedLine(strLine, iWidth, fnRow);
	}
	rule(iWidth + PROFILE_BORDER_PADDING, "╚", "╝");
	this->setColor(Tone::DEFAULT);
}

void ConsoleUI::showMessage(std::string_view strMessage) const {
	std::cout << strMessage << '\n';
}

void ConsoleUI::showSuccess(std::string_view strMessage) const { 
	this->showStatus(Tone::GREEN, "THÀNH CÔNG", strMessage);
}

void ConsoleUI::showError(std::string_view strMessage) const { 
	this->showStatus(Tone::RED, "LỖI", strMessage);
}

void ConsoleUI::showWarning(std::string_view strMessage) const { 
	this->showStatus(Tone::YELLOW, "CẢNH BÁO", strMessage);
}

int ConsoleUI::getColumns() const noexcept {
#ifdef _WIN32
	CONSOLE_SCREEN_BUFFER_INFO oInfo{};
	if (this->_bInteractiveOutput && GetConsoleScreenBufferInfo(this->_pOutput, &oInfo)) {
		return oInfo.srWindow.Right - oInfo.srWindow.Left + 1;
	}
#else
	winsize oSize{};
	if (isatty(STDOUT_FILENO) && ioctl(STDOUT_FILENO, TIOCGWINSZ, &oSize) == 0 && oSize.ws_col) {
		return oSize.ws_col;
	}
#endif
	return DEFAULT_CONSOLE_WIDTH;
}

bool ConsoleUI::isInteractive() const noexcept {
#ifdef _WIN32
	return this->_bInteractiveInput && this->_bInteractiveOutput;
#else
	return isatty(STDIN_FILENO) && isatty(STDOUT_FILENO);
#endif
}

void ConsoleUI::showStatus(const Tone eTone, std::string_view strLabel, std::string_view strMessage) const {
	this->setColor(eTone);
	std::cout << '[' << strLabel << "] " << strMessage << '\n';
	this->setColor(Tone::DEFAULT);
}

void ConsoleUI::setColor(const Tone eTone) const {
#ifdef _WIN32
	if (this->_bInteractiveOutput) {
		constexpr WORD PALETTE[] = {0, 9, 11, 15, 10, 14, 12};
		std::cout.flush();
		SetConsoleTextAttribute(this->_pOutput, eTone == Tone::DEFAULT ? this->_wOriginalColor
				: (this->_wOriginalColor & 0xf0) | PALETTE[static_cast<int>(eTone)]);
	}
#else
	if (isatty(STDOUT_FILENO)) {
		constexpr const char* PALETTE[] = {"0", "94", "96", "97", "92", "93", "91"};
		std::cout << "\x1b[" << PALETTE[static_cast<int>(eTone)] << 'm';
	}
#endif
}
