#include "parser.hpp"

#include <cstddef>
#include <vector>

pars::pars(std::vector<tk> src)
    : tokens(src) {}

tk pars::peek() const
{
    if(!isEnd()) return tokens[pos];
}

bool pars::isEnd() const
{
    return tokens[pos].type == tkType::TkTOE;
}

tk pars::advance()
{
    const tk currentToken = peek();
    if(!isEnd())
    {
        ++pos;   
    }
    return currentToken; 
}

bool pars::match(tkType reqType)
{
    if(peek().type == reqType)
    {
        advance();
        return true;
    } 
    else
    {
        return false;
    }
}