#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "PG.h"

void saveUsersToFile(Information *info)
{
    FILE *fp = fopen("users.csv", "w");
    if (fp == NULL) return;

    for(int i = 0; i < info->infoCount; i++)
    {
        fprintf(fp, "%s,%s,%s,%s\n",
                info->arr[i].name,
                info->arr[i].phone,
                info->arr[i].pass,
                info->arr[i].role);
    }
    fclose(fp);
}

void loadUsersFromFile(Information *info)
{
    FILE *fp = fopen("users.csv", "r");
    if (fp == NULL) return;

    while(fscanf(fp,"%49[^,],%19[^,],%19[^,],%9[^\n]",
                 info->arr[info->infoCount].name,
                 info->arr[info->infoCount].phone,
                 info->arr[info->infoCount].pass,
                 info->arr[info->infoCount].role) == 4)
    {
        info->infoCount++;
    }
    fclose(fp);
}

void savePGsToFile(PGDatabase *pgDB)
{
    FILE *fp = fopen("pgdata.csv", "w");
    if (fp == NULL) return;

    for(int i = 0; i < pgDB->pgCount; i++)
    {
        PG *pg = &pgDB->pgArr[i];
        fprintf(fp, "%s,%s,%d,%d,%d,%d,%d,%d,%s\n",
                pg->city, pg->pgName, pg->totalRooms, pg->availableRooms,
                pg->rent, pg->sharing1, pg->sharing2, pg->sharing3,
                pg->ownerName);
    }
    fclose(fp);
}

void loadPGsFromFile(PGDatabase *pgDB)
{
    FILE *fp = fopen("pgdata.csv", "r");
    if (fp == NULL) return;

    while(fscanf(fp, " %49[^,],%49[^,],%d,%d,%d,%d,%d,%d,%19[^\n]\n",
                 pgDB->pgArr[pgDB->pgCount].city,
                 pgDB->pgArr[pgDB->pgCount].pgName,
                 &pgDB->pgArr[pgDB->pgCount].totalRooms,
                 &pgDB->pgArr[pgDB->pgCount].availableRooms,
                 &pgDB->pgArr[pgDB->pgCount].rent,
                 &pgDB->pgArr[pgDB->pgCount].sharing1,
                 &pgDB->pgArr[pgDB->pgCount].sharing2,
                 &pgDB->pgArr[pgDB->pgCount].sharing3,
                 pgDB->pgArr[pgDB->pgCount].ownerName) == 9)
    {
        pgDB->pgCount++;
    }
    fclose(fp);
}