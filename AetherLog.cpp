#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_BODIES = 50;
const int MAX_LOGS = 100;

const int ROLE_OBSERVER = 1;
const int ROLE_ASTRONOMER = 2;
const int ROLE_ADMIN = 3;

struct CelestialBody {
    string name;
    string type;
    double magnitude;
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
    int rating;
};

// ---------------- SEEDING & CATALOG OVERVIEW ----------------

void seedBodies(CelestialBody bodies[], int* count) {
    bodies[0] = {"Aldebaran", "Star", 0.85, 0.92, 0.24, 0.28};
    bodies[1] = {"Betelgeuse", "Star", 0.50, 0.24, 0.96, 0.13};
    bodies[2] = {"Jupiter", "Planet", -2.20, 0.65, 0.66, 0.37};
    bodies[3] = {"Mars", "Planet", -0.80, -0.14, 0.91, 0.39};
    bodies[4] = {"Saturn", "Planet", 0.60, 0.94, -0.26, -0.16};
    bodies[5] = {"Sirius", "Star", -1.46, -0.13, 0.95, -0.29};
    *count = 6;
}

void showBodies(const CelestialBody bodies[], int count) {
    cout << "\n--- Catalog Overview (" << count << ") ---\n";
    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << bodies[i].name
             << " (" << bodies[i].type << ")"
             << " Magnitude: " << bodies[i].magnitude
             << " XYZ coordinates: (" << bodies[i].x << ", "
             << bodies[i].y << ", " << bodies[i].z << ")\n";
    }
}

// ---------------- PERSISTENT STORAGE ----------------

bool saveCatalogToFile(const string& filename, const CelestialBody bodies[], int count) {
    ofstream out(filename);
    if (!out.is_open()) return false;

    for (int i = 0; i < count; i++) {
        out << bodies[i].name << " "
            << bodies[i].type << " "
            << bodies[i].magnitude << " "
            << bodies[i].x << " "
            << bodies[i].y << " "
            << bodies[i].z << "\n";
    }
    return true;
}

bool loadCatalogFromFile(const string& filename, CelestialBody bodies[], int& count) {
    ifstream in(filename);
    if (!in.is_open()) return false;

    count = 0;
    while (count < MAX_BODIES &&
           in >> bodies[count].name >> bodies[count].type >> bodies[count].magnitude
              >> bodies[count].x >> bodies[count].y >> bodies[count].z) {
        count++;
    }
    return count > 0;
}

bool saveLogsToFile(const string& filename, const ObservationLog logs[], int logCount) {
    ofstream out(filename);
    if (!out.is_open()) return false;

    for (int i = 0; i < logCount; i++) {
        out << logs[i].observerName << "\n"
            << logs[i].bodyName << "\n"
            << logs[i].timestamp << "\n"
            << logs[i].latitude << " " << logs[i].longitude << " "
            << logs[i].rating << "\n";
    }
    return true;
}

bool loadLogsFromFile(const string& filename, ObservationLog logs[], int& logCount) {
    ifstream in(filename);
    if (!in.is_open()) return false;

    logCount = 0;
    while (logCount < MAX_LOGS) {
        ObservationLog entry;
        if (!getline(in, entry.observerName)) break;
        if (!getline(in, entry.bodyName)) break;
        if (!getline(in, entry.timestamp)) break;
        if (!(in >> entry.latitude >> entry.longitude >> entry.rating)) break;
        in.ignore();
        logs[logCount++] = entry;
    }
    return true;
}

// ---------------- DUAL SEARCH ----------------

void sortCatalogByName(CelestialBody bodies[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (bodies[j].name > bodies[j + 1].name) {
                CelestialBody temp = bodies[j];
                bodies[j] = bodies[j + 1];
                bodies[j + 1] = temp;
            }
        }
    }
}

