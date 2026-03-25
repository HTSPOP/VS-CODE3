// This program is a mini games hub with multiple games: Quiz, Rock Paper Scissors, Number Guess
#include <stdio.h> // Include standard input/output library for printf, scanf, etc.
#include <stdlib.h> // Include standard library for system, rand, etc.
#include <string.h> // Include string library for strcpy, strcmp, etc.
#include <time.h> // Include time library for time functions
#include <conio.h> // Include conio for getch, kbhit (Windows specific)
#include <ctype.h> // Include ctype for toupper, etc.

// -------- COLORS -------- // Define color macros for console output
#define RED "\033[1;31m" // Red color code
#define GREEN "\033[1;32m" // Green color code
#define YELLOW "\033[1;33m" // Yellow color code
#define CYAN "\033[1;36m" // Cyan color code
#define RESET "\033[0m" // Reset color code

// -------- STRUCT -------- // Define structures
#define MAX_Q 50 // Maximum number of questions

struct Question // Structure to hold a question
{
    char ques[200]; // Question text
    char opt[4][100]; // Four options
    char correct; // Correct option letter
};

struct Question q[MAX_Q]; // Array of questions
int totalQ = 0; // Total questions loaded

// -------- GLOBAL -------- // Global variables
int score1 = 0, score2 = 0; // Scores, but not used globally?

// -------- CLEAR -------- // Function to clear screen
void clearScreen() // Define clearScreen function
{
#ifdef _WIN32 // If Windows
    system("cls"); // Clear screen with cls
#else // Else
    system("clear"); // Clear screen with clear
#endif // End if
}

// -------- TITLE -------- // Function to print title
void title(char text[]) // Define title function
{
    printf(CYAN "\n==============================\n" RESET); // Print top border in cyan
    printf(YELLOW "        %s\n" RESET, text); // Print title in yellow
    printf(CYAN "==============================\n" RESET); // Print bottom border in cyan
}

// -------- SAVE RESULT -------- // Function to save result to file
void saveResult(char game[], char winner[]) // Define saveResult function
{
    FILE *fp = fopen("scoreboard.txt", "a"); // Open scoreboard file in append mode
    if (fp != NULL) // If file opened successfully
    {
        fprintf(fp, "%s - Winner: %s\n", game, winner); // Write game and winner
        fclose(fp); // Close file
    }
}

// -------- RETURN TO MENU -------- // Function to return to menu or exit
void returnToMenu() // Define returnToMenu function
{
    clearScreen(); // Clear screen
    title("RETURN TO MENU"); // Print title
    printf("\n\n"); // Print new lines
    printf(CYAN "1. Return to Main Menu\n" RESET); // Print option 1
    printf(RED "2. Exit Game\n" RESET); // Print option 2
    printf("\nChoose: "); // Prompt for choice
    int ch = getch() - '0'; // Get choice as int
    if (ch == 2) // If choose exit
    {
        exit(0); // Exit program
    }
}

// -------- LOAD QUESTIONS -------- // Function to load questions from file
void loadQuestions() // Define loadQuestions function
{
    totalQ = 0; // Reset total questions
    FILE *fp = fopen("questions.txt", "r"); // Open questions file for reading
    if (fp == NULL) // If file not found
    {
        printf(RED "questions.txt not found!\n" RESET); // Print error
        getch(); // Wait for key
        exit(0); // Exit
    }
    while (fscanf(fp, " %199[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]| %c", // Read question format
                  q[totalQ].ques, // Question text
                  q[totalQ].opt[0], // Option A
                  q[totalQ].opt[1], // Option B
                  q[totalQ].opt[2], // Option C
                  q[totalQ].opt[3], // Option D
                  &q[totalQ].correct) == 6) // Correct answer
    {
        totalQ++; // Increment total
    }
    fclose(fp); // Close file
}

