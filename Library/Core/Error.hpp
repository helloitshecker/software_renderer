#pragma once
#include <string>

// Any Constructor should always modify error so var decay doesnt occur :)
struct Error {
    std::string msg;
    bool error;

    Error(const std::string& msg) : msg(msg), error(true) {}
    Error() : msg(""), error(false) {}

    explicit operator bool() const noexcept {
        return error;
    }
};
