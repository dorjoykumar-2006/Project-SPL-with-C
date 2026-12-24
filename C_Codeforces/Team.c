#include<stdio.h>
int main()
{
    int n , count = 0;

    scanf("%d", &n);

    int a[n] , b[n], c[n] ;

    for(int i=0; i < n ; i++)
    {
        scanf("%d%d%d", &a[i], &b[i], &c[i]);
    }

    for(int j=0; j<n; j++)
    {
        if(a[j]+b[j]+c[j] >= 2)
        {
            count++;
        }
        else
        {
            continue;
        }
    }

    printf("%d\n", count);

    return 0;
}