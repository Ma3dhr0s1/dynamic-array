#include <array.h>

int main(void) {
    int *numbers = NULL;
    array_push(numbers, 10);
    array_push(numbers, 12);
    array_push(numbers, 13);
    array_push(numbers, 14);

    int res = array_pop(numbers);
    int res2 = array_pop(numbers);
    printf("pop = %d, size = %zu\n", res2, array_len(numbers));

    array_free(numbers);


}