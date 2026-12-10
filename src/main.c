
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13
#define KEY_ESC   27

void printAt(int row, int col, const char *text)
{
    _settextposition(row, col);
    _outtext(text);
}

void setNormalColors(void)
{
    _setbkcolor(_BLUE);
    _settextcolor(7);
}

void drawMenu(int choice)
{
    int i;

    setNormalColors();
    _clearscreen(_GCLEARSCREEN);

    printAt(5, 30, "KEYCHECK");
    printAt(7, 25, "DOS KEYBOARD DIAGNOSTIC");

    for (i = 1; i <= 2; i++)
    {
        if (choice == i)
        {
            _setbkcolor(_GRAY);
            _settextcolor(1);
        }
        else
        {
            setNormalColors();
        }

        if (i == 1)
            printAt(11, 25, " KEYBOARD CHECK ");

        if (i == 2)
            printAt(13, 25, " EXIT           ");
    }

    setNormalColors();
    printAt(22, 20, "Use UP/DOWN and ENTER");
}

void keyboardCheck(void)
{
    int key;
    int secondKey;
    char buffer[40];

    setNormalColors();
    _clearscreen(_GCLEARSCREEN);

    printAt(5, 25, "KEYBOARD CHECK");
    printAt(9, 15, "Press any key to test.");
    printAt(11, 15, "Press ESC to return.");

    while (1)
    {
        key = getch();

        if (key == 0 || key == 224)
        {
            secondKey = getch();

            sprintf(buffer, "Extended key: %d       ",
                    secondKey);

            printAt(15, 15, buffer);
        }
        else
        {
            if (key == KEY_ESC)
                break;

            sprintf(buffer, "Key code: %d       ", key);
            printAt(15, 15, buffer);

            sprintf(buffer, "Character: %c       ",
                    key >= 32 && key <= 126 ? key : ' ');

            printAt(17, 15, buffer);
        }
    }
}

int main(void)
{
    int choice = 1;
    int key;
    int running = 1;

    _setvideomode(_TEXTC80);

    while (running)
    {
        drawMenu(choice);

        key = getch();

        if (key == 0 || key == 224)
        {
            key = getch();

            if (key == KEY_UP && choice > 1)
                choice--;

            if (key == KEY_DOWN && choice < 2)
                choice++;
        }
        else if (key == KEY_ENTER)
        {
            switch (choice)
            {
                case 1:
                    keyboardCheck();
                    break;

                case 2:
                    running = 0;
                    break;
            }
        }
    }

    _setvideomode(_DEFAULTMODE);
    return 0;
}
