#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <conio.h>

#define ui_ unsigned int
#define MAX 1000

typedef struct
{
    char content[80];
    int start_pos;
    char begin;
    char end;
} Word;

typedef struct
{
    char content[MAX];
    int start_pos;
    char begin;
    char end;
} Line;

/*  Function Prototypes  */ /*  Defined By  */

void console_clear(void);                                               /*  Md. Nabidul Islam Nafi  */
char menu_choice(void);                                                 /*  Md. Nabidul Islam Nafi  */
void edit(char text[]);                                                  /*  Md. Nabidul Islam Nafi  */
int isbackspace(char character);                                        /*  Md. Nabidul Islam Nafi  */
int canprint(char character);                                           /*  Md. Nabidul Islam Nafi  */
void delete(char text[]);                                               /*  Md. Nabidul Islam Nafi  */
void save_word_change(char text[], Word words[], int length, int flag); /*  Md. Nabidul Islam Nafi  */
void save_line_change(char text[], Line lines[], int length, int flag); /*  Md. Nabidul Islam Nafi  */
void print_thank_you(void);                                             /*  Md. Nabidul Islam Nafi  */
void search(char text[]);                                               /*  Md. Nabidul Islam Nafi  */
void analyze(char text[]);                                              /*  Md. Nabidul Islam Nafi  */
void add(char text[]);                                                  /*  Md. Nabidul Islam Nafi  */
void add_word(char text[], char flag);                                  /*  Md. Nabidul Islam Nafi  */
void add_line(char textp[], char flag);                                 /*  Md. Nabidul Islam Nafi  */
void caesar_cipher(char text[]);                                        /*  Md. Nabidul Islam Nafi  */
void format(char text[]);     /*  Md. Nabidul Islam Nafi  */
void write_file(char text[]); /*  Md. Nabidul Islam Nafi  */
void read_file(char text[]);  /*  Md. Nabidul Islam Nafi  */
void sort(char text[]);       /*  Md. Nabidul Islam Nafi  */

int search_text(char text[], char target[], int positions[]); /*  Sammya Saha   */
int word_separator(char text[], Word words[]);                /*  Sammya Saha   */
int check_palindrome(Word words[], int length, Word found[]); /*  Sammya Saha   */

void letter_frequency(char text[]); /*  Meskatul Jannat */
int squeeze_spaces(char text[]);    /*  Meskatul Jannat */
void reverse_text(char text[]);     /*  Meskatul Jannat */

void shift_text(char text[], int k);           /*  Muntasir Mamun Fahim    */
int line_separator(char text[], Line lines[]); /*  Muntasir Mamun Fahim    */
void sort_lines(Line lines[], int length);     /*  Muntasir Mamun Fahim    */

void sort_words(Word words[], int length);                   /*  Niladri Das Chanchal    */
int search_word(Word word[], int length, char key[]);        /*  Niladri Das Chanchal    */
void delete_word(Word words[], int length, int word_number); /*  Niladri Das Chanchal    */

int check_anagram(Word words[], int length, char target[], Word found[]); /* Gourav Saha */
int search_line(Line lines[], int length, char key[]);                    /* Gourav Saha */
void delete_line(Line lines[], int length, int line_number);              /* Gourav Saha */

int main(void)
{
    char text[MAX], choice;
    int i = 0;

    read_file(text);

    console_clear();
    while (1)
    {
        choice = menu_choice();
        console_clear();

        if (choice == '0')
        {
            console_clear();
            print_thank_you();

            break;
        }
        else if (choice == '1')
        {
            add(text);
        }
        else if (choice == '2')
        {
            edit(text);
        }
        else if (choice == '3')
        {
            search(text);
        }
        else if (choice == '4')
        {
            analyze(text);
        }
        else if (choice == '5')
        {
            format(text);
        }
        else if (choice == '6')
        {
            delete(text);
        }
        else if (choice == '7')
        {
            sort(text);
        }
        else if (choice == '8')
        {
            caesar_cipher(text);
        }
        else if (choice == '9')
        {
            reverse_text(text);
            printf("Reversed text:\n%s\n\n", text);

            while (1)
            {
                char choice;
                printf("Save changes(y/n): ");
                scanf(" %c", &choice);
                while (getchar() != '\n')
                    ;

                if (choice == 'y')
                {
                    write_file(text);
                    break;
                }
                else if (choice == 'n')
                {
                    read_file(text);
                    break;
                }
                else
                {
                    printf("\nType y or n!\n\n");
                }
            }
            printf("\n");
        }
    }

    return 0;
}

