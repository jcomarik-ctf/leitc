#include "lexer.hpp"
#include "token.hpp"

#include "leittype/leittype.hpp"

#include <string_view>
#include <vector>
#include <unordered_map>
#include <iostream>

static const std::unordered_map<std::string_view , tkType> keywords{

    /* Data Types */
    {"int" ,    tkType::TkInt},
    {"double" , tkType::TkDouble},
    {"real" ,   tkType::TkReal},
    {"bool" ,   tkType::TkBool},
    {"str" ,    tkType::TkString},
    {"short" ,  tkType::TkShort},
    {"char" ,   tkType::TkChar},
    {"byte" ,   tkType::TkByte},
    {"void" ,   tkType::TkVoid},

    /* Language constructs */
    {"ret" ,    tkType::TkReturn},
    {"fnc" ,    tkType::TkFnc},
    {"const" ,  tkType::TkConst},
    {"null" ,   tkType::TkNull},
    {"import" , tkType::TkImport},
    {"use",     tkType::TkUse},

    /* Inputable boolean literals */
    {"true" ,   tkType::TkTrue},
    {"false",   tkType::TkFalse},

};

static const std::unordered_map<std::string_view , tkType> punctuation{

    /* Punctuation */
    {":=" ,     tkType::Declare},
    {"=" ,      tkType::Assign},
    {"," ,      tkType::Comma},
    {"." ,      tkType::Dot},
    {"==" ,     tkType::Equal},
    {"===" ,    tkType::StrongEqual},
    {"+" ,      tkType::Plus},
    {"-" ,      tkType::Minus},
    {"/" ,      tkType::Divide},
    {"*" ,      tkType::Star},
    {";" ,      tkType::Semicolon},
    {":" ,      tkType::Colon},
    {"(" ,      tkType::OpenRound},
    {")" ,      tkType::CloseRound},
    {"{" ,      tkType::OpenBrace},
    {"}" ,      tkType::CloseBrace},
    {"[" ,      tkType::OpenSquare},
    {"]" ,      tkType::CloseSquare},
    {"\"",      tkType::Quotes},
};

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
        else if(leitwords(c))
        {
            std::size_t startPosition = pos;
            std::size_t startColumn = column;

            while(!isEnd() && leitwords(peek()))
            {
                advance();
            }

            std::string_view lexeme = source.substr(startPosition , (pos - startPosition));
            const auto exist = keywords.find(lexeme);

            if(exist != keywords.end())
            {
                tokens.push_back({exist->second , lexeme , line , startColumn});
            }
            else
            {
                tokens.push_back({tkType::TkIdentifier , lexeme , line , startColumn});
            }

        }
        else if(c == '"')
        {
            std::size_t startPosition = pos;

            std::size_t startColumn = column;
            std::size_t startLine = line;

            advance();
            while(!isEnd() && peek() != '"')
            {
                advance();
            }

            if(isEnd())
            {
                std::cerr << "unterminated string at line: " << startLine << ", column: " << column << "\n"; 
            }
            else
            {
                std::string_view lexeme = source.substr(startPosition , (pos - startPosition));
                tokens.push_back({tkType::LitString, lexeme , line , startColumn});

                advance();
            }

        }
        else if(leitpunct(c))
        {
            std::size_t startColumn = column;

            bool match = false;

            for(std::size_t i = 3 ; i >= 1 && !match ; --i)
            {
                std::string_view lexeme = source.substr(pos , i);
                const auto exist = punctuation.find(lexeme);

                if(exist != punctuation.end())
                {
                    tokens.push_back({exist->second , lexeme , line , startColumn});
                    match = true;

                    for(std::size_t i = 0 ; i < lexeme.size() ; ++i)
                    {
                        advance();
                    }
                }
            }

            if(!match)
            {
                std::cerr << "unknown operator on line: " << line << ", column: " << column << "\n"; 
                advance();
            }

        }
        else
        {
            advance();
        }
    }

    tokens.push_back({tkType::TkTOE , "END" , line , column});

    return tokens;
}