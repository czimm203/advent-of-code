#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

const ssize_t INIT_ARR_SIZE = 128;

typedef struct {
    int len;
    int capacity;
    int *items;
}DArray;

typedef struct {
    DArray winners;
    DArray nums;
} Card;

void darray_append(DArray* arr, int item) {
    if(arr->len >= arr->capacity) {
        arr->capacity = arr->capacity == 0 ? INIT_ARR_SIZE : arr->capacity*2;
        arr->items = realloc(arr->items, arr->capacity*2);
    }
    arr->items[arr->len] = item;
    arr->len++;
}

Card parse_card(char* str) {
    Card card = {0};
    char *buf = malloc(sizeof(char)*16);
    buf = strtok(str, " ");
    buf = strtok(NULL, ":");
    buf = strtok(NULL, " ");
    while(buf != NULL) {
        if(strcmp(buf, "|") == 0) break;
        darray_append(&card.nums, atoi(buf));
        buf = strtok(NULL, " ");
    }
    buf = strtok(NULL, " ");
    while(buf != NULL) {
        darray_append(&card.winners, atoi(buf));
        buf = strtok(NULL, " ");
    }
    /* free(buf); */
    return card;
}

int calc_score(Card c) {
    int score = 0;
    for(int i = 0; i < c.nums.len; i++) {
        for(int j = 0; j < c.winners.len; j++) {
            if(c.nums.items[i] == c.winners.items[j]) {
                if(score == 0) {
                    score = 1;
                } else {
                    score *= 2;
                }
            }
        }
    }
    return score;
}

int calc_wins(Card c) {
    int score = 0;
    for(int i = 0; i < c.nums.len; i++) {
        for(int j = 0; j < c.winners.len; j++) {
            if(c.nums.items[i] == c.winners.items[j]) {
                score += 1;
            }
        }
    }
    return score;
}

void part1(char* path) {
    FILE* f = fopen(path, "r");
    if(f == NULL) {
        printf("Failed to open file: %s\n", path);
        exit(1);
    }
    int total = 0;
    char buf[1024];
    while (fgets(buf, 1024, f) != NULL) {
        Card c = parse_card(buf);
        total += calc_score(c);
    }
    fclose(f);
    printf("Part 1: %d\n", total);
}

void part2(char* path) {
    FILE* f = fopen(path, "r");
    if(f == NULL) {
        printf("Failed to open file: %s\n", path);
        exit(1);
    }
    int total = 0;
    int num_wins[256] = {0};
    char buf[1024];
    int i = 0;
    while (fgets(buf, 1024, f) != NULL) {
        Card c = parse_card(buf);
        num_wins[i] = calc_wins(c);
        i++;
    }
    int multiplier[256];
    for(int x = 0; x < 256; x++) {
        multiplier[x] = 1;
    }
    for(int x = 0; x < i; x++) {
        for(int y = 1; y <= num_wins[x]; y++) {
            multiplier[x+y] += multiplier[x];
        }
    }
    for(int z = 0; z < i; z++) {
        total += multiplier[z];
    }
    fclose(f);
    printf("Part 2: %d\n", total);
}

int main(int argc, char* argv[]) {
    part1(argv[1]);
    part2(argv[1]);
    return 0;
}