char menu_choice(void)
{
    char choice;

    while (1)
    {
        printf("%s",
               "1 - Add    : Word/Line\n"
               "2 - Edit   : Append/Truncate\n"
               "3 - Search : Text/Word/Line\n"
               "4 - Analyze: Frequency/Anagram/Palindrome\n"
               "5 - Format : Reverse/Punctuation\n"
               "6 - Delete : Word/Line\n"
               "7 - Sort   : Words/Lines\n"
               "8 - Caesar Cipher: Encryption/Decryption\n"
               "9 - Reverse text\n"
               "0 - Exit\n");

        printf("? ");
        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice >= '0' && choice <= '9')
        {
            return choice;
        }

        console_clear();
        printf("\n\nInvalid Choice!\n\n");
    }
}

void print_thank_you(void)
{
    int i;

    printf("\n\n/");
    for (i = 0; i <= 39; ++i)
        printf("=");
    printf("\\\n||");
    for (i = 0; i < 38; ++i)
        printf(" ");
    printf("||\n");

    printf("||\t\t Thank you!\t\t||\n||");

    for (i = 0; i < 38; ++i)
        printf(" ");
    printf("||\n\\");
    for (i = 0; i <= 39; ++i)
        printf("=");
    printf("/\n\n");
}

void add(char text[])
{
    char choice, type;

    while (1)
    {
        printf("%s", "Add-\n"
                     "1 - Word\n"
                     "2 - Line\n"
                     "? ");

        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == '1' || choice == '2')
        {
            break;
        }

        printf("\n Invalid Choice\n\n");
    }

    while (1)
    {
        printf("%s", "At-\n"
                     "a - Beginning\n"
                     "b - Input index\n"
                     "c - End\n"
                     "? ");

        scanf(" %c", &type);
        while (getchar() != '\n')
            ;

        if (type == 'a' || type == 'b' || type == 'c')
        {
            break;
        }

        printf("\nInvalid Choice!\n\n");
    }

    if (choice == '1')
    {

        add_word(text, type);
    }
    else if (choice == '2')
    {
        add_line(text, type);
    }
}

void add_word(char text[], char flag)
{
    Word words[MAX];
    char word[80];
    int wns, i, idx, shift, start_pos;

    wns = word_separator(text, words);

    while (flag == 'b')
    {
        printf("Enter the index: ");
        scanf("%d", &idx);

        if (idx >= 0 && idx <= wns)
            break;

        printf("\nInvalid Index\n\n");
    }

    printf("Enter word: ");
    scanf("%s", word);

    if (flag == 'a')
    {
        idx = 0;
        words[0].begin = ' ';
    }

    if (flag == 'c' || idx == wns)
    {
        strcpy(words[wns].content, word);
        words[wns].start_pos = strlen(text);
        words[wns].end = words[wns - 1].end;
        words[wns].begin = ' ';
        ++wns;

        save_word_change(text, words, wns, -1);
        printf("Successfully added: %s\n\n", word);
        return;
    }

    shift = strlen(word) + 1;
    start_pos = words[idx].start_pos;

    i = wns - 1;
    while (i >= idx)
    {
        words[i + 1] = words[i];
        words[i + 1].start_pos += shift;
        --i;
    }

    strcpy(words[idx].content, word);
    words[idx].start_pos = start_pos;
    words[idx].end = words[idx].begin = ' ';
    ++wns;

    save_word_change(text, words, wns, -1);
    printf("Successfully Added: %s\n\n", word);
}

void add_line(char text[], char flag)
{
    Line lines[MAX];
    char line[MAX];
    int lns, i, idx, shift, start_pos;

    lns = line_separator(text, lines);

    while (flag == 'b')
    {
        int ch;
        printf("Enter the index: ");
        scanf("%d", &idx);
        while ((ch = getchar()) != '\n' && ch != EOF);

        if (idx >= 0 && idx <= lns)
            break;

        printf("\nInvalid Index\n\n");
    }

    printf("Enter line: ");
    scanf("%[^\n]", line);

    if (flag == 'c' || idx == lns)
    {
        strcpy(lines[lns].content, line);
        lines[lns].start_pos = strlen(text) + 2;
        lines[lns].end = '.';
        lines[lns].begin = ' ';
        ++lns;

        save_line_change(text, lines, lns, -1);
        printf("Successfully added: %s\n\n", line);
        return;
    }
    if (flag == 'a')
    {
        idx = 0;
        lines[0].begin = ' ';
    }

    shift = strlen(line) + 2;
    start_pos = lines[idx].start_pos;

    i = lns - 1;
    while (i >= idx)
    {
        lines[i + 1] = lines[i];
        lines[i + 1].start_pos += shift;
        --i;
    }

    strcpy(lines[idx].content, line);
    lines[idx].start_pos = start_pos;
    lines[idx].end = '.';
    lines[idx].begin = ' ';
    ++lns;

    save_line_change(text, lines, lns, -1);
    printf("Successfully Added: %s\n\n", line);
}

