#ifndef TERMINAL_MODE_H
#define TERMINAL_MODE_H

#ifndef _WIN32
#include <termios.h>

class TerminalMode {
public:
	/**********************************************************
	 * @Description Tắt echo và chế độ nhập theo dòng.
	 **********************************************************/
	TerminalMode();
	/**********************************************************
	 * @Description Khôi phục chế độ Terminal ban đầu.
	 **********************************************************/
	~TerminalMode();

private:
	termios _oOriginal{};
};
#endif

#endif
