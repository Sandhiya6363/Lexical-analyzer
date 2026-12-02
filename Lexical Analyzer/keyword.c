#include <stdio.h>
#include <string.h>
#include <ctype.h>

int check_keyword(char *word)
{
    char *keywords[] = {
    "int", "char", "float", "double",
    "if", "else", "for", "while",
    "do", "switch", "case", "break",
    "continue", "return", "void"};
   
    for(int j = 0;j < 15;j++)
    {
    if(strcmp(word,keywords[j])==0)
        return 1;
    }
    return 0;
}



int check_constant(char *word)
{
    int i = 0;
    int dot_count = 0;
    int digit_count = 0;
    int exp_count = 0;
    int exp_digit_count = 0;

    while(word[i] != '\0')
    {
        if(isdigit((unsigned char)word[i]))
        {
            digit_count++;

            if(exp_count)
                exp_digit_count++;
        }
        else if(word[i] == '.')
        {
            dot_count++;

            if(exp_count)
                return 0;
        }
        else if(word[i] == 'e' || word[i] == 'E')
        {
            exp_count++;

            if(exp_count > 1 || digit_count == 0)
                return 0;

            if(word[i+1] == '+' || word[i+1] == '-')
                i++;
        }
        else
        {
            return 0;
        }

        i++;
    }

    if(digit_count == 0)
        return 0;

    if(exp_count && exp_digit_count == 0)
        return 0;

    if(dot_count > 1)
        return 0;

    if(dot_count == 1 || exp_count == 1)
        return 2;

    return 1;
}


int check_operator(char ch)
{
    switch(ch)
    {
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '>':
        case '<':
        case '!':
        case '&':
        case '|':
        case '^':
        case '=':
        return 1;
        default: 
        return 0;
    }
}

int check_special_symbol(char ch)
{
    if(ch == '(' || ch ==')' || ch == '{' || ch == '}' || ch == '['||ch == ']' || ch == ';' || ch == ',')
    return 1;
    else
    return 0;
}