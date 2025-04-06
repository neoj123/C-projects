#include <stdio.h>
#include <stdbool.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <string.h>
#include <stdlib.h>

// max length 100 characters, escape character
#define MAX_NAME_LENGTH 101

// Patient structure
typedef struct Patient {
    int patientId;
    char name [MAX_NAME_LENGTH];
    int severity;
    // pointer to next Patient node in linked list
    struct Patient *next;
} Patient;

// global pointer to first patient, set to NULL as list is empty
Patient *front = NULL;

// traverses list, checks if a patient exists given id
bool patientExists(int patientId) {
    Patient *current = front;
    while (current  != NULL) {
        if (current-> patientId == patientId){
            return true; 
        }
        current = current ->next;
    }
    return false;
}

// adds patient to list and keeps sorted in descending order by severity, if same severity then in arrival order
void addPatient(int patientId, char *name, int severity) {
    if (patientExists( patientId)) { //error if patient ID is not unique
        printf("Error: Patient %d already exists.\n", patientId);
        return;
    }
    
    // allocates memory for new patient
    Patient *newPatient = malloc(sizeof(Patient));

    // set patient ID, copy name and set severity, next in line is NULL
    newPatient ->patientId = patientId;

    strncpy(newPatient->name,name, MAX_NAME_LENGTH - 1);
    newPatient ->name[MAX_NAME_LENGTH - 1] = '\0';  // Ensure null termination
    newPatient-> severity = severity;
    newPatient ->next = NULL;
    
    // insert patient at front if list is empty or has highest severity
    if (front == NULL || severity > front-> severity) {
        newPatient-> next = front;
        front = newPatient;
    } else {
        // go through list until next node is found with lower severity
        Patient *current = front;
        while (current -> next != NULL && current-> next ->severity >= severity) {
            current = current->next;
        }
        newPatient ->next = current-> next;
        current-> next = newPatient;
    }
    printf("Patient %d Added.\n", patientId);
}

// removes patient at front, "treats"
void treatPatient() {
    if (front==NULL) {
        printf("Queue is empty.\n" );
        return;
    } 

    Patient *temp = front;
    front = front-> next;
    printf("Patient %d Treated.\n", temp ->patientId);
    free(temp);
}

// removes patient
void removePatient(int patientId) {
    // if empty list
    if (front == NULL) {
        printf("Error: Patient %d not found.\n",patientId);
        return;
    }

    // checks if front patient is one to be removed
    if (front-> patientId == patientId) {
        Patient *temp = front;
        front = front-> next;
        printf("Patient %d Removed.\n",patientId);
        free(temp);
        return;
    }
    
    // traverse list until until it finds corresponding patient id
    Patient *current = front;
    while (current-> next != NULL && current-> next ->patientId !=patientId) {
        current = current-> next;
    }
    // if end of list
    if (current-> next == NULL) {
        printf("Error: Patient %d not found.\n", patientId);
    } else {
    // if not end of list then continue searching
        Patient *temp = current ->next;
        current->next = temp-> next;
        printf("Patient %d Removed.\n",patientId);
        free(temp);
    }
}

// displays the queue of patients
void displayQueue() {
    if (front ==NULL) {
        printf("Queue is empty.\n");
        return;
    }
    Patient *current = front;
    while (current != NULL) {
        // prints name and severity
        printf("%s %d\n", current ->name, current ->severity);
        current = current ->next;
    }
}

// frees all dynamically allocated memory
void freeQueue() {
    Patient *current = front;
    while (current != NULL) {
        Patient *temp = current;
        current = current ->next;
        free(temp);
    }
    front = NULL;
}

int main(void) {
    char operation = '\0';
    int patientId = 0; 
    int severity = 0;
    char name[MAX_NAME_LENGTH];
    
    // reads and processes command until Q
    while (1) {
        // read op command
        scanf("%c", &operation);
        if (operation == 'A') {
            
            // add patient operation
            scanf("%d %s %d", &patientId,name,&severity);
            addPatient(patientId, name, severity);

        } else if (operation == 'T') {

            // treat patient operation
            treatPatient();

        } else if (operation == 'R') {

            // remove patient operation
            scanf("%d", &patientId);
            removePatient(patientId);

        } else if (operation =='D') {
            displayQueue();

        } else if (operation== 'Q') {
            // free memory and exit
            freeQueue();
            break;

        } 

    }
    return 0;
}