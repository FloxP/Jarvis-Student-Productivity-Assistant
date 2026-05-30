#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#ifdef _WIN32
  #include <windows.h>
  #define SLEEP_MS(ms) Sleep(ms)
#else
  #include <unistd.h>
  #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

// ================= ANSI CODES =================
#define RESET           "\033[0m"
#define BOLD            "\033[1m"
#define DIM             "\033[2m"
#define CLEAR_SCREEN    "\033[2J"
#define CURSOR_HOME     "\033[H"
#define HIDE_CURSOR     "\033[?25l"
#define SHOW_CURSOR     "\033[?25h"

#define BLACK           "\033[30m"
#define RED             "\033[31m"
#define GREEN           "\033[32m"
#define YELLOW          "\033[33m"
#define BLUE            "\033[34m"
#define MAGENTA         "\033[35m"
#define CYAN            "\033[36m"
#define WHITE           "\033[37m"
#define BRIGHT_RED      "\033[91m"
#define BRIGHT_GREEN    "\033[92m"
#define BRIGHT_YELLOW   "\033[93m"
#define BRIGHT_BLUE     "\033[94m"
#define BRIGHT_MAGENTA  "\033[95m"
#define BRIGHT_CYAN     "\033[96m"
#define BRIGHT_WHITE    "\033[97m"

#define BG_BLACK        "\033[40m"
#define BG_BLUE         "\033[44m"
#define BG_NAVY         "\033[48;2;31;78;121m"
#define BG_LIGHT_BLUE   "\033[48;2;214;228;240m"

// ================= GLOBALS =================
char name[50];
#define WIDTH 60

// ================= CURSOR POSITIONING =================
void move_cursor(int row, int col) {
    printf("\033[%d;%dH", row, col);
}

// ================= CENTERING HELPER =================
void print_centered(const char *text, const char *color) {
    int len = (int)strlen(text);
    int pad = (WIDTH - len) / 2;
    if (pad < 0) pad = 0;
    printf("%*s%s%s%s\n", pad, "", color, text, RESET);
}

void print_centered_fmt(const char *left_color, const char *left,
                         const char *mid_color, const char *mid,
                         const char *right_color, const char *right) {
    char buf[256];
    snprintf(buf, sizeof(buf), "%s%s%s", left, mid, right);
    int visible_len = (int)strlen(buf);
    int pad = (WIDTH - visible_len) / 2;
    if (pad < 0) pad = 0;
    printf("%*s%s%s%s%s%s%s\n", pad, "",
           left_color, left, mid_color, mid, right_color, right);
    printf(RESET);
}

// ================= DIVIDER =================
void line_centered() {
    print_centered("====================================================", CYAN);
}

// ================= HEADER =================
void header(const char *title) {
    printf("\n");
    line_centered();
    print_centered("Student Productivity Assistant (JARVIS)", BOLD BRIGHT_CYAN);
    char buf[80];
    snprintf(buf, sizeof(buf), ">> %-32s <<", title);
    print_centered(buf, BOLD BRIGHT_YELLOW);
    line_centered();
}

// ================= INPUT HELPERS =================
void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int get_int(const char *prompt) {
    int val;
    while (1) {
        print_centered(prompt, BRIGHT_GREEN);
        printf(BRIGHT_GREEN "  > " RESET);
        if (scanf("%d", &val) == 1) { clear_buffer(); return val; }
        print_centered("Invalid input. Please enter a number.", BRIGHT_RED);
        clear_buffer();
    }
}

float get_float(const char *prompt) {
    float val;
    while (1) {
        print_centered(prompt, BRIGHT_GREEN);
        printf(BRIGHT_GREEN "  > " RESET);
        if (scanf("%f", &val) == 1) { clear_buffer(); return val; }
        print_centered("Invalid input. Please enter a number.", BRIGHT_RED);
        clear_buffer();
    }
}

char get_char(const char *prompt) {
    char val;
    print_centered(prompt, BRIGHT_GREEN);
    printf(BRIGHT_GREEN "  > " RESET);
    scanf(" %c", &val);
    clear_buffer();
    return val;
}

int retry_or_menu() {
    line_centered();
    print_centered("What would you like to do?", BOLD BRIGHT_YELLOW);
    print_centered("1. Retry", BRIGHT_CYAN);
    print_centered("2. Back to Main Menu", BRIGHT_CYAN);
    int c = get_int("");
    return (c == 1);
}

