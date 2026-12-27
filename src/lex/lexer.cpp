#include <cctype>

#include "lexer.hpp"
#include "token.hpp"
#include "leittype/leittype.hpp"

#include <string_view>
#include <vector>


lex::lex(const std::string_view src)
    :   source(src) {} 

char lex::peek() const
{
    if(isEnd()) return '\0';
    return source[pos];
}

bool lex::isEnd() const
{
    return pos >= source.size();
}

char lex::advance()
{
    if(isEnd()) return '\0';

    const char c = peek();
    ++pos;

    if(c == '\n')
    {
        ++line;

        column = 1;
    } 
    else
    {
        ++column;
    }

    return c;
}

std::vector<tk> lex::analyzer()
{
    std::vector<tk> tokens;

    while(!isEnd())
    {
        const char c = static_cast<unsigned char>(peek());
        if(leitspace(c))
        {
            advance();

        } 
        else if(leitdigit(c))
        {
            std::size_t startPosition = pos;
            std::size_t startColumn = column;

            while(!isEnd() && leitdigit(peek()))
            {
                advance();
            }

            std::string_view lexeme = source.substr(startPosition , (pos - startPosition));
            tokens.push_back({tkType::LitInt , lexeme , line , startColumn});

            
        } 
        else
        {
            advance();
        }
    }

    return tokens;
}