#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_BODIES = 50;
const int NAME_LEN = 32;
const int TYPE_LEN = 24;

const int OBSERVOR = 1;
const int ASTRONOMER = 2;
const int ADMIN = 3;


string Role(int role) {
    if (role == ADMIN)
     return "Admin";
    if (role == ASTRONOMER)
     return "Astronomer";

    return "Observer";
}

bool catalogue_modify_access(int role) {

    return (role == ASTRONOMER || role == ADMIN);
}


void count_of_catalogue(int* countPtr, int newCount) {
    if (countPtr != nullptr) {
        *countPtr = newCount;
    }
}

void pointer_adjuct_mag(double* magPtr, double delta) {

    if (magPtr != nullptr) {
        *magPtr = (*magPtr) + delta;
    }
}


// Functions with arrays, pointers, and loops
void BODIES(char names[][NAME_LEN],
            char types[][TYPE_LEN],
            double magnitudes[],

             double xs[],
             double ys[],
             double zs[],

             int* countPtr) {

    const char* body_names[6] = {
        "Aldebaran", "Betelgeuse", "Jupiter", "Mars", "Saturn", "Sirius"
    };


    const char* body_types[6] = {
        "Star", "Star", "Planet", "Planet", "Planet", "Star"
    };


    const double body_magnitude[6]  = {0.85, 0.50, -2.20, -0.80, 0.60, -1.46};
    const double body_x_coordinate[6]    = {0.92, 0.24, 0.65, -0.14, 0.94, -0.13};
    const double body_y_coordinate[6]    = {0.24, 0.96, 0.66, 0.91, -0.26, 0.95};
    const double body_z_coordinate[6]    = {0.28, 0.13, 0.37, 0.39, -0.16, -0.29};

    count_of_catalogue(countPtr, 6);
    int total = (countPtr != nullptr) ? *countPtr : 0;

    for (int i = 0; i < total; i++) {
        int k = 0;
        while (body_names[i][k] != '\0' && k < NAME_LEN - 1) {
             names[i][k] = body_names[i][k];
         k++;
        }
        names[i][k] = '\0';

        k = 0;
        while (body_types[i][k] != '\0' && k < TYPE_LEN - 1) {
            types[i][k] = body_types[i][k];
            k++;
        }
        types[i][k] = '\0';

        magnitudes[i] = body_magnitude[i];
        xs[i] = body_x_coordinate[i];
        ys[i] = body_y_coordinate[i];
        zs[i] = body_z_coordinate[i];
    }
}


void view_bodies(const char names[][NAME_LEN],
     const char types[][TYPE_LEN],

                const double magnitudes[],
                 const double xs[], const double ys[],
                 const double zs[], int count) { 

    cout << "\n Catalog Overview (" << count << ")\n";

    for (int i = 0; i < count; i++) {
        cout << (i + 1) << ". " << names[i]
             << " (" << types[i] << ")"
             << " | Mag: " << magnitudes[i]
             << " | XYZ: (" << xs[i] << ", " << ys[i] << ", " << zs[i] << ")\n";
    }
}


bool changing_to_binary(const string& filename, const char names[][NAME_LEN],

                         const char types[][TYPE_LEN], const double magnitudes[],
                         const double xs[], const double ys[], const double zs[],
                         const int& count) {
    ofstream out(filename, ios::binary);
    if (!out.is_open()) return false;

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < count; i++) {
        out.write(names[i], NAME_LEN);
        out.write(types[i], TYPE_LEN);
        out.write(reinterpret_cast<const char*>(&magnitudes[i]), sizeof(double));
        out.write(reinterpret_cast<const char*>(&xs[i]), sizeof(double));
        out.write(reinterpret_cast<const char*>(&ys[i]), sizeof(double));
        out.write(reinterpret_cast<const char*>(&zs[i]), sizeof(double));
    }
    return out.good();
}

bool loading_from_binary(const string& filename, char names[][NAME_LEN],
                          char types[][TYPE_LEN], double magnitudes[],
                          double xs[], double ys[], double zs[], int& count) {
     ifstream in(filename, ios::binary);
    if (!in.is_open()) return false;

    int fileCount = 0;
    in.read(reinterpret_cast<char*>(&fileCount), sizeof(fileCount));
    if (!in.good() || fileCount <= 0 || fileCount > MAX_BODIES) return false;

    for (int i = 0; i < fileCount; i++) {
        in.read(names[i], NAME_LEN);
        in.read(types[i], TYPE_LEN);
        in.read(reinterpret_cast<char*>(&magnitudes[i]), sizeof(double));
        in.read(reinterpret_cast<char*>(&xs[i]), sizeof(double));
        in.read(reinterpret_cast<char*>(&ys[i]), sizeof(double));
        in.read(reinterpret_cast<char*>(&zs[i]), sizeof(double));
        if (!in.good()) return false;
        names[i][NAME_LEN - 1] = '\0';
        types[i][TYPE_LEN - 1] = '\0';
    }

    count = fileCount;
    return true;
}