// ====================================================
//  STARFIELD ANIMATION
// ====================================================
#define STAR_COUNT 80
#define ROWS 24
#define COLS 60

typedef struct {
    int x, y;
    char ch;
    int bright;
} Star;

Star stars[STAR_COUNT];
char screen_buf[ROWS][COLS + 1];

void init_stars() {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < STAR_COUNT; i++) {
        stars[i].x     = rand() % COLS;
        stars[i].y     = rand() % ROWS;
        stars[i].ch    = (rand() % 2) ? '*' : '.';
        stars[i].bright = rand() % 2;
    }
}

void draw_starfield_frame(int frame) {
    for (int r = 0; r < ROWS; r++) {
        memset(screen_buf[r], ' ', COLS);
        screen_buf[r][COLS] = '\0';
    }
    for (int i = 0; i < STAR_COUNT; i++) {
        int r = stars[i].y;
        int c = stars[i].x;
        if (r >= 0 && r < ROWS && c >= 0 && c < COLS)
            screen_buf[r][c] = ((frame + i) % 3 == 0) ? ' ' : stars[i].ch;
    }
    printf(CURSOR_HOME);
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            char ch = screen_buf[r][c];
            if      (ch == '*') printf(BRIGHT_WHITE "%c" RESET, ch);
            else if (ch == '.') printf(DIM WHITE "%c" RESET, ch);
            else printf(" ");
        }
        printf("\n");
    }
}

void overlay_text(int row, const char *text, const char *color) {
    int len = (int)strlen(text);
    int col = (COLS - len) / 2 + 1;
    if (col < 1) col = 1;
    move_cursor(row, col);
    printf("%s%s%s", color, text, RESET);
    fflush(stdout);
}

void run_starfield_intro() {
    printf(HIDE_CURSOR);
    printf(CLEAR_SCREEN);
    init_stars();
    int frames = 40;
    for (int f = 0; f < frames; f++) {
        draw_starfield_frame(f);
        if (f >= 8) {
            overlay_text(8,  "====================================================", CYAN);
            overlay_text(10, "  Student Productivity Assistant (JARVIS)",            BOLD BRIGHT_CYAN);
            overlay_text(11, "        YOUR PERSONAL AI ASSISTANT",                   DIM BRIGHT_CYAN);
            overlay_text(13, "====================================================", CYAN);
        }
        if (f >= 18) overlay_text(15, "       SYSTEM INITIALIZING . . .",             BRIGHT_YELLOW);
        if (f >= 28) overlay_text(17, "        >> WELCOME, COMMANDER <<",             BOLD BRIGHT_GREEN);
        fflush(stdout);
        SLEEP_MS(50);
    }
    SLEEP_MS(800);
    printf(CLEAR_SCREEN);
    printf(SHOW_CURSOR);
}

// ====================================================
//  CALCULATOR
// ====================================================
void calculator() {
    header("CALCULATOR");
    float a = get_float("First number");
    char op = get_char("Operator  ( + - * / )");
    float b = get_float("Second number");
    line_centered();
    switch (op) {
        case '+': { char r[64]; snprintf(r, sizeof(r), "RESULT >  %.4g", a + b); print_centered(r, BOLD BRIGHT_MAGENTA); break; }
        case '-': { char r[64]; snprintf(r, sizeof(r), "RESULT >  %.4g", a - b); print_centered(r, BOLD BRIGHT_MAGENTA); break; }
        case '*': { char r[64]; snprintf(r, sizeof(r), "RESULT >  %.4g", a * b); print_centered(r, BOLD BRIGHT_MAGENTA); break; }
        case '/':
            if (b != 0) { char r[64]; snprintf(r, sizeof(r), "RESULT >  %.4g", a / b); print_centered(r, BOLD BRIGHT_MAGENTA); }
            else print_centered("ERROR: Division by zero", BOLD BRIGHT_RED);
            break;
        default: { char r[64]; snprintf(r, sizeof(r), "Unknown operator '%c'", op); print_centered(r, BRIGHT_RED); }
    }
}

