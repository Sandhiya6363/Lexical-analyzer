
#include <stdio.h>
#include <ctype.h>
#include "keyword.h"

void print_header();
void print_token(char *token,char *type);
void print_char_token(int ch, char *type);
int main()
{
    FILE *fp;
    int ch;
    int i = 0;
    int type;
    char word[50];

    fp = fopen("input.c", "r");
   

    if(fp == NULL)
    {
        printf("File not found\n");
        return 1;
    }
     print_header();
    while((ch = fgetc(fp)) != EOF)
    {
        
        if(isalnum((unsigned char)ch) || ch == '_' || ch == '.' ||
                  ((ch == '+' || ch == '-') && i > 0 &&
                    (word[i-1] == 'e' || word[i-1] == 'E')))
        {
            if(i < 49)
            {
                word[i] = ch;
                i++;
            }
        }
        else
        {
            if(i > 0)
            {
                word[i] = '\0';

                type = check_constant(word);

                if(check_keyword(word))
                {
                    print_token(word,"Keyword");
                }

                else if(type == 1)
                {
                    print_token(word,"Integer Constant");
                }
                else if(type == 2)
                {
                    print_token(word,"Float Constant");
                }
                else if(isdigit((unsigned char)word[0]) || word[0] == '.')
                {
                    print_token(word,"Invalid Constant");
                }
                else
                {
                    print_token(word,"Identifier");
                }

                i = 0;
            }
        if(ch == '=' || ch == '!')
        {
            int next = fgetc(fp);

            if(next == '=')
            {
                char op[3] = {ch,next,'\0'};
                print_token(op,"Operator");
            }
            else
            {
                print_char_token(ch,"Operator");
                if(next != EOF)
                ungetc(next, fp);
            }
        }
        else if(ch == '>')
        {
            int next = fgetc(fp);

            if(next == '=')
            print_token(">=","Operator");
            else
            {
                print_token(">","Operator");
                if(next != EOF)
                ungetc(next, fp);
            }
        }
        else if(ch == '<')
        {
            int next = fgetc(fp);

            if(next == '=')
            print_token("<=","Operator");
            else
            {
                print_token("<","Operator");
                if(next != EOF)
                ungetc(next, fp);
            }
        }
        else if(ch == '&')
        {
            int next = fgetc(fp);

            if(next == '&')
            print_token("&&","Operator");
            else
            {
                print_char_token(ch,"Operator");

            if(next != EOF)
            ungetc(next, fp);
            }
        }
        else if(ch == '|')
        {
            int next = fgetc(fp);

            if(next == '|')
                print_token("||","Operator");
            else
            {
                print_token("|","Operator");

                if(next != EOF)
                ungetc(next, fp);
            }
        }
        else if(ch == '+')
        {
            int next = fgetc(fp);

            if(next == '+')
                print_token("++","Operator");
            else if(next == '=')
                print_token("+=","Operator");

            else
            {
                print_token("+","Operator");

                if(next != EOF)
                ungetc(next, fp);
            }   
        }
        else if(ch == '-')
        {
            int next = fgetc(fp);

            if(next == '-')
                print_token("--","Operator");
            else if(next == '=')
                print_token("-=","Operator");

            else
            {
                print_char_token(ch,"Operator");

                if(next != EOF)
                    ungetc(next, fp);
            }
        }
        else if(ch == '*')
        {
            int next = fgetc(fp);

            if(next == '=')
                print_token("*=","Operator");
            else
            {
                print_token("*","Operator");

                if(next != EOF)
                    ungetc(next, fp);
            }
        }
        else if(ch == '#')
        {
            char directive[100];
            int j = 0;

            directive[j++] = '#';

            while((ch = fgetc(fp)) != '\n' && ch != EOF)
            {
                if(j < 99)
                {
                    directive[j++] = ch;
                }
            }
            while(j > 0 && (directive[j - 1] == '\r' || directive[j - 1] == '\n'))
            {
                j--;
            }

            directive[j] = '\0';
            // printf("DEBUG: j = %d\n", j);
            // printf("DEBUG: %s\n", directive);

            print_token(directive,"Preprocessor Directive");
        }
        else if(ch == '%')
        {
            int next = fgetc(fp);

            if(next == '=')
                print_token("%=","Operator");
            else
            {
                print_token("%","Operator");

                if(next != EOF)
                    ungetc(next, fp);
            }
        }
        else if(ch == '/')
        {
            int next = fgetc(fp);

            if(next == '/')
            {
                // Single-line comment
                while((ch = fgetc(fp)) != '\n' && ch != EOF)
                {
                    // Skip comment
                }
            }
            else if(next == '*')
            {
                // Multi-line comment
                int prev = 0;
                int closed = 0;
                while((ch = fgetc(fp)) != EOF)
                {
                if(prev == '*' && ch == '/')
                {
                    closed = 1;
                    break;
                }
                prev = ch;
            }
            if(!closed)
            {
                printf("Unterminated Multiline comments\n");
                break;
            }
        }
            else if(next == '=')
            {
                print_token("/=","Operator");
            }
            else
            {
                print_token("/","Operator");

            if(next != EOF)
            ungetc(next, fp);
            }
        }
        
        
        else if(ch == '"')
        {
            char str[100];
            int j = 0;
            int valid = 1;

            while((ch = fgetc(fp)) != EOF && ch != '"')
            {
                if(ch == '\n')
                {
                    valid = 0;
                    break;
                }

                if(ch == '\\')
                {
                    if(j < 99)
                    str[j++] = ch;

                    ch = fgetc(fp);

                    if(ch == EOF || ch == '\n')
                    {
                        valid = 0;
                        break;
                    }
                }

                if(j < 99)
                str[j++] = ch;
            }

            str[j] = '\0';

            if(valid && ch == '"')
                print_token(str,"String Literal");
            else
                print_token(str,"Invalid String Literal");
        }


        else if(ch == '\'')
        {
            char character[100];
            int j = 0;
            int valid = 1;

            while(1)
            {
                ch = fgetc(fp);

                if(ch == EOF || ch == '\n')
                {
                    valid = 0;
                    break;
                }

                if(ch == '\'')
                    break;

                if(ch == '\\')
                {
                    if(j<99)
                    character[j++] = ch;

                    ch = fgetc(fp);

                    if(ch == EOF || ch == '\n')
                    {
                        valid = 0;
                        break;
                    }
                }

                if(j < 99)
                    character[j++] = ch;
                }

                character[j] = '\0';

            if(valid && (j == 1 || (j == 2 && character[0] == '\\')))
                print_token(character,"Character Constant");
            else
                print_token(character,"Invalid Character Constant");
        }


        else if(check_operator(ch))
        {
            print_char_token(ch,"Operator");
        }
        else if(check_special_symbol(ch))
        {
            print_char_token(ch,"Special Symbol");
        }
        }
    }

    // Process the last token before EOF
    if(i > 0)
    {
        word[i] = '\0';

        type = check_constant(word);

        if(check_keyword(word))
        {
            print_token(word,"Keyword");
        }
        else if(type == 1)
        {
            print_token(word,"Integer Constant");
        }
        else if(type == 2)
        {
            print_token(word,"Float Constant");
        }
        else if(isdigit((unsigned char)word[0]) || word[0] == '.')
        {
            print_token(word,"Invalid Constant");
        }
        else
        {
            print_token(word,"Identifier");
        }
    }
    
    printf("+----------------------+----------------------+\n");
    fclose(fp);
    
    return 0;
}

void print_header()
{
    printf("+----------------------+----------------------+\n");
    printf("| %-20s | %-20s |\n", "Token", "Token Type");
    printf("+----------------------+----------------------+\n");
}

void print_token(char *token, char *type)
{
    printf("| %-20s | %-20s |\n", token, type);
}

void print_char_token(int ch, char *type)
{
    char token[2];

    token[0] = ch;
    token[1] = '\0';

    print_token(token, type);
}