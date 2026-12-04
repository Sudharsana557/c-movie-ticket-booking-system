#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define TOTAL_SEATS 100
#define MAX_MOVIES 4
#define MAX_SHOW 3
#define NUM_ROWS 10
#define NUM_COL 10
#define ECONOMY_START 1
#define ECONOMY_END 30
#define PREMIUM_START 31
#define PREMIUM_END 70
#define VIP_START 71
#define VIP_END 100

typedef struct {
    char name[50];
    char showtiming[MAX_SHOW][10];
    int seats[NUM_ROWS][NUM_COL];
} Movie;

void displayMovielist(Movie movies[], int count);
void displayShowtiming(char showTiming[][10], int count);
void initializeseats(bool seats[], int size);
void displayvacantseats(bool seats[], int start, int end);
bool bookseats(bool seats[], int seatNumbers[], int count);
void getPrice(char level, int *start, int *end, float *price);
void logToFile(const char *filename, const char *message);

void displayMovielist(Movie movies[], int count) {
    printf("\n****MOVIE LIST****\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, movies[i].name);
    }
}

void displayShowtiming(char showtiming[][10], int count) {
    printf("\n****SHOW TIMINGS****\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, showtiming[i]);
    }
}

void initializeseats(bool seats[], int size) {
    for (int i = 0; i < size; i++) {
        seats[i] = true;  // All seats are initially available
    }
}

void displayvacantseats(bool seats[], int start, int end) {
    printf("Vacant seats from %d to %d: ", start, end);
    char buffer[1024];
    sprintf(buffer, "Vacant seats from %d to %d: ", start, end);

    for (int i = start; i <= end; i++) {
        if (seats[i]) {
            printf("%d ", i);
            char seatNumber[10];
            sprintf(seatNumber, "%d ", i);
            strcat(buffer, seatNumber);
        }
    }
    printf("\n");
    strcat(buffer, "\n");
}

bool bookseats(bool seats[], int seatNumbers[], int count) {
    for (int i = 0; i < count; i++) {
        if (seatNumbers[i] < 1 || seatNumbers[i] > TOTAL_SEATS || !seats[seatNumbers[i]]) {
            return false;
        }
    }
    for (int i = 0; i < count; i++) {
        seats[seatNumbers[i]] = false;
    }

    char buffer[1024];
    sprintf(buffer, "Booked seats: ");
    for (int i = 0; i < count; i++) {
        char seatNumber[10];
        sprintf(seatNumber, "%d ", seatNumbers[i]);
        strcat(buffer, seatNumber);
    }
    strcat(buffer, "\n");
    logToFile("movie_log.txt", buffer);

    return true;
}

void getPrice(char level, int *start, int *end, float *price) {
    switch (level) {
        case 'E':
        case 'e':
            *start = ECONOMY_START;
            *end = ECONOMY_END;
            *price = 80.0f;
            break;
        case 'P':
        case 'p':
            *start = PREMIUM_START;
            *end = PREMIUM_END;
            *price = 120.0f;
            break;
        case 'V':
        case 'v':
            *start = VIP_START;
            *end = VIP_END;
            *price = 150.0f;
            break;
        default:
            *start = -1;
            *end = -1;
            *price = 0.0f;
            break;
    }
}

void logToFile(const char *filename, const char *message) {
    FILE *file = fopen(filename, "a");
    if (file != NULL) {
        fprintf(file, "%s", message);
        fclose(file);
    } else {
        printf("Unable to open the file.\n");
    }
}

int main() {
    Movie movies[MAX_MOVIES] = {
        {"TITANIC", {"10.00 A.M", "2.00 P.M", "6.00 P.M"}},
        {"HOME ALONE", {"11.00 A.M", "3.00 P.M", "7.00 P.M"}},
        {"THE STRANGERS", {"12.00 A.M", "4.00 P.M", "8.00 P.M"}},
        {"JUMANJI", {"1.00 P.M", "5.00 P.M", "9.00 P.M"}}
    };

    bool seats[TOTAL_SEATS + 1];
    int choice, numSeats, seatNumbers[10];
    char level;
    int movieChoice, showTimeChoice;
    float totalAmount;

    initializeseats(seats, TOTAL_SEATS + 1);

    while (1) {
        printf("\nMENU\n");
        printf("1. View seat availability\n");
        printf("2. Book seats\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter the level to view availability (E or e for ECONOMY, P or p for PREMIUM, V or v for VIP): ");
                scanf("%c", &level);
                getchar(); // Consume newline character

                if (level == 'E' || level == 'e') {
                    displayvacantseats(seats, ECONOMY_START, ECONOMY_END);
                } else if (level == 'P' || level == 'p') {
                    displayvacantseats(seats, PREMIUM_START, PREMIUM_END);
                } else if (level == 'V' || level == 'v') {
                    displayvacantseats(seats, VIP_START, VIP_END);
                } else {
                    printf("Invalid level entered\n");
                }
                break;
            case 2:
                displayMovielist(movies, MAX_MOVIES);
                printf("Enter the movie number to book: ");
                scanf("%d", &movieChoice);
                getchar(); // Consume newline character
                if (movieChoice < 1 || movieChoice > MAX_MOVIES) {
                    printf("Invalid movie choice\n");
                    break;
                }

                displayShowtiming(movies[movieChoice - 1].showtiming, MAX_SHOW);
                printf("Enter the show timing number to book: ");
                scanf("%d", &showTimeChoice);
                getchar(); // Consume newline character
                if (showTimeChoice < 1 || showTimeChoice > MAX_SHOW) {
                    printf("Invalid show timing choice\n");
                    break;
                }

                printf("Enter the level of seats (E or e for ECONOMY, P or p for PREMIUM, V or v for VIP): ");
                scanf("%c", &level);
                getchar(); // Consume newline character

                int start, end;
                float price;
                getPrice(level, &start, &end, &price);
                if (start == -1) {
                    printf("Invalid level entered\n");
                    break;
                }

                printf("Enter number of seats to book: ");
                scanf("%d", &numSeats);
                getchar(); // Consume newline character

                if (numSeats <= 0 || numSeats > 10) {
                    printf("You can book between 1 and 10 seats at a time\n");
                    break;
                }

                printf("Enter the seat numbers to book: ");
                for (int i = 0; i < numSeats; i++) {
                    scanf("%d", &seatNumbers[i]);
                }
                getchar(); // Consume newline character

                if (bookseats(seats, seatNumbers, numSeats)) {
                    printf("Seats are successfully booked\n");
                    
                    // Log booking information
                    char buffer[1024];
                    sprintf(buffer, "Movie: %s\nTime: %s\nSeat Numbers: ", movies[movieChoice - 1].name, movies[movieChoice - 1].showtiming[showTimeChoice - 1]);
                    for (int i = 0; i < numSeats; i++) {
                        char seatNumber[10];
                        sprintf(seatNumber, "%d ", seatNumbers[i]);
                        strcat(buffer, seatNumber);
                    }
                    totalAmount = numSeats * price;
                    char amount[50];
                    sprintf(amount, "\nTotal Amount: $%.2f\n", totalAmount);
                    strcat(buffer, amount);
                    logToFile("movie_log.txt", buffer);
                } else {
                    printf("Seats are already booked, booking has failed\n");
                }
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Try again!\n");
        }
    }
}
