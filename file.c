#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "file.h"

#define REGISTRY_FILE "vehicle.registry"
#define FILE_LINE_LENGTH 55

static int read_file_line(FILE *fp, char text[], int size)
{
    int ch;

    if (fgets(text, size, fp) == NULL) {
        return 0;
    }

    if (strchr(text, '\n') == NULL) {
        /* Accept a maximum-length field when the next character is its newline. */
        ch = fgetc(fp);
        if (ch == '\n') {
            return 1;
        }
        while (ch != '\n' && ch != EOF) {
            ch = fgetc(fp);
        }
        return 0;
    }

    text[strcspn(text, "\n")] = '\0';
    return 1;
}

static int valid_file_number(const char text[])
{
    int i;

    if (text[0] == '\0') {
        return 0;
    }

    for (i = 0; text[i] != '\0'; i++) {
        if (!isdigit((unsigned char)text[i])) {
            return 0;
        }
    }
    return 1;
}

int save_registry(const vehicle registry[], int count)
{
    FILE *fp;
    int i;

    fp = fopen(REGISTRY_FILE, "w");
    if (fp == NULL) {
        printf("Error opening file for saving.\n");
        return 0;
    }

    if (fprintf(fp, "%d\n", count) < 0) {
        fclose(fp);
        printf("Error writing registry file.\n");
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (fprintf(fp, "%s\n%s\n%s\n%s\n%d\n",
                    registry[i].brand,
                    registry[i].type,
                    registry[i].license_plate,
                    registry[i].owners.name,
                    registry[i].owners.age) < 0) {
            fclose(fp);
            printf("Error writing registry file.\n");
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        printf("Error closing registry file after saving.\n");
        return 0;
    }
    return 1;
}

int load_registry(vehicle registry[], int *count)
{
    FILE *fp;
    char buffer[FILE_LINE_LENGTH];
    int i;

    fp = fopen(REGISTRY_FILE, "r");
    if (fp == NULL) {
        /* Creating an empty registry file is part of the assignment. */
        *count = 0;
        return save_registry(registry, 0);
    }

    if (!read_file_line(fp, buffer, FILE_LINE_LENGTH) ||
        !valid_file_number(buffer) || strlen(buffer) > 2) {
        printf("Invalid vehicle count in the file. Starting with an empty registry.\n");
        fclose(fp);
        *count = 0;
        return 0;
    }

    *count = atoi(buffer);
    if (*count < 0 || *count > MAX_VEHICLES) {
        printf("Invalid vehicle count in the file. Starting with an empty registry.\n");
        fclose(fp);
        *count = 0;
        return 0;
    }

    for (i = 0; i < *count; i++) {
        if (!read_file_line(fp, registry[i].brand, BRAND_LENGTH) ||
            !read_file_line(fp, registry[i].type, CAR_TYPE) ||
            !read_file_line(fp, registry[i].license_plate, CAR_PLATE) ||
            !read_file_line(fp, registry[i].owners.name, NAME_LENGTH) ||
            !read_file_line(fp, buffer, FILE_LINE_LENGTH) ||
            !valid_file_number(buffer) || strlen(buffer) > 3) {
            printf("Invalid or incomplete vehicle data in the file. Starting with an empty registry.\n");
            fclose(fp);
            *count = 0;
            return 0;
        }

        registry[i].owners.age = atoi(buffer);
        if (registry[i].owners.age < MIN_AGE || registry[i].owners.age > MAX_AGE) {
            printf("Invalid age in the file. Starting with an empty registry.\n");
            fclose(fp);
            *count = 0;
            return 0;
        }
    }

    fclose(fp);
    return 1;
}
