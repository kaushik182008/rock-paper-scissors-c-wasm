/*
 * Rock Paper Scissors - C Implementation for WebAssembly
 * Converted from Lovable prototype: aa4287c0-06c6-402a-820f-6f97d4113035
 * Based on ChatGPT discussion: "Write Lovable Prompt"
 *
 * This implementation retains the same user interface concepts
 * while the game logic runs in pure C compiled to WebAssembly.
 */

/* -- Includes -- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* -- Constants -- */
#define MAX_HISTORY 10
#define MAX_NAME 100
#define ROCK 'R'
#define PAPER 'P'
#define SCISSORS 'S'
#define QUIT 'Q'

/* -- Type Definitions -- */

/* Move structure - stores player and computer choices */
typedef struct {
    char player;
    char computer;
    char result; /* 'P' player win, 'C' computer win, 'D' draw */
} Move;

/* Game state structure - maintains all game data */
typedef struct {
    char player_name[MAX_NAME];
    int player_wins;
    int computer_wins;
    int draws;
    int total_games;
    Move history[MAX_HISTORY];
    int history_count;
} GameState;

/* -- Function Prototypes -- */
void init_game(GameState *state, const char *name);
void play_round(GameState *state);
char get_computer_choice(void);
void determine_result(char player, char computer, char *result);
void display_move(char choice);
void display_game_stats(const GameState *state);
void save_game(const GameState *state, const char *filename);
void load_game(GameState *state, const char *filename);
void reset_history(GameState *state);
void clear_input_buffer(void);

/* -- Main Entry Point -- */
int main(void) {
    GameState state;
    char input;

    /* Initialize game with player name */
    printf("=== Rock Paper Scissors - C Edition ===\n");
    printf("Enter your name: ");
    if (fgets(state.player_name, MAX_NAME, stdin) != NULL) {
        state.player_name[strcspn(state.player_name, "\n")] = '\0';
    }

    /* Load saved game if exists */
    printf("Loading saved game...\n");
    load_game(&state, "rps_save.dat");

    /* Main game loop */
    while (1) {
        /* Display menu */
        printf("\n=== Menu ===\n");
        printf("1. Play Round\n");
        printf("2. View Statistics\n");
        printf("3. View History\n");
        printf("4. Reset Game\n");
        printf("5. Quit (save and exit)\n");
        printf("Choose option: ");

        input = getchar();
        clear_input_buffer();
        input = toupper(input);

        switch (input) {
            case '1':
                play_round(&state);
                break;
            case '2':
                display_game_stats(&state);
                break;
            case '3':
                printf("\n=== Game History ===\n");
                for (int i = 0; i < state.history_count; i++) {
                    printf("Game %d: You %c vs Computer %c - %s\n",
                           i + 1,
                           state.history[i].player,
                           state.history[i].computer,
                           state.history[i].result == 'P' ? "You Win" :
                           state.history[i].result == 'C' ? "Computer Wins" : "Draw");
                }
                printf("\nPress Enter to continue...");
                getchar();
                break;
            case '4':
                reset_history(&state);
                printf("Game reset.\n");
                break;
            case '5':
                save_game(&state, "rps_save.dat");
                printf("Game saved. Goodbye, %s!\n", state.player_name);
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}

/* -- Function Implementations -- */

/* Clear input buffer */
void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Get random computer choice */
char get_computer_choice(void) {
    srand((unsigned int)time(NULL));
    int choice = rand() % 3;
    return (char)('R' + choice);
}

/* Determine game result */
void determine_result(char player, char computer, char *result) {
    if (player == computer) {
        *result = 'D'; /* Draw */
    } else if (
        (player == ROCK && computer == SCISSORS) ||
        (player == PAPER && computer == ROCK) ||
        (player == SCISSORS && computer == PAPER)
    ) {
        *result = 'P'; /* Player wins */
    } else {
        *result = 'C'; /* Computer wins */
    }
}

/* Display choice as text */
void display_move(char choice) {
    switch (choice) {
        case ROCK: printf("Rock\n"); break;
        case PAPER: printf("Paper\n"); break;
        case SCISSORS: printf("Scissors\n"); break;
        default: printf("Unknown\n"); break;
    }
}

/* Display game statistics */
void display_game_stats(const GameState *state) {
    printf("\n=== Statistics ===\n");
    printf("Player: %s\n", state->player_name);
    printf("Total Games: %d\n", state->total_games);
    printf("Wins: %d\n", state->player_wins);
    printf("Losses: %d\n", state->computer_wins);
    printf("Draws: %d\n", state->draws);
    if (state->total_games > 0) {
        float win_rate = (float)state->player_wins / state->total_games * 100;
        printf("Win Rate: %.1f%%\n", win_rate);
    }
    printf("================\n");
}

/* Save game state to file */
void save_game(const GameState *state, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not save game file.\n");
        return;
    }

    fprintf(file, "Rock Paper Scissors Save File\n");
    fprintf(file, "player_name: %s\n", state->player_name);
    fprintf(file, "total_games: %d\n", state->total_games);
    fprintf(file, "player_wins: %d\n", state->player_wins);
    fprintf(file, "computer_wins: %d\n", state->computer_wins);
    fprintf(file, "draws: %d\n", state->draws);
    fprintf(file, "history_count: %d\n", state->history_count);

    /* Save history */
    for (int i = 0; i < state->history_count; i++) {
        fprintf(file, "player_move: %c\n", state->history[i].player);
        fprintf(file, "computer_move: %c\n", state->history[i].computer);
        fprintf(file, "result: %c\n", state->history[i].result);
    }

    fclose(file);
    printf("Game saved to %s\n", filename);
}

/* Load game state from file */
void load_game(GameState *state, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        /* No saved game, initialize fresh */
        printf("(No saved game - starting new game)\n");
        init_game(state, "");
        return;
    }

    char line[100];
    while (fgets(line, sizeof(line), file) != NULL) {
        if (strncmp(line, "player_name:", 12) == 0) {
            strncpy(state->player_name, line + 12, MAX_NAME - 1);
            state->player_name[MAX_NAME - 1] = '\0';
        } else if (strncmp(line, "total_games:", 12) == 0) {
            state->total_games = atoi(line + 12);
        } else if (strncmp(line, "player_wins:", 12) == 0) {
            state->player_wins = atoi(line + 12);
        } else if (strncmp(line, "computer_wins:", 14) == 0) {
            state->computer_wins = atoi(line + 14);
        } else if (strncmp(line, "draws:", 6) == 0) {
            state->draws = atoi(line + 6);
        } else if (strncmp(line, "history_count:", 14) == 0) {
            state->history_count = atoi(line + 14);
        }
    }

    /* Read history moves */
    for (int i = 0; i < state->history_count && i < MAX_HISTORY; i++) {
        if (fgets(line, sizeof(line), file) != NULL) {
            if (strncmp(line, "player_move:", 12) == 0) {
                state->history[i].player = line[12];
            } else if (strncmp(line, "computer_move:", 14) == 0) {
                state->history[i].computer = line[14];
            } else if (strncmp(line, "result:", 7) == 0) {
                state->history[i].result = line[7];
            }
        }
    }

    fclose(file);
    printf("Game loaded from %s\n", filename);
}

