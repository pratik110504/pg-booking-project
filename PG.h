#ifndef PG_H
#define PG_H

typedef struct 
{
    char name[50];
    char phone[20];
    char pass[20];
    char role[10];
}Info;

typedef struct 
{
    int infoCount;
    Info arr[100];
}Information;

typedef struct
{
    char city[50];
    char pgName[50];
    int totalRooms;
    int availableRooms;
    int rent;

    int sharing1;
    int sharing2;
    int sharing3;
    char ownerName[20];

} PG;


typedef struct
{
    int pgCount;
    PG pgArr[100];
} PGDatabase;



void initialize(Information *information,PGDatabase *pgDB);
void createRegister(Information *information);
void UserLogin(Information *information,PGDatabase *pgDB);
void ownerMenu(PGDatabase *pgDB,char *ownername);
void userMenu(PGDatabase *pgDB,Information *information);
void addpg(PGDatabase *pgDB,char *ownername);
void Viewavailablity(PGDatabase *pgDB);
void bookpg(PGDatabase *pgDB,Information *information);
void viewmypg(PGDatabase *pgDB,char *ownername);
void editpg(PGDatabase *pgDB,char *ownername);
int namevalidation(char *str);
int isnumber(char *str);
void saveUsersToFile(Information *information);
void loadUsersFromFile(Information *information);
void savePGsToFile(PGDatabase *pgDB);
void loadPGsFromFile(PGDatabase *pgDB);



#endif