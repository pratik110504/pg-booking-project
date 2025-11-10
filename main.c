#include<stdio.h>
#include "PG.h"


int main()
{
    int choice;
    Information information;
    PGDatabase pgDB;

    initialize(&information,&pgDB);
   



    do
    {
        printf("WELCOME TO PG BOOKING.....!!!\n");
        printf("1)Register\n");
        printf("2)Login\n");
        printf("3)Exit\n");
        printf("Enter the Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
            createRegister(&information);
            saveUsersToFile(&information);
            break;

            case 2:
            UserLogin(&information,&pgDB);
            break;

            case 3:
            printf("\n\nThank you for using PG Booking System....!\n\n");
            break;

            default:
            printf("Invalid Choice.....!\n");
        }


    }while(choice != 3);
    return 0;
}