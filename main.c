#include <stdio.h>
#include <stddef.h>

size_t string_length(const char *str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

int concatenate_strings(char *dest, size_t dest_size, const char *src) {
    if (dest == NULL || src == NULL || dest_size == 0) {
        return -1;
    }

    size_t dest_len = string_length(dest);
    size_t src_len = string_length(src);

    /* Ensure room for src plus the null terminator */
    if (dest_len + src_len + 1 > dest_size) {
        return -1;
    }

    size_t i = 0;
    while (src[i] != '\0') {
        dest[dest_len + i] = src[i];
        i++;
    }
    dest[dest_len + i] = '\0';
    return 0;
}

void remove_newline(char *str) {
    size_t len = string_length(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main(void) {
    char first[256];
    char second[128];

    printf("Enter first string: ");
    if (fgets(first, sizeof(first), stdin) == NULL) {
        return 1;
    }
    remove_newline(first);

    printf("Enter second string: ");
    if (fgets(second, sizeof(second), stdin) == NULL) {
        return 1;
    }
    remove_newline(second);

    if (concatenate_strings(first, sizeof(first), second) == 0) {
        printf("Concatenated string: %s\n", first);
    } else {
        printf("Error: Buffer too small for concatenation.\n");
    }

    return 0;
}
