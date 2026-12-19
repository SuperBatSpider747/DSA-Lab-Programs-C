#include <ctype.h>
#include <stdio.h>

#define MAX 512

int precedence(char op) {
    if (op == '^') {
        return 3;
    }
    if (op == '*' || op == '/') {
        return 2;
    }
    if (op == '+' || op == '-') {
        return 1;
    }
    return 0;
}

void infix_to_postfix(const char infix[], char postfix[]) {
    char stack[MAX];
    int top = -1;
    int pos = 0;

    for (int i = 0; infix[i] != '\0' && infix[i] != '\n'; ++i) {
        char c = infix[i];

        if (isspace((unsigned char)c)) {
            continue;
        }

        if (isalnum((unsigned char)c)) {
            postfix[pos++] = c;
        } else if (c == '(') {
            if (top < MAX - 1) {
                stack[++top] = c;
            }
        } else if (c == ')') {
            while (top >= 0 && stack[top] != '(') {
                postfix[pos++] = stack[top--];
            }
            if (top >= 0) {
                --top;
            }
        } else if (precedence(c) > 0) {
            while (top >= 0 && stack[top] != '(' &&
                   (precedence(stack[top]) > precedence(c) ||
                    (precedence(stack[top]) == precedence(c) && c != '^'))) {
                postfix[pos++] = stack[top--];
            }
            if (top < MAX - 1) {
                stack[++top] = c;
            }
        }
    }

    while (top >= 0) {
        if (stack[top] != '(') {
            postfix[pos++] = stack[top];
        }
        --top;
    }

    postfix[pos] = '\0';
}

int main(void) {
    char infix[MAX];
    char postfix[MAX];

    printf("Enter a valid parenthesized infix expression: ");
    if (!fgets(infix, sizeof(infix), stdin)) {
        printf("Invalid input.\n");
        return 1;
    }

    infix_to_postfix(infix, postfix);
    printf("Postfix expression: %s\n", postfix);
    return 0;
}