int recursiveBinarySearch(const CelestialBody bodies[], int left, int right, const string& targetName) {
    if (left > right) return -1;

    int mid = (left + right) / 2;
    if (bodies[mid].name == targetName) return mid;
    if (bodies[mid].name > targetName) {
        return recursiveBinarySearch(bodies, left, mid - 1, targetName);
    }
    return recursiveBinarySearch(bodies, mid + 1, right, targetName);
}

void searchByType(const CelestialBody bodies[], int count, const string& targetType) {
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (bodies[i].type == targetType) {
            found = true;
            cout << "- " << bodies[i].name
                 << " | Mag: " << bodies[i].magnitude
                 << " | XYZ: (" << bodies[i].x << ", "
                 << bodies[i].y << ", " << bodies[i].z << ")\n";
        }
    }
    if (!found) cout << "No bodies of type '" << targetType << "' found.\n";
}

// ---------------- ROLE-BASED ACTIONS & TELEMETRY UPDATE ----------------

string roleName(int role) {
    if (role == ROLE_ADMIN) return "Admin";
    if (role == ROLE_ASTRONOMER) return "Astronomer";
    return "Observer";
}

void registerBody(CelestialBody bodies[], int& count, int role, const string& catalogFile) {
    if (role != ROLE_ASTRONOMER && role != ROLE_ADMIN) {
        cout << "Access denied (Astronomer or Admin only).\n";
        return;
    }
    if (count >= MAX_BODIES) {
        cout << "Catalog full.\n";
        return;
    }

    CelestialBody body;
    cout << "Name (one word): ";
    cin >> body.name;
    cout << "Type (one word): ";
    cin >> body.type;
    cout << "Magnitude: ";
    cin >> body.magnitude;
    cout << "X coordinate: ";
    cin >> body.x;
    cout << "Y coordinate: ";
    cin >> body.y;
    cout << "Z coordinate: ";
    cin >> body.z;
    cin.ignore();

    bodies[count++] = body;
    sortCatalogByName(bodies, count);
    saveCatalogToFile(catalogFile, bodies, count);
    cout << "Registered and saved.\n";
}

void updateTelemetry(CelestialBody bodies[], int count, int role, const string& catalogFile) {
    if (role != ROLE_ASTRONOMER && role != ROLE_ADMIN) {
        cout << "Access denied (Astronomer or Admin only).\n";
        return;
    }

    string target;
    cout << "Body name to update telemetry: ";
    cin >> target;
    cin.ignore();

    for (int i = 0; i < count; i++) {
        if (bodies[i].name == target) {
            cout << "New magnitude: ";
            cin >> bodies[i].magnitude;
            cout << "New X coordinate: ";
            cin >> bodies[i].x;
            cout << "New Y coordinate: ";
            cin >> bodies[i].y;
            cout << "New Z coordinate: ";
            cin >> bodies[i].z;
            cin.ignore();

            saveCatalogToFile(catalogFile, bodies, count);
            cout << "Telemetry updated and saved.\n";
            return;
        }
    }
    cout << "Body not found.\n";
}

void deleteBody(CelestialBody bodies[], int& count, int role, const string& catalogFile) {
    if (role != ROLE_ADMIN) {
        cout << "Access denied (Admin only).\n";
        return;
    }

    string target;
    cout << "Body name to delete: ";
    cin >> target;
    cin.ignore();

    int idx = -1;
    for (int i = 0; i < count; i++) {
        if (bodies[i].name == target) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        cout << "Not found.\n";
        return;
    }

    for (int i = idx; i < count - 1; i++) {
        bodies[i] = bodies[i + 1];
    }
    count--;
    saveCatalogToFile(catalogFile, bodies, count);
    cout << "Deleted and saved.\n";
}

void logObservation(ObservationLog logs[], int& logCount, const string& userName, const string& logFile) {
    if (logCount >= MAX_LOGS) {
        cout << "Logs full.\n";
        return;
    }

    ObservationLog entry;
    entry.observerName = userName;

    cout << "Body name: ";
    cin >> entry.bodyName;
    cin.ignore();
    cout << "Timestamp: ";
    getline(cin, entry.timestamp);
    cout << "Latitude: ";
    cin >> entry.latitude;
    cout << "Longitude: ";
    cin >> entry.longitude;
    cout << "Rating (1-5): ";
    cin >> entry.rating;
    cin.ignore();

    logs[logCount++] = entry;
    saveLogsToFile(logFile, logs, logCount);
    cout << "Observation saved.\n";
}

