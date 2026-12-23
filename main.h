#ifndef MAIN_H
#define MAIN_H

#define MAX_VEHICLES 10
#define NAME_LENGTH 36
#define BRAND_LENGTH 33
#define CAR_TYPE 32
#define CAR_PLATE 39
#define MIN_AGE 1
#define MAX_AGE 130
#define CHOICE_LENGTH 55
#define AGE_TEXT_LENGTH 5
#define POSITION_TEXT_LENGTH 4
#define NAME_COL 15
#define BRAND_COL 10
#define TYPE_COL 10
#define LICENSE_PLATE_COL 15
#define POSITION_COL 13
#define AGE_COL 3
#define NAME_COUNT 10
#define BRAND_COUNT 10
#define TYPE_COUNT 10
#define LETTER_COUNT 26
#define DIGIT_COUNT 10
#define PLATE_LETTERS 3
#define PLATE_DIGITS 3

typedef struct owner {
    char name[NAME_LENGTH];
    int age;
} owner;

typedef struct vehicle {
    char brand[BRAND_LENGTH];
    char type[CAR_TYPE];
    char license_plate[CAR_PLATE];
    owner owners;
} vehicle;

int is_valid_number(const char user_input[]);

#endif
