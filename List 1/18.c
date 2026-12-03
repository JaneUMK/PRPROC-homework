#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Fisher-Yates shuffle
void shuffle(short *array, size_t n) {
    if (n > 1) {
        for (size_t i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            short t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void get_ticket(short* lotto_numbers, int numbers_length, short* ticket, int ticket_length){
    short shuffled_numbers[numbers_length];
    for(int i = 0; i < numbers_length; i++){
        shuffled_numbers[i] = lotto_numbers[i];
    }
    shuffle(shuffled_numbers, numbers_length);
    for(int i = 0; i < ticket_length; i++){
        ticket[i] = shuffled_numbers[i];
    }
}

int get_matches(short* winning_numbers, short* ticket_numbers, int length){
    int count = 0;
    for(int i = 0; i < length; i++){
        for(int j = 0; j < length; j++){
            if(winning_numbers[i] == ticket_numbers[j]){
                count++;
                break;
            }
        }
    }
    return count;
}

int main(){
    short lotto_numbers[49], winning_numbers[6], ticket[6], results[7] = {0};
    int length = sizeof(lotto_numbers)/sizeof(lotto_numbers[0]), ticket_length = sizeof(winning_numbers)/sizeof(winning_numbers[0]), match;

    srand(time(0));

    for(int i = 0; i < length; i++){
        lotto_numbers[i] = i + 1;
    }

    get_ticket(lotto_numbers, length, winning_numbers, ticket_length);
    printf("Winning numbers: ");
    for(int i = 0; i < 6; i++){
        printf(" %d ", winning_numbers[i]);
    }

    for (int i = 0; i < 1000; i++) {
        get_ticket(lotto_numbers, length, ticket, ticket_length);
        match = get_matches(winning_numbers, ticket, ticket_length);
        results[match]++;
    }

    printf("\n3 matches: %d", results[3]);
    printf("\n4 matches: %d", results[4]);
    printf("\n5 matches: %d", results[5]);
    printf("\n6 matches: %d", results[6]);

    return 0;
}
