#ifndef STRUCTURESAE_H_INCLUDED
#define STRUCTURESAE_H_INCLUDED
#define TAILLE 50

long long nb_client;
int marge;

typedef struct{
    int jour ;
    int mois ;
    int annee ;
} DATE ;

DATE date_jour;

typedef struct {
    char prenom[TAILLE] , nom[TAILLE] , ville[TAILLE] , mel[TAILLE] , profession[TAILLE] ;
    char cp[6] ;
    DATE date_nai ;
    char tel[15];
    int age;
} CLIENT ;


#endif // STRUCTURESAE_H_INCLUDED