void search(char text[])
{
    char choice, word[MAX];
    Line lines[MAX];
    int i, j, count, lns;

    while (1)
    {
        printf("%s", "Search by:\n"
                     "1 - Occurence\n"
                     "2 - Word\n"
                     "3 - Line Number\n"
                     "? ");

        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == '1' || choice == '2' || choice == '3')
        {
            break;
        }

        printf("\nInvalid Choice!\n\n");
    }

    lns = line_separator(text, lines);

    if (choice == '3')
    {
        int ln;

        while (1)
        {
            printf("Enter line number: ");
            scanf("%d", &ln);

            if (ln < 1 || ln > lns)
            {
                printf("ln%d does not exists\n", ln);
            }
            else
            {
                --ln;
                break;
            }
        }

        printf("ln%d: %s\n\n", ln, lines[ln].content);
        return;
    }

    printf("Enter word: ");
    if (choice == '1')
    {
        int locations[MAX];
        scanf("%999s", word);

        count = search_text(text, word, locations);
        if (count <= 0)
        {
            printf("No occurence found\n\n");
            return;
        }

        printf("Occurence found at %d places\n", count);
        printf("Found in:\n");
        printf("Line Number Position in line\n");
        for (i = j = 0; i < count; ++i)
        {
            while (j < lns)
            {
                if (lines[j].start_pos <= locations[i] &&
                    (lines[j].start_pos + strlen(lines[j].content) >= locations[i]))
                    break;
                ++j;
            }

            printf("%-11d %-3d\n", j + 1, locations[i] - lines[j].start_pos);
        }
        printf("\n\n");
    }
    else if (choice == '2')
    {
        Word words[MAX];
        int wns, idx;

        wns = word_separator(text, words);

        scanf("%79s", word);

        idx = i = j = count = 0;
        while (idx < wns)
        {
            idx = search_word(words + i, wns - i, word);

            if (idx == -1)
                break;
            i += idx;
            ++count;
            while (j < lns)
            {
                if (lines[j].start_pos <= words[i].start_pos &&
                    (lines[j].start_pos + strlen(lines[j].content) >= words[i].start_pos))
                    break;
                ++j;
            }
            ++i;
            if (count == 1)
                printf("Found in: ");
            else
                printf(", ");
            printf("ln%d", j + 1);
        }
        if (count == 0)
            printf("No such word found");
        else 
            printf("\nFound word \'%s\' in %d places\n", word, count);

        printf("\n\n");
    }
}

void analyze(char text[])
{
    Word words[MAX], found[MAX];
    char choice;
    int wns, count, i;

    while (1)
    {
        printf("%s", "Check-\n"
                     "1 - Frequency\n"
                     "2 - Anagram\n"
                     "3 - Palindrome\n"
                     "? ");

        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == '1' || choice == '2' || choice == '3')
            break;

        printf("\nInvalid Choice\n\n");
    }

    if (choice == '1')
    {
        letter_frequency(text);
        return;
    }

    wns = word_separator(text, words);

    if (choice == '2')
    {
        char word[80];
        printf("Enter word: ");
        scanf("%s", word);

        count = check_anagram(words, wns, word, found);
        if (count <= 0)
            printf("No anagrammatic word found");
        else
        {
            printf("Anagrammatic word found: %d\n", count);
        }
    }
    else if (choice == '3')
    {
        count = check_palindrome(words, wns, found);
        if (count <= 0)
            printf("No palindromic word found");
        else
        {
            printf("Palindromic word found: %d\n", count);
        }
    }

    if (count > 0)
    {
        printf("Found Words: ");
        for (i = 0; i < count; ++i)
        {
            if (i != 0)
                printf(", ");
            printf("%s", found[i].content);
        }
    }

    printf("\n\n");
}

