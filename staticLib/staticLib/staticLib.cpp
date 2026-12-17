#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

enum IddKind
{
    IDD_KIND_KUBIT = 1,
    IDD_KIND_PERO = 2
};
extern "C"
{
    void __cdecl idd_print(int argCount, int* kinds, int* values)
    {
        for (int i = 0; i < argCount; i++)
        {
            if (kinds[i] == IDD_KIND_KUBIT)
                printf("%d", (signed char)values[i]);
            else if (kinds[i] == IDD_KIND_PERO)
            {
                const char* str = (const char*)values[i];
                printf("%s", str ? str : "");
            }
        }
        printf("\n");
    }
    int __stdcall idd_signal(const char* str)
    {
        if (!str || strlen(str) < 9 || strcmp(str + 8, "д") != 0)
        {
            printf("Ошибка: неверный формат двоичного числа!\n");
            exit(1);
        }
        int result = 0;
        for (int i = 0; i < 8; i++)
        {
            if (str[i] != '0' && str[i] != '1')
            {
                printf("Ошибка: допускаются только 0 и 1!\n");
                exit(1);
            }
            result = result * 2 + (str[i] - '0');
        }
        if (result >= 128)
            result -= 256;
        return result;
    }
    const char* __stdcall idd_inspect(int kind)
    {
        if (kind == IDD_KIND_KUBIT)
            return "кубит";
        return "перо";
    }
    int __stdcall idd_melt(const char* str)
    {
        if (str == NULL || *str == '\0') {
            printf("Ошибка: передана пустая строка!\n");
            fflush(stdout);
            exit(1);
        }
        char* end;
        long result = strtol(str, &end, 10);
        if (end == str) {
            printf("Ошибка: строка не содержит число!\n");
            fflush(stdout);
            exit(1);
        }
        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
            end++;
        }
        if (*end != '\0') {
            printf("Ошибка: строка содержит недопустимые символы!\n");
            fflush(stdout);
            exit(1);
        }
        if (result < -128 || result > 127) {
            printf("Ошибка: число выходит за пределы типа кубит (-128..127)!\n");
            fflush(stdout);
            exit(1);
        }
        return (int)result;
    }
    const char* __stdcall idd_input()
    {
        static char buf[256];
        if (!fgets(buf, sizeof(buf), stdin)) {
            printf("Ошибка: не удалось прочитать строку\n");
            fflush(stdout);
            exit(1);
        }
        int len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') {
                buf[len - 1 ] = '\0';
                len--;
        }
        if (len == 0) {
            printf("Ошибка: передана пустая строка\n");
            fflush(stdout);
            exit(1);
        }
        return buf;
    }
    void __stdcall idd_overflow()
    {
        printf("Ошибка: результат вышел за пределы типа кубит (-128..127)!\n");
        fflush(stdout);
        exit(1);
    }
}
