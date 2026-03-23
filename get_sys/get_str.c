#include <stdio.h>
#include <stdlib.h>

char *get_string(const char *prompt)
{
    printf("%s",prompt);

    char *buffer = malloc(100 * sizeof(char));
    if (buffer == NULL) return NULL;

    scanf("%99s",buffer);
    return buffer;

    free(buffer);
}

int main(void)
{
    char *s = get_string("String: ");
    printf("get string is: %s\n",s);
}