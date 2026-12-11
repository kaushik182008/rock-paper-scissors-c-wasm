/*
 * ============================================================
 *  Project No. 12 : ROCK PAPER SCISSORS GAME
 *  Subject        : C Programming
 *
 *  Problem Statement:
 *  Create a game that allows a user to play Rock Paper Scissors
 *  against the computer and maintains the scores.
 *
 *  Team Members (4):
 *    1. ____________________   Roll No: __________
 *    2. ____________________   Roll No: __________
 *    3. ____________________   Roll No: __________
 *    4. ____________________   Roll No: __________
 *
 *  How to compile :  gcc rps_game.c -o rps_game
 *  How to run     :  ./rps_game        (Windows: rps_game.exe)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ---------- Constants ---------- */
#define RECORD_FILE  "rps_records.txt"  /* file where every round is saved */
#define NAME_LENGTH  30                 /* maximum length of player name   */
#define MAX_SESSION  100                /* rounds remembered in one run    */
#define LINE_LENGTH  100                /* size of the keyboard input line */

/* Values returned by determineWinner() */
#define DRAW          0
#define PLAYER_WINS   1
#define COMPUTER_WINS 2

/* ---------- Structures ---------- */

/* Keeps the live score of the current game session */
struct Score {
    int playerWins;
    int computerWins;
    int draws;
    int roundsPlayed;
};

/* One line of the game history (one round) */
struct GameRecord {
    int  roundNo;
    char playerName[NAME_LENGTH];
    char playerChoice[10];
    char computerChoice[10];
    char winner[10];            /* "Player", "Computer" or "Draw" */
};

/* ---------- Global array of strings ---------- */
/* Index 0 = Rock, 1 = Paper, 2 = Scissors (choice number - 1) */
const char CHOICE_NAMES[3][10] = { "Rock", "Paper", "Scissors" };

/* ---------- Function prototypes ---------- */
void displayMenu(void);
int  readNumber(void);
void getPlayerName(char name[]);
int  getPlayerChoice(void);
int  generateComputerChoice(void);
int  determineWinner(int playerChoice, int computerChoice);
void displayScore(struct Score score);
int  saveGameRecord(struct GameRecord record);
int  countSavedRecords(void);
void viewGameHistory(void);
void showInstructions(void);
int  askPlayAgain(void);
void playGame(struct Score *score, const char playerName[],
              struct GameRecord session[], int *sessionCount);
void showSessionSummary(struct GameRecord session[], int sessionCount,
                        struct Score score);

/* ============================================================
 *  main() : program starts here
 * ============================================================ */
int main(void)
{
    struct Score score = { 0, 0, 0, 0 };        /* all scores start at 0 */
    struct GameRecord session[MAX_SESSION];     /* rounds of this run    */
    int  sessionCount = 0;
    char playerName[NAME_LENGTH];
    int  option;
    int  running = 1;

    srand((unsigned int) time(NULL));   /* different random numbers each run */

    printf("==============================================\n");
    printf("        ROCK  PAPER  SCISSORS  GAME\n");
    printf("==============================================\n");

    getPlayerName(playerName);
    printf("Welcome, %s! Let us play against the computer.\n", playerName);

    while (running == 1) {
        displayMenu();
        option = readNumber();

        switch (option) {
        case 1:
            playGame(&score, playerName, session, &sessionCount);
            break;
        case 2:
            displayScore(score);
            break;
        case 3:
            viewGameHistory();
            break;
        case 4:
            score.playerWins   = 0;
            score.computerWins = 0;
            score.draws        = 0;
            score.roundsPlayed = 0;
            printf("\nScores have been reset to zero. A new game starts now.\n");
            break;
        case 5:
            showInstructions();
            break;
        case 6:
        case -2:                        /* -2 means the input has ended */
            running = 0;
            break;
        default:
            printf("\nInvalid option! Please enter a number from 1 to 6.\n");
        }
    }

    showSessionSummary(session, sessionCount, score);
    printf("\nThank you for playing, %s. Goodbye!\n", playerName);
    return 0;
}

