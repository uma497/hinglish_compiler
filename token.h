// token.h
// This file answers: "what kinds of words exist in our language?"

#pragma once       // means: only include this file once, even if included many times
#include <string>  // we need std::string to store the word itself

// An enum is a list of named numbers.
// TOKEN is not stored anywhere — it's just a label.
enum TokenType {
    KEYWORD,      // maan_lo, dikhao
    IDENTIFIER,   // variable names like x, y, result
    NUMBER,       // 5, 10, 42
    ASSIGN,       // =
    END           // marks end of file — very important!
};

// A Token is ONE word from the source file.
// It has two parts:
//   type  → what KIND of word is it?
//   value → what is the actual text?
struct Token {
    TokenType type;   // e.g. NUMBER
    std::string value; // e.g. "5"
};