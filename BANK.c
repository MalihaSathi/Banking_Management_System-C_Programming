#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct user {
   char name[50];
   char phone[50];
   char acnum[50];
   char passw[50];
   float balance;
   };
   int main()
   {
       struct user usr,usr1;
       FILE *fp;
       char filename[50],phone[50],pword[50],passw1[50],passw2[50];
       int opt,choice;
       char cont='y';
       float amount;
       printf("\t What do you want to do?\n");
       printf("\t 1. Register an account\n");
       printf("\t 2.Login to account\n");

       printf("\t Your choice:");
       scanf("%d",&opt);
       getchar();
       if(opt==1)
       {
           system("cls");
           printf("\n\tEnter Your Full Name:");
           gets(usr.name);
           printf("\n\tEnter the Phone Number:");
           gets(usr.phone);
           printf("\n\tEnter the Account Number:");
           gets(usr.acnum);
           printf("\n\tEnter the Password:");
           gets(usr.passw);
           usr.balance=0;
           strcpy(filename,usr.phone);

           fp=fopen(strcat(filename,".dat"),"wb");
           fwrite(&usr,sizeof(struct user),1,fp);
           if(fwrite!=0&&fp)   {
               printf("\n\tAccount registered successfully");
           }
           else {
            printf("\n\tSomething went wrong.Please try again");
           }
           fclose(fp);
       }
           if(opt==2)
           {
               system("cls");
               printf("\n PHone number:\t");
               scanf("%s",phone);
               printf("\n Password:\t");
               scanf("%s",pword);
               strcpy(filename,phone);
               fp=fopen(strcat(filename,".dat"),"rb");
               if(fp== NULL)
               {
                   printf("Account number is not regusterred");
               }
               else {
               fread(&usr,sizeof ( struct user),1,fp);
               fclose(fp);
               if(!strcmp(pword,usr.passw))
               {
                   while(cont=='y')
                   {
                       system("cls");
                       printf("\n Press 1 to check balance");
                       printf("\n Press 2 to deposit an amount");
                       printf("\n Press 3 to withdraw an amount");
                       printf("\n press 4 to transfer an amount");
                       printf("\n Press 5 to change the password");
                       printf("\n\n YOur choice:");
                       scanf("%d",&choice);
                       switch(choice)
                       {
                       case 1:
                        printf("\n Your Current Balance is:%.2f",usr.balance);
                        break;
                       case 2:
                        printf("Enter the amount to deposit:");
                        scanf("%f",&amount);
                         usr.balance+= amount;
                         fp=fopen(filename,"wb");
                         fwrite(&usr,sizeof(struct user),1,fp);

                         if(fwrite!=NULL) {
                            printf("\nSuccessfully deposited\n");
                         }
                         fclose(fp);
                        break;
                       case 3:
                        printf("enter the amount to withdraw:");
                        scanf("%f",&amount);
                        usr.balance=usr.balance- amount;
                        fp=fopen(filename,"wb");
                        fwrite(&usr,sizeof(struct user),1,fp);
                        if(fwrite!=NULL) {
                            printf("Successfully withdrawed");
                        }
                        fclose(fp);
                       case 4:
                        printf("Enter the phone number to transfer");
                        scanf("%s",&phone);
                        printf("Enter the amount to transfer:");
                        scanf("%f",&amount);
                        if(amount>usr.balance) {
                            printf("Insufficient balance");
                        }
                        else {
                            strcpy(filename,phone);
                            fp=fopen(strcat (filename,".dat"),"rb");
                            fread(&usr1,sizeof(struct user),1,fp);
                            fclose(fp);
                            fopen(filename,"wb");
                            usr1.balance+=amount;
                            fwrite(&usr1,sizeof(struct user),1,fp);
                            fclose(fp);
                            if(fwrite!=NULL) {
                            printf("Successfully transfered");
                            strcpy(filename,usr.phone);
                            fp=fopen(strcat (filename,".dat"),"wb");
                            usr.balance=usr.balance-amount;
                            fwrite(&usr,sizeof(struct user),1,fp);

                        fclose(fp);
                            }

                        }



                       case 5:
                        printf("enter the old password:");
                        scanf("%s",&pword);
                        fp=fopen(filename,"wb");
                        fwrite(&usr,sizeof(struct user),1,fp);
                        if(!strcmp(pword,usr.passw))
                        {
                        printf("enter the new password:");
                        scanf("%s",&passw1);
                        printf("confirm the new password:");
                        scanf("%s",passw2);
                        if(passw1==passw2)
                        {
                        strcpy(filename,usr.phone);

                        printf("Password changed successfully.");

                        }
                        }
                        fclose(fp);

                       }
                       printf("\nDo you want to continue the transaction?[y/n]\t");
                       scanf("%s",&cont);

                   }
                   printf("Password matched");
               }
               else {
                printf("Invalid password");
               }
               }


           }

  return 0;
   }
