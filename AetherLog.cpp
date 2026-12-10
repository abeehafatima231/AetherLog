#include <iostream>
#include <string>

using namespace std;

const int MAX_BODIES = 50;
const int MAX_LOGS = 100;
const int SKY_ROWS = 4;
const int SKY_COLS = 6;

const int ROLE_OBSERVER = 1;
const int ROLE_ASTRONOMER = 2;
const int ROLE_ADMIN = 3;

struct CelestialBody {
    string name;
    string type;
    double magnitude;
    double raHours;
    double decDeg;
};

struct ObservationLog {
    string observerName;
    string bodyName;
    string timestamp;
    double latitude;
    double longitude;
    double visibilityScore;
    int rating;
};

// Fill starting bodies so the catalog isn't empty on first run
void seedBodies(CelestialBody bodies[], int* count) {
    bodies[0] = {"Aldebaran", "Star", 0.85, 4.60, 16.51};
    bodies[1] = {"Betelgeuse", "Star", 0.50, 5.92, 7.41};
    bodies[2] = {"Jupiter", "Planet", -2.20, 4.85, 21.60};
    bodies[3] = {"Mars", "Planet", -0.80, 7.40, 23.10};
    bodies[4] = {"Saturn", "Planet", 0.60, 22.80, -9.40};
    bodies[5] = {"Sirius", "Star", -1.46, 6.75, -16.72};
    *count = 6;
}

void showBodies(const CelestialBody bodies[], int count) {
    cout << "\n--- AetherLog Catalog ---\n";
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << bodies[i].name
             << " [" << bodies[i].type << "]"
             << " | Mag: " << bodies[i].magnitude
             << " | RA: " << bodies[i].raHours << "h"
             << " | Dec: " << bodies[i].decDeg << " deg\n";
    }
}

int main() {
    CelestialBody catalog[MAX_BODIES];
    ObservationLog logs[MAX_LOGS];
    double skyGrid[SKY_ROWS][SKY_COLS] = {0.0};

    int bodyCount = 0;
    int logCount = 0;
    int roleChoice = ROLE_OBSERVER;
    string userName;

    cout << "Enter your name: ";
    getline(cin, userName);
    if (userName.empty()) {
        getline(cin, userName);
    }

    cout << "Role (1=Observer, 2=Astronomer, 3=Admin): ";
    cin >> roleChoice;
    cin.ignore();

    if (roleChoice < ROLE_OBSERVER || roleChoice > ROLE_ADMIN) {
        roleChoice = ROLE_OBSERVER;
    }

    seedBodies(catalog, &bodyCount);
    showBodies(catalog, bodyCount);

    cout << "\nWelcome, " << userName << " (Logs ready: " << logCount << ")\n";
    return 0;
}