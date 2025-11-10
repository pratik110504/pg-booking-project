#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "PG.h"


int isnumber(char *str)
{
    int len=strlen(str);
    if(len == 0)
    {
        return 0;
    }
    for(int i = 0;str[i] != '\0';i++)
    {
        if(!isdigit(str[i]))
        {
            return 0;
        }
    }
    return 1;
}

int uniquevalidation(char *str, Information *information)
{
    for(int i = 0; i < information->infoCount;i++)
    {
       if((strcmp(str,information->arr[i].name)==0)|| (strcmp(str,information->arr[i].phone)==0)||(strcmp(str,information->arr[i].pass)==0)) 
       {
            return 0;
       } 
       
       
    }
    return 1;
}

int namevalidation( char *str)
{
    int i;
    for(int i = 0;str[i] != '\0';i++ )
    {
        if(!(str[i] >= 'a' && str[i] <= 'z' ||str[i] >= 'A' && str[i] <= 'Z' || str[i] == ' '))
        {
                return 0; 
        }
       
    }
    return 1;
}

int phonevalidation(char *str)
{
    int len = strlen(str);
    if(len != 10)
    {
        return 0;
    }
   for(int i = 0;i < len;i++)
   {
    if(!(isdigit(str[i]) && strlen(str)==10))
    {
        return 0;
    }
   }
   return 1;

}

int passvalidation(char *str)
{
    int i = 0;
    int count=0;
    int len = strlen(str);
    if ((len < 8  || len > 12))
    {
      printf("Password must be 8–12 characters\n");
      return 0;
    }
    for(i = 0;str[i] != '\0';i++)
    {
        if(ispunct(str[i]))
        {
            count = 1;
        }
        else if(!isalnum(str[i]))
        {
            printf("Password contains invalid characters\n");
            return 0;
        }
    }
    if (!count)
    {
        printf("Password must contain at least one special character.\n");
        return 0;
    }
    return 1;
}

void initialize(Information *information,PGDatabase *pgDB)
{
    information->infoCount = 0;
     pgDB->pgCount = 0;

    loadUsersFromFile(information);
    loadPGsFromFile(pgDB);
    return;
}
void createRegister(Information *information)
{
    char name[50];
    char phone[50];
    char pass[100];
    char role[10];
    while(1)
    {
        printf("Enter Name: ");
        scanf(" %[^\n]",name);

        if(namevalidation(name))
        {
            if(uniquevalidation(name, information))
            {
                strcpy(information->arr[information->infoCount].name , name);
                break;
            }
            else
            {
                printf("Username Already Exist....!\nTRY WITH DIFFERENT NAME\n");
            }
        }
        else
        {
            printf("Pls Enter Alphabets....!\n");
        }
    }
    while(1)
    {                
        printf("Enter Phone Number: ");
        scanf(" %[^\n]",phone);

        if(phonevalidation(phone))
        {
            if(uniquevalidation(phone,information))
            {
                strcpy(information->arr[information->infoCount].phone , phone);
                break;
            }
            else
            {
                    printf("Phone Already Found....!\nTRY WITH DIFFERENT PHONE\n");
            }

        }
        else
        {
                printf("Pls Enter 10 digits Number\n");
                 
        }
    }
    while(1)
    {
        printf("Enter Password: ");
        scanf(" %[^\n]",pass);

        if(passvalidation(pass))
        {
            
            strcpy(information->arr[information->infoCount].pass , pass);
            break;
        }
        else
        {
            printf("Pls Enter Valid Password \n");
        }
    }
    while(1)
    {
        printf("Enter Role: ");
        scanf(" %[^\n]",role);

        if(strcmp(role,"owner")==0 || strcmp(role,"user")==0)
        {
            
            strcpy(information->arr[information->infoCount].role , role);
            break;
        }
        else
        {
            printf("Pls Enter Valid Password \n");
        }
    }
    

    printf("Registeration Successfully.........!\n\n\n");
    information->infoCount++;   
    return;   
            
        
}
void UserLogin(Information *information,PGDatabase *pgDB)
{
    char name[20];
    char pass[20];
    char role[10];
    int found = 0;
    
    while(1)
    {
        printf("Enter the user name: ");
        scanf(" %[^\n]",name);
        printf("Enter the Password: ");
        scanf(" %[^\n]",pass);

        if(namevalidation(name))
        {
            for(int i = 0; i < information->infoCount;i++)
            {
                if((strcmp(name,information->arr[i].name)==0) && (strcmp(pass,information->arr[i].pass)==0))
                {
                    
                    found = 1;
                    strcpy(role,information->arr[i].role);
                    break;
                } 
                
            }
            if(found)
            {
                printf("Login Successfully\n\n");
                if (strcmp(role, "owner") == 0)
                    ownerMenu(pgDB,name); // new function for owner
                else
                    userMenu(pgDB,information); // new function for users
                return;
            }
            else
                {
                    printf("Invalid Credential\n\n");
                }
           
        }

    }

    return;
}
