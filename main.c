#include <stdio.h>
#include <linux/input.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

void print_ie(const struct input_event *ie)
{
    printf("%u\n", ie->code);
    printf("%u\n", ie->type);
    printf("%d\n", ie->value);
}

int main(void)
{
    int fd = open("/dev/input/event2", O_RDONLY);

    struct input_event ie;

    while (read(fd, &ie, sizeof(struct input_event)) > 0) {
        printf("click fetched!\n");
        print_ie(&ie);
    }

    return EXIT_SUCCESS;
}
