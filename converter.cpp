#include "converter.h"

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