// -------- SHUFFLE OPTIONS -------- // Function to shuffle options
void shuffleOptions(struct Question *q) // Define shuffleOptions function
{
    for (int i = 3; i > 0; i--) // Loop from 3 to 1
    {
        int r = rand() % (i + 1); // Random index
        char temp[100]; // Temp string
        strcpy(temp, q->opt[i]); // Copy to temp
        strcpy(q->opt[i], q->opt[r]); // Swap
        strcpy(q->opt[r], temp); // Swap
        if (q->correct == 'A' + i) // If correct was i
            q->correct = 'A' + r; // Update to r
        else if (q->correct == 'A' + r) // If correct was r
            q->correct = 'A' + i; // Update to i
    }
}

// -------- QUIZ GAME -------- // Quiz game function
void quizGame() // Define quizGame function
{
    char name[50]; // Player name
    int score = 0; // Player score
    clearScreen(); // Clear screen
    title("QUIZ GAME"); // Print title
    printf("Enter your name: "); // Prompt name
    scanf(" %[^\n]", name); // Read name
    loadQuestions(); // Load questions
    if (totalQ < 5) // If less than 5 questions
    {
        printf(RED "Not enough questions!\n" RESET); // Print error
        getch(); // Wait
        return; // Return
    }
    int asked[MAX_Q] = {0}; // Array to track asked questions
    for (int i = 0; i < 5; i++) // Loop for 5 questions
    {
        int idx; // Question index
        // RANDOM UNIQUE QUESTION // Comment
        do // Do while
        {
            idx = rand() % totalQ; // Random index
        } while (asked[idx]); // Until not asked
        asked[idx] = 1; // Mark as asked
        shuffleOptions(&q[idx]); // Shuffle options
        clearScreen(); // Clear screen
        title("QUIZ GAME"); // Print title
        printf("\nQ%d: %s\n\n", i + 1, q[idx].ques); // Print question
        for (int j = 0; j < 4; j++) // Loop for options
        {
            printf("%c. %s\n", 'A' + j, q[idx].opt[j]); // Print option
        }
        printf("\nYou have 10 seconds!\n"); // Print timer
        time_t start = time(0); // Start time
        char ans = 'X'; // Default answer
        while (1) // Infinite loop
        {
            if (kbhit()) // If key pressed
            {
                ans = toupper(getch()); // Get answer
                break; // Break
            }
            if (time(0) - start >= 10) // If time up
            {
                ans = 'X'; // Set to X
                break; // Break
            }
        }
        // -------- CHECK ANSWER FINAL -------- // Comment
        if (ans == q[idx].correct) // If correct
        {
            printf(GREEN "\nCorrect!\n" RESET); // Print correct
            score++; // Increment score
        }
        else if (ans == 'X') // If time up
        {
            printf(RED "\nTime Up!\n" RESET); // Print time up
            printf(GREEN "Correct Answer: %c. %s\n" RESET, // Print correct answer
                   q[idx].correct,
                   q[idx].opt[q[idx].correct - 'A']);
        }
        else // Else wrong
        {
            printf(RED "\nWrong!\n" RESET); // Print wrong
            printf(GREEN "Correct Answer: %c. %s\n" RESET, // Print correct
                   q[idx].correct,
                   q[idx].opt[q[idx].correct - 'A']);
        }
        printf("\nPress any key to continue..."); // Prompt continue
        getch(); // Wait
    }
    // -------- FINAL RESULT -------- // Comment
    clearScreen(); // Clear
    title("FINAL RESULT"); // Title
    printf(YELLOW "%s Score: %d / 5\n" RESET, name, score); // Print score
    char result[100]; // Result string
    sprintf(result, "%s (%d/5)", name, score); // Format result
    saveResult("QuizGame", result); // Save result
    printf(GREEN "\nSaved to Scoreboard!\n" RESET); // Print saved
    returnToMenu(); // Return to menu
}

