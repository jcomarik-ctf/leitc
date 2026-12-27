#pragma once

#include <cctype>
#include <vector>
#include <string_view>
#include <cstddef>


#include "token.hpp"

class lex {
private:

    /* info for errors */
    std::size_t line{1};
    std::size_t column{1};

    std::string_view source;
    size_t pos{0};

    bool isEnd() const;

    char peek() const;

    char advance();

public:

    explicit lex(const std::string_view src);
    std::vector<tk> analyzer();


};