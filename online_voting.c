#include <stdio.h>
#include <string.h>

#define MAX_CANDIDATES 10

typedef struct {
    char name[50];
    char symbol;
    int votes;
} Candidate;

void getCandidateDetails(Candidate allCandidates[], int *candidateCount);
void displayAllCandidates(Candidate allCandidates[], int candidateCount);
void getVotes(Candidate allCandidates[], int candidateCount, int voterNumber);
void getResults(Candidate allCandidates[], int candidateCount);

void getCandidateDetails(Candidate allCandidates[], int *candidateCount) {
    do {
        printf("Enter the number of candidates (1-%d): ", MAX_CANDIDATES);
        if (scanf("%d", candidateCount) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return;
        }
        if (*candidateCount < 1 || *candidateCount > MAX_CANDIDATES) {
            printf("Please enter between 1 and %d candidates.\n", MAX_CANDIDATES);
        }
    } while (*candidateCount < 1 || *candidateCount > MAX_CANDIDATES);

    for (int i = 0; i < *candidateCount; i++) {
        printf("Enter the name of candidate %d (no spaces): ", i + 1);
        scanf("%49s", allCandidates[i].name);

        printf("Enter the symbol for candidate %d: ", i + 1);
        scanf(" %c", &allCandidates[i].symbol);

        allCandidates[i].votes = 0;
    }
}

void displayAllCandidates(Candidate allCandidates[], int candidateCount) {
    printf("\nCandidates:\n");
    printf("No.\tName\t\tSymbol\n");

    for (int i = 0; i < candidateCount; i++) {
        printf("%d\t%-15s\t%c\n", i + 1,
               allCandidates[i].name, allCandidates[i].symbol);
    }
}

void getVotes(Candidate allCandidates[], int candidateCount, int voterNumber) {
    int choice;

    displayAllCandidates(allCandidates, candidateCount);

    while (1) {
        printf("Voter %d, please enter your choice (1-%d): ",
               voterNumber + 1, candidateCount);

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
                /* Clear invalid input. */
            }
            continue;
        }

        if (choice >= 1 && choice <= candidateCount) {
            allCandidates[choice - 1].votes++;
            break;
        }

        printf("Invalid choice! Please vote again.\n");
    }
}

void getResults(Candidate allCandidates[], int candidateCount) {
    int maxVotes = 0;
    int winnerIndex = -1;
    int winnerFrequency = 0;

    for (int i = 0; i < candidateCount; i++) {
        if (allCandidates[i].votes > maxVotes) {
            maxVotes = allCandidates[i].votes;
            winnerIndex = i;
        }
    }

    for (int i = 0; i < candidateCount; i++) {
        if (allCandidates[i].votes == maxVotes) {
            winnerFrequency++;
        }
    }

    printf("\n----- ELECTION RESULTS -----\n");

    if (winnerFrequency > 1) {
        printf("The election ended in a tie. No single winner.\n");
    } else if (winnerIndex != -1) {
        printf("The winner is: %s\n", allCandidates[winnerIndex].name);
        printf("Candidate Symbol: %c\n", allCandidates[winnerIndex].symbol);
        printf("Votes: %d\n", maxVotes);
    } else {
        printf("No winner.\n");
    }
}

int main(void) {
    Candidate allCandidates[MAX_CANDIDATES];
    int candidateCount;
    int voterCount;

    getCandidateDetails(allCandidates, &candidateCount);

    printf("Enter the number of voters: ");
    if (scanf("%d", &voterCount) != 1 || voterCount < 1) {
        printf("Invalid number of voters.\n");
        return 1;
    }

    for (int i = 0; i < voterCount; i++) {
        getVotes(allCandidates, candidateCount, i);
    }

    getResults(allCandidates, candidateCount);

    return 0;
}