// -------- ROCK PAPER SCISSORS -------- // RPS game
void rockPaperScissors() // Define function
{
    // -------- VARIABLES -------- // Comment
    char p1[50], p2[50]; // Player names
    int mode, rounds, winTarget; // Game settings
    int c1, c2; // Choices
    int s1 = 0, s2 = 0; // Scores
    clearScreen(); // Clear
    title("ROCK PAPER SCISSORS"); // Title
    // -------- MODE SELECTION -------- // Comment
    printf(CYAN "1. Player vs Computer\n" RESET); // Option 1
    printf(CYAN "2. Player vs Player\n" RESET); // Option 2
    printf("\nChoose Mode: "); // Prompt
    mode = getch() - '0'; // Get mode
    // -------- PLAYER NAMES -------- // Comment
    printf("\nEnter Player 1 Name: "); // Prompt p1
    scanf("%s", p1); // Read p1
    if (mode == 2) // If pvp
    {
        printf("Enter Player 2 Name: "); // Prompt p2
        scanf("%s", p2); // Read p2
    }
    else // Else
    {
        strcpy(p2, "Computer"); // Set p2 to computer
    }
    // -------- FIXED FIRST PLAYER -------- // Comment
    char firstPlayer[50], secondPlayer[50]; // Temp names
    strcpy(firstPlayer, p1); // Copy p1
    strcpy(secondPlayer, p2); // Copy p2
    clearScreen(); // Clear
    title("FIRST PLAYER"); // Title
    printf(YELLOW "%s will play first!\n" RESET, firstPlayer); // Print first
    printf("\nPress any key to continue..."); // Prompt
    getch(); // Wait
    // -------- ROUND SELECTION -------- // Comment
    clearScreen(); // Clear
    title("SELECT ROUNDS"); // Title
    printf("1. Best of 3\n"); // Option 1
    printf("2. Best of 5\n"); // Option 2
    printf("\nChoose: "); // Prompt
    int choice = getch() - '0'; // Get choice
    // Decide rounds and win target // Comment
    if (choice == 1) // If 1
    {
        rounds = 3; // Set rounds
        winTarget = 2; // Win target
    }
    else // Else
    {
        rounds = 5; // Set rounds
        winTarget = 3; // Win target
    }
    // Choices array // Comment
    char *choices[] = {"", "Rock", "Paper", "Scissors"}; // Choices strings
    // -------- GAME LOOP -------- // Comment
    for (int round = 1; round <= rounds; round++) // Loop rounds
    {
        // Stop early if someone already wins // Comment
        if (s1 == winTarget || s2 == winTarget) // If win
            break; // Break
        clearScreen(); // Clear
        title("SCORE BOARD"); // Title
        printf("Round %d / %d\n\n", round, rounds); // Print round
        printf(RED "%s : %d\n" RESET, p1, s1); // Print score p1
        printf(GREEN "%s : %d\n" RESET, p2, s2); // Print score p2
        printf("\nPress any key to continue..."); // Prompt
        getch(); // Wait
        // -------- PLAYER 1 TURN -------- // Comment
        clearScreen(); // Clear
        printf(YELLOW "%s TURN\n" RESET, p1); // Print turn
        printf("1 = Rock  2 = Paper  3 = Scissors\n"); // Print options
        // Input validation loop // Comment
        do // Do
        {
            c1 = getch() - '0'; // Get choice
        } while (c1 < 1 || c1 > 3); // While invalid
        // -------- PLAYER 2 / COMPUTER TURN -------- // Comment
        if (mode == 1) // If vs computer
        {
            c2 = rand() % 3 + 1; // Random choice
        }
        else // Else
        {
            clearScreen(); // Clear
            printf(YELLOW "%s TURN\n" RESET, p2); // Print turn
            printf("1 = Rock  2 = Paper  3 = Scissors\n"); // Print options
            do // Do
            {
                c2 = getch() - '0'; // Get choice
            } while (c2 < 1 || c2 > 3); // While invalid
        }
        // -------- RESULT -------- // Comment
        clearScreen(); // Clear
        title("ROUND RESULT"); // Title
        printf("%s chose: %s\n", p1, choices[c1]); // Print p1 choice
        printf("%s chose: %s\n\n", p2, choices[c2]); // Print p2 choice
        // Compare results // Comment
        if (c1 == c2) // If draw
        {
            printf(YELLOW "Draw!\n" RESET); // Print draw
        }
        else if ((c1 == 1 && c2 == 3) || // If p1 wins
                 (c1 == 2 && c2 == 1) ||
                 (c1 == 3 && c2 == 2))
        {
            printf(GREEN "%s Wins this round!\n" RESET, p1); // Print p1 win
            s1++; // Increment s1
        }
        else // Else p2 wins
        {
            printf(GREEN "%s Wins this round!\n" RESET, p2); // Print p2 win
            s2++; // Increment s2
        }
        printf("\nPress any key to continue..."); // Prompt
        getch(); // Wait
    }
    // -------- FINAL RESULT -------- // Comment
    clearScreen(); // Clear
    title("FINAL RESULT"); // Title
    printf(RED "%s Score: %d\n" RESET, p1, s1); // Print s1
    printf(GREEN "%s Score: %d\n\n" RESET, p2, s2); // Print s2
    if (s1 > s2) // If p1 wins
    {
        printf(GREEN "%s Wins the Game!\n" RESET, p1); // Print win
        score1++; // Increment global? But not used
        saveResult("RPS", p1); // Save
    }
    else if (s2 > s1) // If p2 wins
    {
        printf(GREEN "%s Wins the Game!\n" RESET, p2); // Print win
        score2++; // Increment
        saveResult("RPS", p2); // Save
    }
    else // Else draw
    {
        printf(YELLOW "Game Draw!\n" RESET); // Print draw
        saveResult("RPS", "Draw"); // Save
    }
    returnToMenu(); // Return
}

