#include<stdio.h>
int main()
{

    char str[4] ;
    int n , x=0 ;

    scanf("%d",&n);

    for(int i=0; i<n; i++)
    {
        scanf("%s",str);
        if(str[0]=='+')
        {
            ++x;
        }
        else if(str[0]=='-')
        {
            --x;
        }
        else if(str[2]=='+')
        {
            x++;
        }
        else 
        {
            x--;
        }
    }

    printf("%d\n",x);

    return 0;
}