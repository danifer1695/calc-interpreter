#pragma once

#include<cstddef>
#include<string>
#include<vector>

enum class TokenType
{
    Number,         //ex: 5, 15, 924...
    Identifier,     //assignment, "="
    Plus,
    Minus,
    Star,
    Slash,
    Equals,
    LeftParen,       //left parenthesis
    RightParen,
    End
};

struct Token
{
public:
    TokenType type;
    std::string text;   //The specific set of chas, empty for end
    double value;       //used only if Number, 0 otherwise
    std::size_t column;  //position of first character, starting at 1
};

//=================================================
//tokenize()
//=================================================
//Splits source into tokens, last token is always End.
//Throws an Syntax error if it meets a character that does not start 
// any token.
std::vector<Token> tokenize(const std::string& source)
{
    //WIP
}