/* Reset game history */
void reset_history(GameState *state) {
    state->player_wins = 0;
    state->computer_wins = 0;
    state->draws = 0;
    state->total_games = 0;
    state->history_count = 0;
    printf("Game history reset.\n");
}

/* Play a single round */
void play_round(GameState *state) {
    char player_choice;
    char computer_choice;
    char result;

    /* Get player choice */
    printf("\n=== Play Round ===\n");
    printf("Choose:\n");
    printf("R - Rock\n");
    printf("P - Paper\n");
    printf("S - Scissors\n");
    printf("Q - Quit to Menu\n");
    printf("Your choice: ");

    player_choice = getchar();
    clear_input_buffer();
    player_choice = toupper(player_choice);

    if (player_choice == QUIT) {
        printf("Returning to menu.\n");
        return;
    }

    if (player_choice != ROCK && player_choice != PAPER && player_choice != SCISSORS) {
        printf("Invalid choice! Please enter R, P, S, or Q.\n");
        return;
    }

    /* Get computer choice */
    computer_choice = get_computer_choice();

    /* Determine result */
    determine_result(player_choice, computer_choice, &result);

    /* Update game state */
    state->total_games++;

    switch (result) {
        case 'P':
            state->player_wins++;
            break;
        case 'C':
            state->computer_wins++;
            break;
        case 'D':
            state->draws++;
            break;
    }

    /* Add to history (maintain MAX_HISTORY) */
    if (state->history_count < MAX_HISTORY) {
        state->history[state->history_count].player = player_choice;
        state->history[state->history_count].computer = computer_choice;
        state->history[state->history_count].result = result;
        state->history_count++;
    } else {
        /* Shift history and add new at end */
        for (int i = 0; i < MAX_HISTORY - 1; i++) {
            state->history[i] = state->history[i + 1];
        }
        state->history[MAX_HISTORY - 1].player = player_choice;
        state->history[MAX_HISTORY - 1].computer = computer_choice;
        state->history[MAX_HISTORY - 1].result = result;
    }

    /* Display round result */
    printf("\n=== Result ===\n");
    printf("You chose: ");
    display_move(player_choice);
    printf("Computer chose: ");
    display_move(computer_choice);
    if (result == 'P') printf("You Win!\n");
    else if (result == 'C') printf("Computer Wins!\n");
    else printf("It's a Draw!\n");

    printf("\nScore -\n");
    printf("You: %d | Computer: %d | Draws: %d\n",
           state->player_wins, state->computer_wins, state->draws);
}
