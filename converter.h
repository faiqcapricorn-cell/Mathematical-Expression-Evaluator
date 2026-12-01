#ifndef CONVERTER_H
#define CONVERTER_H

#include "stacks_token_helpers.h"

// Step 2: converts infix tokens to postfix tokens (Shunting-yard).
// Returns the number of tokens stored in postfix[].
// Throws const char* on mismatched parentheses.
int infixToPostfix(const Token tokens[], int count, Token postfix[]);

#endif