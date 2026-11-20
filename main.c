#include <linux/input-event-codes.h>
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

static inline int filter_event(const struct input_event *ie)
{
    if (ie->type == EV_KEY && ie->value == 1)
        return 0;

    return -1;
}

int main(void)
{
    int fd = open("/dev/input/event2", O_RDONLY);

    size_t c = 0;

    struct input_event ie;

    printf("%d, %d\n", EV_SYN, EV_KEY);

    while (read(fd, &ie, sizeof(struct input_event)) > 0) {
        c++;
        if (filter_event(&ie) != -1) {
            printf("click fetched!\n");
        }
    }

    return EXIT_SUCCESS;
}
