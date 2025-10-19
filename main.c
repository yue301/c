#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define STACK_SIZE 100

typedef struct {
    char* data[STACK_SIZE];
    int top;
} Stack;

// 入栈
void stack_push(Stack* s, const char* str) {
    if (s->top < STACK_SIZE - 1) {
        char* new_str = (char*)malloc(strlen(str) + 1);
        strcpy(new_str, str);
        s->data[++s->top] = new_str;
    }
}

// 出栈
char* stack_pop(Stack* s) {
    if (s->top >= 0) {
        return s->data[s->top--];
    }
    return NULL;
}

typedef struct {
    int data[30];
    int top;
} Stack_int;

void push(Stack_int* s, int e) {
    s->top++;
    s->data[s->top] = e;
}

int pop(Stack_int* s) {
    int t = s->data[s->top];
    s->top--;
    return t;
}

char* decodeString(char* s) {
    Stack_int numStack;
    numStack.top = -1;
    Stack strStack;
    strStack.top = -1;

    // 正确初始化当前字符串
    char* currentStr = malloc(1 * sizeof(char));
    currentStr[0] = '\0';  // 初始化为空字符串

    int currentNum = 0;
    int len = strlen(s);

    for (int i = 0; i < len; i++) {
        if (isdigit(s[i])) {
            // 处理数字，可能是多位数
            currentNum = currentNum * 10 + (s[i] - '0');
        }
        else if (s[i] == '[') {
            // 遇到'['，将当前数字和字符串压入栈
            push(&numStack, currentNum);
            stack_push(&strStack, currentStr);

            currentNum = 0;
            // 重新分配新的当前字符串
            currentStr = malloc(1 * sizeof(char));
            currentStr[0] = '\0';
        }
        else if (s[i] == ']') {
            int repeatTimes = pop(&numStack);
            char* prevStr = stack_pop(&strStack);

            // 构建重复后的字符串
            char* temp = malloc(strlen(prevStr) + strlen(currentStr) * repeatTimes + 1);
            strcpy(temp, prevStr);

            for (int j = 0; j < repeatTimes; j++) {
                strcat(temp, currentStr);
            }

            // 更新当前字符串
            free(currentStr);
            free(prevStr);
            currentStr = temp;
        }
        else {
            // 普通字符，添加到当前字符串
            int currentLen = strlen(currentStr);
			currentStr = realloc(currentStr, currentLen + 2); 
            currentStr[currentLen] = s[i];
            currentStr[currentLen + 1] = '\0';
        }
    }

    return currentStr;
}

int main() {
    // 测试用例
    char* result1 = decodeString("3[a]2[bc]");
    printf("输入: 3[a]2[bc]\n输出: %s\n\n", result1);
    free(result1);

    char* result2 = decodeString("3[a2[c]]");
    printf("输入: 3[a2[c]]\n输出: %s\n\n", result2);
    free(result2);

    char* result3 = decodeString("2[abc]3[cd]ef");
    printf("输入: 2[abc]3[cd]ef\n输出: %s\n\n", result3);
    free(result3);

    return 0;
}