// ====================================================
//  ALGEBRA
// ====================================================
void algebra() {
    header("ALGEBRA SOLVER");
    print_centered("1.  Quadratic   ax^2 + bx + c = 0", BRIGHT_CYAN);
    print_centered("2.  Cubic       ax^3 + bx^2 + cx + d = 0", BRIGHT_CYAN);
    line_centered();
    int t = get_int("Choose");
    if (t == 1) {
        float a = get_float("a");
        float b = get_float("b");
        float c = get_float("c");
        if (a == 0) { print_centered("Not a quadratic (a = 0).", BRIGHT_RED); return; }
        float disc = b*b - 4*a*c;
        line_centered();
        if (disc > 0) {
            char r1[64], r2[64];
            snprintf(r1, sizeof(r1), "x1 = %.4g", (-b + sqrtf(disc)) / (2*a));
            snprintf(r2, sizeof(r2), "x2 = %.4g", (-b - sqrtf(disc)) / (2*a));
            print_centered(r1, BOLD BRIGHT_GREEN);
            print_centered(r2, BOLD BRIGHT_GREEN);
        } else if (disc == 0) {
            char r[64];
            snprintf(r, sizeof(r), "x = %.4g  (repeated root)", -b / (2*a));
            print_centered(r, BOLD BRIGHT_YELLOW);
        } else {
            print_centered("No real roots (discriminant < 0)", BRIGHT_RED);
            char r[80];
            snprintf(r, sizeof(r), "Complex: %.4g +/- %.4gi", -b/(2*a), sqrtf(-disc)/(2*a));
            print_centered(r, BRIGHT_MAGENTA);
        }
    } else if (t == 2) {
        float a = get_float("a");
        float b = get_float("b");
        float c = get_float("c");
        float d = get_float("d");
        char eq[128];
        snprintf(eq, sizeof(eq), "(%.4g)x^3 + (%.4g)x^2 + (%.4g)x + (%.4g) = 0", a, b, c, d);
        print_centered(eq, BRIGHT_WHITE);
        print_centered("(Use Wolfram Alpha for numerical roots of cubics)", DIM YELLOW);
    } else {
        print_centered("Invalid option.", BRIGHT_RED);
    }
}

// ====================================================
//  UNIT CONVERTER
// ====================================================
void unitConverter() {
    while (1) {
        header("UNIT CONVERTER");
        print_centered("1.  Kilometers   ->  Miles",       BRIGHT_CYAN);
        print_centered("2.  Miles        ->  Kilometers",  BRIGHT_CYAN);
        print_centered("3.  Celsius      ->  Fahrenheit",  BRIGHT_CYAN);
        print_centered("4.  Fahrenheit   ->  Celsius",     BRIGHT_CYAN);
        print_centered("5.  Back to Math Menu",            BRIGHT_RED);
        line_centered();
        int choice = get_int("Choose");
        if (choice == 5) return;
        float val, result;
        char out[128];
        switch (choice) {
            case 1: val = get_float("Enter kilometers");  result = val * 0.621371f; snprintf(out, sizeof(out), "%.4g km  =  %.4g miles", val, result); print_centered(out, BOLD BRIGHT_YELLOW); break;
            case 2: val = get_float("Enter miles");       result = val * 1.60934f;  snprintf(out, sizeof(out), "%.4g miles  =  %.4g km", val, result);  print_centered(out, BOLD BRIGHT_YELLOW); break;
            case 3: val = get_float("Enter Celsius");     result = (val*9.0f/5.0f)+32.0f; snprintf(out, sizeof(out), "%.4g C  =  %.4g F", val, result); print_centered(out, BOLD BRIGHT_YELLOW); break;
            case 4: val = get_float("Enter Fahrenheit");  result = (val-32.0f)*5.0f/9.0f; snprintf(out, sizeof(out), "%.4g F  =  %.4g C", val, result); print_centered(out, BOLD BRIGHT_YELLOW); break;
            default: print_centered("Invalid option.", BRIGHT_RED);
        }
    }
}

// ====================================================
//  MATH GAME
// ====================================================
typedef struct { const char *question; char correct; } Question;

