/*
 * EECS 348 Lab 8
 * Task 1: Football Score Possibilities
 *
 * This program calculates and displays all possible scoring combinations
 * for a given NFL score.
 */

#include <stdio.h>

/**
 * @brief Finds and prints all scoring combinations for a given score.
 * * Iterates through all possible combinations of 5 scoring plays:
 * - Touchdown + 2-point conversion (8 points)
 * - Touchdown + 1-point field goal (7 points)
 * - Touchdown (6 points)
 * - Field Goal (3 points)
 * - Safety (2 points)
 * * @param score The total score to find combinations for.
 */
void find_combinations(int score) {
    int td_2pt, td_fg, td, fg, safety;
    int count = 0; // To track if any combinations are found

    // Loop for TD + 2pt (8 points)
    for (td_2pt = 0; td_2pt * 8 <= score; td_2pt++) {
        // Loop for TD + FG (7 points)
        for (td_fg = 0; td_fg * 7 <= score - (td_2pt * 8); td_fg++) {
            // Loop for TD (6 points)
            for (td = 0; td * 6 <= score - (td_2pt * 8) - (td_fg * 7); td++) {
                // Loop for 3pt FG (3 points)
                for (fg = 0; fg * 3 <= score - (td_2pt * 8) - (td_fg * 7) - (td * 6); fg++) {
                    
                    // Calculate remaining points for Safeties
                    int remaining = score - (td_2pt * 8) - (td_fg * 7) - (td * 6) - (fg * 3);
                    
                    // Check if remaining points can be exactly covered by Safeties (2 points)
                    if (remaining >= 0 && remaining % 2 == 0) {
                        safety = remaining / 2;
                        printf("%d TD + 2pt, %d TD + FG, %d TD, %d 3pt FG, %d Safety\n",
                               td_2pt, td_fg, td, fg, safety);
                        count++;
                    }
                }
            }
        }
    }
    
    // Handle the score == 0 case specifically
    if (score == 0) {
        printf("0 TD + 2pt, 0 TD + FG, 0 TD, 0 3pt FG, 0 Safety\n");
    } else if (count == 0) {
        // This will only happen for score = 1, which is the stop condition,
        // but good to have in case of other impossible scores.
        printf("No possible combinations found for score %d.\n", score);
    }
}

int main() {
    int score;

    // Main program loop
    while (1) {
        printf("Enter the NFL score (Enter 1 to stop): ");
        
        // Validate input: Check if it's an integer
        if (scanf("%d", &score) != 1) {
            printf("Invalid input. Please enter an integer.\n\n");
            // Clear the input buffer to prevent an infinite loop
            while (getchar() != '\n');
            continue;
        }

        // Check for the stop condition
        if (score == 1) {
            break;
        }

        // Check for invalid negative scores (as per grading criteria)
        if (score < 0) {
            printf("Invalid score. Please enter a non-negative score.\n\n");
            continue;
        }

        printf("Possible combinations of scoring plays if a team's score is %d:\n", score);
        find_combinations(score);
        printf("\n"); // Add a newline for better readability between prompts
    }

    printf("Exiting.\n");
    return 0;
}