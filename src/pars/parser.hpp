#pragma once

#include <cstddef>
#include <vector>

#include "../lex/token.hpp"

class pars {
private:

    std::size_t pos{0};

    std::vector<tk> tokens;
    
    bool isEnd() const;

    tk peek() const;

    tk advance();

    bool match(tkType reqType);

public:

    explicit pars(std::vector<tk> src);
    
    
};