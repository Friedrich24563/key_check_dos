
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13
#define KEY_ESC   27

void setColors(void)
{
    _setbkcolor(_BLUE);
    _settextcolor(7);
}

void drawMenu(int choice)
{
    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(5, 30);
    _outtext("KEYCHECK");

    _settextposition(7, 25);
    _outtext("DOS KEYBOARD DIAGNOSTIC");

    _settextposition(11, 25);
    if (choice == 1)
    {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    }
    else
        setColors();

    _outtext(" KEYBOARD CHECK ");

    setColors();
    _settextposition(13, 25);

    if (choice == 2)
    {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    }
    else
        setColors();

    _outtext(" EXIT           ");

    setColors();
    _settextposition(22, 20);
    _outtext("Use UP/DOWN and ENTER");
}

void keyboardCheck(void)
{
    int key;
    int secondKey;
    char buffer[40];

    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(5, 25);
    _outtext("KEYBOARD CHECK");

    _settextposition(9, 15);
    _outtext("Press any key to test.");

    _settextposition(11, 15);
    _outtext("Press ESC to return.");

    while (1)
    {
        key = getch();

        if (key == 0 || key == 224)
        {
            secondKey = getch();
            sprintf(buffer, "Extended key: %d       ", secondKey);
            _settextposition(15, 15);
            _outtext(buffer);
        }
        else
        {
            if (key == KEY_ESC)
                break;

            sprintf(buffer, "Key code: %d       ", key);
            _settextposition(15, 15);
            _outtext(buffer);

            sprintf(buffer, "Character: %c       ",
                    key >= 32 && key <= 126 ? key : ' ');

            _settextposition(17, 15);
            _outtext(buffer);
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
            if (choice == 1)
                keyboardCheck();
            else if (choice == 2)
                running = 0;
        }
    }

    _setvideomode(_DEFAULTMODE);
    return 0;
}