/* ------------------------------------------------------------
 *  displayMenu() : prints the main menu
 * ------------------------------------------------------------ */
void displayMenu(void)
{
    printf("\n---------------- MAIN MENU ----------------\n");
    printf(" 1. Play Game\n");
    printf(" 2. View Score\n");
    printf(" 3. View Game History\n");
    printf(" 4. Restart (Reset Score)\n");
    printf(" 5. How to Play\n");
    printf(" 6. Exit\n");
    printf("-------------------------------------------\n");
    printf("Enter your option (1-6): ");
}

/* ------------------------------------------------------------
 *  readNumber() : reads one whole line and converts it to a number.
 *  Returns the number typed by the user,
 *          -1 if the input is not a valid whole number,
 *          -2 if there is no more input (end of file).
 *  Reading the whole line means wrong input such as "abc" or
 *  "2x" can never crash the program or cause an endless loop.
 * ------------------------------------------------------------ */
int readNumber(void)
{
    char line[LINE_LENGTH];
    int  number;
    char extra;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -2;
    }

    /* If the line was longer than the buffer, throw the rest away */
    if (strchr(line, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* skip */
        }
    }

    /* Exactly one number and nothing else must be present */
    if (sscanf(line, "%d %c", &number, &extra) != 1) {
        return -1;
    }
    if (number < 0) {
        return -1;
    }
    return number;
}

/* ------------------------------------------------------------
 *  getPlayerName() : reads the player's name as a string.
 *  Spaces are changed to '_' so the name is stored as one word
 *  in the record file. An empty name becomes "Player".
 * ------------------------------------------------------------ */
void getPlayerName(char name[])
{
    int i;
    int length;
    int letters;

    printf("Enter your name: ");
    if (fgets(name, NAME_LENGTH, stdin) == NULL) {
        strcpy(name, "Player");
        return;
    }

    length = (int) strlen(name);
    if (length > 0 && name[length - 1] == '\n') {
        name[length - 1] = '\0';        /* remove the Enter key */
        length--;
    } else {
        int ch;                         /* name was too long: skip the rest */
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* skip */
        }
    }

    letters = 0;                        /* characters that are not spaces */
    for (i = 0; i < length; i++) {
        if (name[i] == ' ' || name[i] == '\t') {
            name[i] = '_';
        } else {
            letters++;
        }
    }

    if (letters == 0) {
        strcpy(name, "Player");
        printf("No name entered, so you will be called \"Player\".\n");
    }
}

/* ------------------------------------------------------------
 *  getPlayerChoice() : asks the player for Rock, Paper or Scissors
 *  and repeats until a valid choice (1, 2 or 3) is entered.
 *  Returns 1, 2 or 3 (or 0 if the input has ended).
 * ------------------------------------------------------------ */
int getPlayerChoice(void)
{
    int choice;

    while (1) {
        printf("\nChoose your move:\n");
        printf(" 1. Rock\n");
        printf(" 2. Paper\n");
        printf(" 3. Scissors\n");
        printf("Enter your choice (1-3): ");

        choice = readNumber();

        if (choice >= 1 && choice <= 3) {
            return choice;
        } else if (choice == -2) {
            return 0;
        } else {
            printf("Invalid choice! Please enter only 1, 2 or 3.\n");
        }
    }
}

/* ------------------------------------------------------------
 *  generateComputerChoice() : returns a random number 1, 2 or 3
 * ------------------------------------------------------------ */
int generateComputerChoice(void)
{
    return (rand() % 3) + 1;
}

/* ------------------------------------------------------------
 *  determineWinner() : compares the two choices.
 *  1 = Rock, 2 = Paper, 3 = Scissors
 *  Rules: Rock beats Scissors, Paper beats Rock, Scissors beats Paper.
 * ------------------------------------------------------------ */
int determineWinner(int playerChoice, int computerChoice)
{
    if (playerChoice == computerChoice) {
        return DRAW;
    } else if ((playerChoice == 1 && computerChoice == 3) ||
               (playerChoice == 2 && computerChoice == 1) ||
               (playerChoice == 3 && computerChoice == 2)) {
        return PLAYER_WINS;
    } else {
        return COMPUTER_WINS;
    }
}

