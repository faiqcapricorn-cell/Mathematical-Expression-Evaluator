int tokenize(const char* expr, Token tokens[]) {
    int count = 0;
    int i = 0;

    while (expr[i] != '\0') {
        char c = expr[i];

        if (isSpace(c)) {
            i++;
            continue;
        }

        if (count >= MAX_SIZE - 1)
            throw "Expression too long";

        if (isDigit(c) || c == '.') {
            double value = 0;
            double scale = 1;
            int digits = 0, dots = 0;

            while (isDigit(expr[i]) || expr[i] == '.') {
                if (expr[i] == '.') {
                    dots++;
                }
                else {
                    digits++;

                    if (dots == 0) {
                        value = value * 10 + (expr[i] - '0');
                    }
                    else {
                        scale /= 10;
                        value += (expr[i] - '0') * scale;
                    }

                    if (value > LIMIT)
                        throw "Number too large";
                }
                i++;
            }

            if (dots > 1)
                throw "Invalid number (too many decimal points)";

            if (digits == 0)
                throw "Invalid number";

            tokens[count].type = NUMBER;
            tokens[count].value = value;
            tokens[count].op = ' ';
            count++;
            continue;
        }

        bool prevIsOperand = count > 0 &&
            (tokens[count - 1].type == NUMBER ||
             tokens[count - 1].type == RIGHT_PAREN);

        if (c == '+' || c == '-') {
            if (prevIsOperand) {
                tokens[count].type = OPERATOR;
                tokens[count].op = c;
                count++;
            }
            else if (c == '-') {
                tokens[count].type = OPERATOR;
                tokens[count].op = '~';
                count++;
            }
        }
        else if (c == '*' || c == '/' || c == '^') {
            tokens[count].type = OPERATOR;
            tokens[count].op = c;
            count++;
        }
        else if (c == '(' || c == '{' || c == '[') {
            // 2(3) or )( means multiply
            if (prevIsOperand) {
                if (count >= MAX_SIZE - 2)
                    throw "Expression too long";
                tokens[count].type = OPERATOR;
                tokens[count].op = '*';
                count++;
            }
            tokens[count].type = LEFT_PAREN;
            tokens[count].op = c;
            count++;
        }
        else if (c == ')' || c == '}' || c == ']') {
            tokens[count].type = RIGHT_PAREN;
            tokens[count].op = c;
            count++;
        }
        else {
            throw "Invalid character in expression";
        }

        i++;
    }

    return count;
}