// -------- NUMBER GUESS -------- // Number guess game
void numberGuess() // Define function
{
    int mode; // Game mode
    clearScreen(); // Clear
    title("NUMBER GUESS"); // Title
    // -------- MODE SELECTION -------- // Comment
    printf("1. Player vs Computer\n"); // Option 1
    printf("2. Player vs Player\n"); // Option 2
    printf("\nChoose Mode: "); // Prompt
    mode = getch() - '0'; // Get mode
    // ======================= // Comment
    // PLAYER vs COMPUTER // Comment
    // ======================= // Comment
    if (mode == 1) // If pvc
    {
        int num = rand() % 100 + 1; // Random number 1-100
        int g; // Guess
        int attempts = 7; // Max attempts
        int startTime = time(0); // Start time
        int timeLimit = 75; // Time limit
        while (attempts > 0) // While attempts left
        {
            clearScreen(); // Clear
            title("PVC - GUESS"); // Title
            // Calculate remaining time // Comment
            int remaining = timeLimit - (time(0) - startTime); // Remaining time
            // Time over // Comment
            if (remaining <= 0) // If time up
            {
                printf(RED "Time's Up!\n" RESET); // Print time up
                printf("Number was: %d\n", num); // Print number
                saveResult("NumberGuess", "Computer"); // Save computer win
                break; // Break
            }
            printf("Attempts Left: %d\n", attempts); // Print attempts
            printf("Time Left: %d sec\n\n", remaining); // Print time
            printf("Enter guess (1-100): "); // Prompt guess
            scanf("%d", &g); // Read guess
            // Input validation // Comment
            if (g < 1 || g > 100) // If invalid
            {
                printf(RED "Invalid input!\n" RESET); // Print invalid
            }
            else if (g == num) // If correct
            {
                printf(GREEN "\nCorrect Guess!\n" RESET); // Print correct
                score1++; // Increment
                saveResult("NumberGuess", "Player"); // Save player win
                break; // Break
            }
            else if (g < num) // If too low
            {
                printf(YELLOW "Try Higher!\n" RESET); // Print higher
            }
            else // Else too high
            {
                printf(YELLOW "Try Lower!\n" RESET); // Print lower
            }
            attempts--; // Decrement attempts
            // Out of attempts // Comment
            if (attempts == 0) // If no attempts
            {
                printf(RED "\nNo attempts left!\n" RESET); // Print no attempts
                printf("Number was: %d\n", num); // Print number
                saveResult("NumberGuess", "Computer"); // Save computer win
            }
            printf("\nPress any key to continue..."); // Prompt
            getch(); // Wait
        }
    }
    // ======================= // Comment
    // PLAYER vs PLAYER // Comment
    // ======================= // Comment
    else if (mode == 2) // If pvp
    {
        int num, g; // Number and guess
        clearScreen(); // Clear
        title("PVP SET NUMBER"); // Title
        printf("Player 1: Enter number (1-100): "); // Prompt number
        scanf("%d", &num); // Read number
        clearScreen(); // Clear
        int attempts = 7; // Attempts
        int startTime = time(0); // Start time
        int timeLimit = 75; // Time limit
        while (attempts > 0) // While attempts
        {
            clearScreen(); // Clear
            title("PLAYER 2 GUESS"); // Title
            int remaining = timeLimit - (time(0) - startTime); // Remaining
            if (remaining <= 0) // If time up
            {
                printf(RED "Time's Up!\n" RESET); // Print time up
                printf("Number was: %d\n", num); // Print number
                saveResult("NumberGuess", "Player1"); // Save p1 win
                break; // Break
            }
            printf("Attempts Left: %d\n", attempts); // Print attempts
            printf("Time Left: %d sec\n\n", remaining); // Print time
            printf("Player 2: Enter guess: "); // Prompt guess
            scanf("%d", &g); // Read guess
            if (g < 1 || g > 100) // If invalid
            {
                printf(RED "Invalid input!\n" RESET); // Print invalid
            }
            else if (g == num) // If correct
            {
                printf(GREEN "\nPlayer 2 Wins!\n" RESET); // Print win
                score2++; // Increment
                saveResult("NumberGuess", "Player2"); // Save p2 win
                break; // Break
            }
            else if (g < num) // If low
            {
                printf(YELLOW "Try Higher!\n" RESET); // Print higher
            }
            else // Else high
            {
                printf(YELLOW "Try Lower!\n" RESET); // Print lower
            }
            attempts--; // Decrement
            if (attempts == 0) // If no attempts
            {
                printf(RED "\nPlayer 2 failed!\n" RESET); // Print failed
                printf("Number was: %d\n", num); // Print number
                score1++; // Increment
                saveResult("NumberGuess", "Player1"); // Save p1 win
            }
        }
    }
    else // Else invalid mode
    {
        printf(RED "\nInvalid Mode!\n" RESET); // Print invalid
        getch(); // Wait
        return; // Return
    }
    returnToMenu(); // Return to menu
}

