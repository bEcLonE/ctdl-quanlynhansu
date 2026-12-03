#include "Personnel.h"
#include "TextIO.h"
#include "Utf8.h"

#include <initializer_list>
#include <ostream>

namespace {
bool alnum(char value) noexcept {
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z')
        || (value >= '0' && value <= '9');
}

bool decimalDigit(std::uint32_t code) noexcept {
    // Unicode decimal digits are encoded in consecutive sets of ten.
    constexpr std::uint32_t ZEROES[] = {
        0x30, 0x660, 0x6f0, 0x7c0, 0x966, 0x9e6, 0xa66, 0xae6,
        0xb66, 0xbe6, 0xc66, 0xce6, 0xd66, 0xde6, 0xe50, 0xed0,
        0xf20, 0x1040, 0x1090, 0x17e0, 0x1810, 0x1946, 0x19d0, 0x1a80,
        0x1a90, 0x1b50, 0x1bb0, 0x1c40, 0x1c50, 0xa620, 0xa8d0, 0xa900,
        0xa9d0, 0xa9f0, 0xaa50, 0xabf0, 0xff10, 0x104a0, 0x10d30, 0x10d40,
        0x11066, 0x110f0, 0x11136, 0x111d0, 0x112f0, 0x11450, 0x114d0, 0x11650,
        0x116c0, 0x116d0, 0x116da, 0x11730, 0x118e0, 0x11950, 0x11bf0, 0x11c50,
        0x11d50, 0x11da0, 0x11f50, 0x16130, 0x16a60, 0x16ac0, 0x16b50, 0x16d70,
        0x1ccf0, 0x1d7ce, 0x1d7d8, 0x1d7e2, 0x1d7ec, 0x1d7f6, 0x1e140, 0x1e2f0,
        0x1e4f0, 0x1e5f1, 0x1e950, 0x1fbf0,
    };
    for (const auto zero : ZEROES) {
        if (code >= zero && code - zero < 10) {
            return true;
        }
    }
    return false;
}
}

std::string Validation::accountKey(std::string_view username) {
    std::string result(username);
    for (auto& letter : result) {
        if (letter >= 'A' && letter <= 'Z') {
            letter = static_cast<char>(letter + ('a' - 'A'));
        }
    }
    return result;
}

bool Validation::username(std::string_view value) {
    if (value.empty() || value.size() > 48) {
        return false;
    }
    for (const auto ch : value) {
        if (!alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    const auto key = accountKey(value);
    if (key == "administrators" || key == "employees" || key == "con"
        || key == "prn" || key == "aux" || key == "nul") {
        return false;
    }
    return !(key.size() == 4 && (key.compare(0, 3, "com") == 0
        || key.compare(0, 3, "lpt") == 0) && key[3] >= '0' && key[3] <= '9');
}

bool Validation::password(std::string_view value) {
    if (value.empty() || value.size() > 128) {
        return false;
    }
    for (const auto ch : value) {
        if (ch < '!' || ch > '~') {
            return false;
        }
    }
    return true;
}

bool Validation::text(std::string_view value) {
    if (value.empty() || value.size() > 512) {
        return false;
    }
    bool nonSpace = false;
    std::size_t offset = 0;
    while (offset < value.size()) {
        std::uint32_t code = 0;
        if (!Utf8::next(value, offset, code) || code < 0x20 || (code >= 0x7f && code <= 0x9f)) {
            return false;
        }
        nonSpace = nonSpace || (code != ' ' && code != 0xa0 && code != 0x3000);
    }
    return nonSpace;
}

bool Validation::name(std::string_view value) {
    if (!text(value)) {
        return false;
    }
    std::size_t offset = 0;
    while (offset < value.size()) {
        std::uint32_t code = 0;
        Utf8::next(value, offset, code);
        if (decimalDigit(code)) {
            return false;
        }
    }
    return true;
}

bool Validation::phone(std::string_view value) {
    return value.size() == 10 && value.find_first_not_of("0123456789") == std::string_view::npos;
}

bool Validation::email(std::string_view value) {
    const auto at = value.find('@');
    if (value.size() > 254 || at == std::string_view::npos || at == 0 || at > 64
        || value.back() == '.' || value[at - 1] == '.' || value.front() == '.'
        || value.find("..") != std::string_view::npos) {
        return false;
    }
    for (const auto ch : value.substr(0, at)) {
        if (!alnum(ch) && ch != '.' && ch != '_' && ch != '+' && ch != '-') {
            return false;
        }
    }
    auto domain = value.substr(at + 1);
    if (domain.find('.') == std::string_view::npos) {
        return false;
    }
    while (!domain.empty()) {
        const auto dot = domain.find('.');
        const auto label = domain.substr(0, dot);
        if (label.empty() || label.size() > 63 || !alnum(label.front()) || !alnum(label.back())) {
            return false;
        }
        for (const auto ch : label) {
            if (!alnum(ch) && ch != '-') {
                return false;
            }
        }
        if (dot == std::string_view::npos) {
            return true;
        }
        domain.remove_prefix(dot + 1);
    }
    return false;
}

void User::swapAccount(User& other) noexcept {
    username_.swap(other.username_);
    password_.swap(other.password_);
}

void Employee::setField(ProfileField field, std::string value) {
    switch (field) {
    case ProfileField::Name:
        if (!Validation::name(value)) {
            throw std::invalid_argument("Họ tên không hợp lệ hoặc chứa chữ số.");
        }
        name_ = std::move(value);
        return;
    case ProfileField::Address:
        if (!Validation::text(value)) {
            throw std::invalid_argument("Địa chỉ không hợp lệ.");
        }
        address_ = std::move(value);
        return;
    case ProfileField::Phone:
        if (!Validation::phone(value)) {
            throw std::invalid_argument("Số điện thoại phải có đúng 10 chữ số.");
        }
        phone_ = std::move(value);
        return;
    case ProfileField::Email:
        if (!Validation::email(value)) {
            throw std::invalid_argument("Email không hợp lệ.");
        }
        email_ = std::move(value);
        return;
    }
    throw std::invalid_argument("Trường hồ sơ không hợp lệ.");
}

void Employee::swap(Employee& other) noexcept {
    swapAccount(other);
    name_.swap(other.name_);
    address_.swap(other.address_);
    phone_.swap(other.phone_);
    email_.swap(other.email_);
}

std::istream& operator>>(std::istream& input, Employee& employee) {
    Employee candidate(employee);
    for (const auto field : {ProfileField::Name, ProfileField::Address, ProfileField::Phone,
                             ProfileField::Email}) {
        std::string line;
        if (!readLine(input, line)) {
            input.setstate(std::ios::failbit);
            return input;
        }
        if (field == ProfileField::Name && line.compare(0, 3, "\xef\xbb\xbf") == 0) {
            line.erase(0, 3);
        }
        try {
            candidate.setField(field, std::move(line));
        } catch (const std::invalid_argument&) {
            input.setstate(std::ios::failbit);
            return input;
        }
    }
    employee.swap(candidate);
    return input;
}

std::ostream& operator<<(std::ostream& output, const Employee& employee) {
    return output << "Username: " << employee.username() << '\n'
                  << "Họ tên: " << employee.name() << '\n'
                  << "Địa chỉ: " << employee.address() << '\n'
                  << "Điện thoại: " << employee.phone() << '\n'
                  << "Email: " << employee.email() << '\n';
}
