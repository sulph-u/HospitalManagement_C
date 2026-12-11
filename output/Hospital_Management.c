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

// --- BASIC STRING COMPARE (Avoids string.h) ---
int isSameString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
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
            if (fscanf(fp, "%d %s %d %s %d", &d->id, d->name, &d->age, d->expertise, &d->capacity) != 5) {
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
            if (fscanf(fp, "%d %s %d %d", &n->id, n->name, &n->age, &n->capacity) != 4) {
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
            if (fscanf(fp, "%d %s", &b->buildingNum, b->name) != 2) {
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
            if (fscanf(fp, "%d %d %s", &r->buildingNum, &r->roomNum, r->name) != 3) {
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
            if (fscanf(fp, "%d %s %d %s %s %d %d %d %d %d %d",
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
            struct Doctor *d = docHead;
            while (d != NULL) {
                if (d->id == p->doctorId) d->currentPatients++;
                d = d->next;
            }
            struct Nurse *n = nurseHead;
            while (n != NULL) {
                if (n->id == p->nurseId) n->currentPatients++;
                n = n->next;
            }
        }
        p = p->next;
    }
}

// --- HOSPITAL FUNCTIONS ---
void addDoctor() {
    struct Doctor *d = (struct Doctor *)malloc(sizeof(struct Doctor));
    printf("Enter Doctor's name (use_underscores): ");
    scanf("%s", d->name);
    printf("Enter Doctor's ID: ");
    scanf("%d", &d->id);
    printf("Enter Doctor's age: ");
    scanf("%d", &d->age);
    printf("Enter Doctor's patient capacity: ");
    scanf("%d", &d->capacity);
    printf("Enter Doctor's specialization/disease expertise: ");
    scanf("%s", d->expertise);
    d->currentPatients = 0;

    insertDoctorNode(d);
    saveDoctorToFile(d);
    printf("Doctor added and saved to doctors.txt.\n");
}

void addNurse() {
    struct Nurse *n = (struct Nurse *)malloc(sizeof(struct Nurse));
    printf("Enter Nurse's name (use_underscores): ");
    scanf("%s", n->name);
    printf("Enter Nurse's ID: ");
    scanf("%d", &n->id);
    printf("Enter Nurse's age: ");
    scanf("%d", &n->age);
    printf("Enter Nurse's patient capacity: ");
    scanf("%d", &n->capacity);
    n->currentPatients = 0;

    insertNurseNode(n);
    saveNurseToFile(n);
    printf("Nurse added and saved to nurses.txt.\n");
}

void addPatient() {
    struct Patient *p = (struct Patient *)malloc(sizeof(struct Patient));
    printf("Enter Patient's name (use_underscores): ");
    scanf("%s", p->name);
    printf("Enter Patient's ID: ");
    scanf("%d", &p->id);
    printf("Enter Patient's age: ");
    scanf("%d", &p->age);
    printf("Enter Patient's disease: ");
    scanf("%s", p->disease);
    printf("Enter Patient's condition: ");
    scanf("%s", p->status);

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
    struct Building *b = (struct Building *)malloc(sizeof(struct Building));
    printf("Enter Building number: ");
    scanf("%d", &b->buildingNum);
    printf("Enter Building name (use_underscores): ");
    scanf("%s", b->name);

    insertBuildingNode(b);
    saveBuildingToFile(b);
    printf("Building added and saved to buildings.txt.\n");
}

void addRoom() {
    struct Room *r = (struct Room *)malloc(sizeof(struct Room));
    printf("Enter Building number: ");
    scanf("%d", &r->buildingNum);
    printf("Enter Room number: ");
    scanf("%d", &r->roomNum);
    printf("Enter Room name (use_underscores): ");
    scanf("%s", r->name);

    insertRoomNode(r);
    saveRoomToFile(r);
    printf("Room added and saved to rooms.txt.\n");
}

void addWard() {
    struct Ward *w = (struct Ward *)malloc(sizeof(struct Ward));
    printf("Enter Building number: ");
    scanf("%d", &w->buildingNum);
    printf("Enter Room number: ");
    scanf("%d", &w->roomNum);
    printf("Enter Ward number: ");
    scanf("%d", &w->wardNum);
    printf("Enter Ward capacity: ");
    scanf("%d", &w->capacity);
    printf("Enter Available beds: ");
    scanf("%d", &w->availableBeds);

    insertWardNode(w);
    updateWardsFile();
    printf("Ward added and saved to wards.txt.\n");
}

void admitPatient() {
    int pid, bno, rno, wno;
    printf("Enter Patient's ID: ");
    scanf("%d", &pid);
    printf("Enter Building number: ");
    scanf("%d", &bno);
    printf("Enter Room number: ");
    scanf("%d", &rno);
    printf("Enter Ward number: ");
    scanf("%d", &wno);

    struct Patient *p = patHead;
    while (p != NULL) {
        if (p->id == pid && p->active == 1) break;
        p = p->next;
    }
    if (p == NULL) {
        printf("Patient not found!\n");
        return;
    }

    struct Ward *w = wardHead;
    while (w != NULL) {
        if (w->buildingNum == bno && w->roomNum == rno && w->wardNum == wno) {
            if (w->availableBeds > 0) {
                p->buildingNo = bno;
                p->roomNo = rno;
                p->wardNo = wno;
                w->availableBeds--;
                updatePatientsFile();
                updateWardsFile();
                printf("Patient %s admitted and files updated.\n", p->name);
            } else {
                printf("No available beds in this ward.\n");
            }
            return;
        }
        w = w->next;
    }
    printf("Building, Room, or Ward not found.\n");
}

void assignDoctor() {
    int did, pid;
    printf("Enter Doctor's ID: ");
    scanf("%d", &did);
    printf("Enter Patient's ID: ");
    scanf("%d", &pid);

    struct Doctor *d = docHead;
    while (d != NULL && d->id != did) d = d->next;

    struct Patient *p = patHead;
    while (p != NULL && !(p->id == pid && p->active == 1)) p = p->next;

    if (d == NULL || p == NULL) {
        printf("Doctor or Patient not found.\n");
        return;
    }

    if (d->currentPatients < d->capacity) {
        p->doctorId = did;
        d->currentPatients++;
        updatePatientsFile();
        printf("Doctor assigned and patients.txt updated.\n");
    } else {
        printf("Doctor is at full capacity.\n");
    }
}

void assignNurse() {
    int nid, pid;
    printf("Enter Nurse's ID: ");
    scanf("%d", &nid);
    printf("Enter Patient's ID: ");
    scanf("%d", &pid);

    struct Nurse *n = nurseHead;
    while (n != NULL && n->id != nid) n = n->next;

    struct Patient *p = patHead;
    while (p != NULL && !(p->id == pid && p->active == 1)) p = p->next;

    if (n == NULL || p == NULL) {
        printf("Nurse or Patient not found.\n");
        return;
    }

    if (n->currentPatients < n->capacity) {
        p->nurseId = nid;
        n->currentPatients++;
        updatePatientsFile();
        printf("Nurse assigned and patients.txt updated.\n");
    } else {
        printf("Nurse is at full capacity.\n");
    }
}

void removePatient() {
    int pid;
    struct Patient *p = patHead;
    printf("Active Patients:\n");
    while (p != NULL) {
        if (p->active == 1) {
            printf("ID: %d | Name: %s | Disease: %s\n", p->id, p->name, p->disease);
        }
        p = p->next;
    }

    printf("Enter Patient's ID to remove: ");
    scanf("%d", &pid);

    p = patHead;
    while (p != NULL) {
        if (p->id == pid && p->active == 1) {
            p->active = 0;

            struct Doctor *d = docHead;
            while (d != NULL) {
                if (d->id == p->doctorId) d->currentPatients--;
                d = d->next;
            }

            struct Nurse *n = nurseHead;
            while (n != NULL) {
                if (n->id == p->nurseId) n->currentPatients--;
                n = n->next;
            }

            struct Ward *w = wardHead;
            while (w != NULL) {
                if (w->buildingNum == p->buildingNo &&
                    w->roomNum == p->roomNo &&
                    w->wardNum == p->wardNo) {
                    w->availableBeds++;
                }
                w = w->next;
            }

            updatePatientsFile();
            updateWardsFile();
            printf("Patient %d released and files updated.\n", pid);
            return;
        }
        p = p->next;
    }
    printf("Patient not found.\n");
}

void recommendDoctor() {
    char disease[50];
    int found = 0;
    printf("Enter disease to find the best doctor: ");
    scanf("%s", disease);

    printf("\nRecommended Doctors for %s:\n", disease);
    struct Doctor *d = docHead;
    while (d != NULL) {
        if (isSameString(d->expertise, disease)) {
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

    printf("\n--- DOCTORS ---\n");
    struct Doctor *d = docHead;
    while (d != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Expertise: %s | Capacity: %d/%d\n",
               d->id, d->name, d->age, d->expertise, d->currentPatients, d->capacity);
        d = d->next;
    }

    printf("\n--- NURSES ---\n");
    struct Nurse *n = nurseHead;
    while (n != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Capacity: %d/%d\n",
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
        printf("10. Remove Patient\n");
        printf("11. Find Best Doctor for a Disease\n");
        printf("12. View All Records\n");
        printf("0. Exit\n");
        printf("-------------------------\n");
        printf("Choose an option: ");
        scanf("%d", &select);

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

    return 0;
}