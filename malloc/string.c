#include <stdio.h>
#include <malloc.h>
#include <string.h>

int main(int argc, char const *argv[])
{
    char * string;
    
    if (string == NULL)
    {
        printf("OMM!\n");
    }

    // string = malloc(100 * sizeof(char));
    string = malloc(_MAX_PATH);// 260 byte
snprintf(string, _MAX_PATH,"https://www.google.com/search?client=opera-gx&q=cats&sourceid=opera&ie=UTF-8&oe=UTF-8");
    printf("Memory avaiable\n");
    printf("Path : %s\n", string);
    printf("Length: %d, %d\n",strlen(string), _MAX_PATH);

    free(string);
    printf("Memory free!");

    return 0;
}
