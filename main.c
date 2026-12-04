#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <conio.h>


#define ui_ unsigned int
#define MAX 1000




/*  Function Prototypes  */                                             /*  Defined By  */
int menu_choice(void);
int edit(char text[], int size);                                        /*  Md.Nabidul Islam Nafi  */
void search_word(char text[], char key[], int location[]);
void search_first_char(char text[], char key, int location[]);
void delete_word(char text[], char target[]);
void change_occurence(char text[], char from[], char to[]);
void print_file(char text[]);
void read_file(char text []);
void console_clear(void);
void format(char text[]);



int main(void)
{
    char text[MAX] = "This is only for testing.";
    int locations[MAX], len;

    len = strlen(text);
    
    char choice;
    while (1)
    {
        // choice = menu_choice();

        // Only for testing(can be moved to 'menu_choice()' function)
        printf("?: ");
        scanf(" %c", &choice);
        while (getchar() != '\n');
    
        if (choice == 'q')   break;

        switch (choice)
        {
            case '1': 
                len = edit(text, len);
                break;
            case '2': 
            case '3':
            default:
                printf("Invalid Choice!\n");
        }
    }



    return 0;
}

void console_clear(void)
{
    #ifdef _WIN32   
        system("cls");
    #else           
        system("clear");
    #endif
}

int edit(char text[], int n)
{
    char ch;
    
    while (1)
    {
        console_clear();
        printf("%s", text);

        ch = _getch();

        if (text[n - 1] == '\n' && (ui_)ch == 13)
        {
            break;
        } else if ((ui_)ch == 8 || (ui_)ch == 127)
        {   
            if (n != 0)
            {
                --n;
                text[n] = '\0';
            }
        } else
        {
            if ((ui_)ch == 13)  text[n] = '\n';
            else                text[n] = ch;
            
            ++n;
            text[n] = '\0';
        }
    }

    return n;
}