void mathGame() {
    header("MATH GAME");
    Question easy[] = {
        {"Q1 [Easy]:  2 + 2 = ?     a) 3   b) 4   c) 5", 'b'},
        {"Q2 [Easy]:  5 * 1 = ?     a) 5   b) 10  c) 6", 'a'},
        {"Q3 [Easy]:  10 - 7 = ?    a) 2   b) 3   c) 4", 'b'},
    };
    Question hard[] = {
        {"Q4 [Hard]:  12 * 12 = ?   a) 144  b) 124  c) 132", 'a'},
        {"Q5 [Hard]:  100 / 25 = ?  a) 2    b) 4    c) 5",   'b'},
        {"Q6 [Hard]:  15 + 27 = ?   a) 42   b) 40   c) 43",  'a'},
    };
    int score = 0;
    print_centered("--- EASY ROUND ---", BOLD BRIGHT_YELLOW); printf("\n");
    for (int i = 0; i < 3; i++) {
        char ans = get_char(easy[i].question);
        if (ans == easy[i].correct) { print_centered("Correct!", BOLD BRIGHT_GREEN); score++; }
        else print_centered("Wrong!", BRIGHT_RED);
        printf("\n");
    }
    print_centered("--- HARD ROUND ---", BOLD BRIGHT_RED); printf("\n");
    for (int i = 0; i < 3; i++) {
        char ans = get_char(hard[i].question);
        if (ans == hard[i].correct) { print_centered("Correct!", BOLD BRIGHT_GREEN); score++; }
        else print_centered("Wrong!", BRIGHT_RED);
        printf("\n");
    }
    header("GAME RESULT");
    char sc[64]; snprintf(sc, sizeof(sc), "Score:  %d / 6", score);
    print_centered(sc, BOLD BRIGHT_WHITE);
    if      (score == 6) { char msg[80]; snprintf(msg, sizeof(msg), "PERFECT score, %s! Outstanding!", name); print_centered(msg, BOLD BRIGHT_GREEN); }
    else if (score >= 4) { char msg[80]; snprintf(msg, sizeof(msg), "Well done, %s! Keep it up!", name); print_centered(msg, BOLD BRIGHT_CYAN); }
    else                 { char msg[80]; snprintf(msg, sizeof(msg), "Nice try, %s. Practice makes perfect!", name); print_centered(msg, BRIGHT_YELLOW); }
}

// ====================================================
//  MATH MENU
// ====================================================
void mathMenu() {
    while (1) {
        header("MATH MODULE");
        print_centered("1.  Calculator",     BRIGHT_CYAN);
        print_centered("2.  Algebra Solver", BRIGHT_CYAN);
        print_centered("3.  Math Quiz",      BRIGHT_CYAN);
        print_centered("4.  Unit Converter", BRIGHT_CYAN);
        print_centered("5.  Back to Main Menu", BRIGHT_RED);
        line_centered();
        switch (get_int("Enter choice")) {
            case 1: calculator();    break;
            case 2: algebra();       break;
            case 3: mathGame();      break;
            case 4: unitConverter(); break;
            case 5: return;
            default: print_centered("Invalid choice.", BRIGHT_RED);
        }
    }
}

// ====================================================
//  GAME 1: NUMBER GUESSING
// ====================================================
void numberGuessingGame() {
    do {
        header("NUMBER GUESSING GAME");
        srand((unsigned int)time(NULL));
        int secret = rand() % 100 + 1;
        int guess, attempts = 0;
        int maxAttempts = 7;
        print_centered("I'm thinking of a number between 1 and 100.", BRIGHT_CYAN);
        char attmsg[64]; snprintf(attmsg, sizeof(attmsg), "You have %d attempts. Good luck!", maxAttempts);
        print_centered(attmsg, BRIGHT_YELLOW); printf("\n");
        int won = 0;
        while (attempts < maxAttempts) {
            char leftmsg[40]; snprintf(leftmsg, sizeof(leftmsg), "Attempts left: %d", maxAttempts - attempts);
            print_centered(leftmsg, BRIGHT_MAGENTA);
            guess = get_int("Your guess"); attempts++;
            if (guess == secret) {
                char win[80]; snprintf(win, sizeof(win), "CORRECT! You got it in %d attempt(s), %s!", attempts, name);
                print_centered(win, BOLD BRIGHT_GREEN); won = 1; break;
            } else if (guess < secret) print_centered("Too LOW! Try higher.", BRIGHT_BLUE);
            else                        print_centered("Too HIGH! Try lower.", BRIGHT_RED);
            printf("\n");
        }
        if (!won) {
            char lose[64]; snprintf(lose, sizeof(lose), "Out of attempts! The number was %d.", secret);
            print_centered(lose, BRIGHT_RED);
        }
    } while (retry_or_menu());
}

