#pragma once

#include <stdexcept>

namespace katan::exceptions {

    class BoardGenerationError : public std::logic_error {
    public:
        using std::logic_error::logic_error;
    };

}