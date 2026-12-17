/*
 * Mathematical Expression Evaluator
 * ---------------------------------
 * Features:
 * 1. Tokenization
 * 2. Infix to Postfix Conversion
 * 3. Postfix Evaluation
 * 4. Expression Tree
 * 5. Calculation History
 * 6. Sorting History
 *
 * Supports: + - * / ^, decimals, unary minus and ( ) { } [ ] brackets.
 */
#include <iostream>
using namespace std;

#define MAX_SIZE 500
#define MAX_HISTORY 100
#define LIMIT 1000000000000.0

enum TokenType {
    NUMBER,
    OPERATOR,
    LEFT_PAREN,
    RIGHT_PAREN
};

struct Token {
    TokenType type;
    double value;
    char op;
};

template <class T>
class Stack {
private:
    T data[MAX_SIZE];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(T value) {
        if (top >= MAX_SIZE - 1)
            throw "Stack overflow";
        data[++top] = value;
    }

    T pop() {
        if (isEmpty())
            throw "Stack underflow";
        return data[top--];
    }

    T peek() {
        if (isEmpty())
            throw "Stack is empty";
        return data[top];
    }

    bool isEmpty() {
        return top == -1;
    }

    int size() {
        return top + 1;
    }
};

bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

bool equals(const char* a, const char* b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i])
            return false;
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
        if (result == 0)
            throw "Division by zero";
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
        case '~': return 3;
        case '^': return 4;
        default: return 0;
    }
}

bool isRightAssociative(char op) {
    return op == '^' || op == '~';
}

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
                if (t.op == '~') {
                    ops.push(t);
                    break;
                }

                while (!ops.isEmpty() &&
                       ops.peek().type == OPERATOR) {

                    char top = ops.peek().op;

                    bool popIt =
                        precedence(top) > precedence(t.op) ||
                        (precedence(top) == precedence(t.op) &&
                         !isRightAssociative(t.op));

                    if (!popIt)
                        break;

                    postfix[outCount++] = ops.pop();
                }

                ops.push(t);
                break;

            case LEFT_PAREN:
                ops.push(t);
                break;

            case RIGHT_PAREN:
                while (!ops.isEmpty() &&
                       ops.peek().type != LEFT_PAREN) {
                    postfix[outCount++] = ops.pop();
                }

                if (ops.isEmpty())
                    throw "Mismatched parentheses";

                {
                    char open = ops.pop().op;
                    if ((t.op == ')' && open != '(') ||
                        (t.op == '}' && open != '{') ||
                        (t.op == ']' && open != '['))
                        throw "Mismatched brackets";
                }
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

// Rejects expressions whose pieces are in the wrong order
void validate(const Token tokens[], int count) {
    bool needOperand = true;

    for (int i = 0; i < count; i++) {
        Token t = tokens[i];

        if (t.type == NUMBER || t.type == LEFT_PAREN) {
            if (!needOperand)
                throw "Missing operator";
            needOperand = (t.type == LEFT_PAREN);
        }
        else if (t.type == RIGHT_PAREN) {
            if (needOperand)
                throw "Missing number";
        }
        else if (t.op != '~') {
            if (needOperand)
                throw "Missing number";
            needOperand = true;
        }
    }

    if (needOperand)
        throw "Missing number";
}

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
            if (t.op == '~') {
                if (top < 0)
                    throw "Invalid expression";

                values[top] = 0 - values[top];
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

                if (result == 0)
                    result = 0;     // avoid printing -0

                values[++top] = result;
            }
        }
    }

    if (top != 0)
        throw "Invalid postfix expression";

    return values[top];
}

void printPostfix(const Token postfix[], int count) {
    for (int i = 0; i < count; i++) {
        if (postfix[i].type == NUMBER)
            cout << postfix[i].value << ' ';
        else if (postfix[i].op == '~')
            cout << "neg ";
        else
            cout << postfix[i].op << ' ';
    }

    cout << endl;
}