// ====================================================
//  GAME 2: HANGMAN
// ====================================================
void hangmanGame() {
    const char *words[] = {"programming","computer","science","keyboard","function","variable","algorithm","compiler"};
    int numWords = 8;
    const char *hangman[7][6] = {
        {"   +---+   ","   |   |   ","       |   ","       |   ","       |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","       |   ","       |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","   |   |   ","       |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","  /|   |   ","       |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","  /|\\  |   ","       |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","  /|\\  |   ","  /    |   ","  ========="},
        {"   +---+   ","   |   |   ","   O   |   ","  /|\\  |   ","  / \\  |   ","  ========="},
    };
    do {
        header("HANGMAN");
        srand((unsigned int)time(NULL));
        const char *word = words[rand() % numWords];
        int len = (int)strlen(word);
        char guessed[26] = {0}; int guessCount = 0, lives = 6, won = 0;
        char display[32];
        for (int i = 0; i < len; i++) display[i] = '_'; display[len] = '\0';
        print_centered("Guess the word! You have 6 lives.", BRIGHT_CYAN); printf("\n");
        while (lives > 0) {
            int stage = 6 - lives;
            for (int r = 0; r < 6; r++) print_centered(hangman[stage][r], BRIGHT_YELLOW);
            printf("\n");
            char disp_spaced[64] = "";
            for (int i = 0; i < len; i++) {
                char tmp[4];
                if (display[i] == '_') snprintf(tmp, sizeof(tmp), "_ ");
                else snprintf(tmp, sizeof(tmp), "%c ", display[i]);
                strncat(disp_spaced, tmp, sizeof(disp_spaced)-strlen(disp_spaced)-1);
            }
            char word_line[80]; snprintf(word_line, sizeof(word_line), "Word:   %s", disp_spaced);
            print_centered(word_line, BRIGHT_WHITE);
            char lives_line[40]; snprintf(lives_line, sizeof(lives_line), "Lives:  %d", lives);
            if      (lives >= 5) print_centered(lives_line, BRIGHT_GREEN);
            else if (lives >= 3) print_centered(lives_line, BRIGHT_YELLOW);
            else                 print_centered(lives_line, BOLD BRIGHT_RED);
            if (guessCount > 0) {
                char gline[60] = "Guessed:  ";
                for (int i = 0; i < guessCount; i++) { char tmp[3] = {guessed[i],' ','\0'}; strncat(gline,tmp,sizeof(gline)-strlen(gline)-1); }
                print_centered(gline, BRIGHT_MAGENTA);
            }
            int revealed = 1;
            for (int i = 0; i < len; i++) if (display[i] == '_') { revealed = 0; break; }
            if (revealed) { won = 1; break; }
            char ch = get_char("Enter a letter");
            int already = 0;
            for (int i = 0; i < guessCount; i++) if (guessed[i] == ch) { already = 1; break; }
            if (already) { char msg[48]; snprintf(msg,sizeof(msg),"You already guessed '%c'!",ch); print_centered(msg, BRIGHT_YELLOW); printf("\n"); continue; }
            guessed[guessCount++] = ch;
            int found = 0;
            for (int i = 0; i < len; i++) if (word[i] == ch) { display[i] = ch; found = 1; }
            if (found) print_centered("Good guess!", BOLD BRIGHT_GREEN);
            else { lives--; char msg[48]; snprintf(msg,sizeof(msg),"Wrong! %d lives remaining.",lives); print_centered(msg, BOLD BRIGHT_RED); }
            printf("\n");
        }
        int final_stage = 6 - lives; if (final_stage > 6) final_stage = 6;
        for (int r = 0; r < 6; r++) print_centered(hangman[final_stage][r], BRIGHT_YELLOW);
        printf("\n"); line_centered();
        if (won) { char msg[80]; snprintf(msg,sizeof(msg),"You got it! The word was \"%s\". Well done, %s!",word,name); print_centered(msg, BOLD BRIGHT_GREEN); }
        else     { char msg[80]; snprintf(msg,sizeof(msg),"Game over! The word was \"%s\".",word); print_centered(msg, BOLD BRIGHT_RED); }
    } while (retry_or_menu());
}

