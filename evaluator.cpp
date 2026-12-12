
#include "evaluator.h"

double evaluatePostfix(const Token postfix[], int count) {
    double values[MAX_SIZE];
    int top = -1;

    for (int i = 0; i < count; i++) {

        Token t = postfix[i];

        if (t.type == NUMBER) {
            if (top >= MAX_SIZE - 1)
                throw "Stack overflow";

            values[++top] = t.value;
        }

        else if (t.type == OPERATOR) {

            // Unary minus
            if (t.op == '~') {
                if (top < 0)
                    throw "Invalid expression";

                values[top] = -values[top];
            }

            else {
                if (top < 1)
                    throw "Invalid expression";

                double b = values[top--];
                double a = values[top--];
                double result = 0;

                switch (t.op) {
                    case '+': result = a + b; break;
                    case '-': result = a - b; break;
                    case '*': result = a * b; break;

                    case '/':
                        if (b == 0)
                            throw "Division by zero";
                        result = a / b;
                        break;

                    case '^':
                        result = power(a, b);
                        break;

                    default:
                        throw "Unknown operator";
                }

                if (result > LIMIT || result < -LIMIT)
                    throw "Result too large";

                values[++top] = result;
            }
        }
    }

    if (top != 0)
        throw "Invalid postfix expression";

    return values[top];
}
