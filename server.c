#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Define BusRoute structure
struct BusRoute {
    int routeID;
    char busName[50];
    int availableSeats;
    int fare;
};

// Define User structure
struct User {
    char username[50];
    char password[50];
    char email[50];
};

// Define Booking structure
struct Booking {
    int bookingID;
    int routeID;
    char username[50];
    int seatsBooked;
    int totalFare;
    char busName[50];
};

// Global arrays
struct BusRoute routes[100];
struct User users[100];
struct Booking bookings[100];
int routeCount = 0;
int userCount = 0;
int bookingCount = 0;

// Function to add sample routes
void addSampleRoutes() {
    routes[0].routeID = 101;
    strcpy(routes[0].busName, "GreenLine Express");
    routes[0].availableSeats = 40;
    routes[0].fare = 500;

    routes[1].routeID = 102;
    strcpy(routes[1].busName, "BlueSky Travels");
    routes[1].availableSeats = 30;
    routes[1].fare = 450;

    routes[2].routeID = 103;
    strcpy(routes[2].busName, "Mountain Rider");
    routes[2].availableSeats = 25;
    routes[2].fare = 600;

    routes[3].routeID = 104;
    strcpy(routes[3].busName, "City Cruiser");
    routes[3].availableSeats = 50;
    routes[3].fare = 350;

    routes[4].routeID = 105;
    strcpy(routes[4].busName, "Sunset Express");
    routes[4].availableSeats = 35;
    routes[4].fare = 550;

    routeCount = 5;
}

// Function to add sample users
void addSampleUsers() {
    strcpy(users[0].username, "admin");
    strcpy(users[0].password, "admin123");
    strcpy(users[0].email, "admin@busticket.com");

    strcpy(users[1].username, "john");
    strcpy(users[1].password, "john123");
    strcpy(users[1].email, "john@email.com");

    userCount = 2;
}

// Function to login user
int loginUser(char* username, char* password) {
    int i;
    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0 &&
            strcmp(users[i].password, password) == 0) {
            return i; // Return user index if found
        }
    }
    return -1; // Return -1 if not found
}

// Function to register user
int registerUser(char* username, char* password, char* email) {
    int i;
    // Check if username already exists
    for (i = 0; i < userCount; i++) {
        if (strcmp(users[i].username, username) == 0) {
            return 0; // Username already exists
        }
    }
    // Add new user
    strcpy(users[userCount].username, username);
    strcpy(users[userCount].password, password);
    strcpy(users[userCount].email, email);
    userCount++;
    return 1; // Success
}

// Function to book ticket
int bookTicket(int routeID, char* username, int seats) {
    int i;
    for (i = 0; i < routeCount; i++) {
        if (routes[i].routeID == routeID) {
            if (seats > routes[i].availableSeats) {
                return -1; // Not enough seats
            }
            routes[i].availableSeats -= seats;

            // Save booking
            bookings[bookingCount].bookingID = bookingCount + 1;
            bookings[bookingCount].routeID = routeID;
            strcpy(bookings[bookingCount].username, username);
            bookings[bookingCount].seatsBooked = seats;
            bookings[bookingCount].totalFare = seats * routes[i].fare;
            strcpy(bookings[bookingCount].busName, routes[i].busName);
            bookingCount++;

            return bookings[bookingCount - 1].totalFare; // Return total fare
        }
    }
    return -2; // Route not found
}

// Function to sort routes by fare (Bubble Sort)
void sortRoutesByFare() {
    int i, j;
    struct BusRoute temp;
    for (i = 0; i < routeCount - 1; i++) {
        for (j = 0; j < routeCount - i - 1; j++) {
            if (routes[j].fare > routes[j + 1].fare) {
                temp = routes[j];
                routes[j] = routes[j + 1];
                routes[j + 1] = temp;
            }
        }
    }
}

// Display all routes
void displayRoutes() {
    int i;
    printf("\n%-10s %-25s %-15s %-10s\n",
           "Route ID", "Bus Name", "Seats Left", "Fare");
    printf("------------------------------------------------------------\n");
    for (i = 0; i < routeCount; i++) {
        printf("%-10d %-25s %-15d %-10d\n",
               routes[i].routeID,
               routes[i].busName,
               routes[i].availableSeats,
               routes[i].fare);
    }
}

// Display bookings for a user
void displayUserBookings(char* username) {
    int i, found = 0;
    printf("\n--- Your Bookings ---\n");
    for (i = 0; i < bookingCount; i++) {
        if (strcmp(bookings[i].username, username) == 0) {
            printf("Booking ID: %d | Bus: %s | Seats: %d | Total Fare: %d\n",
                   bookings[i].bookingID,
                   bookings[i].busName,
                   bookings[i].seatsBooked,
                   bookings[i].totalFare);
            found = 1;
        }
    }
    if (!found) {
        printf("No bookings found.\n");
    }
}

// Main function
int main() {
    int choice, loggedIn = 0;
    char currentUser[50];
    char username[50], password[50], email[50];

    addSampleRoutes();
    addSampleUsers();

    printf("====================================\n");
    printf("   Welcome to Bus Ticket System     \n");
    printf("====================================\n");

    while (1) {
        if (!loggedIn) {
            printf("\n1. Login\n2. Register\n3. Exit\n");
            printf("Choice: ");
            scanf("%d", &choice);

            if (choice == 1) {
                printf("Username: ");
                scanf("%s", username);
                printf("Password: ");
                scanf("%s", password);

                int result = loginUser(username, password);
                if (result >= 0) {
                    loggedIn = 1;
                    strcpy(currentUser, username);
                    printf("\nLogin successful! Welcome, %s!\n", currentUser);
                } else {
                    printf("\nInvalid credentials!\n");
                }
            } else if (choice == 2) {
                printf("Username: ");
                scanf("%s", username);
                printf("Password: ");
                scanf("%s", password);
                printf("Email: ");
                scanf("%s", email);

                if (registerUser(username, password, email)) {
                    printf("\nRegistration successful! Please login.\n");
                } else {
                    printf("\nUsername already exists!\n");
                }
            } else if (choice == 3) {
                printf("\nGoodbye!\n");
                break;
            }
        } else {
            printf("\n--- Main Menu (User: %s) ---\n", currentUser);
            printf("1. View Routes\n");
            printf("2. Book Ticket\n");
            printf("3. View My Bookings\n");
            printf("4. Sort Routes by Fare\n");
            printf("5. Logout\n");
            printf("Choice: ");
            scanf("%d", &choice);

            if (choice == 1) {
                displayRoutes();
            } else if (choice == 2) {
                int routeID, seats;
                displayRoutes();
                printf("\nEnter Route ID: ");
                scanf("%d", &routeID);
                printf("Enter Seats: ");
                scanf("%d", &seats);

                int result = bookTicket(routeID, currentUser, seats);
                if (result > 0) {
                    printf("\nBooking confirmed! Total fare: %d\n", result);
                } else if (result == -1) {
                    printf("\nNot enough seats!\n");
                } else {
                    printf("\nRoute not found!\n");
                }
            } else if (choice == 3) {
                displayUserBookings(currentUser);
            } else if (choice == 4) {
                sortRoutesByFare();
                printf("\nRoutes sorted!\n");
                displayRoutes();
            } else if (choice == 5) {
                loggedIn = 0;
                printf("\nLogged out successfully!\n");
            }
        }
    }
    return 0;
}
