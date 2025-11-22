#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_STACK_SIZE 100
#define MAX_EXPRESSION_LENGTH 200

// 栈结构定义
typedef struct {
    double data[MAX_STACK_SIZE];
    int top;
} Stack;

typedef struct {
    char data[MAX_STACK_SIZE];
    int top;
} CharStack;

// 栈操作函数
void initStack(Stack *s) {
    s->top = -1;
}

void initCharStack(CharStack *s) {
    s->top = -1;
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

int isCharStackEmpty(CharStack *s) {
    return s->top == -1;
}

void push(Stack *s, double value) {
    if (s->top < MAX_STACK_SIZE - 1) {
        s->data[++(s->top)] = value;
    }
}

void pushChar(CharStack *s, char value) {
    if (s->top < MAX_STACK_SIZE - 1) {
        s->data[++(s->top)] = value;
    }
}

double pop(Stack *s) {
    if (!isStackEmpty(s)) {
        return s->data[(s->top)--];
    }
    return 0;
}

char popChar(CharStack *s) {
    if (!isCharStackEmpty(s)) {
        return s->data[(s->top)--];
    }
    return '\0';
}

double peek(Stack *s) {
    if (!isStackEmpty(s)) {
        return s->data[s->top];
    }
    return 0;
}

char peekChar(CharStack *s) {
    if (!isCharStackEmpty(s)) {
        return s->data[s->top];
    }
    return '\0';
}

// 运算符优先级
int getPriority(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        default:
            return 0;
    }
}

// 判断是否为运算符
int isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

// 执行运算
double applyOperator(double a, double b, char op) {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            if (b == 0) {
                printf("ERROR: Division by zero!\n");
                exit(1);
            }
            return a / b;
        default:
            return 0;
    }
}

// 移除空格
void removeSpaces(char *str) {
    char *p = str;
    char *q = str;
    
    while (*p) {
        if (*p != ' ') {
            *q++ = *p;
        }
        p++;
    }
    *q = '\0';
}

// 标记化函数
int tokenize(char *expression, char **tokens, int *tokenCount) {
    int i = 0, count = 0;
    int len = strlen(expression);
    
    while (i < len) {
        // 处理数字
        if (isdigit(expression[i]) || expression[i] == '.') {
            tokens[count] = malloc(20 * sizeof(char));
            int j = 0;
            
            while (i < len && (isdigit(expression[i]) || expression[i] == '.')) {
                tokens[count][j++] = expression[i++];
            }
            tokens[count][j] = '\0';
            count++;
        }
        // 处理运算符和括号
        else if (isOperator(expression[i]) || expression[i] == '(' || expression[i] == ')') {
            // 处理一元负号
            if (expression[i] == '-' && (count == 0 || 
                (count > 0 && (strcmp(tokens[count-1], "(") == 0 || isOperator(tokens[count-1][0]))))) {
                tokens[count] = malloc(2 * sizeof(char));
                tokens[count][0] = '_';  // 用_表示一元负号
                tokens[count][1] = '\0';
            } else {
                tokens[count] = malloc(2 * sizeof(char));
                tokens[count][0] = expression[i];
                tokens[count][1] = '\0';
            }
            count++;
            i++;
        } else {
            i++;  // 跳过其他字符
        }
    }
    
    *tokenCount = count;
    return count;
}

