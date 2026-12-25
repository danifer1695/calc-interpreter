#include "../src/errors.h"
#include "../src/lexer.h"

#include <cassert>
#include<iostream>
#include<string>
#include<vector>
#include<cstring>

//Global vars
bool DEBUGGING = false;

//visualize what the lexer does
void verbose(const std::vector<Token>& tokens)
{
    for (const auto t: tokens)
        std::cout << "[" << t.text << "] column " << t.column << std::endl;
}

//Returns the column of the character that's causing a SyntaxError
std::size_t errorColumn(const std::string& source)
{
    try{ tokenize(source); } 
    catch( const SyntaxError& error ) { 
        //std::cout << "Error col: " + std::to_string(error.column()) << std::endl; 
        return error.column(); 
    }

    //return 0 if no errors occur
    return 0;
}

//Returns the full error message of a SyntaxError
std::string errorMessage(const std::string& source)
{
    try{ tokenize(source); }
    catch( const SyntaxError& error ) { 
        //std::cout << "Error message: " << error.what() << std::endl;
        return error.what(); 
    }

    //return "" if no errors occur
    return "";
}

void testEmptyInput()
{
    const std::vector<Token> tokens = tokenize("");
    if(DEBUGGING) verbose(tokens);

    assert(tokens.size() == 1);
    assert(tokens[0].type == TokenType::End);
    assert(tokens[0].text == "");
    assert(tokens[0].column == 1);
    assert(tokenize(" \t").size() == 1);
}

void testNumbers() {
    const std::vector<Token> tokens = tokenize("42 3.25 007");
    if(DEBUGGING) verbose(tokens);

    assert(tokens.size() ==4);
    assert(tokens[0].type == TokenType::Number);
    assert(tokens[0].text == "42");
    assert(tokens[0].value == 42.0);
    assert(tokens[1].text == "3.25");
    assert(tokens[1].value == 3.25);
    assert(tokens[2].value == 7.0);
}

void testIdentifiers() {
    const std::vector<Token> tokens = tokenize("x totel_2 _tmp 2x");
    if(DEBUGGING) verbose(tokens);

    assert(tokens.size() == 6);
    assert(tokens[0].type == TokenType::Identifier);
    assert(tokens[0].text == "x");
    assert(tokens[1].text == "totel_2");
    assert(tokens[2].text == "_tmp");
    //Identifier cannot start with numvers, so 2x is 2 tokens
    assert(tokens[3].type == TokenType::Number);
    assert(tokens[4].type == TokenType::Identifier);
}

void testSymbols() {
    const std::vector<Token> tokens = tokenize("+-*/=()");
    if(DEBUGGING) verbose(tokens);

    const std::vector<TokenType> expected = {
        TokenType::Plus,
        TokenType::Minus,
        TokenType::Star,
        TokenType::Slash,
        TokenType::Equals,
        TokenType::LeftParen,
        TokenType::RightParen,
        TokenType::End
    };
    assert(tokens.size() == expected.size());
    for(std::size_t i = 0; i < expected.size(); i++)
        assert(tokens[i].type == expected[i]);
}

void testRunningExample()
{
    //spaces are not added as tokens or to other tokens
    assert(tokenize("x = 3 + 4 * 5").size() == 8);
    //lexer should be able to tell the tokens apart without spaces
    assert(tokenize("x=3+4*5").size() == 8);
}

void testColumns()
{
    const std::vector<Token> tokens = tokenize("ab + 10");
    if(DEBUGGING) verbose(tokens);

    assert(tokens[0].column == 1);
    assert(tokens[1].column == 4);
    assert(tokens[2].column == 6);
    assert(tokens[3].column == 8);  //End token
}

void testErrors()
{
    assert(errorColumn("1 + 2") == 0);
    assert(errorColumn("1 $ 2") == 3);
    assert(errorColumn(".5") == 1);
    assert(errorColumn("5.") == 2);
    assert(errorColumn("1.2.3") == 4);

    //Careful here, we are comparing for an exact match in 
    //error messages. Any small change to them will make the tests fail!
    assert(errorMessage("3 $ 4")
        == "Syntax error at column 3: lexer::tokenize: unexpected character '$'"); 
    assert(errorMessage(std::string(400, '9')) 
        == "Syntax error at column 1: lexer::tokenize: number out of range");
}

int main(int argc, char* args[])
{
    //CL FLAGS
    //---------------------------------------------------------
    //"-v": verbose
    if(argc > 1){
        //returns 0 if equal
        if(!std::strcmp(args[1], "-v")) DEBUGGING = true;
    } 
    
    //---------------------------------------------------------
    testEmptyInput();
    testNumbers();
    testIdentifiers();
    testSymbols();
    testRunningExample();
    testErrors();
    std::cout << "test_lexer::main: All lexer tests passed\n";
}