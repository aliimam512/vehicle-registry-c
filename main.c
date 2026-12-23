#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "main.h"
#include "file.h"

void print_menu(void)
{
    printf("\n1. Add Vehicle\n");
    printf("2. Remove Vehicle\n");
    printf("3. Sort\n");
    printf("4. Info\n");
    printf("5. Show all\n");
    printf("6. Add random\n");
    printf("7. Search\n");
    printf("0. Quit\n");
    printf("Choice: ");
}

int is_valid_number(const char user_input[])
{
    int i;

    if (user_input[0] == '\0') {
        return 0;
    }

    for (i = 0; user_input[i] != '\0'; i++) {
        if (!isdigit((unsigned char)user_input[i])) {
            return 0;
        }
    }
    return 1;
}

int read_text(char details[], int size)
{
    int ch;

    if (fgets(details, size, stdin) == NULL) {
        return 0;
    }

    if (strchr(details, '\n') == NULL) {
        ch = getchar();
        if (ch == '\n' || ch == EOF) {
            details[strcspn(details, "\n")] = '\0';
            return 1;
        }
        printf("Input is too long. Please try again.\n");
        while (ch != '\n' && ch != EOF) {
            ch = getchar();
        }
        return 0;
    }

    details[strcspn(details, "\n")] = '\0';
    return 1;
}

int add_vehicle(vehicle registry[], int *count)
{
    vehicle temp;
    char age_text[AGE_TEXT_LENGTH];
    int owner_age;

    if (*count >= MAX_VEHICLES) {
        printf("The registry is full.\n");
        return 0;
    }

    printf("Owner name: ");
    if (!read_text(temp.owners.name, NAME_LENGTH)) return 0;
    printf("Car brand: ");
    if (!read_text(temp.brand, BRAND_LENGTH)) return 0;
    printf("Car type: ");
    if (!read_text(temp.type, CAR_TYPE)) return 0;
    printf("License plate: ");
    if (!read_text(temp.license_plate, CAR_PLATE)) return 0;
    printf("Owner's age: ");
    if (!read_text(age_text, AGE_TEXT_LENGTH)) return 0;

    if (!is_valid_number(age_text)) {
        printf("The age must be a number.\n");
        return 0;
    }

    owner_age = atoi(age_text);
    if (owner_age < MIN_AGE || owner_age > MAX_AGE) {
        printf("The age must be between %d and %d.\n", MIN_AGE, MAX_AGE);
        return 0;
    }

    temp.owners.age = owner_age;
    registry[*count] = temp;
    *count = *count + 1;
    printf("Vehicle added.\n");
    return 1;
}

void print_registry(const vehicle registry[], int count)
{
    int i;

    if (count == 0) {
        printf("The registry is empty.\n");
        return;
    }

    printf("%-*s %-*s %-*s %-*s %-*s %-*s\n",
           POSITION_COL, "Position", NAME_COL, "Name", BRAND_COL, "Brand",
           TYPE_COL, "Type", LICENSE_PLATE_COL, "License_Plate", AGE_COL, "Age");

    for (i = 0; i < count; i++) {
        printf("%-*d %-*s %-*s %-*s %-*s %-*d\n",
               POSITION_COL, i, NAME_COL, registry[i].owners.name,
               BRAND_COL, registry[i].brand, TYPE_COL, registry[i].type,
               LICENSE_PLATE_COL, registry[i].license_plate, AGE_COL,
               registry[i].owners.age);
    }
}

void print_vehicle_info(const vehicle registry[], int count)
{
    char position_text[POSITION_TEXT_LENGTH];
    int result;

    if (count == 0) {
        printf("The registry is empty.\n");
        return;
    }

    printf("Position: ");
    if (!read_text(position_text, POSITION_TEXT_LENGTH)) return;
    if (!is_valid_number(position_text)) {
        printf("The position must be a whole number, 0 or higher.\n");
        return;
    }

    result = atoi(position_text);
    if (result < 0 || result >= count) {
        printf("There is no vehicle at that position. Valid positions are 0 to %d.\n", count - 1);
        return;
    }

    printf("Position: %d\n", result);
    printf("Brand: %s\n", registry[result].brand);
    printf("Type: %s\n", registry[result].type);
    printf("License plate: %s\n", registry[result].license_plate);
    printf("Owner name: %s\n", registry[result].owners.name);
    printf("Owner age: %d\n", registry[result].owners.age);
}

int remove_vehicle(vehicle registry[], int *count)
{
    char discard[POSITION_TEXT_LENGTH];
    int position;
    int j;

    if (*count == 0) {
        printf("The registry is empty.\n");
        return 0;
    }

    printf("Position: ");
    if (!read_text(discard, POSITION_TEXT_LENGTH)) return 0;
    if (!is_valid_number(discard)) {
        printf("The position must be a whole number, 0 or higher.\n");
        return 0;
    }

    position = atoi(discard);
    if (position < 0 || position >= *count) {
        printf("There is no vehicle at that position. Valid positions are 0 to %d.\n", *count - 1);
        return 0;
    }

    for (j = position; j < *count - 1; j++) {
        registry[j] = registry[j + 1];
    }
    *count = *count - 1;
    printf("The vehicle at position %d has been removed.\n", position);
    return 1;
}

void sorting(vehicle registry[], int count)
{
    vehicle swap_temp;
    int pass;
    int s;

    if (count < 2) {
        printf("Nothing to sort.\n");
        return;
    }

    for (pass = 0; pass < count - 1; pass++) {
        for (s = 0; s < count - 1 - pass; s++) {
            if (strcmp(registry[s].owners.name, registry[s + 1].owners.name) > 0) {
                swap_temp = registry[s];
                registry[s] = registry[s + 1];
                registry[s + 1] = swap_temp;
            }
        }
    }
    printf("Registry sorted by owner name.\n");
}

