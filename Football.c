#include <stdio.h>
#include <string.h>

#define MAX_PLAYERS 100
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int matchesPlayed;
    int goals;
    int assists;
} Player;

Player players[MAX_PLAYERS];
int playerCount = 0;

// Safely read string input (with spaces)
void readLine(char *buffer, int size) {
    fgets(buffer, size, stdin);
    // Remove trailing newline if present
    buffer[strcspn(buffer, "\n")] = 0;
}

// Add new players
void inputPlayers() {
    int n;
    printf("\nEnter number of players to add: ");
    scanf("%d", &n);
    getchar(); // clear newline left in input buffer

    if (playerCount + n > MAX_PLAYERS) {
        printf("Error: Cannot add more than %d players.\n", MAX_PLAYERS);
        return;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Player %d ---\n", playerCount + 1);
        printf("Name: ");
        readLine(players[playerCount].name, MAX_NAME_LENGTH);

        printf("Matches Played: ");
        scanf("%d", &players[playerCount].matchesPlayed);
        printf("Goals: ");
        scanf("%d", &players[playerCount].goals);
        printf("Assists: ");
        scanf("%d", &players[playerCount].assists);
        getchar(); // clear newline
        playerCount++;
    }

    printf("\nPlayers added successfully.\n");
}

// Show all player stats
void displayStats() {
    if (playerCount == 0) {
        printf("\nNo player data available.\n");
        return;
    }

    printf("\nSOCCER SCOREBOARD:\n");
    printf("%-3s %-30s %-15s %-10s %-10s\n", "#", "Name", "Matches", "Goals", "Assists");
    printf("---------------------------------------------------------------------\n");

    for (int i = 0; i < playerCount; i++) {
        printf("%-3d %-30s %-15d %-10d %-10d\n",
               i + 1,
               players[i].name,
               players[i].matchesPlayed,
               players[i].goals,
               players[i].assists);
    }

    int topIndex = -1, maxGoals = -1;
    float bestRatio = -1.0;
    int ratioIndex = -1;

    for (int i = 0; i < playerCount; i++) {
        if (players[i].goals > maxGoals) {
            maxGoals = players[i].goals;
            topIndex = i;
        }

        if (players[i].matchesPlayed > 0) {
            float ratio = (float)players[i].goals / players[i].matchesPlayed;
            if (ratio > bestRatio) {
                bestRatio = ratio;
                ratioIndex = i;
            }
        }
    }

    if (topIndex != -1) {
        printf("\nTop Goal Scorer: %s (%d goals)\n", players[topIndex].name, players[topIndex].goals);
    }

    if (ratioIndex != -1) {
        printf("Best Goal/Match Ratio: %s (%.2f goals/match)\n",
               players[ratioIndex].name,
               (float)players[ratioIndex].goals / players[ratioIndex].matchesPlayed);
    }
}

// Save to CSV
void saveToCSV() {
    if (playerCount == 0) {
        printf("\nNo data to save.\n");
        return;
    }

    FILE *file = fopen("soccer_stats.csv", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fprintf(file, "Name,Matches Played,Goals,Assists\n");
    for (int i = 0; i < playerCount; i++) {
        fprintf(file, "%s,%d,%d,%d\n",
                players[i].name,
                players[i].matchesPlayed,
                players[i].goals,
                players[i].assists);
    }

    fclose(file);
    printf("\nData saved to soccer_stats.csv\n");
}

// Update a player's goals or assists
void updatePlayerStats() {
    if (playerCount == 0) {
        printf("\nNo players available.\n");
        return;
    }

    printf("\nSelect a player to update:\n");
    for (int i = 0; i < playerCount; i++) {
        printf("  %d. %s\n", i + 1, players[i].name);
    }

    int choice;
    printf("Enter player number: ");
    scanf("%d", &choice);
    getchar(); // clear newline

    if (choice < 1 || choice > playerCount) {
        printf("Invalid selection.\n");
        return;
    }

    int updateChoice, value;
    printf("\n1. Add Goals\n2. Add Assists\nEnter your choice: ");
    scanf("%d", &updateChoice);

    if (updateChoice == 1) {
        printf("How many goals to add? ");
        scanf("%d", &value);
        players[choice - 1].goals += value;
        printf("Goals updated for %s\n", players[choice - 1].name);
    } else if (updateChoice == 2) {
        printf("How many assists to add? ");
        scanf("%d", &value);
        players[choice - 1].assists += value;
        printf("Assists updated for %s\n", players[choice - 1].name);
    } else {
        printf("Invalid choice.\n");
    }
}

// Menu
void showMenu() {
    int choice;

    do {
        printf("\n========== Soccer Statistics Analyzer ==========\n");
        printf("1. Add Player Data\n");
        printf("2. View Scoreboard\n");
        printf("3. Update Player (Goals/Assists)\n");
        printf("4. Save Data to CSV\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1:
                inputPlayers();
                break;
            case 2:
                displayStats();
                break;
            case 3:
                updatePlayerStats();
                break;
            case 4:
                saveToCSV();
                break;
            case 5:
                printf("Exiting. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
}

int main() {
    showMenu();
    return 0;
}
