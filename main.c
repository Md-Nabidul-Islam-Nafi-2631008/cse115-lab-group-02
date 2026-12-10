#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <conio.h>


#define ui_ unsigned int
#define MAX 1000

typedef struct
{
    char content[70];
    int start_pos;
} Word;

typedef struct 
{
    char content[MAX];
    int start_pos;
} Line;


/*  Function Prototypes  */                                             /*  Defined By  */

void console_clear(void);                                               /*  Md. Nabidul Islam Nafi  */    
int menu_choice(void);
int edit(char text[], int size);                                        /*  Md. Nabidul Islam Nafi  */
int isbackspace(char character);                                        /*  Md. Nabidul Islam Nafi  */
int canprint(char character);                                           /*  Md. Nabidul Islam Nafi  */
int search_text(char text[], char target[], int positions[]);
void letter_frequency(char text[]);
void format(char text[]);
int word_separator(char text[], Word words[]);
int line_separator(char text[], Line lines[]);
void sort_words(Word words[], int length);
void sort_lines(Line lines[], int length);
int search_words(Word word[], int length, char key[]);
int search_lines(Line lines[], int length, char key[]);                  /* Gourav Saha */
void delete_word(Word words[], int length, char target[]);
void delete_line(Line lines[], int length, char target[]);               /* Gourav Saha */
void shift_text(char text[], int k);
int squeeze_spaces(char text[]);
void reverse_text(char text[]);
int check_anangram(Word words[], char target[], Word found[]);           /* Gourav Saha */
int check_palindrome(Word words[], Word found[]);
void print_file(char text[]);
void read_file(char text []);
void change_occurence(char text[], char from[], char to[]);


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
    int idx = -1;
    
    console_clear();
    printf("%s", text);

    while (1)
    {
        ch = _getch();
        if ((ui_)ch == 13)  ch = '\n';

        if ((ui_)ch == 27)  
        {
            idx = n;
        } else if (isbackspace(ch))
        {   
            if (n != 0)
            {
                --n;
                text[n] = '\0';
                console_clear();
                printf("%s", text);
            }
        } else if (canprint(ch))
        {
            printf("%c", ch);

            text[n] = ch;   
            ++n;
            text[n] = '\0';
        }

        if (idx != -1 &&
            ((strncmp(&text[idx], ":q\n", 3) == 0) || 
             (strncmp(&text[idx], ":wq\n", 4) == 0)))
        {
            n = idx;
            text[n] = '\0';
            break;
        } else if (n < idx)
        {
            idx = -1;
        }
    }

    return n;
}

int isbackspace(char character)
{
    ui_ ch = (ui_)character;
    if (ch == 8 || ch == 127)
        return 1;
    else    
        return 0;
}

int canprint(char character)
{
    ui_ ch = (ui_)character;

    if (ch >= 32 || ch == 9 || ch == 10)
        return 1;
    else
        return 0;
}

int search_text(char text[], char word[], int locations[])
{
    /*  
        Same as in Exercise no. 15
        Here just places changed to locations
    */
}

void letter_frequency(char text[])
{
    /*
        As in Exercise 7
        Here just implement them in a function,
        and make sure you are printing them
    */
}

void format(char text[])
{
    /*
        As in exercise 11
        But a little advance, Like in exercise we capitalise all the word
        but in this function make sure to implement it in a it follow punctuation
        as much as possible like a single I would always be capital and at the beginning of 
        the sentence first alphabet would be capital and so on.
        
        And if you only follow the exercise then make sure to change the function name to 
        void capitalise(char text[]);
    */
}

int word_separator(char text[], Word words[])
{
    /*
        Exercise 10 partly 
        Here we will separate each word by space only
        and assign each word in words structure array with its starting position
        make sure to place null character after each word
        and at the end return the word count
    */
}

int line_separator(char text[], Line lines[])
{
    /*
        Separate each sentence by (.) fullstop or (;) semicolon
        and assigning them as instructed in word_separator
        place null character after each line
        and return the line count 
    */
}

void delete_word(Word words[], int length, char target[])
{
    /*
        delete the first word that matches the target
        And also change the starting index of every word dynamically 
        for every word that comes after the deleted word
        like say deleted word has starting position of 7
        then after deletion the starting position of the word that comes after would be 7
        and lets say the deleted word has 6 characters then every words starting position would be 
        shifted by 6 characters 
    */
}

void delete_line(Line lines[], int length, char target[])
{
    int i, pos = -1;

    for (i = 0; i < length; i++)
    {
        if (strcmp(lines[i].content, target) == 0)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        return;
    }

    int shift = (int)strlen(lines[pos].content);
    if (pos < length - 1)
    {
        shift = lines[pos + 1].start_pos - lines[pos].start_pos;
    }

    for (i = pos; i < length - 1; i++)
    {
        lines[i] = lines[i + 1];
        lines[i].start_pos -= shift;
    }

    lines[length - 1].content[0] = '\0';
    lines[length - 1].start_pos = -1;
}

void shift_text(char text[], int k)
{
    /*
        same as Exercise 13
    */
}


int squeeze_spaces(char text[])
{
    /*
        As in Exercise 12
    */
}

void reverse_text(char text[])
{
    /*
        As in exercise 3
    */
}

int check_anangram(Word words[], char target[], Word found[])
{
    int i, j, found_count = 0;

    for (i = 0; words[i].content[0] != '\0'; i++)
    {
        int count[26] = {0};
        int is_anagram = 1;

        for (j = 0; words[i].content[j] != '\0'; j++)
        {
            if (isalpha((unsigned char)words[i].content[j]))
            {
                count[tolower((unsigned char)words[i].content[j]) - 'a']++;
            }
        }

        for (j = 0; target[j] != '\0'; j++)
        {
            if (isalpha((unsigned char)target[j]))
            {
                count[tolower((unsigned char)target[j]) - 'a']--;
            }
        }

        for (j = 0; j < 26; j++)
        {
            if (count[j] != 0)
            {
                is_anagram = 0;
                break;
            }
        }

        if (is_anagram)
        {
            found[found_count] = words[i];
            found_count++;
        }
    }

    return found_count;
}

int check_palindrome(Word words[], Word found[])
{
    /*
        As in Exercise 9
        but check for every word if they are plindrome or not
        and assign if found 
        and return how many such word exist
    */
}


int search_words(Word word[], int length, char key[])
{
    /*
        first search using any algorithm you like
        if you use binary search then first sort the 
        word using the given sort function
        and return the index at which you found the word
        and if not found return -1
    */
}

int search_lines(Line lines[], int length, char key[])
{
    int i;
    for (i = 0; i < length; i++)
    {
        if (strcmp(lines[i].content, key) == 0)
        {
            return i;
        }
    }
    return -1;
}