void viewObservations(const ObservationLog logs[], int logCount, const string& userName, int role) {
    bool all = (role == ROLE_ASTRONOMER || role == ROLE_ADMIN);
    cout << "\n--- Observation Logs ---\n";
    for (int i = 0; i < logCount; i++) {
        if (all || logs[i].observerName == userName) {
            cout << logs[i].timestamp << " | " << logs[i].observerName
                 << " -> " << logs[i].bodyName
                 << " (" << logs[i].latitude << ", " << logs[i].longitude << ")"
                 << " | Rating: " << logs[i].rating << "/5\n";
        }
    }
}

int main() {
    CelestialBody catalog[MAX_BODIES];
    ObservationLog logs[MAX_LOGS];

    int bodyCount = 0;
    int logCount = 0;
    int role = ROLE_OBSERVER;
    string userName;

    const string catalogFile = "aether_catalog.txt";
    const string logFile = "aether_observations.txt";

    cout << "Enter name: ";
    getline(cin, userName);
    if (userName.empty()) getline(cin, userName);

    cout << "Role (1=Observer, 2=Astronomer, 3=Admin): ";
    cin >> role;
    cin.ignore();
    if (role < ROLE_OBSERVER || role > ROLE_ADMIN) role = ROLE_OBSERVER;

    if (!loadCatalogFromFile(catalogFile, catalog, bodyCount)) {
        seedBodies(catalog, &bodyCount);
        saveCatalogToFile(catalogFile, catalog, bodyCount);
    }
    sortCatalogByName(catalog, bodyCount);
    loadLogsFromFile(logFile, logs, logCount);

    cout << "Logged in as " << userName << " [" << roleName(role) << "]\n";

    int choice = 0;
    do {
        cout << "\n1. Catalog Overview\n"
             << "2. Search by Name (Recursive Binary Search)\n"
             << "3. Search by Type\n"
             << "4. Register Celestial Body\n"
             << "5. Update Telemetry\n"
             << "6. Delete Celestial Body\n"
             << "7. Log Observation\n"
             << "8. View Observations\n"
             << "9. Exit\n"
             << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                showBodies(catalog, bodyCount);
                break;
            case 2: {
                string name;
                cout << "Search name: ";
                cin >> name;
                cin.ignore();
                sortCatalogByName(catalog, bodyCount);
                int idx = recursiveBinarySearch(catalog, 0, bodyCount - 1, name);
                if (idx != -1) {
                    cout << "Found: " << catalog[idx].name
                         << " (" << catalog[idx].type << ")"
                         << " | Mag: " << catalog[idx].magnitude
                         << " | XYZ: (" << catalog[idx].x << ", "
                         << catalog[idx].y << ", " << catalog[idx].z << ")\n";
                } else {
                    cout << "Not found.\n";
                }
                break;
            }
            case 3: {
                string type;
                cout << "Search type (e.g., Star, Planet): ";
                cin >> type;
                cin.ignore();
                searchByType(catalog, bodyCount, type);
                break;
            }
            case 4:
                registerBody(catalog, bodyCount, role, catalogFile);
                break;
            case 5:
                updateTelemetry(catalog, bodyCount, role, catalogFile);
                break;
            case 6:
                deleteBody(catalog, bodyCount, role, catalogFile);
                break;
            case 7:
                logObservation(logs, logCount, userName, logFile);
                break;
            case 8:
                viewObservations(logs, logCount, userName, role);
                break;
            case 9:
                saveCatalogToFile(catalogFile, catalog, bodyCount);
                saveLogsToFile(logFile, logs, logCount);
                cout << "Saved and exited.\n";
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    } while (choice != 9);

    return 0;
}