/* ------------------------------------------------------------
 *  displayScore() : prints the current score board
 * ------------------------------------------------------------ */
void displayScore(struct Score score)
{
    printf("\n*********** SCORE BOARD ***********\n");
    printf(" Rounds played : %d\n", score.roundsPlayed);
    printf(" Player wins   : %d\n", score.playerWins);
    printf(" Computer wins : %d\n", score.computerWins);
    printf(" Draws         : %d\n", score.draws);
    printf("***********************************\n");
}

/* ------------------------------------------------------------
 *  saveGameRecord() : adds one round to the end of the record file.
 *  Returns 1 if saved, 0 if the file could not be opened.
 * ------------------------------------------------------------ */
int saveGameRecord(struct GameRecord record)
{
    FILE *fp;

    fp = fopen(RECORD_FILE, "a");       /* "a" = append at the end */
    if (fp == NULL) {
        printf("Error: could not open %s to save the record.\n", RECORD_FILE);
        return 0;
    }

    fprintf(fp, "%d %s %s %s %s\n",
            record.roundNo, record.playerName, record.playerChoice,
            record.computerChoice, record.winner);
    fclose(fp);
    return 1;
}

/* ------------------------------------------------------------
 *  countSavedRecords() : counts the rounds already saved in the
 *  file, so that new rounds continue the numbering.
 * ------------------------------------------------------------ */
int countSavedRecords(void)
{
    FILE *fp;
    struct GameRecord record;
    int count = 0;

    fp = fopen(RECORD_FILE, "r");
    if (fp == NULL) {
        return 0;                       /* no file yet = no records */
    }

    while (fscanf(fp, "%d %29s %9s %9s %9s",
                  &record.roundNo, record.playerName, record.playerChoice,
                  record.computerChoice, record.winner) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}

/* ------------------------------------------------------------
 *  viewGameHistory() : reads all saved rounds from the file
 *  and prints them as a table.
 * ------------------------------------------------------------ */
void viewGameHistory(void)
{
    FILE *fp;
    struct GameRecord record;
    int count = 0;

    fp = fopen(RECORD_FILE, "r");       /* "r" = read */
    if (fp == NULL) {
        printf("\nNo saved game records found yet. Play a round first!\n");
        return;
    }

    printf("\n======================= GAME HISTORY =======================\n");
    printf("%-6s %-15s %-10s %-10s %-10s\n",
           "Round", "Player", "You", "Computer", "Winner");
    printf("------------------------------------------------------------\n");

    while (fscanf(fp, "%d %29s %9s %9s %9s",
                  &record.roundNo, record.playerName, record.playerChoice,
                  record.computerChoice, record.winner) == 5) {
        printf("%-6d %-15s %-10s %-10s %-10s\n",
               record.roundNo, record.playerName, record.playerChoice,
               record.computerChoice, record.winner);
        count++;
    }
    fclose(fp);

    printf("------------------------------------------------------------\n");
    if (count == 0) {
        printf("The record file is empty.\n");
    } else {
        printf("Total saved rounds: %d\n", count);
    }
}

/* ------------------------------------------------------------
 *  showInstructions() : explains the rules of the game
 * ------------------------------------------------------------ */
void showInstructions(void)
{
    printf("\n--------------- HOW TO PLAY ---------------\n");
    printf(" 1. You choose Rock, Paper or Scissors.\n");
    printf(" 2. The computer also chooses one at random.\n");
    printf(" 3. Rock beats Scissors.\n");
    printf(" 4. Paper beats Rock.\n");
    printf(" 5. Scissors beats Paper.\n");
    printf(" 6. Same choice = Draw.\n");
    printf(" 7. The winner of each round gets 1 point.\n");
    printf(" 8. Every round is saved in %s.\n", RECORD_FILE);
    printf("-------------------------------------------\n");
}

/* ------------------------------------------------------------
 *  askPlayAgain() : asks y/n and repeats until the answer is valid.
 *  Returns 1 for yes and 0 for no.
 * ------------------------------------------------------------ */
int askPlayAgain(void)
{
    char line[LINE_LENGTH];

    while (1) {
        printf("\nDo you want to play again? (y/n): ");

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }
        if (strchr(line, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* skip */
            }
        }

        if ((line[0] == 'y' || line[0] == 'Y') && line[1] == '\n') {
            return 1;
        } else if ((line[0] == 'n' || line[0] == 'N') && line[1] == '\n') {
            return 0;
        } else {
            printf("Invalid input! Please type y for yes or n for no.\n");
        }
    }
}

