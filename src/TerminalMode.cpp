#include "TerminalMode.h"

#ifndef _WIN32
#include <stdexcept>
#include <unistd.h>

TerminalMode::TerminalMode() {
	if (tcgetattr(STDIN_FILENO, &this->_oOriginal) != 0) {
		throw std::runtime_error("Không đọc được chế độ terminal.");
	}
	auto oTermMode = this->_oOriginal;
	oTermMode.c_lflag &= ~(ECHO | ICANON);
	oTermMode.c_cc[VMIN] = 1;
	oTermMode.c_cc[VTIME] = 0;
	if (tcsetattr(STDIN_FILENO, TCSANOW, &oTermMode) != 0) {
		throw std::runtime_error("Không bật được chế độ che mật khẩu.");
	}
}

TerminalMode::~TerminalMode() {
	tcsetattr(STDIN_FILENO, TCSANOW, &this->_oOriginal);
}
#endif
