#include "../src/errors.h"
#include "../src/lexer.h"

#include <cassert>
#include<iostream>
#include<string>
#include<vector>

//Returns the column of the character that's causing a SyntaxError
std::size_t errorColumn(const std::string& source)
{
    try{ tokenize(source); } 
    catch( const SyntaxError& error ) { return error.column(); }

    //return 0 if no errors occur
    return 0;
}

//Returns the full error message of a SyntaxError
std::string errorMessage(const std::string& source)
{
    try{ tokenize(source); }
    catch( const SyntaxError& error ) { return error.what(); }

    //return "" if no errors occur
    return "";
}

void testEmptyInput()
{
    const std::vector<Token> tokens = tokenize("");
    assert(tokens.size() == 1);
    assert(tokens[0].type == TokenType::End);
    assert(tokens[0].text == "");
    assert(tokens[0].column == 1);
    assert(tokenize(" \t").size() == 1);
}

int main()
{
    testEmptyInput();
    std::cout << "All lexer tests passed\n";
}