int add_random_vehicle(vehicle registry[], int *count)
{
    vehicle temp;
    int i;
    const char *names[NAME_COUNT] = {
        "Bob", "Anna", "Ali", "Martin", "Philips",
        "Jane", "Hopper", "Dustin", "Max", "Steve"
    };
    const char *brands[BRAND_COUNT] = {
        "Volvo", "Saab", "Audi", "BMW", "Ford",
        "Toyota", "Honda", "Kia", "Tesla", "Fiat"
    };
    const char *type[TYPE_COUNT] = {
        "SUV", "Hatchback", "Crossover", "Convertible", "Sedan",
        "Minivan", "Coupe", "SuperCar", "MiniTruck", "Jeep"
    };

    if (*count >= MAX_VEHICLES) {
        printf("The registry is full.\n");
        return 0;
    }

    strcpy(temp.owners.name, names[rand() % NAME_COUNT]);
    strcpy(temp.brand, brands[rand() % BRAND_COUNT]);
    strcpy(temp.type, type[rand() % TYPE_COUNT]);
    temp.owners.age = MIN_AGE + rand() % (MAX_AGE - MIN_AGE + 1);

    for (i = 0; i < PLATE_LETTERS; i++) {
        temp.license_plate[i] = (char)('A' + rand() % LETTER_COUNT);
    }
    for (i = PLATE_LETTERS; i < PLATE_LETTERS + PLATE_DIGITS; i++) {
        temp.license_plate[i] = (char)('0' + rand() % DIGIT_COUNT);
    }
    temp.license_plate[PLATE_LETTERS + PLATE_DIGITS] = '\0';

    registry[*count] = temp;
    *count = *count + 1;
    printf("Random vehicle added.\n");
    return 1;
}

typedef struct name_suffix {
    const char *suffix;
    int vehicle_index;
} name_suffix;

static int compare_suffixes(const void *left, const void *right)
{
    const name_suffix *a = (const name_suffix *)left;
    const name_suffix *b = (const name_suffix *)right;
    return strcmp(a->suffix, b->suffix);
}

int search_owner(vehicle registry[], int count)
{
    name_suffix suffixes[MAX_VEHICLES * (NAME_LENGTH - 1)];
    char search_text[NAME_LENGTH];
    int suffix_count = 0;
    int length;
    int i;
    int j;
    int low;
    int high;
    int middle;
    int comparison;
    int found = -1;

    if (count == 0) {
        printf("The registry is empty.\n");
        return 0;
    }

    sorting(registry, count);
    printf("Search for text contained in an owner name: ");
    if (!read_text(search_text, NAME_LENGTH)) return 0;

    length = (int)strlen(search_text);
    if (length == 0) {
        printf("The search text cannot be empty.\n");
        return 0;
    }

    /* The sorted suffix index lets binary search find text anywhere in a name. */
    for (i = 0; i < count; i++) {
        int name_length = (int)strlen(registry[i].owners.name);
        for (j = 0; j < name_length; j++) {
            suffixes[suffix_count].suffix = &registry[i].owners.name[j];
            suffixes[suffix_count].vehicle_index = i;
            suffix_count++;
        }
    }

    qsort(suffixes, (size_t)suffix_count, sizeof(suffixes[0]), compare_suffixes);

    low = 0;
    high = suffix_count;
    while (low < high) {
        middle = low + (high - low) / 2;
        comparison = strncmp(suffixes[middle].suffix, search_text, (size_t)length);
        if (comparison < 0) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }

    for (i = low; i < suffix_count &&
         strncmp(suffixes[i].suffix, search_text, (size_t)length) == 0; i++) {
        if (found == -1 || suffixes[i].vehicle_index < found) {
            found = suffixes[i].vehicle_index;
        }
    }

    if (found == -1) {
        printf("No owner name contains \"%s\".\n", search_text);
        return 0;
    }

    printf("Position: %d\n", found);
    printf("Brand: %s\n", registry[found].brand);
    printf("Type: %s\n", registry[found].type);
    printf("License plate: %s\n", registry[found].license_plate);
    printf("Owner name: %s\n", registry[found].owners.name);
    printf("Owner age: %d\n", registry[found].owners.age);
    return 1;
}

int main(void)
{
    vehicle registry[MAX_VEHICLES];
    int count = 0;
    char user_input[CHOICE_LENGTH];
    int choice = -1;

    srand((unsigned int)time(NULL));
    if (!load_registry(registry, &count)) {
        printf("The registry file could not be read. Starting with an empty registry.\n");
    }

    while (choice != 0) {
        print_menu();
        if (!read_text(user_input, CHOICE_LENGTH)) {
            if (feof(stdin)) {
                choice = 0;
            }
            continue;
        }

        if (is_valid_number(user_input) && strlen(user_input) == 1) {
            choice = atoi(user_input);
        } else {
            printf("Sorry, enter one menu digit from 0 to 7.\n");
            continue;
        }

        switch (choice) {
            case 1: add_vehicle(registry, &count); break;
            case 2: remove_vehicle(registry, &count); break;
            case 3: sorting(registry, count); break;
            case 4: print_vehicle_info(registry, count); break;
            case 5: print_registry(registry, count); break;
            case 6: add_random_vehicle(registry, &count); break;
            case 7: search_owner(registry, count); break;
            case 0: printf("Saving registry and quitting.\n"); break;
            default: printf("That menu number is not available.\n"); break;
        }
    }

    if (!save_registry(registry, count)) {
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
