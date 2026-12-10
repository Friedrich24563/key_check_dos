
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP       72
#define KEY_DOWN     80
#define KEY_ENTER    13
#define KEY_ESC      27
#define KEY_BACKSPACE 8
#define KEY_SPACE    32
#define KEY_DELETE   83
#define KEY_F1       59

int layout = 0; /* 0 = DE, 1 = US */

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
    if (choice == 1) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else setColors();
    _outtext(" KEYBOARD CHECK ");

    setColors();
    _settextposition(13, 25);
    if (choice == 2) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else setColors();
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

    while (1)
    {
        setColors();
        _clearscreen(_GCLEARSCREEN);

        _settextposition(4, 25);
        _outtext("KEYBOARD CHECK");

        _settextposition(6, 25);
        _outtext(layout == 0 ? "LAYOUT: DE (GERMAN)" : "LAYOUT: US (ENGLISH)");

        _settextposition(8, 15);
        _outtext("F1 = CHANGE LAYOUT");

        _settextposition(10, 15);
        _outtext("Press any key to test.");

        _settextposition(22, 15);
        _outtext("ESC = EXIT");

        key = getch();

        if (key == 0 || key == 224)
        {
            secondKey = getch();

            if (secondKey == KEY_F1)
            {
                layout = !layout;
                continue;
            }

            if (secondKey == KEY_DELETE)
                sprintf(buffer, "Key: DELETE");
            else
                sprintf(buffer, "Extended key: %d", secondKey);
        }
        else
        {
            if (key == KEY_ESC)
                break;

            if (key == KEY_ENTER)
                sprintf(buffer, "Key: ENTER");
            else if (key == KEY_SPACE)
                sprintf(buffer, "Key: SPACE");
            else if (key == KEY_BACKSPACE)
                sprintf(buffer, "Key: BACKSPACE");
            else
                sprintf(buffer, "Key code: %d", key);
        }

        _settextposition(15, 15);
        _outtext("                              ");
        _settextposition(15, 15);
        _outtext(buffer);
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
            if (key == KEY_UP && choice > 1) choice--;
            if (key == KEY_DOWN && choice < 2) choice++;
        }
        else if (key == KEY_ENTER)
        {
            if (choice == 1) keyboardCheck();
            else if (choice == 2) running = 0;
        }
    }

    _setvideomode(_DEFAULTMODE);
    return 0;
}
