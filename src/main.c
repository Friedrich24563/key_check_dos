
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP        72
#define KEY_DOWN      80
#define KEY_ENTER     13
#define KEY_ESC       27
#define KEY_BACKSPACE 8
#define KEY_TAB       9
#define KEY_SPACE     32
#define KEY_DELETE    83

void setColors(void)
{
    _setbkcolor(_BLUE);
    _settextcolor(7);
}

void clearLine(int row)
{
    _settextposition(row, 10);
    _outtext("                                                                      ");
}

void drawMainMenu(int choice)
{
    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(4, 30);
    _outtext("KEYCHECK");

    _settextposition(6, 25);
    _outtext("DOS KEYBOARD DIAGNOSTIC");

    _settextposition(11, 25);

    if (choice == 1) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }

    _outtext(" KEYBOARD CHECK ");

    setColors();
    _settextposition(13, 25);

    if (choice == 2) {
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

void showKey(const char *name, int code)
{
    char buffer[80];

    sprintf(buffer, "%s %d", name, code);

    clearLine(15);
    _settextposition(15, 15);
    _outtext(buffer);
}

void showExtendedKey(int scan)
{
    switch (scan)
    {
        case 59: showKey("F1", scan); break;
        case 60: showKey("F2", scan); break;
        case 61: showKey("F3", scan); break;
        case 62: showKey("F4", scan); break;
        case 63: showKey("F5", scan); break;
        case 64: showKey("F6", scan); break;
        case 65: showKey("F7", scan); break;
        case 66: showKey("F8", scan); break;
        case 67: showKey("F9", scan); break;
        case 68: showKey("F10", scan); break;

        case 71: showKey("HOME", scan); break;
        case 72: showKey("UP", scan); break;
        case 73: showKey("PAGE UP", scan); break;
        case 75: showKey("LEFT", scan); break;
        case 77: showKey("RIGHT", scan); break;
        case 79: showKey("END", scan); break;
        case 80: showKey("DOWN", scan); break;
        case 81: showKey("PAGE DOWN", scan); break;
        case 82: showKey("INSERT", scan); break;
        case 83: showKey("DELETE", scan); break;

        case 133: showKey("F11", scan); break;
        case 134: showKey("F12", scan); break;

        default: showKey("SCAN", scan); break;
    }
}

void keyboardCheck(void)
{
    int key;
    int scan;
    char name[20];

    setColors();
    _clearscreen(_GCLEARSCREEN);

    _settextposition(4, 27);
    _outtext("KEYBOARD CHECK");

    _settextposition(8, 15);
    _outtext("PRESS ANY KEY TO TEST.");

    _settextposition(10, 15);
    _outtext("THE PRESSED KEY WILL BE DISPLAYED BELOW.");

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
            showExtendedKey(scan);
        }
        else if (key == KEY_BACKSPACE)
        {
            showKey("BACKSPACE", key);
        }
        else if (key == KEY_TAB)
        {
            showKey("TAB", key);
        }
        else if (key == KEY_ENTER)
        {
            showKey("ENTER", key);
        }
        else if (key == KEY_SPACE)
        {
            showKey("SPACE", key);
        }
        else if (key >= 33 && key <= 126)
        {
            name[0] = (char)key;
            name[1] = '\0';
            showKey(name, key);
        }
        else if (key >= 1 && key <= 26)
        {
            name[0] = 'C';
            name[1] = 'T';
            name[2] = 'R';
            name[3] = 'L';
            name[4] = '+';
            name[5] = (char)('A' + key - 1);
            name[6] = '\0';
            showKey(name, key);
        }
        else
        {
            showKey("UNKNOWN", key);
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

            if (key == KEY_DOWN && choice < 2)
                choice++;
        }
        else if (key == KEY_ENTER)
        {
            if (choice == 1)
                keyboardCheck();

            else if (choice == 2)
                break;
        }
    }

    _setvideomode(_DEFAULTMODE);
    return 0;
}
