 #include <stdio.h>
 #include <string.h>
 #include <time.h>

// char * test(int choice ){
//     char * toto;
//     if (choice){
//         strcpy(toto,"Answer 1 \n");
//     }
//     else {
//         strcpy(toto,"Answer 0 \n");
//     }
//     return toto;
// }

 void main(int argc, char ** argv){
     char chaine[]="zeub  ";
     char chai[]="nonee ";
     if (strcmp(chaine,chai)){
         printf("oui\n");
     }
     time_t ti ;
     time(&ti);
     printf("%s",ctime(&ti));
     //strcpy(chaine,chai);
     printf("%s\n", chaine);
     if (strcmp(chaine,chai)){
         printf("ouioui\n");
     }
     printf("Result : %s\n",strncpy(chai,chaine,strlen(chaine)));
     printf("diabete %i\n",strcmp("oui","ouie"));
    // char * answer1=test(0);
    // char * answer2=test(1);
    // printf("%s \n %s \n",answer1,answer2);

 }