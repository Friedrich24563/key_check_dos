
#include <stdio.h>
#include <conio.h>

#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13
#define KEY_ESC   27

void drawMenu(int choice)
{
    int i;

    clrscr();
    textbackground(BLUE);
    textcolor(WHITE);
    clrscr();

    gotoxy(30, 5);
    printf("KEYCHECK");

    gotoxy(25, 7);
    printf("DOS KEYBOARD DIAGNOSTIC");

    for (i = 1; i <= 2; i++)
    {
        gotoxy(25, 11 + (i - 1) * 2);

        if (choice == i)
        {
            textbackground(LIGHTGRAY);
            textcolor(BLUE);
        }
        else
        {
            textbackground(BLUE);
            textcolor(WHITE);
        }

        if (i == 1) printf(" KEYBOARD CHECK ");
        if (i == 2) printf(" EXIT           ");
    }

    textbackground(BLUE);
    textcolor(WHITE);

    gotoxy(20, 22);
    printf("Use UP/DOWN and ENTER");
}

void keyboardCheck(void)
{
    int key;
    int secondKey;

    clrscr();
    textbackground(BLUE);
    textcolor(WHITE);
    clrscr();

    gotoxy(25, 5);
    printf("KEYBOARD CHECK");

    gotoxy(15, 9);
    printf("Press any key to test.");

    gotoxy(15, 11);
    printf("Press ESC to return.");

    while (1)
    {
        key = getch();

        if (key == 0 || key == 224)
        {
            secondKey = getch();

            gotoxy(15, 15);
            printf("Extended key: %d       ", secondKey);
        }
        else
        {
            if (key == KEY_ESC)
                break;

            gotoxy(15, 15);
            printf("Key code: %d       ", key);

            gotoxy(15, 17);
            printf("Character: %c       ",
                   key >= 32 && key <= 126 ? key : ' ');
        }
    }
}

int main(void)
{
    int choice = 1;
    int key;
    int running = 1;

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

    clrscr();
    return 0;
}
