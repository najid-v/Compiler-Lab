#include <stdio.h>
#include <ctype.h>
#include <string.h>

char stack[100];
int top = -1;

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

void push(char ch)
{
    stack[++top] = ch;
}

char pop()
{
    return stack[top--];
}

char peek()
{
    return stack[top];
}

int infixToPostfix(char infix[], char postfix[])
{
    int i, j = 0;
    char ch;
    int expectOperand = 1;

    top = -1;

    for (i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if (isalnum((unsigned char)ch))
        {
            if (!expectOperand)
                return 0;

            postfix[j++] = ch;
            expectOperand = 0;
        }

        else if (ch == '(')
        {
            if (!expectOperand)
                return 0;

            push(ch);
        }

        else if (ch == ')')
        {
            if (expectOperand)
                return 0;

            while (top != -1 && peek() != '(')
                postfix[j++] = pop();

            if (top == -1)
                return 0;

            pop();
            expectOperand = 0;
        }

        else if (ch == '+' || ch == '-' ||
                 ch == '*' || ch == '/')
        {
            if (expectOperand)
                return 0;

            while (top != -1 && peek() != '(' &&
                   precedence(peek()) >= precedence(ch))
            {
                postfix[j++] = pop();
            }

            push(ch);
            expectOperand = 1;
        }

        else
        {
            return 0;
        }
    }

    if (expectOperand)
        return 0;

    while (top != -1)
    {
        if (peek() == '(')
            return 0;

        postfix[j++] = pop();
    }

    postfix[j] = '\0';

    return 1;
}

void generateAssembly(char postfix[])
{
    char operandStack[100][20];
    char temp[20], op1[20], op2[20];
    int operandTop = -1;
    int reg = 0;
    int i;

    for (i = 0; postfix[i] != '\0'; i++)
    {
        char ch = postfix[i];

        if (isalnum((unsigned char)ch))
        {
            operandTop++;
            operandStack[operandTop][0] = ch;
            operandStack[operandTop][1] = '\0';
        }
        else
        {
            strcpy(op2, operandStack[operandTop--]);
            strcpy(op1, operandStack[operandTop--]);

            sprintf(temp, "R%d", reg++);

            printf("MOV %s,%s\n", temp, op1);

            if (ch == '+')
                printf("ADD %s,%s\n", temp, op2);

            else if (ch == '-')
                printf("SUB %s,%s\n", temp, op2);

            else if (ch == '*')
                printf("MUL %s,%s\n", temp, op2);

            else if (ch == '/')
                printf("DIV %s,%s\n", temp, op2);

            operandTop++;
            strcpy(operandStack[operandTop], temp);
        }
    }

    if (operandTop == 0)
        printf("Final Result: %s\n", operandStack[0]);
}

int main()
{
    char infix[100], postfix[100];

    printf("Enter infix expression:\n");
    scanf("%99s", infix);

    if (!infixToPostfix(infix, postfix))
    {
        printf("Invalid expression\n");
        return 0;
    }

    printf("\nPostfix Expression: %s\n", postfix);

    printf("\nAssembly Code:\n");
    generateAssembly(postfix);

    return 0;
}