struct TreeNode {
    double value;
    char op;
    bool isNumber;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* createNumberNode(double value) {
    TreeNode* node = new TreeNode;

    node->value = value;
    node->op = '\0';
    node->isNumber = true;
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode* createOperatorNode(char op) {
    TreeNode* node = new TreeNode;

    node->value = 0;
    node->op = op;
    node->isNumber = false;
    node->left = NULL;
    node->right = NULL;

    return node;
}

TreeNode* buildExpressionTree(const Token postfix[], int count) {
    TreeNode* stack[MAX_SIZE];
    int top = -1;

    for (int i = 0; i < count; i++) {
        if (postfix[i].type == NUMBER) {
            stack[++top] = createNumberNode(postfix[i].value);
        }
        else if (postfix[i].op == '~') {
            if (top < 0)
                return NULL;

            TreeNode* node = createOperatorNode('~');
            node->right = stack[top--];
            stack[++top] = node;
        }
        else {
            if (top < 1)
                return NULL;

            TreeNode* node = createOperatorNode(postfix[i].op);
            node->right = stack[top--];
            node->left = stack[top--];

            stack[++top] = node;
        }
    }

    if (top != 0)
        return NULL;

    return stack[top];
}

void printOp(char op) {
    if (op == '~')
        cout << "neg ";
    else
        cout << op << " ";
}

void preorder(TreeNode* root) {
    if (root == NULL)
        return;

    if (root->isNumber)
        cout << root->value << " ";
    else
        printOp(root->op);

    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode* root) {
    if (root == NULL)
        return;

    if (!root->isNumber)
        cout << "(";

    if (root->op == '~') {
        cout << "-";
        inorder(root->right);
    }
    else {
        inorder(root->left);

        if (root->isNumber)
            cout << root->value;
        else
            cout << " " << root->op << " ";

        inorder(root->right);
    }

    if (!root->isNumber)
        cout << ")";
}

void postorder(TreeNode* root) {
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);

    if (root->isNumber)
        cout << root->value << " ";
    else
        printOp(root->op);
}

void deleteTree(TreeNode* root) {
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

void showTraversal(const char* command,
                   const Token postfix[], int count) {
    TreeNode* root = buildExpressionTree(postfix, count);

    if (root == NULL) {
        cout << "Error   : Unable to build expression tree" << endl;
        return;
    }

    if (equals(command, "inorder")) {
        cout << "Inorder   : ";
        inorder(root);
    }
    else if (equals(command, "preorder")) {
        cout << "Preorder  : ";
        preorder(root);
    }
    else {
        cout << "Postorder : ";
        postorder(root);
    }
    cout << endl;

    deleteTree(root);
}

struct History {
    char expression[MAX_SIZE];
    double result;
};

void addHistory(History history[], int& count,
                const char* expression, double result) {

    if (count >= MAX_HISTORY) {
        for (int i = 1; i < MAX_HISTORY; i++)
            history[i - 1] = history[i];

        count--;
    }

    int i = 0;

    while (expression[i] != '\0' && i < MAX_SIZE - 1) {
        history[count].expression[i] = expression[i];
        i++;
    }

    history[count].expression[i] = '\0';
    history[count].result = result;

    count++;
}

void displayHistory(const History history[], int count) {
    if (count == 0) {
        cout << "No history available." << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << i + 1 << ". "
             << history[i].expression
             << " = " << history[i].result << endl;
    }
}

void sortHistoryAscending(History history[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (history[j].result > history[j + 1].result) {
                History temp = history[j];
                history[j] = history[j + 1];
                history[j + 1] = temp;
            }
        }
    }
}

void sortHistoryDescending(History history[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (history[j].result < history[j + 1].result) {
                History temp = history[j];
                history[j] = history[j + 1];
                history[j + 1] = temp;
            }
        }
    }
}

int main() {
    cout << "=== Mathematical Expression Evaluator ===" << endl;
    cout << "Operators: + - * / ^   Brackets: ( ) { } [ ]" << endl;
    cout << "Type 'exit' to quit." << endl;
    cout << "Commands: postfix, inorder, preorder, postorder" << endl;
    cout << "          history, sort ascending, sort descending"
         << endl << endl;

    cout.precision(10);

    char line[MAX_SIZE];
    Token tokens[MAX_SIZE];
    Token postfix[MAX_SIZE];

    Token lastPostfix[MAX_SIZE];
    int lastCount = 0;

    History history[MAX_HISTORY];
    int historyCount = 0;

    while (true) {
        cout << "Enter expression or command: ";

        if (!cin.getline(line, MAX_SIZE)) {
            if (cin.eof())
                break;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Error   : Expression too long" << endl << endl;
            continue;
        }

        if (equals(line, "exit") ||
            equals(line, "quit") ||
            equals(line, "q")) {
            cout << "Goodbye!" << endl;
            break;
        }

        // Show postfix or a traversal of the last expression
        if (equals(line, "postfix") || equals(line, "inorder") ||
            equals(line, "preorder") || equals(line, "postorder")) {
            if (lastCount == 0) {
                cout << "Enter an expression first." << endl;
            }
            else if (equals(line, "postfix")) {
                cout << "Postfix : ";
                printPostfix(lastPostfix, lastCount);
            }
            else {
                showTraversal(line, lastPostfix, lastCount);
            }
            cout << endl;
            continue;
        }

        if (equals(line, "history")) {
            displayHistory(history, historyCount);
            cout << endl;
            continue;
        }

        if (equals(line, "sort ascending")) {
            if (historyCount == 0) {
                cout << "History is empty. Nothing to sort."
                     << endl << endl;
            }
            else {
                sortHistoryAscending(history, historyCount);

                cout << "\nHistory sorted in Ascending Order!"
                     << endl;

                displayHistory(history, historyCount);
                cout << endl;
            }
            continue;
        }

        if (equals(line, "sort descending")) {
            if (historyCount == 0) {
                cout << "History is empty. Nothing to sort."
                     << endl << endl;
            }
            else {
                sortHistoryDescending(history, historyCount);

                cout << "\nHistory sorted in Descending Order!"
                     << endl;

                displayHistory(history, historyCount);
                cout << endl;
            }
            continue;
        }

        try {
            int tokenCount = tokenize(line, tokens);

            if (tokenCount == 0)
                throw "Empty expression";

            validate(tokens, tokenCount);

            // Step 2: Convert Infix Expression into Postfix
            int postfixCount =
                infixToPostfix(tokens, tokenCount, postfix);

            double result =
                evaluatePostfix(postfix, postfixCount);

            cout << "Result  : " << result << endl;

            for (int i = 0; i < postfixCount; i++)
                lastPostfix[i] = postfix[i];
            lastCount = postfixCount;

            addHistory(history, historyCount, line, result);

            cout << "\nCalculation saved in history."
                 << endl << endl;
        }
        catch (const char* message) {
            cout << "Error   : " << message << endl << endl;
        }
    }
    return 0;
}
