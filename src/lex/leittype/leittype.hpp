#pragma once

/*

    This header file provides functions for checking a single character to see if it is a digit,
    a letter, a punctuation mark, or a whitespace character. In short, it serves as an alternative 
    to the standard library functions found in `<cctype>`.

    Этот заголовочный файл предоставляет функции для проверки отдельного символа: является ли он цифрой,
    буквой, знаком пунктуации или пробельным символом. По сути, он служит альтернативой функциям
    из стандартной библиотеки, представленным в `<cctype>`.

*/

bool leitspace(const unsigned char c);
bool leitdigit(const unsigned char c);
bool leitpunct(const unsigned char c);
bool leitwords(const unsigned char c);