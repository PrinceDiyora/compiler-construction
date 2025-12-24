#include <stdio.h>

int main() {
    
    
    char a[100];
    int i=0;
    scanf("%s",a);
    
    while(a[i]== 'a')
    {
        i++;
    }
    
    if(a[i]=='b' && a[i+1]=='b' && a[i+2]=='\0'){
        printf("valid string");
    }
    else{
        printf("invalid string");
    }
    
    return 0;
}