void delete(char text[])
{
    char choice;
    int wn, ln, n, i;

    printf("%s", "Delete:\n"
                 "1 - Word\n"
                 "2 - Line\n"
                 "? ");
    choice = getc(stdin);
    while (getchar() != '\n')
        ;

    if (choice == '1')
    {
        Word words[MAX];
        n = word_separator(text, words);

        while (1)
        {
            printf("%s",
                   "a - Word Number\n"
                   "b - Typed Word\n"
                   "? ");
            choice = getc(stdin);
            while (getchar() != '\n')
                ;

            if (choice == 'a' || choice == 'b')
                break;

            printf("\nInvalid Choice\n");
        }

        if (choice == 'a')
        {
            for (i = 0; i < n; ++i)
                printf("w%d: %s\n", i + 1, words[i].content, words[i].start_pos);

            printf("Enter the word number: ");
            scanf("%d", &wn);
            --wn;
        }
        else if (choice == 'b')
        {
            char word[80];
            printf("Enter word: ");
            scanf("%s", word);

            wn = search_word(words, n, word);
        }

        if (wn == -1)
        {
            printf("No such word exists\n\n");
        }
        else if (wn >= n)
            printf("Exceeds the current number of words by %d\n\n", wn - n + 1);
        else
        {
            delete_word(words, n, wn);
            printf("Successfully deleted the number %d word\n", wn + 1);

            save_word_change(text, words, n - 1, -1);
        }
    }
    else if (choice == '2')
    {
        Line lines[MAX];
        int ch;

        n = line_separator(text, lines);

        while (1)
        {
            printf("%s",
                   "a - Line Number\n"
                   "b - Typed Line\n"
                   "? ");
            scanf(" %c", &choice);
            while (getchar() != '\n')
                ;

            if (choice == 'a' || choice == 'b')
                break;

            printf("\nInvalid Choice\n");
        }

        if (choice == 'a')
        {
            for (i = 0; i < n; ++i)
                printf("ln%d: %s\n", i + 1, lines[i].content);

            printf("Enter the line number: ");
            scanf("%d", &ln);
            --ln;
        }
        else if (choice == 'b')
        {
            char line[MAX];
            printf("Enter line: ");
            scanf("%[^\n]", line);

            ln = search_line(lines, n, line);
        }

        if (ln == -1)
        {
            printf("No such line exists\n\n");
        }
        else if (ln >= n)
            printf("Exceeds the current number of lines by %d\n\n", ln - n + 1);
        else
        {
            delete_line(lines, n, ln);
            printf("Successfully deleted the number %d line\n", ln + 1);

            save_line_change(text, lines, n - 1, -1);
        }
    }
    else
    {
        console_clear();
        printf("\n\nInvalid Choice!\n\n");
    }
}

void caesar_cipher(char text[])
{
    char choice;
    int key;

    while (1)
    {
        printf("%s",
               "a - Encryption\n"
               "b - Decryption\n"
               "? ");

        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == 'a' || choice == 'b')
            break;

        printf("\nInvalid Choice!\n\n");
    }

    printf("Key: ");
    scanf("%d", &key);

    if (choice == 'b')
    {
        key = 26 - key;
        printf("Decrypted text:\n");
    }
    else if (choice == 'a')
    {
        printf("Encrypted text:\n");
    }

    shift_text(text, key);

    printf("%s\n\n", text);

    while (1)
    {
        printf("Save changes(y/n): ");
        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == 'y')
        {
            write_file(text);
            break;
        }
        else if (choice == 'n')
        {
            read_file(text);
            break;
        }
        else
        {
            printf("\nType y or n!\n\n");
        }
    }
}

void sort(char text[])
{
    char choice;
    int i;

    while (1)
    {
        printf("%s", "Sort by-\n"
                     "a - Words\n"
                     "b - Lines\n"
                     "? ");

        scanf(" %c", &choice);
        while (getchar() != '\n')
            ;

        if (choice == 'a' || choice == 'b')
            break;

        printf("\nInvalid Choice!\n\n");
    }

    if (choice == 'a')
    {
        Word words[MAX];
        int wns;

        wns = word_separator(text, words);

        printf("Unsorted words: \n");
        for (i = 0; i < wns; ++i)
            printf("wn%d: %s\n", i + 1, words[i].content);

        sort_words(words, wns);

        printf("\nSorted words: \n");
        for (i = 0; i < wns; ++i)
            printf("wn%d: %s\n", i + 1, words[i].content);
    }
    else if (choice == 'b')
    {
        Line lines[MAX];
        int lns;

        lns = line_separator(text, lines);

        printf("Unsorted lines: \n");
        for (i = 0; i < lns; ++i)
            printf("ln%d: %s\n", i + 1, lines[i].content);

        sort_lines(lines, lns);

        printf("\nSorted lines: \n");
        for (i = 0; i < lns; ++i)
            printf("ln%d: %s\n", i + 1, lines[i].content);
    }

    printf("\n\n");
    read_file(text);
}