void search_by_name(char names[][NAME_LEN], char types[][TYPE_LEN],
                       double magnitudes[], double xs[], double ys[],
                       double zs[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (string(names[j]) > string(names[j + 1])) {
                char tempName[NAME_LEN];
                for (int k = 0; k < NAME_LEN; k++) {
                    tempName[k] = names[j][k];
                    names[j][k] = names[j + 1][k];
                    names[j + 1][k] = tempName[k];
                }

                char tempType[TYPE_LEN];
                for (int k = 0; k < TYPE_LEN; k++) {
                    tempType[k] = types[j][k];
                    types[j][k] = types[j + 1][k];
                    types[j + 1][k] = tempType[k];
                }

                double tempMag = magnitudes[j];
                magnitudes[j] = magnitudes[j + 1];
                magnitudes[j + 1] = tempMag;

                double tempX = xs[j];
                xs[j] = xs[j + 1];
                xs[j + 1] = tempX;

                double tempY = ys[j];
                ys[j] = ys[j + 1];
                ys[j + 1] = tempY;

                double tempZ = zs[j];
                zs[j] = zs[j + 1];
                zs[j + 1] = tempZ;
            }
        }
    }
}

// Recursion + binary search over sorted names array
int search_by_binary(const char names[][NAME_LEN], int left, int right,
                          const string& targetName) {
    if (left > right) return -1;

    int mid = (left + right) / 2;
    string midName(names[mid]);

    if (midName == targetName) return mid;
    if (midName > targetName) {
        return search_by_binary(names, left, mid - 1, targetName);
    }
    return search_by_binary(names, mid + 1, right, targetName);
}


void search_by_type(const char names[][NAME_LEN], const char types[][TYPE_LEN],
                  const double magnitudes[], const double xs[], const double ys[],
                  const double zs[], int count, const string& targetType) {
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (string(types[i]) == targetType) {
            found = true;
            cout << "- " << names[i]
                 << " | Mag: " << magnitudes[i]
                 << " | XYZ: (" << xs[i] << ", " << ys[i] << ", " << zs[i] << ")\n";
        }
    }
    if (!found) {
        cout << "No bodies of type '" << targetType << "' found.\n";
    }
}

// ---------------- REGISTRATION & TELEMETRY UPDATE ----------------

// Pass by reference (int& count) & pass by value (int role)
void registerBody(char names[][NAME_LEN], char types[][TYPE_LEN],
                  double magnitudes[], double xs[], double ys[], double zs[],
                  int& count, int role, const string& catalogFile) {
    if (!catalogue_modify_access(role)) {
        cout << "Access denied (Astronomer or Admin only).\n";
        return;
    }
    if (count >= MAX_BODIES) {
        cout << "Catalog full.\n";
        return;
    }

    string nameInput, typeInput;
    double mag, x, y, z;

    cout << "Name (one word): ";
    cin >> nameInput;
    cout << "Type (one word): ";
    cin >> typeInput;
    cout << "Magnitude: ";
    cin >> mag;
    cout << "X coordinate: ";
    cin >> x;
    cout << "Y coordinate: ";
    cin >> y;
    cout << "Z coordinate: ";
    cin >> z;
    cin.ignore();

    int k = 0;
    while (k < (int)nameInput.size() && k < NAME_LEN - 1) {
        names[count][k] = nameInput[k];
        k++;
    }
    names[count][k] = '\0';

    k = 0;
    while (k < (int)typeInput.size() && k < TYPE_LEN - 1) {
        types[count][k] = typeInput[k];
        k++;
    }
    types[count][k] = '\0';

    magnitudes[count] = mag;
    xs[count] = x;
    ys[count] = y;
    zs[count] = z;

    int updatedCount = count + 1;
    count_of_catalogue(&count, updatedCount);

    search_by_name(names, types, magnitudes, xs, ys, zs, count);
    changing_to_binary(catalogFile, names, types, magnitudes, xs, ys, zs, count);
    cout << "Registered and saved to binary catalog.\n";
}

