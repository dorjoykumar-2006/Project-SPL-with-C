// Example 2 : using fputs() function to write to a file

#include<stdio.h> 
int main()
{
    FILE *file;
    char name[50];

    file = fopen("test_2.txt" , "w");

    if(file == NULL)
    {
        printf("FILE NOT FOUND");
    }
    else
    {
        printf("Enter your name : ");
        fgets(name , sizeof(name) , stdin);
        fputs(name , file );
        fclose(file);
        printf("String written to the file successfully");
    }

    return 0 ;
}