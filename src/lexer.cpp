#include <iostream>
#include "lexer.hpp"
#include <stdexcept>

Lexer::Lexer(std::string text) : text(text) {}

Token Lexer::nextToken() 
{
    if (index >= text.size()) 
    {
        return Token{TokenType::END_OF_FILE, "", line, column};
    }

    char current = text[index];

    index++;
    column++;


    switch (current) 
    {
    case '(':
        return Token
        {
            .type = TokenType::LPAREN, 
            .lexeme = std::string_view(&text[index - 1], 1),
            .line = line,
            .column = column - 1
        };

    default:
        throw std::runtime_error(
            std::string("Unexpected character: '") + current + "'"
        );

    case ')':
        return Token 
        {
            .type = TokenType::RPAREN,
            .lexeme = std::string_view(&text[index - 1], 1),
            .line = line,
            .column = column - 1
        };

    case '+':
        return Token
        {
            .type = TokenType::PLUS,
            .lexeme = std::string_view(&text[index - 1], 1),
            .line = line,
            .column = column - 1
        };

    case '-':
        return Token 
        {
            .type = TokenType::MINUS,
            .lexeme = std::string_view(&text[index - 1], 1),
            .line = line,
            .column = column - 1
        };
    }

    
}