// -------- MAIN -------- // Main function
int main() // Define main
{
    int ch; // User choice
    srand(time(0)); // Seed random
    while (1) // Infinite loop
    {
        clearScreen(); // Clear
        title("MINI GAME HUB"); // Title
        // -------- MENU OPTIONS -------- // Comment
        printf(CYAN "1. Rock Paper Scissors\n" RESET); // Option 1
        printf(CYAN "2. Number Guess\n" RESET); // Option 2
        printf(CYAN "3. Quiz Game\n" RESET); // Option 3
        printf(CYAN "4. Score Board\n" RESET); // Option 4
        printf(CYAN "5. Exit\n" RESET); // Option 5
        printf("\nEnter Choice: "); // Prompt
        ch = getch() - '0'; // Get choice
        // -------- SWITCH CASE -------- // Comment
        switch (ch) // Switch on choice
        {
        case 1: // Case 1
            rockPaperScissors(); // Call rps
            break; // Break
        case 2: // Case 2
            numberGuess(); // Call number guess
            break; // Break
        case 3: // Case 3
            quizGame(); // Call quiz
            break; // Break
        case 4: // Case 4
        {
            FILE *fp; // File pointer
            char ch; // Character
            clearScreen(); // Clear
            title("SCORE BOARD"); // Title
            fp = fopen("scoreboard.txt", "r"); // Open file
            if (fp == NULL) // If no file
            {
                printf(RED "No records found!\n" RESET); // Print no records
            }
            else // Else
            {
                // Read file character by character // Comment
                while ((ch = fgetc(fp)) != EOF) // While not end
                {
                    putchar(ch); // Print char
                }
                fclose(fp); // Close file
            }
            returnToMenu(); // Return to menu
            break; // Break
        }
        case 5: // Case 5
            exit(0); // Exit
        }
    }
}