// Telemetry update using pointer to magnitude & XYZ coordinates
void updateTelemetry(const char names[][NAME_LEN], const char types[][TYPE_LEN],
                     double magnitudes[], double xs[], double ys[], double zs[],
                     int count, int role, const string& catalogFile) {
    if (!catalogue_modify_access(role)) {
        cout << "Access denied (Astronomer or Admin only).\n";
        return;
    }

    string target;
    cout << "Body name to update telemetry: ";
    cin >> target;
    cin.ignore();

    for (int i = 0; i < count; i++) {
        if (string(names[i]) == target) {
            double newMag = 0.0;
            double* magPtr = &magnitudes[i];

            cout << "New magnitude: ";
            cin >> newMag;
            *magPtr = newMag;

            double magOffset = 0.0;
            cout << "Optional magnitude adjustment (enter 0 for none): ";
            cin >> magOffset;
            if (magOffset != 0.0) {
                pointer_adjuct_mag(magPtr, magOffset);
            }

            cout << "New X coordinate: ";
            cin >> xs[i];
            cout << "New Y coordinate: ";
            cin >> ys[i];
            cout << "New Z coordinate: ";
            cin >> zs[i];
            cin.ignore();

            changing_to_binary(catalogFile, names, types, magnitudes, xs, ys, zs, count);
            cout << "Telemetry updated and saved to binary catalog.\n";
            return;
        }
    }
    cout << "Body not found.\n";
}

int main() {
    // Multidimensional char arrays + 1D numeric parallel arrays
    char bodyNames[MAX_BODIES][NAME_LEN];
    char bodyTypes[MAX_BODIES][TYPE_LEN];
    double bodyMagnitudes[MAX_BODIES];
    double bodyX[MAX_BODIES];
    double bodyY[MAX_BODIES];
    double bodyZ[MAX_BODIES];

    int bodyCount = 0;
    int* countPtr = &bodyCount;
    int role = OBSERVOR;
    string userName;
    const string catalogFile = "aether_catalog.dat";

    cout << "Enter name: ";
    getline(cin, userName);
    if (userName.empty()) getline(cin, userName);

    cout << "Role (1=Observer, 2=Astronomer, 3=Admin): ";
    cin >> role;
    cin.ignore();
    if (role < OBSERVOR || role > ADMIN) role = OBSERVOR;

    if (!loading_from_binary(catalogFile, bodyNames, bodyTypes, bodyMagnitudes,
                               bodyX, bodyY, bodyZ, bodyCount)) {
        BODIES(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ, countPtr);
        changing_to_binary(catalogFile, bodyNames, bodyTypes, bodyMagnitudes,
                            bodyX, bodyY, bodyZ, bodyCount);
    }
    search_by_name(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ, bodyCount);

    cout << "Logged in as " << userName << " [" << Role(role) << "]\n";

    int choice = 0;
    do {
        cout << "\n1. Catalog Overview\n"
             << "2. Search by Name (Recursive Binary Search)\n"
             << "3. Search by Type\n"
             << "4. Register Celestial Body (X, Y, Z)\n"
             << "5. Update Telemetry\n"
             << "6. Exit & Save Binary Catalog\n"
             << "Choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                view_bodies(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ, bodyCount);
                break;
            case 2: {
                string name;
                cout << "Search name: ";
                cin >> name;
                cin.ignore();
                search_by_name(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ, bodyCount);
                int idx = search_by_binary(bodyNames, 0, bodyCount - 1, name);
                if (idx != -1) {
                    cout << "Found: " << bodyNames[idx]
                         << " (" << bodyTypes[idx] << ")"
                         << " | Mag: " << bodyMagnitudes[idx]
                         << " | XYZ: (" << bodyX[idx] << ", " << bodyY[idx] << ", " << bodyZ[idx] << ")\n";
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
                search_by_type(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ, bodyCount, type);
                break;
            }
            case 4:
                registerBody(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ,
                             bodyCount, role, catalogFile);
                break;
            case 5:
                updateTelemetry(bodyNames, bodyTypes, bodyMagnitudes, bodyX, bodyY, bodyZ,
                                bodyCount, role, catalogFile);
                break;
            case 6:
                changing_to_binary(catalogFile, bodyNames, bodyTypes, bodyMagnitudes,
                                    bodyX, bodyY, bodyZ, bodyCount);
                cout << "Binary catalog saved and exited.\n";
                break;
            default:
                cout << "Invalid choice.\n";
                break;
        }
    } while (choice != 6);

    return 0;
}