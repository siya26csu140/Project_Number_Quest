/*
 * ============================================================
 *  Project  : Number Quest - Guess the Secret Number
 *  Course   : FOCP-I (C Programming) Mini Project
 *  Team     : Quest Coders, Section D
 *  Members  : Siya Saini (26CSU140), Khushi Gaur (26CSU138),
 *             Alba Ahuja (26CSU164)
 *  File     : Number_Quest.c
 *
 *  Description:
 *  A console game in which the computer picks a secret number
 *  and the player tries to guess it within a limited number of
 *  attempts. After every wrong guess the program gives a
 *  "too high" or "too low" hint.
 *
 *  Compile : gcc -Wall Number_Quest.c -o number_quest
 *  Run     : ./number_quest        (Windows: number_quest.exe)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>   /* rand(), srand(), exit() */
#include <string.h>   /* strchr() */
#include <time.h>     /* time() - used to seed the random generator */

/* ---------- Difficulty settings (constants) ---------- */
#define EASY_MAX        50    /* Easy   : number between 1 and 50  */
#define EASY_ATTEMPTS   10    /*          10 attempts              */
#define EASY_BASE       50    /*          base points              */

#define MEDIUM_MAX      100   /* Medium : number between 1 and 100 */
#define MEDIUM_ATTEMPTS 7     /*          7 attempts               */
#define MEDIUM_BASE     100   /*          base points              */

#define HARD_MAX        500   /* Hard   : number between 1 and 500 */
#define HARD_ATTEMPTS   8     /*          8 attempts               */
#define HARD_BASE       150   /*          base points              */

#define BONUS_PER_ATTEMPT 10  /* extra points for each unused attempt */

/* ---------- Session score (kept until the program exits) ---------- */
int rounds_played = 0;   /* total rounds finished in this session  */
int rounds_won    = 0;   /* rounds in which the secret was found   */
int total_score   = 0;   /* sum of the scores of all rounds        */
int best_score    = 0;   /* highest score earned in one round      */

/* ---------- Function prototypes ---------- */
void print_title(void);
void print_menu(void);
void print_instructions(void);
void print_session_score(void);
int  read_integer(int *number);
int  choose_difficulty(void);
const char *get_level_name(int level);
void set_level(int level, int *max_number, int *max_attempts);
int  calculate_score(int level, int attempts_left);
void play_round(int level);

/* ============================================================
 *  main : shows the menu repeatedly until the user chooses Exit
 * ============================================================ */
int main(void)
{
    int choice;
    int running = 1;

    /* Seed the random number generator once, using the clock,
       so that every run of the program gives different numbers. */
    srand((unsigned int) time(NULL));

    print_title();

    while (running == 1)
    {
        print_menu();
        printf("Enter your choice (1-4): ");

        /* read_integer() returns 1 for a valid number, 0 for invalid
           text and -1 if the input has ended */
        int status = read_integer(&choice);

        if (status == -1)
        {
            printf("\nInput ended. Exiting the game.\n");
            break;
        }
        if (status == 0)
        {
            printf("\n[!] Invalid input. Please enter a number from 1 to 4.\n");
            continue;
        }

        /* switch-case handles the menu choice */
        switch (choice)
        {
            case 1:
            {
                int level = choose_difficulty();
                if (level != 0)          /* 0 means "go back" */
                {
                    play_round(level);
                }
                break;
            }
            case 2:
                print_instructions();
                break;
            case 3:
                print_session_score();
                break;
            case 4:
                printf("\nFinal session summary:\n");
                print_session_score();
                printf("Thanks for playing Number Quest. Goodbye!\n\n");
                running = 0;
                break;
            default:
                printf("\n[!] Invalid choice. Please select 1, 2, 3 or 4.\n");
        }
    }

    return 0;
}

/* Prints the game title banner */
void print_title(void)
{
    printf("\n");
    printf("+==========================================================+\n");
    printf("|                                                          |\n");
    printf("|                N U M B E R     Q U E S T                 |\n");
    printf("|                                                          |\n");
    printf("|                 Guess the Secret Number!                 |\n");
    printf("|                                                          |\n");
    printf("|        FOCP-I Mini Project  |  Team Quest Coders         |\n");
    printf("+==========================================================+\n");
}

