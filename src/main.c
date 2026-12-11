
#include <stdio.h>
#include <conio.h>
#include <graph.h>

#define KEY_UP         72
#define KEY_DOWN       80
#define KEY_ENTER      13
#define KEY_ESC        27
#define KEY_BACKSPACE  8
#define KEY_TAB        9
#define KEY_SPACE      32
#define KEY_DELETE     83
#define KEY_F1         59

/* 0 = US, 1 = GERMAN */
int layout = 0;

char lastKey[80] = "";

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

void drawKeyboardScreen(void)
{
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

    _settextposition(22, 42);
    _outtext("F1 = CHANGE LAYOUT");

    if (lastKey[0] != '\0') {
        _settextposition(15, 15);
        _outtext(lastKey);
    }
}

void showKey(const char *name, int code)
{
    sprintf(lastKey, "%s %d", name, code);

    clearLine(15);
    _settextposition(15, 15);
    _outtext(lastKey);
}

void drawPopupLine(int row, const char *text, int selected)
{
    char line[35];
    int i;

    for (i = 0; i < 34; i++)
        line[i] = ' ';

    line[34] = '\0';

    for (i = 0; text[i] != '\0' && i < 34; i++)
        line[i] = text[i];

    _settextposition(row, 24);
    setColors();
    _outtext("|");

    _settextposition(row, 25);

    if (selected) {
        _setbkcolor(_GRAY);
        _settextcolor(1);
    } else {
        setColors();
    }

    _outtext(line);

    setColors();
    _settextposition(row, 59);
    _outtext("|");
}

void drawLayoutPopup(int choice)
{
    setColors();

    _settextposition(8, 24);
    _outtext("+----------------------------------+");

    drawPopupLine(9, "     CHANGE KEYBOARD LAYOUT", 0);

    drawPopupLine(10, "----------------------------------", 0);

    if (choice == 1)
        drawPopupLine(11, "> US LAYOUT", 1);
    else
        drawPopupLine(11, "  US LAYOUT", 0);

    if (choice == 2)
        drawPopupLine(12, "> GERMAN LAYOUT", 1);
    else
        drawPopupLine(12, "  GERMAN LAYOUT", 0);

    drawPopupLine(13, "UP/DOWN: SELECT  ENTER: OK", 0);

    _settextposition(14, 24);
    setColors();
    _outtext("+----------------------------------+");
}

int changeLayout(int currentLayout)
{
    int choice = currentLayout + 1;
    int key;

    while (1)
    {
        drawLayoutPopup(choice);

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
            return choice - 1;
        }
        else if (key == KEY_ESC)
        {
            return currentLayout;
        }
    }
}

int isGermanCharacter(int key)
{
    switch (key)
    {
        case 129: /* ü */
        case 132: /* ä */
        case 148: /* ö */
        case 142: /* Ä */
        case 153: /* Ö */
        case 154: /* Ü */
        case 225: /* ß */
            return 1;

        default:
            return 0;
    }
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
    char name[2];

    lastKey[0] = '\0';
    drawKeyboardScreen();

    while (1)
    {
        key = getch();

        if (key == KEY_ESC)
            break;

        if (key == 0 || key == 224)
        {
            scan = getch();

            if (scan == KEY_F1)
            {
                layout = changeLayout(layout);
                drawKeyboardScreen();
            }
            else
            {
                showExtendedKey(scan);
            }
        }
        else if (key == KEY_ENTER)
        {
            showKey("ENTER", key);
        }
        else if (key == KEY_SPACE)
        {
            showKey("SPACE", key);
        }
        else if (key == KEY_BACKSPACE)
        {
            showKey("BACKSPACE", key);
        }
        else if (key == KEY_TAB)
        {
            showKey("TAB", key);
        }
        else if (key >= 33 && key <= 126)
        {
            name[0] = (char)key;
            name[1] = '\0';

            showKey(name, key);
        }
        else if (layout == 1 && isGermanCharacter(key))
        {
            name[0] = (char)key;
            name[1] = '\0';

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
