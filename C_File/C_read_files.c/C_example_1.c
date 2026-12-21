// example 1 : using fgetc() function to read from a file

#include<stdio.h> 
int main ()
{
    FILE *file;
    char str;

    file = fopen("test_1.txt" , "r");

    if(file == NULL)
    {
        printf("File Not Found");
    }
    else 
    {
        printf("File Open successfully\n");

        while(!feof(file))
        {
            str = fgetc(file); //reads the string from the file character by character
            printf("%c", str);
        }
    }
    return 0;
}