void save_word_change(char text[], Word words[], int n, int flag)
{
    int i, j, k;
    char choice;

    while (1)
    {
        if (flag == -1)
        {
            printf("Save changes(y/n): ");
            scanf(" %c", &choice);
            while (getchar() != '\n')
                ;
        }

        if (choice == 'y' || flag == 1)
        {

            for (i = j = 0; j < n; ++j)
            {
                while (i < words[j].start_pos - 1)
                    text[i++] = ' ';

                if (i != 0 && j != 0)
                {
                    if (words[j].begin == '\n' || !isspace(words[j - 1].end))
                        text[i++] = words[j].begin;
                }

                for (k = 0; words[j].content[k] != '\0'; ++k)
                    text[i++] = words[j].content[k];
                text[i++] = words[j].end;
                text[i] = '\0';
            }

            write_file(text);
            break;
        }
        else if (choice == 'n')
        {
            break;
        }
        else
        {
            printf("\nInvalid Choice\n\n");
        }
    }
    printf("\n");
}

void save_line_change(char text[], Line lines[], int n, int flag)
{
    int i, j, k;
    char choice;

    while (1)
    {
        if (flag == -1)
        {
            printf("Save changes(y/n): ");
            scanf(" %c", &choice);
            while (getchar() != '\n')
                ;
        }

        if (choice == 'y' || flag == 1)
        {
            for (i = j = 0; j < n; ++j)
            {
                while (i < lines[j].start_pos)
                    text[i++] = ' ';

                if (i != 0)
                {
                    if (lines[j].begin == '\n')
                        text[i++] = '\n';
                    else
                        text[i - 1] = lines[j].begin;
                }

                for (k = 0; lines[j].content[k] != '\0'; ++k)
                    text[i++] = lines[j].content[k];
                text[i++] = lines[j].end;
                text[i] = '\0';
            }

            write_file(text);
            break;
        }
        else if (choice == 'n')
        {
            break;
        }
        else
        {
            printf("\nInvalid Choice\n\n");
        }
    }
    printf("\n");
}

void read_file(char text[])
{
    FILE *fp = NULL;
    int ch, i;

    fp = fopen("text.txt", "r");
    if (fp == NULL)
    {
        printf("text.txt file cannot be opened!\n");
        return;
    }

    i = 0;
    while (1)
    {
        ch = fgetc(fp);
        if (ch == EOF)
            break;

        text[i] = (char)ch;
        ++i;
    }
    text[i] = '\0';

    fclose(fp);
    fp = NULL;
}

void write_file(char text[])
{
    FILE *fp = NULL;

    fp = fopen("text.txt", "w");
    if (fp == NULL)
    {
        printf("text.txt can't be opened to write\n");
        return;
    }

    fprintf(fp, "%s", text);

    fclose(fp);
    fp == NULL;
}