// ====================================================
//  GAME 3: ROCK PAPER SCISSORS
// ====================================================
void rockPaperScissors() {
    const char *choices[] = {"Rock","Paper","Scissors"};
    do {
        header("ROCK PAPER SCISSORS");
        srand((unsigned int)time(NULL));
        print_centered("a.  Rock",     BRIGHT_CYAN);
        print_centered("b.  Paper",    BRIGHT_CYAN);
        print_centered("c.  Scissors", BRIGHT_CYAN);
        line_centered();
        char userChar = get_char("Your choice  ( a / b / c )");
        int userChoice;
        if      (userChar == 'a') userChoice = 1;
        else if (userChar == 'b') userChoice = 2;
        else if (userChar == 'c') userChoice = 3;
        else { print_centered("Invalid choice.", BRIGHT_RED); continue; }
        int cpuChoice = rand() % 3 + 1;
        char uc[48], cc[48];
        snprintf(uc, sizeof(uc), "You chose  :  %s", choices[userChoice-1]);
        snprintf(cc, sizeof(cc), "JARVIS     :  %s", choices[cpuChoice-1]);
        print_centered(uc, BRIGHT_YELLOW); print_centered(cc, BRIGHT_MAGENTA); line_centered();
        if (userChoice == cpuChoice) print_centered("It's a DRAW!", BOLD BRIGHT_YELLOW);
        else if ((userChoice==1&&cpuChoice==3)||(userChoice==2&&cpuChoice==1)||(userChoice==3&&cpuChoice==2)) {
            char msg[64]; snprintf(msg,sizeof(msg),"YOU WIN! Well played, %s!",name); print_centered(msg, BOLD BRIGHT_GREEN);
        } else print_centered("JARVIS wins this round!", BOLD BRIGHT_RED);
    } while (retry_or_menu());
}

// ====================================================
//  GAME 4: COIN TOSS
// ====================================================
void coinToss() {
    do {
        header("COIN TOSS");
        srand((unsigned int)time(NULL));
        print_centered("Call it before the toss!", BRIGHT_CYAN); printf("\n");
        print_centered("a.  Heads", BRIGHT_YELLOW);
        print_centered("b.  Tails", BRIGHT_WHITE);
        line_centered();
        char callChar = get_char("Your call  ( a / b )");
        int userCall;
        if      (callChar == 'a') userCall = 1;
        else if (callChar == 'b') userCall = 2;
        else { print_centered("Invalid choice.", BRIGHT_RED); continue; }
        int result = rand() % 2 + 1;
        printf(BRIGHT_MAGENTA); print_centered("Flipping the coin . . .", ""); printf(RESET);
        fflush(stdout); SLEEP_MS(600);
        if (result == 1) print_centered("Result :  HEADS", BOLD BRIGHT_YELLOW);
        else             print_centered("Result :  TAILS", BOLD BRIGHT_WHITE);
        line_centered();
        char msg[80];
        if (userCall == result) { snprintf(msg,sizeof(msg),"Correct call! Lucky you, %s!",name); print_centered(msg, BOLD BRIGHT_GREEN); }
        else                    { snprintf(msg,sizeof(msg),"Wrong call! Better luck next time, %s.",name); print_centered(msg, BRIGHT_RED); }
    } while (retry_or_menu());
}

// ====================================================
//  GAME MENU
// ====================================================
void gameMenu() {
    while (1) {
        header("GAME ROOM");
        print_centered("1.  Number Guessing",     BRIGHT_CYAN);
        print_centered("2.  Hangman",              BRIGHT_CYAN);
        print_centered("3.  Rock Paper Scissors",  BRIGHT_CYAN);
        print_centered("4.  Coin Toss",            BRIGHT_CYAN);
        print_centered("5.  Back to Main Menu",    BRIGHT_RED);
        line_centered();
        switch (get_int("Enter choice")) {
            case 1: numberGuessingGame(); break;
            case 2: hangmanGame();        break;
            case 3: rockPaperScissors();  break;
            case 4: coinToss();           break;
            case 5: return;
            default: print_centered("Invalid choice.", BRIGHT_RED);
        }
    }
}

// ====================================================
//  SPREADSHEET VIEWER  (display only — no file writing)
// ====================================================

#define MAX_COLS 20
#define MAX_ROWS 100
#define MAX_CELL 64
#define COL_W    14

/* box-drawing chars (UTF-8) */
#define TL "\xe2\x94\x8c"
#define TR "\xe2\x94\x90"
#define BL "\xe2\x94\x94"
#define BR "\xe2\x94\x98"
#define HZ "\xe2\x94\x80"
#define VT "\xe2\x94\x82"
#define TM "\xe2\x94\xac"
#define BM "\xe2\x94\xb4"
#define ML "\xe2\x94\x9c"
#define MR "\xe2\x94\xa4"
#define CC "\xe2\x94\xbc"

