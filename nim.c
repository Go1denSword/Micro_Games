

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int players, piles;
    int currentPlayer = 0;
    int totalCoins = 0;

    srand(time(NULL));

    printf("========== NIM GAME ==========\n");

    printf("Enter number of players: ");
    scanf("%d", &players);

    printf("Enter number of piles: ");
    scanf("%d", &piles);

    if (players < 2 || piles < 1) {
        printf("Invalid input!\n");
        return 1;
    }

    // Store number of coins in each pile
    int pileSize[piles];

    // Store coin availability in a 1D boolean array
    // 1 = Available, 0 = Removed
    int maxCoins = piles * 10;
    int coins[maxCoins];

    // Initialize piles randomly
    int index = 0;

    for (int i = 0; i < piles; i++) {
        pileSize[i] = (rand() % 10) + 1;
        totalCoins += pileSize[i];

        for (int j = 0; j < pileSize[i]; j++) {
            coins[index++] = 1;
        }
    }

    printf("\nInitial piles:\n");

    index = 0;

    for (int i = 0; i < piles; i++) {
        printf("Pile %d: ", i + 1);

        for (int j = 0; j < pileSize[i]; j++) {
            printf("O ");
        }

        printf("(%d coins)\n", pileSize[i]);
    }

    // Game loop
    while (totalCoins > 0) {

        printf("\nPlayer %d's turn\n", currentPlayer + 1);

        // Display current piles
        index = 0;

        for (int i = 0; i < piles; i++) {
            printf("Pile %d: ", i + 1);

            for (int j = 0; j < pileSize[i]; j++) {
                printf("%c ", coins[index++] ? 'O' : 'X');
            }

            printf("\n");
        }

        int chosenPile, removeCoins;

        printf("\nChoose pile (1-%d): ", piles);
        scanf("%d", &chosenPile);

        if (chosenPile < 1 || chosenPile > piles) {
            printf("Invalid pile!\n");
            continue;
        }

        chosenPile--;

        // Count available coins in selected pile
        int start = 0;

        for (int i = 0; i < chosenPile; i++) {
            start += pileSize[i];
        }

        int available = 0;

        for (int i = 0; i < pileSize[chosenPile]; i++) {
            if (coins[start + i] == 1) {
                available++;
            }
        }

        if (available == 0) {
            printf("This pile is empty!\n");
            continue;
        }

        printf("Coins to remove (1-%d): ", available);
        scanf("%d", &removeCoins);

        if (removeCoins < 1 || removeCoins > available) {
            printf("Invalid number of coins!\n");
            continue;
        }

        // Remove coins from selected pile
        for (int i = pileSize[chosenPile] - 1; i >= 0; i--) {
            if (coins[start + i] == 1) {
                coins[start + i] = 0;
                removeCoins--;
                totalCoins--;

                if (removeCoins == 0)
                    break;
            }
        }

        printf("Coins removed successfully!\n");

        if (totalCoins == 0) {
            printf("\n************************\n");
            printf("Player %d WINS!\n", currentPlayer + 1);
            printf("************************\n");
            break;
        }

        // Next player's turn
        currentPlayer = (currentPlayer + 1) % players;
    }

    return 0;
}
