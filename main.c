// Anis DarHammouda ID:1230834 sec: Lab: 1 lecture: 1
#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE 100
#define NAMESIZE 50
#include <string.h>

void displayMainMenu();
void addBook(char [][NAMESIZE],int [],double [],int *);
void removeBook(char [][NAMESIZE],int [],double [],int *);
void searchForBook(char [][NAMESIZE],int [],double [],int);
void uploadDataFile(char [][NAMESIZE],int [],double [],int *);
void updateDataFile(char [][NAMESIZE],int [],double [],int);
void printBooks(char [][NAMESIZE],int [],double [],int);

int main()
{
    printf("Welcome to My BookStore Management System:\n\n");
    int size;
    int bins[MAXSIZE];
    double prices[MAXSIZE];
    char names[MAXSIZE][NAMESIZE];

    uploadDataFile(names,bins,prices,&size);
    int opr;  // opr : The operation the user had been enter
    do{
    displayMainMenu();
    scanf("%d",&opr);
    switch(opr){
     case 1:
        addBook(names,bins,prices,&size);
        break;
     case 2:
         removeBook(names,bins,prices,&size);
         break;
     case 3:
        searchForBook(names,bins,prices,size);
        break;
     case 4:
        printBooks(names,bins,prices,size);
        break;
     case 5:
        updateDataFile(names,bins,prices,size);
        printf("\nThank you for using My BookStore Management System. GoodBye\n\n");
        break;
     default:
        printf("\nNo such operation!  Please try again.\n\n");
    }
    }
    while(opr != 5);
    return 0;
}

void displayMainMenu()
{
    printf("Please Select an Operation (1-4):\n");
    printf("1- Add a Book:\n");
    printf("2- Remove a Book:\n");
    printf("3- Search for a Book:\n");
    printf("4- Print Book list:\n");
    printf("5- Exit System:\n\n");

}


void addBook(char names[][NAMESIZE],int bins[],double prices[],int *size)
{
    int bin,i,found,temp;
    double price;
    char name[NAMESIZE];
    if ((*size) >= MAXSIZE)
        printf("sorry the list is full\n");
    else
    {
        printf("Enter bin number for Book\n");
        scanf("%d",&bin);

        for (i = 0; i < *size;i++)
        {
            if(bins[i] == bin)
            {
                found = 1;
                break;
            }
            else
                found = 0;
        }
        for(i = 0;i < *size ;i++)
        {
            if(found == 1)
            {
                 printf("book bin number already exist\n");
            break;
            }
                else
                {
                     printf("Enter name of book:\n");
                     scanf("%s",name);
                     printf("Enter price of Book\n");
                     scanf("%lf",&price);
                   for(i = (*size) - 1; i >= 0 && bins[i] > bin ;i--)
                   {
                        bins[i+1] = bins[i];
                        prices[i+1] = prices[i];
                        strcpy(names[i + 1],names[i]);
                   }
                    (*size)++;
                    bins[i + 1] = bin;
                    prices[i + 1] = price;
                    strcpy(names[i + 1],name);
                    printf("Book with bin %d has been added\n\n",bin);
                    break;
                    }
                }
            }
        }



void removeBook(char names[][NAMESIZE],int bins[],double prices[],int *size)
{
    int bin,i,found;
    int p;            // the position of bin to remove
    if(*size > 0)
    {
      printf("Enter bin for book to remove:\n");
      scanf("%d",&bin);
      for(i = 0;i < *size; i++)
      {
      if (bins[i] == bin)
      {
        found = 1;
        p = i;
        break;
      }
      else
        found = 0;
      }
      if (found)
      {
        for(i = p; i < (*size)-1 ;i++)
        {
        bins[i] = bins[i+1];
        prices[i] = prices[i+1];
        strcpy(names[i],names[i+1]);
        }
        (*size)--;
       printf("Book with bin %d has been removed\n\n",bin);
      }
      else
        printf("book with bin %d does not exist\n\n",bin);
    }
    else
        printf("Error: the list is empty\n");


}

void searchForBook(char names[][NAMESIZE],int bins[],double prices[],int size)
{
    int bin,i,found;
    int p; // the position of bin to search
    if(size > 0)
    {
      printf("Enter bin for book to search for \n");
      scanf("%d",&bin);
      for(i = 0;i < size; i++)
      {
      if (bins[i] == bin)
      {
        found = 1;
        p = i;
        break;
      }
      else
        found = 0;
      }
      if (found)
        printf("Name = %s\t\t\tbin# = %d\t\tprice = %.2lf\n\n" ,names[p], bins[p] ,prices[p]);
    else
        printf("book with bin %d does not exist\n\n",bin);
    }


}

void updateDataFile(char names[][NAMESIZE],int bins[],double prices[],int size)
{
     printf("\nUpdating data file ...\n");
     FILE *out;
     out = fopen("books.txt","w");
     for(int i = 0;i < size; i++)
     {
         fprintf(out,"%s\t\t\t%d\t\t%.2lf" ,names[i],bins[i],prices[i]);
         fprintf(out,"\n");
     }
     fclose(out);
     printf("Data File updated\n");
}

void uploadDataFile(char names[][NAMESIZE],int bins[],double prices[],int *size)
{
    *size = 0;
    printf("Uploading data file ...\n");
    FILE *in;
     int status;
     in = fopen("books.txt","r");
     while (*size < MAXSIZE)
     {
          status = fscanf(in,"%s%d%lf" ,&names[*size],&bins[*size],&prices[*size]);
          if (status == EOF)
            break;
          (*size)++;
     }
     fclose(in);
    printf("Data File uploaded\n\n\n");
}

void printBooks(char names[][NAMESIZE],int bins[],double prices[],int size)
{
    int i;
    for(i = 0; i < size ;i++)
    {
        printf(" Name = %-50s bin# = %d\t\tprice = %.2lf" ,names[i],bins[i],prices[i]);
        printf("\n");
    }
    printf("\n");
}
