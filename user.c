#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "PG.h"


void userMenu(PGDatabase *pgDB,Information *information)
{
   int choice;
   do
   {
    printf("1.View Availablity of PGs\n");
    printf("2.Book a PG\n");
    printf("3.Logout\n");
    printf("Enter the choice :");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        Viewavailablity(pgDB);
        break;

        case 2:
        bookpg(pgDB,information);
        break;

        case 3:
        printf("Logging Out\n\n");
        break;

        default:
        printf("Invalid input\n\n");

    }
   }while(choice != 3);
   return;
}

void Viewavailablity(PGDatabase *pgDB)
{
    if(pgDB->pgCount == 0)
    {
        printf("NO PG FOUND..........!\n");
        return;
    }
    
    
    printf("-----------------------------------------------------------------------------------------------------------\n");
    printf("%-3s %-20s %-20s %-10s %-25s %-5s %-5s %-5s\n","No", "City", "PG Name", "Rent", "Avail/Total", "1S", "2S", "3S");
    printf("-----------------------------------------------------------------------------------------------------------\n");
    for(int i = 0;i < pgDB->pgCount;i++)
    {
        PG *pg = &pgDB->pgArr[i]; 
       
        {
        printf("%-3d %-20s %-20s %-10d %-7d/%-7d %-5d %-5d %-5d\n",i + 1,pg->city, pg->pgName, pg->rent, pg->availableRooms,pg->totalRooms, pg->sharing1, pg->sharing2, pg->sharing3);  
        
        }
    }
    
    printf("-------------------------------------------------------------------------------------------------------------\n");

  return;
}

void bookpg(PGDatabase *pgDB,Information *information)
{

      Viewavailablity(pgDB);
      int choice;
      int sharing;
    
    while(1)
    {
        printf("Enter PG number: ");
        scanf("%d",&choice);

        if(choice >=  1 && choice <= pgDB->pgCount)
       {
            PG *pg = &pgDB->pgArr[choice - 1];
            while(1)
            {
                            printf("\n\n-----Select Sharing(1, 2, 3)------------\n");
                            printf("Enter the Sharing:- ");
                            scanf("%d",&sharing);
                        
                if(sharing >= 1  && sharing <= 3 )
                    {
                        if( pg->availableRooms == 0 )
                        {
                                printf("\nNo Rooms are Available........!\n\n");
                                return;
                        }
                        if(sharing == 1 )
                        {
                            int select;
                            printf("Rent for %d sharing is %d\n\n",sharing,pg->rent + 2000);
                            printf("\n----Confirm Booking-----\n");
                            printf("1)YES\n2)NO\n");
                            while(1)
                            {
                                    printf("Enter the choice 1 or 2: \n");
                                    scanf("%d",&select);
                                    if(select == 1 || select == 2 )
                                    {
                                        if(select == 2)
                                        {
                                        return;
                                        }
                                        if(select == 1)
                                        {
                                        pg->sharing1--;
                                        pg->availableRooms--;
                                        printf("PG Booked Successfully...!\n\n");
                                        printf("------------Owner details--------");
                                        printf("Owner name:%s\n \n",pg->ownerName);
                                        savePGsToFile(pgDB);
                                        return;
                                        }
                                    
                                    }
                                    else
                                    {
                                        printf("Enter choice in 1 or 2\n\n");
                                    }
                            }
                        }
                        else if(sharing == 2 )
                        {
                            int select;
                            printf("Rent for %d sharing is %d\n\n",sharing,pg->rent + 1000);
                            printf("\n----Confirm Booking-----\n");
                            printf("1)YES\n2)NO\n");
                            while(1)
                            {
                                    printf("Enter the choice 1 or 2: \n");
                                    scanf("%d",&select);
                                    if(select == 1 || select == 2 )
                                    {
                                        if(select == 2)
                                        {
                                        return;
                                        }
                                        if(select == 1)
                                        {
                                        pg->sharing2--;
                                        
                                        pg->availableRooms--;
                                        printf("PG Booked Successfully...!\n\n");
                                        printf("------------Owner details--------");
                                        printf("Owner name:%s\n \n",pg->ownerName);
                                        savePGsToFile(pgDB);
                                        return;
                                        }
                                    
                                    }
                                    else
                                    {
                                        printf("Enter choice in 1 or 2\n\n");
                                    }
                            }
                        }
                            
                        else if(sharing == 3 )
                        {
                            int select;
                            printf("Rent for %d sharing is %d\n\n",sharing,pg->rent );
                            printf("\n----Confirm Booking-----\n");
                            printf("1)YES\n2)NO\n");
                            while(1)
                            {
                                    printf("Enter the choice 1 or 2: \n");
                                    scanf("%d",&select);
                                    if(select == 1 || select == 2 )
                                    {
                                        if(select == 2)
                                        {
                                        return;
                                        }
                                        if(select == 1)
                                        {
                                        pg->sharing3--;
                                        pg->availableRooms--;
                                        printf("PG Booked Successfully...!\n\n");
                                        printf("------------Owner details--------");
                                        printf("Owner name:%s\n \n",pg->ownerName);
                                        savePGsToFile(pgDB);
                                        return;
                                        }
                                    
                                    }
                                    else
                                    {
                                        printf("Enter choice in 1 or 2\n\n");
                                    }
                            }
                        }
                        
                            
                    }
                    else
                        {
                            printf("Invalid Sharing\n\n");
                        }
                   
        }
        }
    }

}