/* ------------------------------------------------------------
 *  playGame() : plays rounds again and again until the player
 *  says "n". Each round: get choices -> find winner -> update
 *  score -> show score -> save record.
 * ------------------------------------------------------------ */
void playGame(struct Score *score, const char playerName[],
              struct GameRecord session[], int *sessionCount)
{
    int playerChoice;
    int computerChoice;
    int result;
    int playAgain;
    struct GameRecord record;

    do {
        playerChoice = getPlayerChoice();
        if (playerChoice == 0) {
            return;                     /* input ended */
        }
        computerChoice = generateComputerChoice();

        printf("\nYou chose      : %s\n", CHOICE_NAMES[playerChoice - 1]);
        printf("Computer chose : %s\n", CHOICE_NAMES[computerChoice - 1]);

        result = determineWinner(playerChoice, computerChoice);

        /* Fill the record for this round */
        record.roundNo = countSavedRecords() + 1;
        strcpy(record.playerName, playerName);
        strcpy(record.playerChoice, CHOICE_NAMES[playerChoice - 1]);
        strcpy(record.computerChoice, CHOICE_NAMES[computerChoice - 1]);

        /* Announce the winner and update the scores */
        score->roundsPlayed++;
        if (result == PLAYER_WINS) {
            printf("Result         : YOU WIN this round! %s beats %s.\n",
                   CHOICE_NAMES[playerChoice - 1],
                   CHOICE_NAMES[computerChoice - 1]);
            score->playerWins++;
            strcpy(record.winner, "Player");
        } else if (result == COMPUTER_WINS) {
            printf("Result         : COMPUTER WINS this round! %s beats %s.\n",
                   CHOICE_NAMES[computerChoice - 1],
                   CHOICE_NAMES[playerChoice - 1]);
            score->computerWins++;
            strcpy(record.winner, "Computer");
        } else {
            printf("Result         : It is a DRAW! Both chose %s.\n",
                   CHOICE_NAMES[playerChoice - 1]);
            score->draws++;
            strcpy(record.winner, "Draw");
        }

        displayScore(*score);

        if (saveGameRecord(record) == 1) {
            printf("Round saved to %s.\n", RECORD_FILE);
        }

        /* Also remember the round in the array for the final summary */
        if (*sessionCount < MAX_SESSION) {
            session[*sessionCount] = record;
            (*sessionCount)++;
        }

        playAgain = askPlayAgain();
    } while (playAgain == 1);
}

/* ------------------------------------------------------------
 *  showSessionSummary() : shown on exit. Uses a for loop over
 *  the array of structures to list the rounds of this run.
 * ------------------------------------------------------------ */
void showSessionSummary(struct GameRecord session[], int sessionCount,
                        struct Score score)
{
    int i;

    printf("\n============== FINAL SUMMARY ==============\n");
    if (sessionCount == 0) {
        printf("No rounds were played in this session.\n");
    } else {
        for (i = 0; i < sessionCount; i++) {
            printf(" %2d) %-9s vs %-9s -> %s\n", i + 1,
                   session[i].playerChoice, session[i].computerChoice,
                   session[i].winner);
        }
    }
    displayScore(score);

    if (score.playerWins > score.computerWins) {
        printf("Overall winner: YOU!\n");
    } else if (score.computerWins > score.playerWins) {
        printf("Overall winner: COMPUTER.\n");
    } else {
        printf("Overall result: It is a tie.\n");
    }
}
