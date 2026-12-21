// EXmaple 3 : using fprintf() function to write to a file

#include<stdio.h>
int main()
{
    FILE *file ; 
    char name[50];
    int age;

    file = fopen("test_3.txt" , "a");

    if(file == NULL)
    {
        printf("FILE NOT FOUND");
    }
    else
    {
        printf("Enter your name : ");
        fgets(name , sizeof(name) , stdin);
        printf("Enter your age : ");
        scanf("%d" , &age);
        fprintf(file , "Name : %s Age : %d\n\n" , name , age); //fprintf(file pointer , format specifier , variable);
        fclose(file);
        printf("String written to the file successfully");
    }

    return 0;
}