/* Prints the main menu */
void print_menu(void)
{
    printf("\n------------------ MAIN MENU ------------------\n");
    printf("  1. Play Game\n");
    printf("  2. Instructions\n");
    printf("  3. View Session Score\n");
    printf("  4. Exit\n");
    printf("-----------------------------------------------\n");
}

/* Prints how to play, the difficulty levels and the scoring rule */
void print_instructions(void)
{
    printf("\n=============== HOW TO PLAY ===============\n");
    printf("1. The computer thinks of a secret number.\n");
    printf("2. Choose a difficulty level and start guessing.\n");
    printf("3. After each wrong guess you get a hint:\n");
    printf("   'Too HIGH' -> the secret number is smaller.\n");
    printf("   'Too LOW'  -> the secret number is bigger.\n");
    printf("4. Find the number before your attempts run out!\n");
    printf("\nDifficulty levels:\n");
    printf("  Easy   : number from 1 to %d,  %d attempts\n", EASY_MAX, EASY_ATTEMPTS);
    printf("  Medium : number from 1 to %d, %d attempts\n", MEDIUM_MAX, MEDIUM_ATTEMPTS);
    printf("  Hard   : number from 1 to %d, %d attempts\n", HARD_MAX, HARD_ATTEMPTS);
    printf("\nScoring (only when you win):\n");
    printf("  Score = base points + %d x unused attempts\n", BONUS_PER_ATTEMPT);
    printf("  Base points: Easy = %d, Medium = %d, Hard = %d\n",
           EASY_BASE, MEDIUM_BASE, HARD_BASE);
    printf("\nNote: an invalid or out-of-range guess does NOT use up an attempt.\n");
    printf("===========================================\n");
}

/* Prints the score of the current session */
void print_session_score(void)
{
    printf("\n============ SESSION SCORE ============\n");
    printf("  Rounds played : %d\n", rounds_played);
    printf("  Rounds won    : %d\n", rounds_won);
    printf("  Rounds lost   : %d\n", rounds_played - rounds_won);
    printf("  Total score   : %d\n", total_score);
    printf("  Best score    : %d\n", best_score);
    printf("=======================================\n");
}

/*
 * read_integer : safely reads one whole line and converts it to int.
 * Returns  1 -> a valid integer was stored in *number
 *          0 -> the input was not a valid integer (letters, symbols,
 *               empty line, "12abc", "3.5" ...)
 *         -1 -> no more input available (end of input)
 * Using fgets + sscanf avoids the infinite-loop problem that happens
 * when scanf("%d") is given letters.
 */
int read_integer(int *number)
{
    char line[100];
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL)
    {
        return -1;
    }

    /* If the line was too long to fit, throw away the rest of it */
    if (strchr(line, '\n') == NULL)
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* keep discarding characters */
        }
    }

    /* "%d %c" -> after the number, a second item (a character) must
       NOT be present. If it is, the input was something like "12abc". */
    if (sscanf(line, "%d %c", number, &extra) == 1)
    {
        return 1;
    }
    return 0;
}

/*
 * choose_difficulty : asks the player for a level.
 * Returns 1 (Easy), 2 (Medium), 3 (Hard) or 0 (back to main menu).
 */
