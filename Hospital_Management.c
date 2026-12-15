#include <stdio.h>
#include <stdlib.h>

// --- LINKED LIST NODE STRUCTURES ---
struct Doctor {
    int id;
    char name[50];
    int age;
    char expertise[50];
    int capacity;
    int currentPatients;
    struct Doctor *next;
};

struct Nurse {
    int id;
    char name[50];
    int age;
    int capacity;
    int currentPatients;
    struct Nurse *next;
};

struct Patient {
    int id;
    char name[50];
    int age;
    char disease[50];
    char status[50];
    int buildingNo;
    int roomNo;
    int wardNo;
    int doctorId;
    int nurseId;
    int active; // 1 = in hospital, 0 = discharged
    struct Patient *next;
};

struct Building {
    int buildingNum;
    char name[50];
    struct Building *next;
};

struct Room {
    int buildingNum;
    int roomNum;
    char name[50];
    struct Room *next;
};

struct Ward {
    int buildingNum;
    int roomNum;
    int wardNum;
    int capacity;
    int availableBeds;
    struct Ward *next;
};

// --- GLOBAL HEAD POINTERS ---
struct Doctor *docHead = NULL;
struct Nurse *nurseHead = NULL;
struct Patient *patHead = NULL;
struct Building *buildHead = NULL;
struct Room *roomHead = NULL;
struct Ward *wardHead = NULL;

// --- SAFE INPUT HELPERS ---
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clearInputBuffer();
            return value;
        }
        printf("Invalid input. Please enter a valid number.\n");
        clearInputBuffer();
    }
}

void readString(const char *prompt, char *buffer) {
    printf("%s", prompt);
    scanf("%49s", buffer);
    clearInputBuffer();
}

// --- CASE-INSENSITIVE STRING COMPARE ---
char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') return c + ('a' - 'A');
    return c;
}