// 中缀转后缀（调度场算法）
void shuntingYard(char **tokens, int tokenCount, char **output, int *outputCount) {
    CharStack stack;
    initCharStack(&stack);
    
    int outIndex = 0;
    
    for (int i = 0; i < tokenCount; i++) {
        // 如果是数字，直接加入输出
        if (isdigit(tokens[i][0]) || (tokens[i][0] == '.')) {
            output[outIndex++] = tokens[i];
        }
        // 处理一元负号
        else if (tokens[i][0] == '_') {
            pushChar(&stack, '_');
        }
        // 如果是左括号，压入栈
        else if (tokens[i][0] == '(') {
            pushChar(&stack, '(');
        }
        // 如果是右括号
        else if (tokens[i][0] == ')') {
            // 弹出栈中元素直到遇到左括号
            while (!isCharStackEmpty(&stack) && peekChar(&stack) != '(') {
                output[outIndex] = malloc(2 * sizeof(char));
                output[outIndex][0] = popChar(&stack);
                output[outIndex][1] = '\0';
                outIndex++;
            }
            // 弹出左括号
            if (!isCharStackEmpty(&stack) && peekChar(&stack) == '(') {
                popChar(&stack);
            }
        }
        // 如果是运算符
        else if (isOperator(tokens[i][0])) {
            // 当栈顶运算符优先级 >= 当前运算符时，弹出栈顶加入输出
            while (!isCharStackEmpty(&stack) && 
                   isOperator(peekChar(&stack)) && 
                   getPriority(peekChar(&stack)) >= getPriority(tokens[i][0])) {
                output[outIndex] = malloc(2 * sizeof(char));
                output[outIndex][0] = popChar(&stack);
                output[outIndex][1] = '\0';
                outIndex++;
            }
            // 当前运算符压入栈
            pushChar(&stack, tokens[i][0]);
        }
    }
    
    // 将栈中剩余运算符全部弹出
    while (!isCharStackEmpty(&stack)) {
        output[outIndex] = malloc(2 * sizeof(char));
        output[outIndex][0] = popChar(&stack);
        output[outIndex][1] = '\0';
        outIndex++;
    }
    
    *outputCount = outIndex;
}

// 计算后缀表达式
double evaluateRPN(char **tokens, int tokenCount) {
    Stack stack;
    initStack(&stack);
    
    for (int i = 0; i < tokenCount; i++) {
        // 如果是数字，压入栈
        if (isdigit(tokens[i][0]) || (tokens[i][0] == '.')) {
            push(&stack, atof(tokens[i]));
        }
        // 处理一元负号
        else if (tokens[i][0] == '_') {
            double operand = pop(&stack);
            push(&stack, -operand);
        }
        // 如果是运算符
        else if (isOperator(tokens[i][0])) {
            double b = pop(&stack);
            double a = pop(&stack);
            double result = applyOperator(a, b, tokens[i][0]);
            push(&stack, result);
        }
    }
    
    if (stack.top != 0) {
        printf("ERROR: Invalid expression\n");
        exit(1);
    }
    
    return pop(&stack);
}

// 主计算函数
double calculate(char *expression) {
    // 移除空格
    removeSpaces(expression);
    
    // 标记化
    char *tokens[MAX_EXPRESSION_LENGTH];
    int tokenCount;
    tokenize(expression, tokens, &tokenCount);
    
    // 转换为后缀表达式
    char *output[MAX_EXPRESSION_LENGTH];
    int outputCount;
    shuntingYard(tokens, tokenCount, output, &outputCount);
    
    // 计算后缀表达式
    double result = evaluateRPN(output, outputCount);
    
    // 释放内存
    for (int i = 0; i < tokenCount; i++) {
        free(tokens[i]);
    }
    for (int i = 0; i < outputCount; i++) {
        free(output[i]);
    }
    
    return result;
}

// 测试函数
int main() {
    char expression[MAX_EXPRESSION_LENGTH];
    
    printf("C language calculator\n");
    printf("Input 'quit' to quit the program\n\n");
    
    while (1) {
        printf("Please input your expression: ");
        fgets(expression, MAX_EXPRESSION_LENGTH, stdin);
        
        // 移除换行符
        expression[strcspn(expression, "\n")] = 0;
        
        if (strcmp(expression, "quit") == 0) {
            break;
        }
        
        if (strlen(expression) == 0) {
            continue;
        }
        
        double result = calculate(expression);
        printf("Result: %.2f\n\n", result);
    }
    
    return 0;
}