int choose_difficulty(void)
{
    int choice;
    int status;

    while (1)
    {
        printf("\n------------ SELECT DIFFICULTY ------------\n");
        printf("  1. Easy   (1-%d,  %d attempts)\n", EASY_MAX, EASY_ATTEMPTS);
        printf("  2. Medium (1-%d, %d attempts)\n", MEDIUM_MAX, MEDIUM_ATTEMPTS);
        printf("  3. Hard   (1-%d, %d attempts)\n", HARD_MAX, HARD_ATTEMPTS);
        printf("  4. Back to Main Menu\n");
        printf("-------------------------------------------\n");
        printf("Choose a level (1-4): ");

        status = read_integer(&choice);

        if (status == -1)
        {
            printf("\nInput ended. Exiting the game.\n");
            exit(0);
        }
        if (status == 0)
        {
            printf("\n[!] Invalid input. Please enter a number from 1 to 4.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
            case 2:
            case 3:
                return choice;
            case 4:
                return 0;
            default:
                printf("\n[!] Invalid choice. Please select 1, 2, 3 or 4.\n");
        }
    }
}

/* Returns the name of a level as text (used in messages) */
const char *get_level_name(int level)
{
    switch (level)
    {
        case 1:  return "Easy";
        case 2:  return "Medium";
        default: return "Hard";
    }
}

/*
 * set_level : stores the number range and the number of attempts of
 * the chosen level in the variables whose addresses are passed in.
 */
void set_level(int level, int *max_number, int *max_attempts)
{
    switch (level)
    {
        case 1:
            *max_number   = EASY_MAX;
            *max_attempts = EASY_ATTEMPTS;
            break;
        case 2:
            *max_number   = MEDIUM_MAX;
            *max_attempts = MEDIUM_ATTEMPTS;
            break;
        default:
            *max_number   = HARD_MAX;
            *max_attempts = HARD_ATTEMPTS;
    }
}

/*
 * calculate_score : score = base points of the level
 *                         + BONUS_PER_ATTEMPT x attempts still unused.
 */
int calculate_score(int level, int attempts_left)
{
    int base;

    switch (level)
    {
        case 1:  base = EASY_BASE;   break;
        case 2:  base = MEDIUM_BASE; break;
        default: base = HARD_BASE;
    }
    return base + (attempts_left * BONUS_PER_ATTEMPT);
}

/*
 * play_round : plays one complete round of the game at the given
 * difficulty level and updates the session score.
 */
void play_round(int level)
{
    int max_number, max_attempts;
    int secret, guess;
    int attempts_used = 0;
    int won = 0;
    int status;
    int score;

    set_level(level, &max_number, &max_attempts);

    /* Random secret number between 1 and max_number */
    secret = (rand() % max_number) + 1;

    printf("\n*** %s level started! ***\n", get_level_name(level));
    printf("I am thinking of a number between 1 and %d.\n", max_number);
    printf("You have %d attempts. Good luck!\n", max_attempts);

    /* Keep asking until the player wins or runs out of attempts */
    while (attempts_used < max_attempts && won == 0)
    {
        printf("\nAttempt %d of %d | Attempts left: %d\n",
               attempts_used + 1, max_attempts, max_attempts - attempts_used);
        printf("Enter your guess (1-%d): ", max_number);

        status = read_integer(&guess);

        if (status == -1)
        {
            printf("\nInput ended. Exiting the game.\n");
            exit(0);
        }
        if (status == 0)
        {
            printf("[!] Invalid input! Enter a whole number only. "
                   "Attempt not counted.\n");
            continue;
        }
        if (guess < 1 || guess > max_number)
        {
            printf("[!] Out of range! The number must be between 1 and %d. "
                   "Attempt not counted.\n", max_number);
            continue;
        }

        /* A valid guess: count it */
        attempts_used++;

        if (guess == secret)
        {
            won = 1;
        }
        else if (guess > secret)
        {
            printf("Hint: Too HIGH! Try a smaller number.\n");
        }
        else
        {
            printf("Hint: Too LOW! Try a bigger number.\n");
        }
    }

    /* ---- Round result ---- */
    rounds_played++;
    printf("\n===========================================\n");

    if (won == 1)
    {
        score = calculate_score(level, max_attempts - attempts_used);
        rounds_won++;
        total_score += score;
        if (score > best_score)
        {
            best_score = score;
        }

        printf("  CONGRATULATIONS! YOU WON!\n");
        printf("  The secret number was %d.\n", secret);
        printf("  Level          : %s\n", get_level_name(level));
        printf("  Attempts used  : %d of %d\n", attempts_used, max_attempts);
        printf("  Score earned   : %d\n", score);
        printf("  Session total  : %d\n", total_score);
    }
    else
    {
        printf("  GAME OVER! You ran out of attempts.\n");
        printf("  The secret number was %d.\n", secret);
        printf("  Level          : %s\n", get_level_name(level));
        printf("  Score earned   : 0\n");
        printf("  Session total  : %d\n", total_score);
    }
    printf("===========================================\n");
    printf("Returning to the main menu...\n");
}
