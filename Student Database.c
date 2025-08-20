#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

struct snode {
    int id;
    char *name;
    struct snode *next;
};

struct slist {
    struct snode *front;
};

// Function prototypes
bool is_sorted(struct slist *lst);
struct slist *create_list();
bool insert_student(int id, char name[], struct slist *lst);
bool remove_student(int id, struct slist *lst);
char *find_student(int id, struct slist *lst);
void free_list(struct slist *lst);

int main() {
    struct slist *lst = create_list();
    char command[10];
    int id;
    char name[30];

    while (scanf("%s", command) == 1) {
        if (strcmp(command, "insert") == 0) {
            scanf("%d %s", &id, name);
            if (insert_student(id, name, lst))
                printf("success\n");
            else
                printf("failure\n");
        } else if (strcmp(command, "remove") == 0) {
            scanf("%d", &id);
            if (remove_student(id, lst))
                printf("success\n");
            else
                printf("failure\n");
        } else if (strcmp(command, "find") == 0) {
            scanf("%d", &id);
            char *found_name = find_student(id, lst);
            if (found_name != NULL)
                printf("%s\n", found_name);
            else
                printf("failure\n");
        } else if (strcmp(command, "free") == 0) {
            free_list(lst);
            break;
        }
        assert(is_sorted(lst)); // Ensure list remains sorted after each operation
    }

    return 0;
}

// Function to check if the list is sorted by student ID
bool is_sorted(struct slist *lst) {
    struct snode *current = lst->front;
    while (current != NULL && current->next != NULL) {
        if (current->id > current->next->id)
            return false;
        current = current->next;
    }
    return true;
}

// Function to create an empty list
struct slist *create_list() {
    struct slist *lst = (struct slist *)malloc(sizeof(struct slist));
    if (lst == NULL) {
        perror("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    lst->front = NULL;
    return lst;
}

// Function to insert a student into the list
bool insert_student(int id, char name[], struct slist *lst) {
    // Check if student with the same id already exists
    struct snode *current = lst->front;
    while (current != NULL) {
        if (current->id == id)
            return false; // Student already exists
        current = current->next;
    }

    // Create a new student node
    struct snode *new_student = (struct snode *)malloc(sizeof(struct snode));
    if (new_student == NULL) {
        perror("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    // Copy student name
    new_student->name = strdup(name);
    if (new_student->name == NULL) {
        perror("Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    // Initialize new student node
    new_student->id = id;
    new_student->next = NULL;

    // Insert at the beginning of the list or before the first greater id
    if (lst->front == NULL || lst->front->id > id) {
        new_student->next = lst->front;
        lst->front = new_student;
    } else {
        current = lst->front;
        while (current->next != NULL && current->next->id < id)
            current = current->next;
        new_student->next = current->next;
        current->next = new_student;
    }

    assert(is_sorted(lst)); // Ensure list remains sorted
    return true;
}

// Function to remove a student from the list
bool remove_student(int id, struct slist *lst) {
    struct snode *current = lst->front;
    struct snode *prev = NULL;

    while (current != NULL && current->id != id) {
        prev = current;
        current = current->next;
    }

    // If student not found
    if (current == NULL)
        return false;

    // Remove student node
    if (prev == NULL) {
        lst->front = current->next;
    } else {
        prev->next = current->next;
    }

    free(current->name);
    free(current);
    assert(is_sorted(lst)); // Ensure list remains sorted
    return true;
}

// Function to find a student by id
char *find_student(int id, struct slist *lst) {
    struct snode *current = lst->front;
    while (current != NULL) {
        if (current->id == id)
            return current->name;
        current = current->next;
    }
    return NULL;
}

// Function to free the list and its nodes
void free_list(struct slist *lst) {
    struct snode *current = lst->front;
    while (current != NULL) {
        struct snode *temp = current;
        current = current->next;
        free(temp->name);
        free(temp);
    }
    free(lst);
}
