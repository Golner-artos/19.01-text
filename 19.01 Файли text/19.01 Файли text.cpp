//Завдання 1
//Дано два текстові файли.З'ясувати, чи збігаються їхні рядки. Якщо ні, то вивести рядок, що не збігається, з кожного файлу.
#include <stdio.h>

int main()
{
    FILE* f1 = fopen("file1.txt", "r");
    FILE* f2 = fopen("file2.txt", "r");

    if (!f1 || !f2)
    {
        printf("Error\n");
        return 1;
    }

    char line1[256], line2[256];
    int lineNum = 1;
    int equal = 1;

    while (fgets(line1, 256, f1) && fgets(line2, 256, f2))
    {
        int i = 0;
        while (line1[i] == line2[i] && line1[i] != '\0')
            i++;

        if (line1[i] != line2[i])
        {
            printf("Lines differ at line %d:\n", lineNum);
            printf("File1: %s", line1);
            printf("File2: %s", line2);
            equal = 0;
            break;
        }
        lineNum++;
    }


    if (equal)
        printf("Files lines are identical  \n");

    fclose(f1);
    fclose(f2);

    return 0;
}



//Завдання 2
//Дано текстовий файл.Необхідно створити новий файл і записати в нього таку статистику за вихідним файлом :
//Кількість символів;
//Кількість рядків;
//Кількість голосних букв;
//Кількість приголосних букв;
//Кількість цифр.
#include <stdio.h>

int isVowel(char c)
{
    char vowels[] = "AEIOUYaeiouy";
    for (int i = 0; vowels[i] != '\0'; i++)
        if (c == vowels[i])
            return 1;
    return 0;
}

int isConsonant(char c)
{
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return !isVowel(c);
    return 0;
}

int main()
{
    FILE* fin = fopen("input.txt", "r");
    FILE* fout = fopen("stats.txt", "w");

    if (!fin || !fout)
    {
        printf("Error\n");
        return 1;
    }

    int chars = 0, lines = 0, vowels = 0, consonants = 0, digits = 0;
    int ch;

    while ((ch = fgetc(fin)) != EOF)
    {
        chars++;

        if (ch == '\n')
            lines++;

        if (ch >= '0' && ch <= '9')
            digits++;
        else if (isVowel((char)ch))
            vowels++;
        else if (isConsonant((char)ch))
            consonants++;
    }

    fprintf(fout, "Characters:    %d\n", chars);
    fprintf(fout, "Lines: %d\n", lines);
    fprintf(fout, "Vowels:        %d\n", vowels);
    fprintf(fout, "Consonants: %d\n", consonants);
    fprintf(fout, "Digits:    %d\n", digits);

    fclose(fin);
    fclose(fout);

    return 0;
}




//Завдання 3
//Шифр Цезаря — один із найдавніших шифрів.Під час шифрування кожен символ замінюється іншим, віддаленим від нього в алфавіті на фіксоване число позицій.
//Приклад
//Шифрування з використанням ключа : 3
//Оригінальний текст : Съешь же ещё этих мягких французских булок, да выпей чаю.
//Шифрований текст : Фэзыя йз зьи ахлш пвёнлш чугрщцкфнлш дцосн, жг еютзм ъгб.
//Дано текстовий файл.Зашифрувати його, використовуючи шифр Цезаря.Результат записати в інший файл.
#include <stdio.h>

char encrypt(char c, int key)
{
    if (c >= 'a' && c <= 'z')
        return 'a' + (c - 'a' + key) % 26;

    if (c >= 'A' && c <= 'Z')
        return 'A' + (c - 'A' + key) % 26;

    return c;
}

int main()
{
    FILE* fin = fopen("text.txt", "r");
    FILE* fout = fopen("encrypted.txt", "w");

    if (!fin || !fout)
    {
        printf("Error opening file\n");
        return 1;
    }

    int key = 3;
    int ch;

    while ((ch = fgetc(fin)) != EOF)
        fputc(encrypt((char)ch, key), fout);

    fclose(fin);
    fclose(fout);

    return 0;
}