int isSameStringIgnoreCase(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (toLowerChar(a[i]) != toLowerChar(b[i])) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

// --- LOOKUP HELPERS ---
struct Doctor* findDoctor(int id) {
    struct Doctor *temp = docHead;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

struct Patient* findPatient(int id) {
    struct Patient *temp = patHead;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

struct Building* findBuilding(int buildingNum) {
    struct Building *temp = buildHead;
    while (temp != NULL) {
        if (temp->buildingNum == buildingNum) return temp;
        temp = temp->next;
    }
    return NULL;
}

struct Room* findRoom(int buildingNum, int roomNum) {
    struct Room *temp = roomHead;
    while (temp != NULL) {
        if (temp->buildingNum == buildingNum && temp->roomNum == roomNum) return temp;
        temp = temp->next;
    }
    return NULL;
}

struct Ward* findWard(int buildingNum, int roomNum, int wardNum) {
    struct Ward *temp = wardHead;
    while (temp != NULL) {
        if (temp->buildingNum == buildingNum &&
            temp->roomNum == roomNum &&
            temp->wardNum == wardNum) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

// --- LINKED LIST INSERT HELPERS ---
void insertDoctorNode(struct Doctor *newNode) {
    newNode->next = NULL;
    if (docHead == NULL) {
        docHead = newNode;
        return;
    }
    struct Doctor *temp = docHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

void insertNurseNode(struct Nurse *newNode) {
    newNode->next = NULL;
    if (nurseHead == NULL) {
        nurseHead = newNode;
        return;
    }
    struct Nurse *temp = nurseHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

void insertPatientNode(struct Patient *newNode) {
    newNode->next = NULL;
    if (patHead == NULL) {
        patHead = newNode;
        return;
    }
    struct Patient *temp = patHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

void insertBuildingNode(struct Building *newNode) {
    newNode->next = NULL;
    if (buildHead == NULL) {
        buildHead = newNode;
        return;
    }
    struct Building *temp = buildHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

void insertRoomNode(struct Room *newNode) {
    newNode->next = NULL;
    if (roomHead == NULL) {
        roomHead = newNode;
        return;
    }
    struct Room *temp = roomHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

void insertWardNode(struct Ward *newNode) {
    newNode->next = NULL;
    if (wardHead == NULL) {
        wardHead = newNode;
        return;
    }
    struct Ward *temp = wardHead;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

// --- FILE SAVE / UPDATE FUNCTIONS ---
void saveDoctorToFile(struct Doctor *d) {
    FILE *fp = fopen("doctors.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d %s %d %s %d\n", d->id, d->name, d->age, d->expertise, d->capacity);
        fclose(fp);
    }
}

void saveNurseToFile(struct Nurse *n) {
    FILE *fp = fopen("nurses.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d %s %d %d\n", n->id, n->name, n->age, n->capacity);
        fclose(fp);
    }
}

void saveBuildingToFile(struct Building *b) {
    FILE *fp = fopen("buildings.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d %s\n", b->buildingNum, b->name);
        fclose(fp);
    }
}

void saveRoomToFile(struct Room *r) {
    FILE *fp = fopen("rooms.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%d %d %s\n", r->buildingNum, r->roomNum, r->name);
        fclose(fp);
    }
}

void updateWardsFile() {
    FILE *fp = fopen("wards.txt", "w");
    struct Ward *temp = wardHead;
    if (fp != NULL) {
        while (temp != NULL) {
            fprintf(fp, "%d %d %d %d %d\n", temp->buildingNum, temp->roomNum,
                    temp->wardNum, temp->capacity, temp->availableBeds);
            temp = temp->next;
        }
        fclose(fp);
    }
}

void updatePatientsFile() {
    FILE *fp = fopen("patients.txt", "w");
    struct Patient *temp = patHead;
    if (fp != NULL) {
        while (temp != NULL) {
            fprintf(fp, "%d %s %d %s %s %d %d %d %d %d %d\n",
                    temp->id, temp->name, temp->age,
                    temp->disease, temp->status,
                    temp->buildingNo, temp->roomNo, temp->wardNo,
                    temp->doctorId, temp->nurseId, temp->active);
            temp = temp->next;
        }
        fclose(fp);
    }
}

// --- LOAD ALL DATA ON STARTUP ---
void loadData() {
    FILE *fp = fopen("doctors.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Doctor *d = (struct Doctor *)malloc(sizeof(struct Doctor));
            if (d == NULL) break;
            if (fscanf(fp, "%d %49s %d %49s %d", &d->id, d->name, &d->age, d->expertise, &d->capacity) != 5) {
                free(d);
                break;
            }
            d->currentPatients = 0;
            insertDoctorNode(d);
        }
        fclose(fp);
    }

    fp = fopen("nurses.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Nurse *n = (struct Nurse *)malloc(sizeof(struct Nurse));
            if (n == NULL) break;
            if (fscanf(fp, "%d %49s %d %d", &n->id, n->name, &n->age, &n->capacity) != 4) {
                free(n);
                break;
            }
            n->currentPatients = 0;
            insertNurseNode(n);
        }
        fclose(fp);
    }

    fp = fopen("buildings.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Building *b = (struct Building *)malloc(sizeof(struct Building));
            if (b == NULL) break;
            if (fscanf(fp, "%d %49s", &b->buildingNum, b->name) != 2) {
                free(b);
                break;
            }
            insertBuildingNode(b);
        }
        fclose(fp);
    }

    fp = fopen("rooms.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Room *r = (struct Room *)malloc(sizeof(struct Room));
            if (r == NULL) break;
            if (fscanf(fp, "%d %d %49s", &r->buildingNum, &r->roomNum, r->name) != 3) {
                free(r);
                break;
            }
            insertRoomNode(r);
        }
        fclose(fp);
    }

    fp = fopen("wards.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Ward *w = (struct Ward *)malloc(sizeof(struct Ward));
            if (w == NULL) break;
            if (fscanf(fp, "%d %d %d %d %d", &w->buildingNum, &w->roomNum,
                       &w->wardNum, &w->capacity, &w->availableBeds) != 5) {
                free(w);
                break;
            }
            insertWardNode(w);
        }
        fclose(fp);
    }

    fp = fopen("patients.txt", "r");
    if (fp != NULL) {
        while (1) {
            struct Patient *p = (struct Patient *)malloc(sizeof(struct Patient));
            if (p == NULL) break;
            if (fscanf(fp, "%d %49s %d %49s %49s %d %d %d %d %d %d",
                       &p->id, p->name, &p->age, p->disease, p->status,
                       &p->buildingNo, &p->roomNo, &p->wardNo,
                       &p->doctorId, &p->nurseId, &p->active) != 11) {
                free(p);
                break;
            }
            insertPatientNode(p);
        }
        fclose(fp);
    }

    // Restore current patient counts for doctors and nurses from loaded active patients
    struct Patient *p = patHead;
    while (p != NULL) {
        if (p->active == 1) {
            struct Doctor *d = findDoctor(p->doctorId);
            if (d != NULL) d->currentPatients++;

            struct Nurse *n = findNurse(p->nurseId);
            if (n != NULL) n->currentPatients++;
        }
        p = p->next;
    }
}

// --- HOSPITAL FUNCTIONS ---
void addDoctor() {
    int id = readInt("Enter Doctor's ID: ");
    if (id <= 0 || findDoctor(id) != NULL) {
        printf("Error: Doctor ID must be positive and unique.\n");
        return;
    }

    int age = readInt("Enter Doctor's age: ");
    int capacity = readInt("Enter Doctor's patient capacity: ");
    if (age <= 0 || capacity <= 0) {
        printf("Error: Age and capacity must be positive numbers.\n");
        return;
    }

    struct Doctor *d = (struct Doctor *)malloc(sizeof(struct Doctor));
    if (d == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    d->id = id;
    d->age = age;
    d->capacity = capacity;
    d->currentPatients = 0;
    readString("Enter Doctor's name (use_underscores): ", d->name);
    readString("Enter Doctor's specialization/disease expertise: ", d->expertise);

    insertDoctorNode(d);
    saveDoctorToFile(d);
    printf("Doctor added and saved to doctors.txt.\n");
}

void addNurse() {
    int id = readInt("Enter Nurse's ID: ");
    if (id <= 0 || findNurse(id) != NULL) {
        printf("Error: Nurse ID must be positive and unique.\n");
        return;
    }

    int age = readInt("Enter Nurse's age: ");
    int capacity = readInt("Enter Nurse's patient capacity: ");
    if (age <= 0 || capacity <= 0) {
        printf("Error: Age and capacity must be positive numbers.\n");
        return;
    }

    struct Nurse *n = (struct Nurse *)malloc(sizeof(struct Nurse));
    if (n == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    n->id = id;
    n->age = age;
    n->capacity = capacity;
    n->currentPatients = 0;
    readString("Enter Nurse's name (use_underscores): ", n->name);

    insertNurseNode(n);
    saveNurseToFile(n);
    printf("Nurse added and saved to nurses.txt.\n");
}

void addPatient() {
    int id = readInt("Enter Patient's ID: ");
    if (id <= 0 || findPatient(id) != NULL) {
        printf("Error: Patient ID must be positive and unique.\n");
        return;
    }

    int age = readInt("Enter Patient's age: ");
    if (age < 0) {
        printf("Error: Age cannot be negative.\n");
        return;
    }

    struct Patient *p = (struct Patient *)malloc(sizeof(struct Patient));
    if (p == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    p->id = id;
    p->age = age;
    readString("Enter Patient's name (use_underscores): ", p->name);
    readString("Enter Patient's disease: ", p->disease);
    readString("Enter Patient's condition: ", p->status);

    p->buildingNo = -1;
    p->roomNo = -1;
    p->wardNo = -1;
    p->doctorId = -1;
    p->nurseId = -1;
    p->active = 1;

    insertPatientNode(p);
    updatePatientsFile();
    printf("Patient added and saved to patients.txt.\n");
}

void addBuilding() {
    int bNum = readInt("Enter Building number: ");
    if (bNum <= 0 || findBuilding(bNum) != NULL) {
        printf("Error: Building number must be positive and unique.\n");
        return;
    }

    struct Building *b = (struct Building *)malloc(sizeof(struct Building));
    if (b == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    b->buildingNum = bNum;
    readString("Enter Building name (use_underscores): ", b->name);

    insertBuildingNode(b);
    saveBuildingToFile(b);
    printf("Building added and saved to buildings.txt.\n");
}

void addRoom() {
    int bNum = readInt("Enter Building number: ");
    if (findBuilding(bNum) == NULL) {
        printf("Error: Building #%d does not exist.\n", bNum);
        return;
    }

    int rNum = readInt("Enter Room number: ");
    if (rNum <= 0 || findRoom(bNum, rNum) != NULL) {
        printf("Error: Room number must be positive and unique within Building #%d.\n", bNum);
        return;
    }

    struct Room *r = (struct Room *)malloc(sizeof(struct Room));
    if (r == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    r->buildingNum = bNum;
    r->roomNum = rNum;
    readString("Enter Room name (use_underscores): ", r->name);

    insertRoomNode(r);
    saveRoomToFile(r);
    printf("Room added and saved to rooms.txt.\n");
}

void addWard() {
    int bNum = readInt("Enter Building number: ");
    int rNum = readInt("Enter Room number: ");
    if (findRoom(bNum, rNum) == NULL) {
        printf("Error: Room #%d in Building #%d does not exist.\n", rNum, bNum);
        return;
    }

    int wNum = readInt("Enter Ward number: ");
    if (wNum <= 0 || findWard(bNum, rNum, wNum) != NULL) {
        printf("Error: Ward number must be positive and unique within that room.\n");
        return;
    }

    int capacity = readInt("Enter Ward capacity: ");
    int availableBeds = readInt("Enter Available beds: ");
    if (capacity <= 0 || availableBeds < 0 || availableBeds > capacity) {
        printf("Error: Available beds must be between 0 and ward capacity (%d).\n", capacity);
        return;
    }

    struct Ward *w = (struct Ward *)malloc(sizeof(struct Ward));
    if (w == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    w->buildingNum = bNum;
    w->roomNum = rNum;
    w->wardNum = wNum;
    w->capacity = capacity;
    w->availableBeds = availableBeds;

    insertWardNode(w);
    updateWardsFile();
    printf("Ward added and saved to wards.txt.\n");
}

void admitPatient() {
    int pid = readInt("Enter Patient's ID: ");
    struct Patient *p = findPatient(pid);
    if (p == NULL || p->active == 0) {
        printf("Active patient not found!\n");
        return;
    }

    int bno = readInt("Enter Building number: ");
    int rno = readInt("Enter Room number: ");
    int wno = readInt("Enter Ward number: ");

    struct Ward *newWard = findWard(bno, rno, wno);
    if (newWard == NULL) {
        printf("Building, Room, or Ward not found.\n");
        return;
    }

    // Prevent admitting to the exact same ward they are already in
    if (p->buildingNo == bno && p->roomNo == rno && p->wardNo == wno) {
        printf("Patient %s is already admitted to this ward.\n", p->name);
        return;
    }

    if (newWard->availableBeds <= 0) {
        printf("No available beds in this ward.\n");
        return;
    }

    // Free the old bed if transferring from another ward
    if (p->wardNo != -1) {
        struct Ward *oldWard = findWard(p->buildingNo, p->roomNo, p->wardNo);
        if (oldWard != NULL && oldWard->availableBeds < oldWard->capacity) {
            oldWard->availableBeds++;
        }
    }

    p->buildingNo = bno;
    p->roomNo = rno;
    p->wardNo = wno;
    newWard->availableBeds--;

    updatePatientsFile();
    updateWardsFile();
    printf("Patient %s admitted to B-%d R-%d W-%d and files updated.\n",
           p->name, bno, rno, wno);
}

void assignDoctor() {
    int did = readInt("Enter Doctor's ID: ");
    int pid = readInt("Enter Patient's ID: ");

    struct Doctor *newDoc = findDoctor(did);
    struct Patient *p = findPatient(pid);

    if (newDoc == NULL || p == NULL || p->active == 0) {
        printf("Doctor or active Patient not found.\n");
        return;
    }

    if (p->doctorId == did) {
        printf("Dr. %s is already assigned to this patient.\n", newDoc->name);
        return;
    }

    if (newDoc->currentPatients >= newDoc->capacity) {
        printf("Doctor is at full capacity.\n");
        return;
    }

    // Release slot from previous doctor if re-assigning
    if (p->doctorId != -1) {
        struct Doctor *oldDoc = findDoctor(p->doctorId);
        if (oldDoc != NULL && oldDoc->currentPatients > 0) {
            oldDoc->currentPatients--;
        }
    }

    p->doctorId = did;
    newDoc->currentPatients++;
    updatePatientsFile();
    printf("Doctor assigned and patients.txt updated.\n");
}

void assignNurse() {
    int nid = readInt("Enter Nurse's ID: ");
    int pid = readInt("Enter Patient's ID: ");

    struct Nurse *newNurse = findNurse(nid);
    struct Patient *p = findPatient(pid);

    if (newNurse == NULL || p == NULL || p->active == 0) {
        printf("Nurse or active Patient not found.\n");
        return;
    }

    if (p->nurseId == nid) {
        printf("Nurse %s is already assigned to this patient.\n", newNurse->name);
        return;
    }

    if (newNurse->currentPatients >= newNurse->capacity) {
        printf("Nurse is at full capacity.\n");
        return;
    }

    // Release slot from previous nurse if re-assigning
    if (p->nurseId != -1) {
        struct Nurse *oldNurse = findNurse(p->nurseId);
        if (oldNurse != NULL && oldNurse->currentPatients > 0) {
            oldNurse->currentPatients--;
        }
    }

    p->nurseId = nid;
    newNurse->currentPatients++;
    updatePatientsFile();
    printf("Nurse assigned and patients.txt updated.\n");
}

void removePatient() {
    struct Patient *p = patHead;
    int anyActive = 0;

    printf("Active Patients:\n");
    while (p != NULL) {
        if (p->active == 1) {
            printf("ID: %d | Name: %s | Disease: %s\n", p->id, p->name, p->disease);
            anyActive = 1;
        }
        p = p->next;
    }

    if (!anyActive) {
        printf("No active patients to discharge.\n");
        return;
    }

    int pid = readInt("Enter Patient's ID to discharge: ");
    p = findPatient(pid);

    if (p != NULL && p->active == 1) {
        p->active = 0;

        struct Doctor *d = findDoctor(p->doctorId);
        if (d != NULL && d->currentPatients > 0) d->currentPatients--;

        struct Nurse *n = findNurse(p->nurseId);
        if (n != NULL && n->currentPatients > 0) n->currentPatients--;

        if (p->wardNo != -1) {
            struct Ward *w = findWard(p->buildingNo, p->roomNo, p->wardNo);
            if (w != NULL && w->availableBeds < w->capacity) {
                w->availableBeds++;
            }
        }

        p->doctorId = -1;
        p->nurseId = -1;
        p->buildingNo = -1;
        p->roomNo = -1;
        p->wardNo = -1;

        updatePatientsFile();
        updateWardsFile();
        printf("Patient %d discharged and files updated.\n", pid);
        return;
    }

    printf("Active patient not found.\n");
}

void recommendDoctor() {
    char disease[50];
    int found = 0;
    readString("Enter disease to find the best doctor: ", disease);

    printf("\nRecommended Doctors for %s:\n", disease);
    struct Doctor *d = docHead;
    while (d != NULL) {
        if (isSameStringIgnoreCase(d->expertise, disease)) {
            printf("- Dr. %s (ID: %d) | Free Slots: %d/%d\n",
                   d->name, d->id, d->capacity - d->currentPatients, d->capacity);
            found = 1;
        }
        d = d->next;
    }
    if (!found) {
        printf("No specialist doctor found for %s.\n", disease);
    }
}

void viewAllRecords() {
    printf("\n--- BUILDINGS ---\n");
    struct Building *b = buildHead;
    while (b != NULL) {
        printf("Building #%d: %s\n", b->buildingNum, b->name);
        b = b->next;
    }

    printf("\n--- ROOMS ---\n");
    struct Room *r = roomHead;
    while (r != NULL) {
        printf("B-%d | Room #%d: %s\n", r->buildingNum, r->roomNum, r->name);
        r = r->next;
    }

    printf("\n--- WARDS ---\n");
    struct Ward *w = wardHead;
    while (w != NULL) {
        printf("B-%d R-%d | Ward #%d | Available Beds: %d/%d\n",
               w->buildingNum, w->roomNum, w->wardNum, w->availableBeds, w->capacity);
        w = w->next;
    }

    printf("\n--- DOCTORS ---\n");
    struct Doctor *d = docHead;
    while (d != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Expertise: %s | Load: %d/%d\n",
               d->id, d->name, d->age, d->expertise, d->currentPatients, d->capacity);
        d = d->next;
    }

    printf("\n--- NURSES ---\n");
    struct Nurse *n = nurseHead;
    while (n != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Load: %d/%d\n",
               n->id, n->name, n->age, n->currentPatients, n->capacity);
        n = n->next;
    }

    printf("\n--- ACTIVE PATIENTS ---\n");
    struct Patient *p = patHead;
    while (p != NULL) {
        if (p->active == 1) {
            printf("ID: %d | Name: %s | Disease: %s | DocID: %d | NurseID: %d | B-%d R-%d W-%d\n",
                   p->id, p->name, p->disease, p->doctorId, p->nurseId,
                   p->buildingNo, p->roomNo, p->wardNo);
        }
        p = p->next;
    }
}

// --- CLEANUP MEMORY ON EXIT ---
void freeAllMemory() {
    while (docHead != NULL) {
        struct Doctor *tmp = docHead;
        docHead = docHead->next;
        free(tmp);
    }
    while (nurseHead != NULL) {
        struct Nurse *tmp = nurseHead;
        nurseHead = nurseHead->next;
        free(tmp);
    }
    while (patHead != NULL) {
        struct Patient *tmp = patHead;
        patHead = patHead->next;
        free(tmp);
    }
    while (buildHead != NULL) {
        struct Building *tmp = buildHead;
        buildHead = buildHead->next;
        free(tmp);
    }
    while (roomHead != NULL) {
        struct Room *tmp = roomHead;
        roomHead = roomHead->next;
        free(tmp);
    }
    while (wardHead != NULL) {
        struct Ward *tmp = wardHead;
        wardHead = wardHead->next;
        free(tmp);
    }
}

// --- MAIN MENU ---
int main() {
    loadData();
    int select = -1;

    printf("Welcome to Gollamari General Hospital, Gollamari, Khulna\n");

    while (select != 0) {
        printf("\n-------------------------\n");
        printf("1. Add Doctor\n");
        printf("2. Add Nurse\n");
        printf("3. Add Patient\n");
        printf("4. Add Building\n");
        printf("5. Add Room\n");
        printf("6. Add Ward\n");
        printf("7. Admit Patient\n");
        printf("8. Assign Doctor\n");
        printf("9. Assign Nurse\n");
        printf("10. Discharge Patient\n");
        printf("11. Find Best Doctor for a Disease\n");
        printf("12. View All Records\n");
        printf("0. Exit\n");
        printf("-------------------------\n");

        select = readInt("Choose an option: ");

        if (select == 1) addDoctor();
        else if (select == 2) addNurse();
        else if (select == 3) addPatient();
        else if (select == 4) addBuilding();
        else if (select == 5) addRoom();
        else if (select == 6) addWard();
        else if (select == 7) admitPatient();
        else if (select == 8) assignDoctor();
        else if (select == 9) assignNurse();
        else if (select == 10) removePatient();
        else if (select == 11) recommendDoctor();
        else if (select == 12) viewAllRecords();
        else if (select == 0) printf("Exiting...\n");
        else printf("Invalid option. Please try again.\n");
    }

    freeAllMemory();
    return 0;
}