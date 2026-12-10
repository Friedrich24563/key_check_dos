
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP        72
#define KEY_DOWN      80
#define KEY_ENTER     13
#define KEY_ESC       27
#define KEY_BACKSPACE 8
#define KEY_SPACE     32
#define KEY_DELETE    83

/* 0 = US, 1 = DE */
int layout = 0;

void setColors(void)
{
    _setbkcolor(_BLUE);
    _settextcolor(7);
}

void clearLine(int row)
{
    _settextposition(row, 10);
    _outtext("                                                            ");
}

void drawMainMenu(int choice)
{
    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(4, 30);
    _outtext("KEYCHECK");

    _settextposition(6, 25);
    _outtext("DOS KEYBOARD DIAGNOSTIC");

    _settextposition(10, 25);

    if (choice == 1) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    _outtext(" KEYBOARD CHECK ");

    setColors();
    _settextposition(12, 25);

    if (choice == 2) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    _outtext(" EINSTELLUNGEN ");

    setColors();
    _settextposition(14, 25);

    if (choice == 3) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    _outtext(" EXIT ");

    setColors();
    _settextposition(22, 20);
    _outtext("UP/DOWN = SELECT   ENTER = OK");
}

void drawSettings(int choice)
{
    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(5, 28);
    _outtext("EINSTELLUNGEN");

    _settextposition(8, 25);
    _outtext("TASTATURLAYOUT:");

    _settextposition(11, 25);

    if (choice == 1) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    if (layout == 0)
        _outtext(" US - ENGLISH  [AKTIV]");
    else
        _outtext(" US - ENGLISH");

    setColors();
    _settextposition(13, 25);

    if (choice == 2) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    if (layout == 1)
        _outtext(" DE - DEUTSCH  [AKTIV]");
    else
        _outtext(" DE - DEUTSCH");

    setColors();
    _settextposition(16, 25);

    if (choice == 3) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }
    _outtext(" ZURUECK ");

    setColors();
    _settextposition(22, 20);
    _outtext("UP/DOWN = SELECT   ENTER = OK");
}

void settingsMenu(void)
{
    int choice;
    int key;

    choice = layout + 1;

    while (1)
    {
        drawSettings(choice);
        key = getch();

        if (key == 0 || key == 224)
        {
            key = getch();

            if (key == KEY_UP && choice > 1)
                choice--;

            if (key == KEY_DOWN && choice < 3)
                choice++;
        }
        else if (key == KEY_ENTER)
        {
            if (choice == 1) {
                layout = 0;
                break;
            }

            if (choice == 2) {
                layout = 1;
                break;
            }

            if (choice == 3)
                break;
        }
        else if (key == KEY_ESC)
        {
            break;
        }
    }
}

void showKey(char *name)
{
    clearLine(14);
    _settextposition(14, 15);
    _outtext("Taste: ");
    _outtext(name);
}

void showCharacter(int key)
{
    char buffer[80];

    clearLine(16);
    _settextposition(16, 15);

    sprintf(buffer, "Zeichen: <%c>   Code: %d", key, key);
    _outtext(buffer);
}

void keyboardCheck(void)
{
    int key;
    int scan;
    char buffer[80];

    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(4, 27);
    _outtext("KEYBOARD CHECK");

    _settextposition(6, 25);

    if (layout == 0)
        _outtext("LAYOUT: US - ENGLISH");
    else
        _outtext("LAYOUT: DE - DEUTSCH");

    _settextposition(9, 15);
    _outtext("Press any key to test.");

    _settextposition(11, 15);
    _outtext("The pressed key will appear below.");

    _settextposition(22, 15);
    _outtext("ESC = EXIT");

    while (1)
    {
        key = getch();

        if (key == KEY_ESC)
            break;

        if (key == 0 || key == 224)
        {
            scan = getch();

            if (scan == KEY_DELETE)
            {
                showKey("DELETE");
                clearLine(16);
            }
            else
            {
                sprintf(buffer, "EXTENDED KEY - SCAN CODE: %d", scan);
                showKey(buffer);
                clearLine(16);
            }
        }
        else if (key == KEY_ENTER)
        {
            showKey("ENTER");
            clearLine(16);
        }
        else if (key == KEY_SPACE)
        {
            showKey("SPACE");
            clearLine(16);
            _settextposition(16, 15);
            _outtext("Zeichen: [SPACE]");
        }
        else if (key == KEY_BACKSPACE)
        {
            showKey("BACKSPACE");
            clearLine(16);
        }
        else if (key == 127)
        {
            showKey("DELETE");
            clearLine(16);
        }
        else if (key >= 33 && key <= 255)
        {
            showKey("ZEICHEN");
            showCharacter(key);
        }
        else
        {
            sprintf(buffer, "CONTROL KEY - CODE: %d", key);
            showKey(buffer);
            clearLine(16);
        }
    }
}

int main(void)
{
    int choice = 1;
    int key;

    _setvideomode(_TEXTC80);

    while (1)
    {
        drawMainMenu(choice);
        key = getch();

        if (key == 0 || key == 224)
        {
            key = getch();

            if (key == KEY_UP && choice > 1)
                choice--;

            if (key == KEY_DOWN && choice < 3)
                choice++;
        }
        else if (key == KEY_ENTER)
        {
            if (choice == 1)
                keyboardCheck();

            else if (choice == 2)
                settingsMenu();

            else if (choice == 3)
                break;
        }
    }

    _setvideomode(_DEFAULTMODE);
    return 0;
}
