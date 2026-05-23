#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char email[50];
    char number[15];
};

struct Contact *contacts = NULL;
int contact_count = 0;

void add_contact() {
    struct Contact *temp = realloc(contacts, (contact_count + 1) * sizeof(struct Contact));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }
    contacts = temp;

    printf("Enter contact name: ");
    scanf("%49s", contacts[contact_count].name);
    printf("Enter contact email: ");
    scanf("%49s", contacts[contact_count].email);
    printf("Enter contact number: ");
    scanf("%14s", contacts[contact_count].number);

    contact_count++;
    printf("Contact added successfully!\n");
}

void view_contacts() {
    if (contact_count == 0) {
        printf("No contacts yet!\n");
        return;
    }

    printf("\n%-20s %-30s %-15s\n", "Name", "Email", "Number");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < contact_count; i++) {
        printf("%-20s %-30s %-15s\n", contacts[i].name, contacts[i].email, contacts[i].number);
    }
}

void search_contact() {
    if (contact_count == 0) {
        printf("No contacts yet!\n");
        return;
    }

    char search_name[50];
    printf("Enter contact name to search: ");
    scanf("%49s", search_name);

    for (int i = 0; i < contact_count; i++) {
        if (strcasecmp(contacts[i].name, search_name) == 0) {
            printf("Contact found:\n");
            printf("Name: %s\n", contacts[i].name);
            printf("Email: %s\n", contacts[i].email);
            printf("Number: %s\n", contacts[i].number);
            return;
        }
    }

    printf("Contact not found!\n");
}

void delete_contact() {
    if (contact_count == 0) {
        printf("No contacts yet!\n");
        return;
    }

    char delete_name[50];
    printf("Enter contact name to delete: ");
    scanf("%49s", delete_name);

    for (int i = 0; i < contact_count; i++) {
        if (strcasecmp(contacts[i].name, delete_name) == 0) {
            for (int j = i; j < contact_count - 1; j++) {
                contacts[j] = contacts[j + 1];
            }
            contact_count--;
            struct Contact *temp = realloc(contacts, contact_count * sizeof(struct Contact));
            if (temp != NULL || contact_count == 0) {
                contacts = temp;
            }
            printf("Contact deleted successfully!\n");
            return;
        }
    }

    printf("Contact not found!\n");
}

void save_to_file() {
    FILE *f = fopen("contacts.txt", "w");
    if (f == NULL) {
        printf("Could not open file!\n");
        return;
    }

    fprintf(f, "%d\n", contact_count);
    for (int i = 0; i < contact_count; i++) {
        fprintf(f, "%s %s %s\n", contacts[i].name, contacts[i].email, contacts[i].number);
    }

    fclose(f);
    printf("Saved successfully!\n");
}

void load_from_file() {
    FILE *f = fopen("contacts.txt", "r");
    if (f == NULL) {
        printf("No saved data found!\n");
        return;
    }

    int loaded_count = 0;
    fscanf(f, "%d", &loaded_count);

    if (loaded_count <= 0) {
        printf("No contacts in file!\n");
        fclose(f);
        return;
    }

    struct Contact *temp = realloc(contacts, loaded_count * sizeof(struct Contact));
    if (temp == NULL) {
        printf("Memory allocation failed!\n");
        fclose(f);
        return;
    }
    contacts = temp;
    contact_count = loaded_count;

    for (int i = 0; i < contact_count; i++) {
        fscanf(f, "%49s %49s %14s", contacts[i].name, contacts[i].email, contacts[i].number);
    }

    fclose(f);
    printf("Loaded %d contacts successfully!\n", contact_count);
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Contact Book =====\n");
        printf("1. Add contact\n");
        printf("2. View all contacts\n");
        printf("3. Search contact\n");
        printf("4. Delete contact\n");
        printf("5. Save to file\n");
        printf("6. Load from file\n");
        printf("7. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_contact();
                break;
            case 2:
                view_contacts();
                break;
            case 3:
                search_contact();
                break;
            case 4:
                delete_contact();
                break;
            case 5:
                save_to_file();
                break;
            case 6:
                load_from_file();
                break;
            case 7:
                free(contacts);
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option!\n");
        }
    }

    return 0;
}
