/*
 * Mathematical Expression Evaluator
 * ---------------------------------
 * Evaluates expressions such as:  3 + 4 * (2 - 1) ^ 2
 *
 * Steps:
 *   1. Tokenization          : text    -> tokens
 *   2. Infix to Postfix      : tokens  -> postfix tokens (Shunting-yard)
 *   3. Postfix Evaluation    : postfix -> final result
 *
 * Supports: + - * / ^  (with precedence and associativity), parentheses,
 *           decimals, unary minus, and error handling.
 * Data structure: Stack implemented with an array.
 * Only the <iostream> library is used.
 * Note: the exponent in '^' must be a whole number (e.g. 2 ^ 10, 2 ^ -1).
 */

#include <iostream>
#include "stacks_token_helpers.h"
#include "tokenizer.h"

using namespace std;

// ---------------------------------------------------------------
// Step 2: Infix to Postfix (Shunting-yard algorithm)
// Returns the number of tokens stored in the postfix[] array.
// ---------------------------------------------------------------
int infixToPostfix(const Token tokens[], int count, Token postfix[]) {
    int outCount = 0;
    Stack<Token> ops;

    for (int i = 0; i < count; i++) {
        Token t = tokens[i];

        switch (t.type) {
            case NUMBER:
                postfix[outCount++] = t;
                break;

            case OPERATOR:
                // Unary minus is a prefix operator: just push it
                if (t.op == '~') {
                    ops.push(t);
                    break;
                }
                while (!ops.isEmpty() && ops.peek().type == OPERATOR) {
                    char top = ops.peek().op;
                    bool popIt = precedence(top) > precedence(t.op) ||
                                 (precedence(top) == precedence(t.op) &&
                                  !isRightAssociative(t.op));
                    if (!popIt) break;
                    postfix[outCount++] = ops.pop();
                }
                ops.push(t);
                break;

            case LEFT_PAREN:
                ops.push(t);
                break;

            case RIGHT_PAREN:
                while (!ops.isEmpty() && ops.peek().type != LEFT_PAREN)
                    postfix[outCount++] = ops.pop();
                if (ops.isEmpty())
                    throw "Mismatched parentheses";
                ops.pop();   // discard '('
                break;
        }
    }

    while (!ops.isEmpty()) {
        Token t = ops.pop();
        if (t.type == LEFT_PAREN)
            throw "Mismatched parentheses";
        postfix[outCount++] = t;
    }
    return outCount;
}

// ---------------------------------------------------------------
// Step 3: Postfix evaluation
// ---------------------------------------------------------------
double evaluatePostfix(const Token postfix[], int count) {
    Stack<double> st;

    for (int i = 0; i < count; i++) {
        Token t = postfix[i];

        if (t.type == NUMBER) {
            st.push(t.value);
        }
        else if (t.op == '~') {
            st.push(-st.pop());
        }
        else {
            double b = st.pop();
            double a = st.pop();
            double result = 0;

            switch (t.op) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/':
                    if (b == 0) throw "Division by zero";
                    result = a / b;
                    break;
                case '^':
                    result = power(a, b);
                    break;
            }
            if (result > LIMIT || result < -LIMIT)
                throw "Result too large";
            st.push(result);
        }
    }

    if (st.size() != 1)
        throw "Malformed expression";
    return st.pop();
}

// ---------------------------------------------------------------
// Helper: display the postfix form
// ---------------------------------------------------------------
void printPostfix(const Token postfix[], int count) {
    for (int i = 0; i < count; i++) {
        if (postfix[i].type == NUMBER) cout << postfix[i].value << ' ';
        else if (postfix[i].op == '~') cout << "neg ";
        else cout << postfix[i].op << ' ';
    }
    cout << endl;
}

// ---------------------------------------------------------------
// Main program
// ---------------------------------------------------------------
int main() {
    cout << "=== Mathematical Expression Evaluator ===" << endl;
    cout << "Operators: + - * / ^   Parentheses: ( )" << endl;
    cout << "Type 'exit' to quit." << endl << endl;

    cout.precision(10);

    char line[MAX_SIZE];
    Token tokens[MAX_SIZE];
    Token postfix[MAX_SIZE];

    while (true) {
        cout << "Enter expression: ";
        if (!cin.getline(line, MAX_SIZE)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error   : Expression too long" << endl << endl;
            continue;
        }

        if (equals(line, "exit") || equals(line, "quit") || equals(line, "q")) {
            cout << "Goodbye!" << endl;
            break;
        }

        try {
            int tokenCount = tokenize(line, tokens);
            if (tokenCount == 0)
                throw "Empty expression";

            int postfixCount = infixToPostfix(tokens, tokenCount, postfix);
            double result = evaluatePostfix(postfix, postfixCount);

            cout << "Postfix : ";
            printPostfix(postfix, postfixCount);
            cout << "Result  : " << result << endl << endl;
        }
        catch (const char* message) {
            cout << "Error   : " << message << endl << endl;
        }
    }
    return 0;
}