#pragma once

#include<cstddef>
#include<stdexcept>
#include<string>

//=================================================================
//InterpreterError
//=================================================================
//Base error class: out other error classes will inherit from it
class InterpreterError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

//=================================================================
//SyntaxError
//=================================================================
//Inherits from InterpreterError, text is not a valid program
//Thrown by the lexer and by the parser
//ex: "3 +" -> not a valid equation 
class SyntaxError : public InterpreterError
{
private:
    std::size_t column_;

public:
    //Constructor
    SyntaxError(const std::string& message, std::size_t column)
        : InterpreterError("Syntax error at column " 
            + std::to_string(column)
            + ": "
            + message), 
        column_(column) {}
    
    //Getter
    std::size_t column() const { return column_; }
};

//=================================================================
//EvaluationError
//=================================================================
//Program is valid but cannot be computed, thrown by the evaluator
//ex: "1 / 0" -> valid equation, no valid answer
class EvaluationError : public InterpreterError
{
public:
    explicit EvaluationError(const std::string& message)
        : InterpreterError("Evaluation error: " + message) {}
};