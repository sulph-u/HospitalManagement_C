#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Patient {
    int id;
    char name[100];
    int age;
    char disease[100];
    char doctor[100];
    int room_no;
    float bill;
    struct Patient *next;
    struct Patient *prev;
};

struct Doctor {
    char name[100];
    char specialty[100];
    int patient_count;
    float fee;
    struct Doctor *next;
    struct Doctor *prev;
};

struct Patient *start = NULL;
struct Patient *end = NULL;
struct Doctor *dr_start = NULL;
struct Doctor *dr_end = NULL;

void addDrList(struct Doctor *dr) {
    if (dr_start == NULL) {
        dr_start = dr;
        dr_end = dr;
    } else {
        dr_end->next = dr;
        dr->prev = dr_end;
        dr_end = dr;
    }
}

void saveDrFile() {
    FILE *fdr = fopen("doctors.txt", "w");
    struct Doctor *d = dr_start;
    while (d != NULL) {
        fprintf(fdr, "%s|%s|%d|%.2f\n", d->name, d->specialty, d->patient_count, d->fee);
        d = d->next;
    }
    fclose(fdr);
}

void readDrFile() {
    FILE *fdr = fopen("doctors.txt", "r");
    if (fdr == NULL) return;
    while (1) {
        struct Doctor *dr = (struct Doctor *)malloc(sizeof(struct Doctor));
        dr->next = NULL;
        dr->prev = NULL;
        if (fscanf(fdr, " %[^|]|%[^|]|%d|%f", dr->name, dr->specialty, &dr->patient_count, &dr->fee) != 4) {
            free(dr);
            break;
        }
        addDrList(dr);
    }
    fclose(fdr);
}

void updateDrCount(char drName[], int change) {
    struct Doctor *dr = dr_start;
    while (dr != NULL) {
        if (strcmp(dr->name, drName) == 0) {
            dr->patient_count += change;
            saveDrFile();
            return;
        }
        dr = dr->next;
    }
}

void addDoctor() {
    struct Doctor *dr = (struct Doctor *)malloc(sizeof(struct Doctor));
    dr->next = NULL;
    dr->prev = NULL;
    dr->patient_count = 0;

    printf("\nDoctor Name: ");
    scanf(" %[^\n]", dr->name);
    printf("Specialty/Disease Expertise: ");
    scanf(" %[^\n]", dr->specialty);
    printf("Visit Fee: ");
    scanf("%f", &dr->fee);

    addDrList(dr);
    saveDrFile();
    printf("Doctor added.\n");
}

void displayAllDocs() {
    if (dr_start == NULL) {
        printf("\nNo doctors found.\n");
        return;
    }
    printf("\n--- DOCTORS ---\n");
    struct Doctor *dr = dr_start;
    while (dr != NULL) {
        printf("Name: %s | Specialty: %s | Patients: %d | Fee: %.2f\n",
               dr->name, dr->specialty, dr->patient_count, dr->fee);
        dr = dr->next;
    }
}

void recommendDoctor() {
    char sp[100];
    printf("\nEnter Disease/Specialty: ");
    scanf(" %[^\n]", sp);

    struct Doctor *dr = dr_start;
    struct Doctor *best = NULL;
    int max = -1;

    while (dr != NULL) {
        if (strcmp(dr->specialty, sp) == 0 && dr->patient_count > max) {
            max = dr->patient_count;
            best = dr;
        }
        dr = dr->next;
    }

    if (best == NULL) {
        printf("No doctor found for %s.\n", sp);
    } else {
        printf("Best Doctor in %s: %s (Patients: %d | Fee: %.2f)\n",
               sp, best->name, best->patient_count, best->fee);
    }
}

void addPatList(struct Patient *p) {
    if (start == NULL) {
        start = p;
        end = p;
    } else {
        end->next = p;
        p->prev = end;
        end = p;
    }
}

void savePatFile() {
    FILE *fpat = fopen("patients.txt", "w");
    struct Patient *p = start;
    while (p != NULL) {
        fprintf(fpat, "%s|%d|%d|%s|%s|%d|%.2f\n",
                p->name, p->id, p->age, p->disease, p->doctor, p->room_no, p->bill);
        p = p->next;
    }
    fclose(fpat);
}

void readPatFile() {
    FILE *fp = fopen("patients.txt", "r");
    if (fp == NULL) return;
    while (1) {
        struct Patient *pat = (struct Patient *)malloc(sizeof(struct Patient));
        pat->next = NULL;
        pat->prev = NULL;
        if (fscanf(fp, " %[^|]|%d|%d|%[^|]|%[^|]|%d|%f",
                   pat->name, &pat->id, &pat->age, pat->disease,
                   pat->doctor, &pat->room_no, &pat->bill) != 7) {
            free(pat);
            break;
        }
        addPatList(pat);
    }
    fclose(fp);
}

