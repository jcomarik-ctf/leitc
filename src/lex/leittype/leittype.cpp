#include "leittype.hpp"

bool leitspace(const unsigned char c)
{
    return c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\v' || c == '\f';
}

bool leitdigit(const unsigned char c)
{
    return c >= '0' && c <= '9';
}

bool leitpunct(const unsigned char c)
{
    return (c >= '!' && c <= '/') || (c >= ':' && c <= '@') || (c >= '[' && c <= '`') || (c >= '{' && c <= '~');
}

bool leitwords(const unsigned char c)
{
    return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) || c == '_' || leitdigit(c);
}