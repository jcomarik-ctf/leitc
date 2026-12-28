#pragma once

#include <cstddef>
#include <string_view>

/* 
    This hpp defines all possible token types, 
    including keywords, operators, and various literals.
    It also defines the token structure itself, which encompasses the token type,
    its content (the lexeme), and the line and column number 
    of the token within the source code (which will be important later on).
    
    В этом заголовочном файле описываются все возможные типы токенов ,
    то есть включающие в себя ключ. слова , операторы и общие литералы.
    Также описывается сама структура токена , которая включает в себя тип токена ,
    его содержимое - лексему , номер строки 
    и столбца токена в исходном коде 
    (важно будет в дальнейшем). 
*/

enum class tkType{
    
    // EOF & Unknown

    TkEOF,
    TkTOE,
    TkUnknown,

    // Keywords

        // Data Types

    TkInt,
    TkDouble,
    TkReal,
    TkBool,
    TkString,
    TkShort,
    TkChar,
    TkByte,
    TkVoid,

        // Language

    TkReturn,
    TkFnc,
    TkConst,
    TkNull,
    TkImport,
    TkUse,

    // Identifier

    TkIdentifier,

    // Operators and Punctuation

    Declare,      // :=
    Assign,       // =
    Comma,        // ,
    Dot,          // .
    Equal,        // ==
    StrongEqual,  // ===
    Plus,         // +
    Minus,        // -
    Divide,       // /
    Star,         // *
    Semicolon,    // ;
    Colon,        // :
    OpenRound,    // (
    CloseRound,   // )
    OpenBrace,    // {
    CloseBrace,   // }
    OpenSquare,   // [
    CloseSquare,  // ]
    Quotes,       // "


    // literals

    LitInt,
    LitReal,
    LitString,
    LitChar,

    TkTrue,
    TkFalse,
    

};

/* token struct     */
/* структура токена */
struct tk{

    tkType type{tkType::TkUnknown};        // type
    std::string_view lexeme{};             // "lexeme"

    std::size_t line{1};                   // line of token in src
    std::size_t column{1};                 // column of token in src
           
};