#pragma once
#include <string>

enum TokenType {
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    ASSIGN,
    END
};

struct Token {
    TokenType type;
    std::string value;
};