void admitPatient() {
    struct Patient *p = (struct Patient *)malloc(sizeof(struct Patient));
    p->next = NULL;
    p->prev = NULL;

    printf("\nPatient ID: ");
    scanf("%d", &p->id);
    printf("Patient Name: ");
    scanf(" %[^\n]", p->name);
    printf("Patient Age: ");
    scanf("%d", &p->age);
    printf("Disease: ");
    scanf(" %[^\n]", p->disease);
    printf("Room No: ");
    scanf("%d", &p->room_no);
    printf("Room Rent: ");
    scanf("%f", &p->bill);
    strcpy(p->doctor, "Dr Not Assigned");

    addPatList(p);
    savePatFile();
    printf("Patient admitted successfully.\n");
}

void assignDoctor() {
    if (start == NULL || dr_start == NULL) {
        printf("Make sure both patients and doctors exist.\n");
        return;
    }

    int id;
    printf("\nEnter Patient ID: ");
    scanf("%d", &id);
    struct Patient *p = start;
    while (p != NULL && p->id != id) p = p->next;
    if (p == NULL) {
        printf("Patient not found.\n");
        return;
    }

    char docName[100];
    printf("Enter Doctor Name to assign: ");
    scanf(" %[^\n]", docName);
    struct Doctor *dr = dr_start;
    while (dr != NULL && strcmp(dr->name, docName) != 0) dr = dr->next;
    if (dr == NULL) {
        printf("Doctor not found.\n");
        return;
    }

    if (strcmp(p->doctor, "Dr Not Assigned") != 0) {
        updateDrCount(p->doctor, -1);
    }
    strcpy(p->doctor, docName);
    p->bill += dr->fee;
    updateDrCount(p->doctor, 1);
    savePatFile();
    printf("Doctor assigned. Fee added: %.2f | Total Bill: %.2f\n", dr->fee, p->bill);
}

void displayPatients() {
    if (start == NULL) {
        printf("\nNo patients admitted.\n");
        return;
    }
    printf("\n--- PATIENTS ---\n");
    struct Patient *p = start;
    while (p != NULL) {
        printf("ID: %d | Name: %s | Age: %d | Disease: %s | Doctor: %s | Room: %d | Bill: %.2f\n",
               p->id, p->name, p->age, p->disease, p->doctor, p->room_no, p->bill);
        p = p->next;
    }
}

void dischargePatient() {
    int id;
    printf("\nEnter Patient ID to discharge: ");
    scanf("%d", &id);
    struct Patient *p = start;
    while (p != NULL && p->id != id) p = p->next;
    if (p == NULL) {
        printf("Patient not found.\n");
        return;
    }

    if (p == start && p == end) {
        start = end = NULL;
    } else if (p == start) {
        start = start->next;
        start->prev = NULL;
    } else if (p == end) {
        end = end->prev;
        end->next = NULL;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }

    if (strcmp(p->doctor, "Dr Not Assigned") != 0) {
        updateDrCount(p->doctor, -1);
    }
    free(p);
    savePatFile();
    printf("Patient discharged successfully.\n");
}

void viewAllRecords() {
    displayAllDocs();
    displayPatients();
}

int main() {
    readDrFile();
    readPatFile();
    int choice = -1;

    printf("Welcome to Gollamari General Hospital, Gollamari, Khulna\n");

    while (choice != 0) {
        printf("\n----- HOSPITAL MANAGEMENT SYSTEM -----\n");
        printf("1. Admit Patient\n");
        printf("2. Add Doctor\n");
        printf("3. Assign Doctor to Patient\n");
        printf("4. Display All Patients\n");
        printf("5. Display All Doctors\n");
        printf("6. Find Best Doctor for a Disease\n");
        printf("7. Discharge Patient\n");
        printf("8. View All Records\n");
        printf("0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            admitPatient();

        } else if (choice == 2) {
            addDoctor();

        } else if (choice == 3) {
            assignDoctor();

        } else if (choice == 4) {
            displayPatients();

        } else if (choice == 5) {
            displayAllDocs();

        } else if (choice == 6) {
            recommendDoctor();

        } else if (choice == 7) {
            dischargePatient();

        } else if (choice == 8) {
            viewAllRecords();

        } else if (choice == 0) {
            printf("Exiting...\n");

        } else {
            printf("Invalid option.\n");
        }
    }
    return 0;
}