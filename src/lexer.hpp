#pragma once
#include <cstddef>
#include <string_view>

enum class TokenType {
    IDENTIFIER,

    IF,
    ELSE,
    FOR,
    IN,

    NUMBER,
    STRING,

    PLUS,
    MINUS,
    STAR,
    SLASH,
    MODULO,

    ASSIGN,

    EQ,
    NEQ,
    LT,
    GT,
    LTE,
    GTE,

    LPAREN,
    RPAREN,
    LBRACKET,
    RBRACKET,

    COLON,
    COMMA,
    DOT,

    NEWLINE,
    INDENT,
    DEDENT,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string_view lexeme; 
    std::size_t line;        
    std::size_t column;      
};