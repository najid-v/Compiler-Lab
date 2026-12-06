#include <stdio.h>
#include <string.h>

int p = 0, error = 0;
char input[100];

void E();
void EP();
void T();
void TP();
void F();

int main() {
    printf("Enter the string expression: ");

    if (fgets(input, sizeof(input), stdin) == NULL) {
        printf("Expression is invalid");
        return 0;
    }

    if (strchr(input, '\n') == NULL && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        error = 1;
    }

    input[strcspn(input, "\n")] = '\0';

    E();

    if (input[p] == '\0' && error == 0) {
        printf("The expression is valid\n");
    } else {
        printf("Expression is invalid\n");
    }

    return 0;
}

void E() {
    T();
    EP();
}

void EP() {
    if (input[p] == '+') {
        p++;
        T();
        EP();
    }
}

void T() {
    F();
    TP();
}

void TP() {
    if (input[p] == '*') {
        p++;
        F();
        TP();
    }
}

void F() {
    if (input[p] == 'i') {
        p++;
    }
    else if (input[p] == '(') {
        p++;
        E();

        if (input[p] == ')') {
            p++;
        }
        else {
            error = 1;
        }
    }
    else {
        error = 1;
    }
}