#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX 100

typedef struct {
    int top;
    char items[MAX];
} Stack;

void initStack(Stack *s) { s->top = -1; }
int isEmpty(Stack *s) { return s->top == -1; }
void push(Stack *s, char x) { s->items[++(s->top)] = x; }
char pop(Stack *s) { return s->items[(s->top)--]; }
char peek(Stack *s) { return isEmpty(s) ? ' ' : s->items[s->top]; }

int precedence(char x) {
    if (x == '(') return 0;
    if (x == '+' || x == '-') return 1;
    if (x == '*' || x == '/') return 2;
    if (x == '^') return 3;
    return 0;
}

int main() {
    Stack s;
    initStack(&s);
    char infix[MAX], postfix[MAX];
    int k = 0;

    printf("Enter infix expression: ");
    scanf("%s", infix);

    printf("\nStack Peek | Postfix\n");
    printf("--------------------\n");

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix[k++] = ch;
        }
        else if (ch == '(') {
            push(&s, ch);
        }
        else if (ch == ')') {
            while (!isEmpty(&s) && peek(&s) != '(') {
                postfix[k++] = pop(&s);
                postfix[k] = '\0';
                printf("%-10c | %s\n", peek(&s), postfix);
            }
            pop(&s);
        }
        else {
            while (!isEmpty(&s) && precedence(peek(&s)) >= precedence(ch)) {
                postfix[k++] = pop(&s);
                postfix[k] = '\0';
                printf("%-10c | %s\n", peek(&s), postfix);
            }
            push(&s, ch);
        }

        postfix[k] = '\0';
        printf("%-10c | %s\n", peek(&s), postfix);
    }

    while (!isEmpty(&s)) {
        postfix[k++] = pop(&s);
        postfix[k] = '\0';
        printf("%-10c | %s\n", peek(&s), postfix);
    }

    printf("--------------------\n");
    printf("Final Postfix: %s\n", postfix);

    return 0;
}

