#pragma once

#include<cstddef>
#include<string>
#include<vector>
#include"errors.h"

//We have to make sure chars are not negative in value - on Mac sometimes they are
#define SAFE_ISDIGIT(x) std::isdigit(static_cast<unsigned char>(x))
#define SAFE_ISALPHA(x) std::isalpha(static_cast<unsigned char>(x))
#define SAFE_ISSPACE(x) std::isspace(static_cast<unsigned char>(x))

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

    //Token vector to return
    std::vector<Token> tokens;
    //Cursor position
    std::size_t pos = 0;

    //walk the source string
    while(pos < source.size())
    {
        const char c = source[pos];
        //CASE: white space - advance
        if(SAFE_ISSPACE(c)) pos++;

        //CASE: number - continue advancing until number is over,
        //save all as single token
        else if(SAFE_ISDIGIT(c))
        {
            std::size_t start = pos;
            bool periodFound = false;
            //Check incoming character
            pos++;

            //Start scanning the body of the token
            while(pos < source.size())
            {
                //If next character was a period, advance and continue
                if(source[pos] == '.') {
                    //Move the cursor
                    pos++; 

                    //token cannot have more than one period, exit if
                    //one had already been found
                    if(periodFound == true) {
                        throw SyntaxError("lexer::tokenize: A token cannot contain multiple periods", pos);
                    }
                    
                    //State that a period has been found
                    periodFound = true;
                    
                    //check incoming character is a digit
                    if(!SAFE_ISDIGIT(source[pos]))
                        throw SyntaxError("lexer::tokenize: A period must be followed by a digit", pos);
                    
                    //continue scanning token (restart loop)
                    continue;
                }

                //if next character is a digit, advance cursor
                else if(SAFE_ISDIGIT(source[pos])) pos++;

                //else, exit loop
                else break;
            }

            //add the chars between "start" and "pos" as a token
            std::string token = source.substr(start, pos - start);

            try{
                //convert to double, throws std::out_of_range if invalid
                double token_d = std::stod(token);
                
                //Size check: make sure it is not larger than what's allowed for a double
                tokens.push_back({
                    TokenType::Number,
                    token,
                    token_d,   
                    pos
                });

            } catch(const std::out_of_range& e){
                //start + 1 to give us the 1-based position of the start of the token
                throw SyntaxError("lexer::tokenize: number out of range", start + 1);
            }
        }

        //CASE: identifiers - a var name, starts with a letter or an underscore
        else if(std::isalpha(c) || c == '_')
        {
            std::size_t start = pos;
            pos++;

            //token continues as long as incoming chars are letters, nums,
            //or underscores
            while(
                SAFE_ISDIGIT(source[pos]) ||
                SAFE_ISALPHA(source[pos]) ||
                source[pos] == '_'
            ){
                pos++;
            }

            //Extract token substring, add it to tokens vector
            std::string token = source.substr(start, pos - start);
            tokens.push_back({
                TokenType::Identifier,
                token,
                0.0,      //Non-number tokens always have 0 as value
                pos
            });
        }

        //CASE: symbols - one token each
        else if(c == '+'){
            tokens.push_back({
                TokenType::Plus,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == '-'){
            tokens.push_back({
                TokenType::Minus,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == '*'){
            tokens.push_back({
                TokenType::Star,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == '/'){
            tokens.push_back({
                TokenType::Slash,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == '='){
            tokens.push_back({
                TokenType::Equals,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == '('){
            tokens.push_back({
                TokenType::LeftParen,
                std::string(1, c),
                0.0,
                ++pos
            });
        }
        else if(c == ')'){
            tokens.push_back({
                TokenType::RightParen,
                std::string(1, c),
                0.0,
                ++pos
            });
        }

        //CASE: none of the above - throw exception
        else
        {
            pos++;
            throw SyntaxError("lexer::tokenize: unexpected character '" + std::string(1, c) + "'", pos);
        }
    }

    //Always add an END token at the end
    tokens.push_back({
        TokenType::End,
        "",
        0.0,
        ++pos
    });

    return tokens;
}