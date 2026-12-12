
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
#include "converter.h"
#include "history.h"

using namespace std;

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

    // Calculation history
    History history[MAX_HISTORY];
    int historyCount = 0;

    while (true) {
        cout << "Enter expression (or type 'history' to view history): ";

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

        // Display calculation history
        if (equals(line, "history")) {
            displayHistory(history, historyCount);
            cout << endl;
            continue;
        }

        try {
            int tokenCount = tokenize(line, tokens);
            if (tokenCount == 0)
                throw "Empty expression";

            int postfixCount = infixToPostfix(tokens, tokenCount, postfix);
            double result = evaluatePostfix(postfix, postfixCount);

            cout << "Postfix : ";
            printPostfix(postfix, postfixCount);
            cout << "Result  : " << result << endl;

            // Save successful calculation in history
            addHistory(history, historyCount, line, result);

            cout << endl;
        }
        catch (const char* message) {
            cout << "Error   : " << message << endl << endl;
        }
    }

    return 0;
}
