#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "PG.h"

void ownerMenu(PGDatabase *pgDB,char *ownername)
{
     int choice;
     do
     {  
        printf("--------OWNER MENU--------\n");
        printf("1)Add PG availability\n");
        printf("2)View My PG\n");
        printf("3)Edit PG Details\n");
        printf("4)Logout\n\n ");
        printf("Enter the Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
            addpg(pgDB,ownername);
            break;
            
            case 2:
            viewmypg(pgDB,ownername);
            break;

            case 3:
            editpg(pgDB,ownername);
            break;

            case 4:
            printf("Logging Out....!\n\n");
            break;

            default:
            printf("Invalid Input\n\n");

            
        }
        }while(choice != 4);
        return;
    }

    
void addpg(PGDatabase *pgDB,char *ownername)
{
    char str[50];
    int num;
    strcpy(pgDB->pgArr[pgDB->pgCount].ownerName, ownername);
        
    while(1)
    {
        printf("Enter City name: ");
        scanf(" %[^\n]",str);

        if(namevalidation(str))
        {
            strcpy(pgDB->pgArr[pgDB->pgCount].city,str);
            break;
            
        }
        else
        {
            printf("Enter Valid City name\n");
        }
    }
    while(1)
    {
        printf("Enter PG name: ");
        scanf(" %[^\n]",str);

        if(namevalidation(str))
        {
            strcpy(pgDB->pgArr[pgDB->pgCount].pgName,str);
            break;
            
        }
        else
        {
            printf("Enter Valid Pgname name\n");
        }
    }
    while(1)
    {
        printf("Enter Total Rooms(in digits): ");
        scanf(" %d",&num);

        if(num >= 0  && num <= 999999)
        {
            pgDB->pgArr[pgDB->pgCount].totalRooms = num;
            break;
            
        }
        else
        {
            printf("Enter Valid Number\n");
        }
    }
    
    
    while(1)
    {
        printf("Enter Rent: ");
        scanf(" %d",&num);
        if(num >= 0  && num <= 999999)
        {
            pgDB->pgArr[pgDB->pgCount].rent = num;
            break;
            
        }
        else
        {
            printf("Enter Valid Number\n");
        }
    }
    while(1)
    {
        printf("Enter 1 Sharing rooms: ");
        scanf(" %d",&num);
        if(num >= 0  && num <= 999999)
        {
            pgDB->pgArr[pgDB->pgCount].sharing1 = num;
            break;
            
        }
        else
        {
            printf("Enter Valid Number\n");
        }
    }
    while(1)
    {
       printf("Enter 2 Sharing rooms: ");
        scanf(" %d",&num);
        if(num >= 0  && num <= 999999)
        {
            pgDB->pgArr[pgDB->pgCount].sharing2 = num;
            break;
            
        }
        else
        {
            printf("Enter Valid Number\n");
        }
    }
    while(1)
    {
        printf("Enter 3 Sharing rooms: ");
        scanf(" %d",&num);
        if(num >= 0  && num <= 999999)
        {
            pgDB->pgArr[pgDB->pgCount].sharing3 = num;
            break;
            
        }
        else
        {
            printf("Enter Valid Number\n");
        }
    }
    
        int s1 = pgDB->pgArr[pgDB->pgCount].sharing1;
        int s2 = pgDB->pgArr[pgDB->pgCount].sharing2;
        int s3 = pgDB->pgArr[pgDB->pgCount].sharing3;
        pgDB->pgArr[pgDB->pgCount].availableRooms = s1 + s2 + s3;
        
        
        
    
    printf("PG added successfully........!\n");
    pgDB->pgCount++;
    savePGsToFile(pgDB);
    return ;
}

