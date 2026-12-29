/*
 * huisstijl.c -- kader in de huisstijl van de Cardputer.
 *
 * Tekent een kader over het volledige scherm van de Cardputer
 * (maximale grootte), met de programmanaam "huisstijl" in een
 * uitsparing in de bovenrand en "q/ESC=afsluiten" in een uitsparing
 * in de onderrand.  Verder doet het programma niets: q of ESC
 * sluit het af.
 *
 * let op: het kader wordt met gewone ASCII-tekens (+, - en |) getekend,
 * niet met box()/ACS-grafische tekens.  De CLI-terminal van de
 * Cardputer kent die grafische tekens niet (ze verschijnen als
 * letters) en ook de REP-escape niet.  Draai dit programma met
 * TERM=cardputer (eigen terminfo-entry op de Cardputer).
 *
 * Bouwen:  make
 * Starten: TERM=cardputer ./huisstijl
 * Stoppen: q of ESC
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include <ncurses.h>

/* Kleurparen volgens de voorkeur van de gebruiker. */
enum { PAIR_FRAME = 1 };

#define TITLE " huisstijl "
#define HINT  " q/ESC=afsluiten "

/*
 * Teken het kader over het hele scherm, met titel en hint als
 * uitsparing in respectievelijk de boven- en onderrand.
 */
static void draw_frame(void)
{
    int W = COLS;
    int H = LINES;
    int x, y;
    int title_col, hint_col;

    if (W < 20 || H < 5) {
        mvprintw(0, 0, "Terminal te klein (min. 20x5).");
        refresh();
        return;
    }

    attron(COLOR_PAIR(PAIR_FRAME));

    /* Hoeken en lijnen. */
    mvaddch(0, 0, '+');
    mvaddch(0, W - 1, '+');
    mvaddch(H - 1, 0, '+');
    mvaddch(H - 1, W - 1, '+');
    for (x = 1; x < W - 1; x++) {
        mvaddch(0, x, '-');
        mvaddch(H - 1, x, '-');
    }
    for (y = 1; y < H - 1; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, W - 1, '|');
    }

    /* Titel in een uitsparing in de bovenrand, gecentreerd. */
    title_col = (W - (int)strlen(TITLE)) / 2;
    attron(A_BOLD);
    mvprintw(0, title_col, "%s", TITLE);
    attroff(A_BOLD);

    /* Afsluithint in een uitsparing in de onderrand, gecentreerd. */
    hint_col = (W - (int)strlen(HINT)) / 2;
    mvprintw(H - 1, hint_col, "%s", HINT);

    attroff(COLOR_PAIR(PAIR_FRAME));
    refresh();
}

int main(void)
{
    SCREEN *scr;
    int ch;

    /*
     * Geef de voorkeur aan de eigen terminfo-entry "cardputer" (die
     * de REP- en ACS-escapes vermijdt die de CLI-terminal van de
     * Cardputer niet begrijpt).  Is die entry niet te vinden (bijv.
     * bij lokaal testen op de uConsole), val dan terug op $TERM.
     * Zo rendert het kader goed ongeacht hoe het programma gestart
     * wordt.
     */
    scr = newterm("cardputer", stdout, stdin);
    if (scr == NULL)
        scr = newterm(NULL, stdout, stdin);
    if (scr == NULL) {
        fprintf(stderr, "huisstijl: kan de terminal niet initialiseren.\n");
        return EXIT_FAILURE;
    }

    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(PAIR_FRAME, COLOR_CYAN, -1);
    }

    draw_frame();

    /* Verder niets doen dan wachten op q of ESC. */
    while ((ch = getch()) != 'q' && ch != 'Q' && ch != 27)
        ;

    endwin();
    return EXIT_SUCCESS;
}
