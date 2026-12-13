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
int search_text(char text[], char target[], int positions[]);           /*  Sammya Saha     */
void letter_frequency(char text[]);
void format(char text[]);
int word_separator(char text[], Word words[]);                          /*   Sammya Saha       */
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
int check_palindrome(Word words[], int length, Word found[]);                        /*Sammya Saha    */
void print_file(char text[]);
void read_file(char text []);
void change_occurence(char text[], char from[], char to[]);


int main(void)
{
    char text[MAX] = "This is only for testing.";
    int locations[MAX], len;
    char target[70];
    Word words[MAX], found[MAX];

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
          {
            printf("Target word: ");
            fgets(target, sizeof(target), stdin);
            target[strcspn(target, "\n")] = '\0';

            int count = search_text(text, target, locations);

            if (count == 0)
            {
                printf("Not found\n");
            }
            else
            {
                printf("Count: %d\nPlaces: ", count);

                for (int i = 0; i < count; i++)
                    printf("%d ", locations[i]);

                printf("\n");
            }
            break;
          }

        case '3':
         {
            int word_count = word_separator(text, words);
             
            int palindrome_count = check_palindrome(words,word count,found);

            printf("Words: %d\n", word_count);
            printf("Palindrome words: ");

            if (palindrome_count == 0)
            {
                printf("None");
            }
            else
            {
                for (int i = 0; i < palindrome_count; i++)
                    printf("%s ", found[i].content);
            }

            printf("\n");
            break;
          }   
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
    int count = 0;
    int text_length = strlen(text);
    int word_length = strlen(word);

    if (word_length == 0)
        return 0;

    for (int i = 0; i <= text_length - word_length; i++)
    {
        int j;

        for (j = 0; j < word_length; j++)
        {
            if (text[i + j] != word[j])
                break;
        }

        if (j == word_length)
        {
            locations[count] = i;
            count++;
        }
    }

    return count;
}

void letter_frequency(char text[])
{
    char letter;
    int i, count;

    /* check one letter at a time, from a to z */
    for (letter = 'a'; letter <= 'z'; letter++)
    {
        count = 0;

        /* go through the whole text and count this letter */
        for (i = 0; text[i] != '\0'; i++)
        {
            if (text[i] == letter || text[i] == letter - 32)
            {
                count++;
            }
        }

        if (count > 0)
        {
            printf("%c : %d\n", letter, count);
        }
    }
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
    int count = 0;
    int i = 0;

    while (text[i] != '\0')
    {
        if (text[i] == ' ')
        {
            i++;
            continue;
        }

        words[count].start_pos = i;
        int j = 0;

        while (text[i] != '\0' && text[i] != ' ')
        {
            if (j < 69)
            {
                words[count].content[j] = text[i];
                j++;
            }
            i++;
        }

        words[count].content[j] = '\0';
        count++;
    }

    return count;
}


int line_separator(char text[], Line lines[])
{
    int count = 0;
    int j = 0;

    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '.'||text[i]==';' ) {
            lines[count].content[j] = '\0';
            count++;
            j = 0;
        } else if (j == 0 && !isspace(text[i]))
        {
            lines[count].content[j++] = text[i];
            lines[count].start_pos = i;
        } else if (j != 0)
        {
            lines[count].content[j++] = text[i];
        }
    }

    if (j > 0) {
        lines[count].content[j] = '\0';
        count++;
    }

    return count;
}


void delete_word(Word words[], int length, char target[])
{
    int i, pos = -1;
    int shift;

    for (i = 0; i < length; i++)
    {
        if (strcmp(words[i].content, target) == 0)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        return;
    }

    if (pos < length - 1)
    {
        shift = words[pos + 1].start_pos - words[pos].start_pos;

        for (i = pos; i < length - 1; i++)
        {
            words[i] = words[i + 1];
            words[i].start_pos -= shift;
        }
    }

    words[length - 1].content[0] = '\0';
    words[length - 1].start_pos = -1;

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
    int read = 0;      
    int write = 0;     
    int removed = 0;   

    while (text[read] != '\0')
    {
        if (text[read] == ' ' && read > 0 && text[read - 1] == ' ')
        {
            removed++;
        }
        else
        {
            text[write] = text[read];
            write++;
        }
        read++;
    }

    text[write] = '\0';

    return removed;
}

void reverse_text(char text[])
{
    int length = 0;
    int start, end;
    char temp;

    while (text[length] != '\0')
    {
        length++;
    }

    start = 0;
    end = length - 1;
    while (start < end)
    {
        temp = text[start];
        text[start] = text[end];
        text[end] = temp;

        start++;
        end--;
    }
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

int check_palindrome(Word words[], int n, Word found[])
{
    int found_count = 0;

    for (int i = 0; i < n ; i++)
    {
        int left = 0;
        int right = strlen(words[i].content) - 1;
        int is_palindrome = 1;

        while (left < right)
        {
            if (tolower((unsigned char)words[i].content[left]) !=
                    tolower((unsigned char)words[i].content[right]))
            {
                is_palindrome = 0;
                break;
            }

            left++;
            right--;
        }

        if (is_palindrome)
        {
            found[found_count] = words[i];
            found_count++;
        }
    }

    return found_count;
}



void shift_text(char text[], int k)
{
    k = k % 26;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'A' && text[i] <= 'Z')
        {
            text[i] = 'A' + (text[i] - 'A' + k) % 26;
        }
        else if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = 'a' + (text[i] - 'a' + k) % 26;
        }
    }
}

void search_word(Word words[], int length, char key[])
{
    int i;

    for (i = 0; i < length; i++)
    {   
        if (strcmp(words[i].content, key) == 0)
        {
            return i;
        }
    }

    return -1;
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

void sort_words(Word words[], int length)
{
    int i, j;
    Word temp;

    for (i = 0; i < length - 1; i++)
    {
        for (j = 0; j < length - 1 - i; j++)
        {
            if (words[j].content[0] == '\0' &&
                words[j + 1].content[0] != '\0')
            {
                temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
            else if (words[j].content[0] != '\0' &&
                    words[j + 1].content[0] != '\0' &&
                    strcmp(words[j].content, words[j + 1].content) > 0)
            {
                temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}


void sort_lines(Line lines[], int length)
{
    int i, j, min_idx;
    Line temp;

    for (i = 0; i < length - 1; i++) {
            min_idx = i;
        for (j = i + 1; j < length; j++) {
            if (strcmp(lines[min_idx].content, lines[j].content) > 0) {
               min_idx = j;
            }

            if (min_idx != i)
            {
                temp = lines[i];
                lines[i] = lines[min_idx];
                lines[min_idx] = temp;
            }
        }
    }
}
