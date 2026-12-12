#include "TestDir.h"

#include <chrono>
#include <stdexcept>
#include <system_error>

namespace fs = std::filesystem;

TestDir::TestDir()
	: _oDirectory(fs::temp_directory_path() / ("ctdl-unit-" + std::to_string(
	std::chrono::steady_clock::now().time_since_epoch().count()))) {
	if (!fs::create_directory(this->_oDirectory)) {
		throw std::runtime_error("create fixture");
	}
}

TestDir::~TestDir() {
	std::error_code ecIgnored;
	fs::remove_all(this->_oDirectory, ecIgnored);
}