static int table_left_pad(int cols) {
    int table_w = cols * COL_W + (cols + 1);
    int pad = (WIDTH - table_w) / 2;
    return (pad < 0) ? 0 : pad;
}

static void print_hline(int cols, const char *left, const char *mid,
                         const char *right, int pad) {
    printf("%*s", pad, "");
    printf("%s", left);
    for (int c = 0; c < cols; c++) {
        for (int k = 0; k < COL_W; k++) printf(HZ);
        if (c < cols - 1) printf("%s", mid);
    }
    printf("%s\n", right);
}

static void draw_table(char headers[][MAX_CELL], char data[][MAX_COLS][MAX_CELL],
                       int cols, int rows) {
    int pad = table_left_pad(cols);
    printf("\n");

    printf(BOLD BRIGHT_CYAN);
    print_hline(cols, TL, TM, TR, pad);
    printf(RESET);

    printf("%*s" VT, pad, "");
    for (int c = 0; c < cols; c++) {
        int len = (int)strlen(headers[c]);
        int lp  = (COL_W - len) / 2; if (lp < 0) lp = 0;
        int rp  = COL_W - len - lp;  if (rp < 0) rp = 0;
        char trunc[MAX_CELL];
        if (len > COL_W - 2) {
            strncpy(trunc, headers[c], COL_W - 3);
            trunc[COL_W - 3] = '.'; trunc[COL_W - 2] = '.'; trunc[COL_W - 1] = '\0';
            lp = 0; rp = 1;
        } else {
            strncpy(trunc, headers[c], sizeof(trunc) - 1);
            trunc[sizeof(trunc) - 1] = '\0';
        }
        printf(BG_NAVY BOLD BRIGHT_WHITE "%*s%s%*s" RESET VT, lp, "", trunc, rp, "");
    }
    printf("\n");

    printf(BOLD BRIGHT_CYAN);
    print_hline(cols, ML, CC, MR, pad);
    printf(RESET);

    for (int r = 0; r < rows; r++) {
        const char *bg = (r % 2 == 0) ? BG_LIGHT_BLUE : "\033[48;2;255;255;255m";

        printf("%*s" VT, pad, "");
        for (int c = 0; c < cols; c++) {
            int len = (int)strlen(data[r][c]);
            int lp  = (COL_W - len) / 2; if (lp < 0) lp = 0;
            int rp  = COL_W - len - lp;  if (rp < 0) rp = 0;
            char trunc[MAX_CELL];
            if (len > COL_W - 2) {
                strncpy(trunc, data[r][c], COL_W - 3);
                trunc[COL_W - 3] = '.'; trunc[COL_W - 2] = '.'; trunc[COL_W - 1] = '\0';
                lp = 0; rp = 1;
            } else {
                strncpy(trunc, data[r][c], sizeof(trunc) - 1);
                trunc[sizeof(trunc) - 1] = '\0';
            }
            printf("%s\033[30m%*s%s%*s" RESET VT, bg, lp, "", trunc, rp, "");
        }
        printf("\n");

        if (r < rows - 1) {
            printf(DIM CYAN);
            print_hline(cols, ML, CC, MR, pad);
            printf(RESET);
        }
    }

    printf(BOLD BRIGHT_CYAN);
    print_hline(cols, BL, BM, BR, pad);
    printf(RESET);
}

