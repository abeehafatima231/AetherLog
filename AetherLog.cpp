#include <iostream>
#include <string>
#include <cmath>

using namespace std;

const int MAX_BODIES = 50;
const int MAX_LOGS = 100;
const int SKY_ROWS = 4;
const int SKY_COLS = 6;

const int ROLE_OBSERVER = 1;
const int ROLE_ASTRONOMER = 2;
const int ROLE_ADMIN = 3;

const double PI = 3.14159265358979323846;

struct CelestialBody {
    string name;
    string type;
    double magnitude;
    double raHours;
    double decDeg;
    double x;
    double y;
    double z;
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

// Computes unit-sphere (x, y, z) coordinates from RA (hours) and Dec (degrees)
void computeXYZ(CelestialBody& body) {
    double raRad = body.raHours * (PI / 12.0);
    double decRad = body.decDeg * (PI / 180.0);
    body.x = cos(decRad) * cos(raRad);
    body.y = cos(decRad) * sin(raRad);
    body.z = sin(decRad);
}

// Seed default celestial bodies so the catalog starts with sample data
void seedBodies(CelestialBody bodies[], int* count) {
    bodies[0] = {"Aldebaran", "Star", 0.85, 4.60, 16.51, 0.0, 0.0, 0.0};
    bodies[1] = {"Betelgeuse", "Star", 0.50, 5.92, 7.41, 0.0, 0.0, 0.0};
    bodies[2] = {"Jupiter", "Planet", -2.20, 4.85, 21.60, 0.0, 0.0, 0.0};
    bodies[3] = {"Mars", "Planet", -0.80, 7.40, 23.10, 0.0, 0.0, 0.0};
    bodies[4] = {"Saturn", "Planet", 0.60, 22.80, -9.40, 0.0, 0.0, 0.0};
    bodies[5] = {"Sirius", "Star", -1.46, 6.75, -16.72, 0.0, 0.0, 0.0};
    *count = 6;

    for (int i = 0; i < *count; i++) {
        computeXYZ(bodies[i]);
    }
}

void showBodies(const CelestialBody bodies[], int count) {
    cout << "\n--- AetherLog Catalog ---\n";
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << bodies[i].name
             << " [" << bodies[i].type << "]"
             << " | Mag: " << bodies[i].magnitude
             << " | RA: " << bodies[i].raHours << "h"
             << " | Dec: " << bodies[i].decDeg << " deg"
             << " | XYZ: (" << bodies[i].x << ", "
             << bodies[i].y << ", " << bodies[i].z << ")\n";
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