void console_clear(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void edit(char text[])
{
    char ch;
    int esc_idx, n;

    n = strlen(text);
    esc_idx = -1;

    console_clear();
    printf("\nInstructions: Press (esc + :q) to quit and (esc + :wq) to save and quit\n\n");
    printf("%s", text);

    while (1)
    {
        ch = _getch();
        if ((ui_)ch == 13)
            ch = '\n';

        if ((ui_)ch == 27)
        {
            esc_idx = n;
        }
        else if (isbackspace(ch))
        {
            if (n != 0)
            {
                --n;
                text[n] = '\0';
                console_clear();
                printf("%s", text);
            }
        }
        else if (canprint(ch))
        {
            printf("%c", ch);

            text[n] = ch;
            ++n;
            text[n] = '\0';
        }

        if (esc_idx != -1 &&
            ((strncmp(&text[esc_idx], ":q\n", 3) == 0) ||
             (strncmp(&text[esc_idx], ":wq\n", 4) == 0)))
        {
            n = esc_idx;
            text[n] = '\0';
            if (text[n + 1] == 'w')
                write_file(text);
            break;
        }
        else if (n < esc_idx)
        {
            esc_idx = -1;
        }
    }

    read_file(text);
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

    for (letter = 'a'; letter <= 'z'; letter++)
    {
        count = 0;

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
    Line lines[MAX];
    Word words[MAX];
    int i, wns, lns;

    i = 0;
    while (text[i] != '\0')
    {
        text[i] = tolower(text[i]);
        ++i;
    }
    squeeze_spaces(text);

    lns = line_separator(text, lines);
    for (i = 0; i < lns; ++i)
    {
        lines[i].content[0] = toupper(lines[i].content[0]);

        if (i != 0 && lines[i - 1].end == ';')
            lines[i].content[0] = tolower(lines[i].content[0]);
    }
    save_line_change(text, lines, lns, 1);

    wns = word_separator(text, words);
    for (i = 0; i < wns; ++i)
    {
        if (strcmp(words[i].content, "i") == 0)
            words[i].content[0] = 'I';
    }
    save_word_change(text, words, wns, 1);

    printf("Formatted Successfully\n\n");
}

int word_separator(char text[], Word words[])
{
    int count = 0;
    int i = 0;

    while (text[i] != '\0')
    {
        if (!isalnum(text[i]))
        {
            i++;
            continue;
        }

        words[count].start_pos = i;
        int j = 0;
        if (i != 0)
            words[count].begin = text[i - 1];

        while (text[i] != '\0' && isalnum(text[i]))
        {
            if (j < 79)
            {
                words[count].content[j] = text[i];
                j++;
            }
            i++;
        }

        words[count].end = text[i];
        words[count].content[j] = '\0';
        count++;
    }

    return count;
}

int line_separator(char text[], Line lines[])
{
    int count = 0;
    int j = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '.' || text[i] == ';')
        {
            lines[count].content[j] = '\0';
            lines[count].end = text[i];
            count++;
            j = 0;
        }
        else if (j == 0 && !isspace(text[i]))
        {
            lines[count].content[j++] = text[i];
            lines[count].start_pos = i;
            if (i != 0)
                lines[count].begin = text[i - 1];
        }
        else if (j != 0)
        {
            lines[count].content[j++] = text[i];
        }
    }

    if (j > 0)
    {
        lines[count].content[j] = '\0';
        count++;
    }

    return count;
}

void delete_word(Word words[], int length, int wn)
{
    int i;
    int shift;

    if (wn > 0 && words[wn - 1].end != '.' &&
        (words[wn].end == '.' || words[wn].end == ';'))
        words[wn - 1].end = words[wn].end;

    if (wn < length - 1)
    {
        shift = words[wn + 1].start_pos - words[wn].start_pos;
        if (words[wn].begin == '\n')
            words[wn + 1].begin = '\n';

        for (i = wn; i < length - 1; i++)
        {
            words[i] = words[i + 1];
            words[i].start_pos -= shift;
        }
    }

    words[length - 1].content[0] = '\0';
    words[length - 1].start_pos = -1;
}

void delete_line(Line lines[], int length, int ln)
{
    int i;

    int shift = (int)strlen(lines[ln].content);
    if (ln < length - 1)
    {
        shift = lines[ln + 1].start_pos - lines[ln].start_pos - 1;
    }

    for (i = ln; i < length - 1; i++)
    {
        lines[i] = lines[i + 1];
        lines[i].start_pos -= shift;
    }

    lines[length - 1].content[0] = '\0';
    lines[length - 1].start_pos = -1;
}

int squeeze_spaces(char text[])
{
    int read = 0;
    int write = 0;
    int removed = 0;

    while (text[read] != '\0')
    {
        if ((read == 0 && text[read] == ' ') ||
            (text[read] == ' ' && read > 0 && text[read - 1] == ' '))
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

int check_anagram(Word words[], int n, char target[], Word found[])
{
    int i, j, found_count = 0;

    for (i = 0; i < n; i++)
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

    for (int i = 0; i < n; i++)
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

int search_word(Word words[], int length, char key[])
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

int search_line(Line lines[], int length, char key[])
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

    for (i = 0; i < length - 1; i++)
    {
        min_idx = i;
        for (j = i + 1; j < length; j++)
        {
            if (strcmp(lines[min_idx].content, lines[j].content) > 0)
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