void viewmypg(PGDatabase *pgDB,char *ownername)
{
    int found = 0;
    
    if(pgDB->pgCount == 0)
    {
        printf("\nNo PG Found...!\n");
        return;
    }
    
    printf("-----------------------------------------------------------------------------------------------------------\n");
    printf("%-3s %-20s %-20s %-10s %-25s %-5s %-5s %-5s\n","No", "City", "PG Name", "Rent", "Avail/Total", "1S", "2S", "3S");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    for(int i = 0;i < pgDB->pgCount;i++)
    {
       PG *pg = &pgDB->pgArr[i]; 
       if(strcmp(pg->ownerName,ownername) == 0)
       {
        printf("%-3d %-20s %-20s %-10d %-12d/%-12d %-5d %-5d %-5d\n",i + 1,pg->city, pg->pgName, pg->rent, pg->availableRooms,pg->totalRooms, pg->sharing1, pg->sharing2, pg->sharing3);  
         found = 1;
        printf("----------------------------------------------------------------------------------------------------------\n");
       }
    }
       if(!found)
       printf("No PGs registerd under your name\n\n");
    return;
}

void editpg(PGDatabase *pgDB,char *ownername)
{
    viewmypg(pgDB,ownername);
    printf("\n\n");

    char str[30];
    int num;
    
    int choice; 
    int index;
    printf("Enter pg number: ");
    scanf("%d",&index);

   

    printf("    EDIT PG BY : \n");
    printf("1.Edit by City\n");
    printf("2.Edit by Name\n");
    printf("3.Edit by Total Rooms:\n");
    
    printf("4.Edit by Rent\n");
    printf("5.Edit by 1 Sharing Rooms\n");
    printf("6.Edit by 2 Sharing Rooms\n");
    printf("7.Edit by 3 Sharing Rooms\n\n");
    printf("Enter the choice: ");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        while(1)
            {
                printf("Enter new city: ");
                scanf(" %[^\n]",str);

                if(namevalidation(str))
                {
                    strcpy(pgDB->pgArr[index-1].city,str);
                    break;
                }
                else
                {
                    printf("Pls Enter valid City Name Format....!\n");
                }
            }
        break;
        case 2:
        while(1)
            {
                printf("Enter new PG name: ");
                scanf(" %[^\n]",str);

                if(namevalidation(str))
                {
                    strcpy(pgDB->pgArr[index-1].pgName,str);
                    break;
                }
                else
                {
                    printf("Pls Enter valid PG Name Format....!\n");
                }
            }
        break;
        case 3:
        while(1)
            {
                printf("Enter new Total rooms: ");
                scanf(" %d",&num);
                if(num >= 0  && num <= 999999)
                {
                    pgDB->pgArr[index-1].totalRooms = num;
                    break;
                    
                }
                else
                {
                    printf("Enter Valid Number\n");
                }
            }
        break;
        
        case 4:
        while(1)
            {
               printf("Enter new Rent: ");
                scanf(" %d",&num);
                if(num >= 0  && num <= 999999)
                {
                    pgDB->pgArr[index-1].rent = num;
                    break;
                    
                }
                else
                {
                    printf("Enter Valid Number\n");
                }
            }
        break;
        case 5:
        while(1)
            {
                printf("Enter new number of 1 sharing room: ");
                scanf(" %d",&num);
                if(num >= 0  && num <= 999999)
                {
                    pgDB->pgArr[index-1].sharing1 = num;
                    break;
                    
                }
                else
                {
                    printf("Enter Valid Number\n");
                }
            }
        break;
        case 6:
        while(1)
            {
                printf("Enter new number of 2 sharing room: ");
                scanf(" %d",&num);
                if(num >= 0  && num <= 999999)
                {
                    pgDB->pgArr[index-1].sharing2 = num;
                    break;
                    
                }
                else
                {
                    printf("Enter Valid Number\n");
                }
            }
        break;
        case 8:
        while(1)
            {
                printf("Enter new number of 3 sharing room: ");
                scanf(" %d",&num);
                if(num >= 0  && num <= 999999)
                {
                    pgDB->pgArr[index-1].sharing3 = num;
                    break;
                    
                }
                else
                {
                    printf("Enter Valid Number\n");
                }
            }
        break;
    }

        int s1 = pgDB->pgArr[index-1].sharing1;
        int s2 = pgDB->pgArr[index-1].sharing2;
        int s3 = pgDB->pgArr[index-1].sharing3;
        pgDB->pgArr[index-1].availableRooms = s1 + s2 + s3;
        savePGsToFile(pgDB);
        printf("Your PG edited Successfully......!\n\n");
return;
}