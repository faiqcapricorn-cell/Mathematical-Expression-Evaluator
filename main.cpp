
/*
 * Mathematical Expression Evaluator
 * ---------------------------------
 * Evaluates mathematical expressions using:
 * 1. Tokenization
 * 2. Infix to Postfix Conversion
 * 3. Postfix Evaluation
 * 4. Expression Tree
 * 5. Calculation History
 * 6. Sorting History
 *
 * Supports: + - * / ^, parentheses, decimals and unary minus.
 */

#include <iostream>
#include "stacks_token_helpers.h"
#include "tokenizer.h"
#include "converter.h"
#include "history.h"
#include "expression_tree.h"
#include "sorting.h"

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
                case '^': result = power(a, b); break;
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
// Helper: Display the postfix form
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
// Step 4: Expression Tree Traversals
// ---------------------------------------------------------------
void displayExpressionTree(TreeNode* root) {
    cout << "\nExpression Tree Traversals:" << endl;
    cout << "Inorder   : ";
    inorder(root);
    cout << endl;
    cout << "Preorder  : ";
    preorder(root);
    cout << endl;
    cout << "Postorder : ";
    postorder(root);
    cout << endl;
}

// ---------------------------------------------------------------
// Main program
// ---------------------------------------------------------------
int main() {
    cout << "=== Mathematical Expression Evaluator ===" << endl;
    cout << "Operators: + - * / ^   Parentheses: ( )" << endl;
    cout << "Type 'exit' to quit." << endl;
    cout << "Commands: history, sort ascending, sort descending" << endl << endl;

    cout.precision(10);
    char line[MAX_SIZE];
    Token tokens[MAX_SIZE];
    Token postfix[MAX_SIZE];

    // Calculation history
    History history[MAX_HISTORY];
    int historyCount = 0;

    while (true) {
        cout << "Enter expression (or type a command): ";
        if (!cin.getline(line, MAX_SIZE)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Error   : Expression too long" << endl << endl;
            continue;
        }

        // Check exit command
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

        // Sort history in ascending order
        if (equals(line, "sort ascending")) {
            if (historyCount == 0) {
                cout << "History is empty. Nothing to sort." << endl << endl;
            }
            else {
                sortHistoryAscending(history, historyCount);
                cout << "\nHistory sorted in Ascending Order!" << endl;
                displayHistory(history, historyCount);
                cout << endl;
            }
            continue;
        }

        // Sort history in descending order
        if (equals(line, "sort descending")) {
            if (historyCount == 0) {
                cout << "History is empty. Nothing to sort." << endl << endl;
            }
            else {
                sortHistoryDescending(history, historyCount);
                cout << "\nHistory sorted in Descending Order!" << endl;
                displayHistory(history, historyCount);
                cout << endl;
            }
            continue;
        }

        try {
            // Step 1: Convert input into tokens
            int tokenCount = tokenize(line, tokens);
            if (tokenCount == 0)
                throw "Empty expression";

            // Step 2: Convert infix expression into postfix
            int postfixCount = infixToPostfix(tokens, tokenCount, postfix);

            // Step 3: Evaluate postfix expression
            double result = evaluatePostfix(postfix, postfixCount);

            cout << "Postfix : ";
            printPostfix(postfix, postfixCount);
            cout << "Result  : " << result << endl;

            // Step 4: Build expression tree from postfix
            TreeNode* root = buildExpressionTree(postfix, postfixCount);
            if (root == NULL)
                throw "Unable to build expression tree";

            // Display expression tree traversals
            displayExpressionTree(root);

            // Free dynamically allocated tree memory
            deleteTree(root);

            // Step 5: Save successful calculation in history
            addHistory(history, historyCount, line, result);
            cout << "\nCalculation saved in history." << endl << endl;
        }
        catch (const char* message) {
            cout << "Error   : " << message << endl << endl;
        }
    }
    return 0;
}