void excelSheet() {
    header("SPREADSHEET VIEWER");

    /* ── Dimensions ── */
    int cols, rows;
    do { cols = get_int("Number of columns (1 - 20)"); } while (cols < 1 || cols > MAX_COLS);
    do { rows = get_int("Number of data rows (1 - 100)"); } while (rows < 1 || rows > MAX_ROWS);

    /* ── Column headers ── */
    char headers[MAX_COLS][MAX_CELL];
    print_centered("Enter column headers:", BOLD BRIGHT_YELLOW);
    for (int i = 0; i < cols; i++) {
        char prompt[48]; snprintf(prompt, sizeof(prompt), "Header for column %d", i + 1);
        print_centered(prompt, BRIGHT_GREEN);
        printf(BRIGHT_GREEN "  > " RESET);
        fflush(stdout);
        fgets(headers[i], MAX_CELL, stdin);
        headers[i][strcspn(headers[i], "\n")] = 0;
        if (headers[i][0] == '\0') snprintf(headers[i], MAX_CELL, "Column%d", i + 1);
    }

    /* ── Data entry ── */
    char data[MAX_ROWS][MAX_COLS][MAX_CELL];
    print_centered("Enter row data:", BOLD BRIGHT_YELLOW);
    printf("\n");
    for (int r = 0; r < rows; r++) {
        char rowlabel[32]; snprintf(rowlabel, sizeof(rowlabel), "── Row %d ──", r + 1);
        print_centered(rowlabel, BRIGHT_MAGENTA);
        for (int c = 0; c < cols; c++) {
            char prompt[64]; snprintf(prompt, sizeof(prompt), "%s", headers[c]);
            print_centered(prompt, BRIGHT_GREEN);
            printf(BRIGHT_GREEN "  > " RESET);
            fflush(stdout);
            fgets(data[r][c], MAX_CELL, stdin);
            data[r][c][strcspn(data[r][c], "\n")] = 0;
        }
        printf("\n");
    }

    /* ── Display table ── */
    header("SPREADSHEET PREVIEW");
    draw_table(headers, data, cols, rows);
    printf("\n");
    print_centered("Done! Your table is displayed above.", BOLD BRIGHT_GREEN);
}

// ====================================================
//  MENTAL WELLBEING
// ====================================================
void mentalWellbeing() {
    header("MENTAL WELLBEING");
    char intro[80]; snprintf(intro, sizeof(intro), "Hey %s, how are you feeling today?", name);
    print_centered(intro, BRIGHT_CYAN); printf("\n");
    print_centered("a)  Great",       BRIGHT_GREEN);
    print_centered("b)  Okay",        BRIGHT_YELLOW);
    print_centered("c)  Not so good", BRIGHT_RED);
    line_centered();
    char c = get_char(""); printf("\n");
    char msg[128];
    switch (c) {
        case 'a': snprintf(msg,sizeof(msg),"That's wonderful! Keep shining, %s!",name); print_centered(msg, BOLD BRIGHT_GREEN); break;
        case 'b': snprintf(msg,sizeof(msg),"That's alright. Every day is a new chance, %s.",name); print_centered(msg, BOLD BRIGHT_YELLOW); break;
        case 'c': snprintf(msg,sizeof(msg),"Sending you strength, %s. It's okay to not be okay.",name); print_centered(msg, BOLD BRIGHT_MAGENTA);
                  print_centered("Better days are always coming.", BOLD BRIGHT_MAGENTA); break;
        default:  print_centered("I didn't catch that, but I hope you feel better soon!", BRIGHT_CYAN);
    }
}

// ====================================================
//  MAIN
// ====================================================
int main() {

#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    run_starfield_intro();

    header("INITIALIZING...");
    print_centered("Hello! I am your Student Productivity Assistant (JARVIS).", BRIGHT_CYAN);
    print_centered("May I know your name?", BRIGHT_CYAN);
    printf(BRIGHT_GREEN "  > " RESET);
    fflush(stdout);
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    header("WELCOME");
    char welcome[96]; snprintf(welcome, sizeof(welcome), "Hello, %s! I hope you're having an amazing day.", name);
    print_centered(welcome, BOLD BRIGHT_YELLOW);
    print_centered("How may I assist you?", BRIGHT_CYAN);

    while (1) {
        header("MAIN MENU");
        print_centered("1.  Math Tools",                BRIGHT_CYAN);
        print_centered("2.  Game Room",                 BRIGHT_CYAN);
        print_centered("3.  Spreadsheet Viewer",        BRIGHT_CYAN);
        print_centered("4.  Mental Wellbeing Check-in", BRIGHT_CYAN);
        print_centered("5.  Exit",                      BRIGHT_RED);
        line_centered();

        switch (get_int("Enter choice")) {
            case 1: mathMenu();        break;
            case 2: gameMenu();        break;
            case 3: excelSheet();      break;
            case 4: mentalWellbeing(); break;
            case 5:
                header("SHUTTING DOWN");
                char bye[64]; snprintf(bye, sizeof(bye), "Goodbye, %s! Take care.", name);
                print_centered(bye, BOLD BRIGHT_YELLOW);
                printf("\n");
                return 0;
            default:
                print_centered("Invalid choice. Please try again.", BRIGHT_RED);
        }
    }
}