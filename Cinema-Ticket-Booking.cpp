#include <iostream>
#include <string>

using namespace std;

struct Movie {
    int id;
    string name;
    string showTime;
    double ticketPrice;
    char seats[5][8];
};

void addMovie(Movie movies[], int& count) {
    if (count >= 10) {
        cout << "Movies list is full!\n";
        return;
    }

    movies[count].id = count + 1;
    cout << "Movie ID assigned: " << movies[count].id << endl;

    cout << "Enter movie name: ";
    getline(cin >> ws, movies[count].name);

    cout << "Enter show time: ";
    getline(cin >> ws, movies[count].showTime);

    cout << "Enter ticket price: ";
    cin >> movies[count].ticketPrice;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 8; j++) {
            movies[count].seats[i][j] = 'O';
        }
    }

    count++;
    cout << "Movie added successfully!\n";
}

void showAllMovies(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "ID: " << movies[i].id << endl;
        cout << "Name: " << movies[i].name << endl;
        cout << "Show Time: " << movies[i].showTime << endl;
        cout << "Ticket Price: " << movies[i].ticketPrice << endl;
        cout << "------------------------\n";
    }
}

void showSeats(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    int id;
    cout << "Enter movie ID: ";
    cin >> id;

    int index = id - 1;
    if (index < 0 || index >= count) {
        cout << "Movie not found!\n";
        return;
    }

    cout << "  0 1 2 3 4 5 6 7\n";
    for (int i = 0; i < 5; i++) {
        cout << i << " ";
        for (int j = 0; j < 8; j++) {
            cout << movies[index].seats[i][j] << " ";
        }
        cout << endl;
    }
}

void bookSeat(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    int id;
    cout << "Enter movie ID: ";
    cin >> id;

    int index = id - 1;
    if (index < 0 || index >= count) {
        cout << "Movie not found!\n";
        return;
    }

    int rows, cols;
    cout << "Enter row (0-4) and column (0-7): ";
    cin >> rows >> cols;

    if (rows < 0 || rows > 4 || cols < 0 || cols > 7) {
        cout << "The seat is not found!\n";
        return;
    }

    if (movies[index].seats[rows][cols] == 'X') {
        cout << "The seat is already booked!\n";
    } else {
        movies[index].seats[rows][cols] = 'X';
        cout << "Seat booked successfully!\n";
    }
}

void cancelBooking(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    int id;
    cout << "Enter movie ID: ";
    cin >> id;

    int index = id - 1;
    if (index < 0 || index >= count) {
        cout << "Movie not found!\n";
        return;
    }

    int rows, cols;
    cout << "Enter row (0-4) and column (0-7): ";
    cin >> rows >> cols;

    if (rows < 0 || rows > 4 || cols < 0 || cols > 7) {
        cout << "The seat is not found!\n";
        return;
    }

    if (movies[index].seats[rows][cols] == 'O') {
        cout << "The seat is already available!\n";
    } else if (movies[index].seats[rows][cols] == 'X') {
        movies[index].seats[rows][cols] = 'O';
        cout << "The booking was canceled!\n";
    }
}

void report(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    int id;
    cout << "Enter movie ID: ";
    cin >> id;

    int index = id - 1;
    if (index < 0 || index >= count) {
        cout << "Movie not found!\n";
        return;
    }

    int bookedCount = 0;

    for (int i = 0; i < 5; i++) {
        int freeInRow = 0;
        for (int j = 0; j < 8; j++) {
            if (movies[index].seats[i][j] == 'O') {
                freeInRow++;
            } else if (movies[index].seats[i][j] == 'X') {
                bookedCount++;
            }
        }
        cout << "Row " << i << " has " << freeInRow << " free seats\n";
    }

    cout << "Total Revenue: " << bookedCount * movies[index].ticketPrice << endl;
}

void searchMovie(Movie movies[], int count) {
    if (count == 0) {
        cout << "No movies available!\n";
        return;
    }

    string searchName;
    cout << "Enter movie name to search: ";
    getline(cin >> ws, searchName);

    for (int i = 0; i < count; i++) {
        if (movies[i].name == searchName) {
            cout << "ID: " << movies[i].id << endl;
            cout << "Name: " << movies[i].name << endl;
            cout << "Show Time: " << movies[i].showTime << endl;
            cout << "Ticket Price: " << movies[i].ticketPrice << endl;
            return;
        }
    }

    cout << "Movie not found!\n";
}

int main() {
    Movie movies[10];
    int count = 0;
    int choice;

    do {
        cout << "\n--- Cinema Ticket Booking System ---\n";
        cout << "1. Add Movie\n";
        cout << "2. Show All Movies\n";
        cout << "3. Show Seat Map\n";
        cout << "4. Book a Seat\n";
        cout << "5. Cancel Booking\n";
        cout << "6. Movie Report & Revenue\n";
        cout << "7. Search Movie by Name\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addMovie(movies, count);
                break;
            case 2:
                showAllMovies(movies, count);
                break;
            case 3:
                showSeats(movies, count);
                break;
            case 4:
                bookSeat(movies, count);
                break;
            case 5:
                cancelBooking(movies, count);
                break;
            case 6:
                report(movies, count);
                break;
            case 7:
                searchMovie(movies, count);
                break;
            case 0:
                cout << "Exiting program...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
