#include "stacks_token_helpers.h"

bool isDigit(char c) { return c >= '0' && c <= '9'; }

bool isSpace(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

bool equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return false;
        i++;
    }
    return a[i] == b[i];
}

double power(double a, double b) {
    if (b > 1000 || b < -1000)
        throw "Exponent too large";

    long long n = (long long)b;
    if ((double)n != b)
        throw "Exponent must be a whole number";

    bool negative = false;
    if (n < 0) {
        negative = true;
        n = -n;
    }

    double result = 1;
    for (long long i = 0; i < n; i++) {
        result *= a;
        if (result > LIMIT || result < -LIMIT)
            throw "Result too large";
    }

    if (negative) {
        if (result == 0) throw "Division by zero";
        result = 1 / result;
    }
    return result;
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '~': return 3;   // unary minus
        case '^': return 4;
        default:  return 0;
    }
}

bool isRightAssociative(char op) {
    return op == '^' || op == '~';
}