/*
================================================================================
                    PROGRAM LOGIC EXPLANATION - STEP BY STEP
================================================================================

OVERALL PROGRAM FLOW:
1. Program starts in main() which runs an infinite loop presenting a menu
2. User selects one of 5 options: RPS, Number Guess, Quiz, Scoreboard, or Exit
3. Based on selection, corresponding game function is called
4. After each game, user is prompted to return to main menu or exit
5. All game results are saved to scoreboard.txt file for record-keeping

================================================================================
KEY COMPONENTS:
================================================================================

1. GLOBAL DATA STRUCTURES:
   - struct Question: Stores quiz questions with text, 4 options, and correct answer
   - q[MAX_Q]: Array of 50 questions loaded from questions.txt file
   - totalQ: Count of questions successfully loaded
   - score1, score2: Global scores (updated per game but not used for persistence)

2. UTILITY FUNCTIONS:
   - clearScreen(): Clears console (platform-specific for Windows/Linux)
   - title(text): Prints formatted title with cyan borders and yellow text
   - saveResult(game, winner): Appends game outcome to scoreboard.txt file
   - returnToMenu(): Gives user choice to return to main menu or exit
   - loadQuestions(): Reads questions.txt and parses pipe-delimited format
   - shuffleOptions(): Randomizes quiz answer positions while tracking correct answer

3. GAME FUNCTIONS:

   A) quizGame():
      - Asks player for name
      - Loads 5 random unique questions from file
      - Shuffles answer positions for fairness
      - Gives 10-second time limit per question
      - Displays correct answer if wrong or time expires
      - Calculates final score and saves to scoreboard

   B) rockPaperScissors():
      - Allows Player vs Computer OR Player vs Player modes
      - Lets users choose Best of 3 or Best of 5 rounds
      - Tracks win conditions (must win 2/3 rounds or 3/5 rounds)
      - Handles input validation for rock(1), paper(2), scissors(3)
      - Computer generates random choice in PvC mode
      - Determines round winner using standard RPS logic rules
      - Saves final winner to scoreboard

   C) numberGuess():
      - Two modes: Player vs Computer (guess computer's number)
                   Player vs Player (P1 sets number, P2 guesses)
      - Provides 7 attempts max and 75-second time limit
      - Gives feedback (Try Higher/Lower) to guide guesser
      - Ends when number is guessed or attempts/time runs out
      - Saves winner to scoreboard

4. FILE I/O:
   - questions.txt: Pipe-delimited format (question|optA|optB|optC|optD|correct)
   - scoreboard.txt: Append-only log of all game results (game name - winner)

5. INPUT HANDLING:
   - getch(): Single character input (no Enter key needed)
   - scanf(): For multi-character inputs (names, numbers)
   - kbhit(): Non-blocking key detection for quiz timer

6. COLOR SCHEME:
   - RED: Errors, wrong answers, P1 score display
   - GREEN: Correct answers, wins, success messages
   - YELLOW: Titles, draws, important prompts
   - CYAN: Menu options, borders

EXECUTION FLOW:
1. main() seeds random number generator with current time
2. Infinite loop presents menu and gets user choice
3. Based on choice:
   - Option 1: Calls rockPaperScissors()
   - Option 2: Calls numberGuess()
   - Option 3: Calls quizGame()
   - Option 4: Opens and displays scoreboard.txt contents
   - Option 5: Calls exit(0) to terminate program
4. After any game, returnToMenu() is called
5. User can return to main menu or exit
6. Process repeats until user selects Exit

TIMING AND SCORING:
- Quiz: 10 seconds per question, 5 questions, max score 5
- Number Guess: 7 attempts, 75 seconds total, binary win/loss
- RPS: Best of 3 or 5, first to reach win target wins the match

DATA PERSISTENCE:
- All game results permanently saved to scoreboard.txt
- Scoreboard displays game name and winner name
- New games append to scoreboard, no overwrites

================================================================================
*/
