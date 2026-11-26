#include "util.h"
#include <iostream>
using namespace std;

int clampInt(int val, int minVal, int maxVal)
{
    if (val < minVal)
        return minVal;
    if (val > maxVal)
        return maxVal;
    return val;
}

bool isSpaceChar(char c)
{
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
        return true;
    else
        return false;
}

void trimWhitespace(char *str)
{
    if (str == nullptr)
        return;

    // finding length of string
    int n = 0;
    while (str[n] != '\0')
    {
        n++;
    }
    if (n == 0)
        return;

    int start = 0;
    int end = n - 1;
    while (start <= end && isSpaceChar(str[start]))
    { // moving start forward if space
        start++;
    }
    while (end >= start && isSpaceChar(str[end]))
    { // moving end backward if space
        end--;
    }

    if (start > end)
    {
        str[0] = '\0';
        return;
    }

    // shift char to front
    int k = 0;
    for (int i = start; i <= end; i++)
    {
        str[k] = str[i];
        k++;
    }
    str[k] = '\0'; // stop sign
}

bool stringEquals(const char *a, const char *b)
{
    if (a == nullptr || b == nullptr)
        return false;
    int i = 0;
    while (a[i] != '\0' || b[i] != '\0')
    {
        if (a[i] != b[i])
            return false;
        i++;
    }
    return true;
}

void printHeader(const char *title)
{
    cout << "===========================================\n";
    if (title != nullptr)
        cout << " " << title << endl;
    cout << "===========================================\n";
}

void clearScreen()
{
    cout << "\033[2J\033[H" << flush;
}