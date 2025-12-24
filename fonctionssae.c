#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fonctionssae.h"

void calcul_client (FILE* fichier) {
    char ligne[150];
    rewind(fichier);
    while (!feof(fichier)){
        fgets(ligne, 150, fichier);
        if (strcmp(ligne, "\n\0")!=0)
            nb_client++;
    }
    nb_client=nb_client-1;
}

void suppr_retour_chariot (char ch[]){
    int i=0;
    while (ch[i]!='\n' && ch[i]!='\0')
        i=i+1;
    if (ch[i]=='\n')
        ch[i]='\0';
}

int recherche_tel (CLIENT liste[], char tel[]){
    int trouve=0;
    int i=0;
    while (i<nb_client && trouve<0){
        if (strcmp(liste[i].tel, tel)==0)
            trouve=i;
        i++;
    }
    return trouve;
}

void ajout(CLIENT liste[]){
    int erreur=0;
    printf("Si vous ne voulez pas rentre une information, appuyez sur entrer\n") ;

    printf("Donner le prenom du client : ") ;
    fgets(liste[nb_client].prenom, TAILLE, stdin);
    suppr_retour_chariot(liste[nb_client].prenom);

    printf("Donner le nom du client : ") ;
    fgets(liste[nb_client].nom, TAILLE, stdin);
    suppr_retour_chariot(liste[nb_client].nom);

    printf("Donner la ville du client : ") ;
    fgets(liste[nb_client].ville, TAILLE, stdin);
    suppr_retour_chariot(liste[nb_client].ville);

    printf("Donner le code postal du client : ") ;
    fgets(liste[nb_client].cp, 7, stdin);
    suppr_retour_chariot(liste[nb_client].cp);

    do {
        printf("Donner le telephone du client en separant les numeros par un . (information obligatoire) : ") ;
        fgets(liste[nb_client].tel, 16, stdin);
        suppr_retour_chariot(liste[nb_client].tel);
        if (strlen(liste[nb_client].tel)!=14) {
            printf("Erreur de saisie, il faut 10 chiffres et 4 points\n");
            erreur=-1;
        }
        else {
            erreur=recherche_tel(liste, liste[nb_client].tel);
            if (erreur != -1)
                printf("Ce numero de telephone existe deja, veuillez en entrer un autre.\n");
        }
    } while (erreur > -1);

    printf("Donner l'adresse mail du client : ") ;
    fgets(liste[nb_client].mel, TAILLE, stdin);
    suppr_retour_chariot(liste[nb_client].mel);

    printf("Donner la profession du client : ") ;
    fgets(liste[nb_client].profession, TAILLE, stdin);
    suppr_retour_chariot(liste[nb_client].profession);

    printf("Donner la date de naissance du client en separant les numeros par un / : ") ;
    scanf("%d/%d/%d", &liste[nb_client].date_nai.jour , &liste[nb_client].date_nai.mois , &liste[nb_client].date_nai.annee) ;
    liste[nb_client].age=age(liste[nb_client]);

    nb_client++;
    marge--;
    fflush(stdin);
}

void passe_liste (FILE* fichier, CLIENT liste[]){
    long long no_client=0;
    rewind(fichier);

    while (!feof(fichier) && no_client<nb_client) {
        extraction_char(fichier, liste[no_client].prenom);

        extraction_char(fichier, liste[no_client].nom);

        extraction_char_villecp(fichier, liste[no_client].ville, liste[no_client].cp);

        extraction_char(fichier, liste[no_client].tel);

        extraction_char(fichier, liste[no_client].mel);

        extraction_char(fichier, liste[no_client].profession);

        if (fscanf(fichier, "%d/%d/%d\n", &liste[no_client].date_nai.jour , &liste[no_client].date_nai.mois , &liste[no_client].date_nai.annee)!=3) {
            liste[no_client].date_nai.jour=0;
            liste[no_client].date_nai.mois=0;
            liste[no_client].date_nai.annee=0;
        }
        liste[no_client].age=age(liste[no_client]);

        no_client++;
    }
}

void extraction_char (FILE* fichier, char* pt) {
    char carac;
    int i;

    carac=fgetc(fichier);
    i=0;
    while (!feof(fichier) && (carac!=',' && carac!='\n')){
        *(pt+i)=carac;
        carac=fgetc(fichier);
        i++;
    }
    *(pt+i)='\0';
}

void extraction_char_villecp (FILE* fichier, char* pt_ville, char* pt_cp) {
    char carac;
    int i=0, i_cp=0;

    carac=fgetc(fichier);
    while (!feof(fichier) && (carac!=',' && carac!='\n')){
        *(pt_ville+i)=carac;
        carac=fgetc(fichier);
        i++;
    }
    *(pt_ville+i)='\0';
    if (i>5) {
        i=i-5;
        while (i_cp<=i) {
            *(pt_cp+i_cp)=*(pt_ville+(i+i_cp));
            i_cp++;
        }
        *(pt_ville+i-1)='\0';
    }
}

void affiche (CLIENT liste[], int i_fin, int i_debut) {
    for (int i=i_debut ; i<=i_fin ; i++){

        printf("\n");
        printf("Prenom : %s \n",liste[i].prenom);
        printf("Nom : %s \n",liste[i].nom);
        printf("Ville : %s \n",liste[i].ville);
        printf("Code postal : %s \n",liste[i].cp);
        printf("Telephone : %s \n",liste[i].tel);
        printf("Mail : %s \n",liste[i].mel);
        printf("Profession : %s \n",liste[i].profession);
        printf("Age : %02d ans \n", liste[i].age);
    }
}

void modifier (CLIENT liste[], int i) {
    int reponse, erreur=0;

    printf("1/ Prenom : %s \n",liste[i].prenom);
    printf("2/ Nom : %s \n",liste[i].nom);
    printf("3/ Ville : %s \n",liste[i].ville);
    printf("4/ Code postal : %s \n",liste[i].cp);
    printf("5/ Telephone : %s \n",liste[i].tel);
    printf("6/ Mail : %s \n",liste[i].mel);
    printf("7/ Profession : %s \n",liste[i].profession);
    printf("8/ Date de naissance : %d/%d/%d ",liste[i].date_nai.jour , liste[i].date_nai.mois , liste[i].date_nai.annee ) ;
    do {
        printf("Que voulez vous modifier ? (0 pour arreter): ");
        scanf("%d", &reponse);
        fflush(stdin);
        switch (reponse) {
        case 1:
            printf("Entrez le nouveau prenom : ");
            fgets(liste[i].prenom, TAILLE, stdin);
            suppr_retour_chariot(liste[i].prenom);
            break;
        case 2:
            printf("Entrez le nouveau nom : ");
            fgets(liste[i].nom, TAILLE, stdin);
            suppr_retour_chariot(liste[i].nom);
            break;
        case 3:
            printf("Entrez la nouvelle ville : ");
            fgets(liste[i].ville, TAILLE, stdin);
            suppr_retour_chariot(liste[i].ville);
            break;
        case 4:
            printf("Entrez le nouveau code postal : ");
            fgets(liste[i].cp, TAILLE, stdin);
            suppr_retour_chariot(liste[i].cp);
            break;
        case 5:
            do {
                printf("Donner le telephone du client en separant les numeros par un . (information obligatoire) : ") ;
                fgets(liste[i].tel, 16, stdin);
                suppr_retour_chariot(liste[i].tel);
                if (strlen(liste[nb_client].tel)!=15) {
                    printf("Erreur de saisie\n");
                    erreur=1;
                }
                else {
                    erreur=recherche_tel(liste, liste[nb_client].tel);
                    if (erreur)
                        printf("Ce numero de telephone existe deja, veuillez en entrer un autre.\n");
                }
            } while (erreur);
            break;
        case 6:
            printf("Entrez la nouvelle adresse email : ");
            fgets(liste[i].mel, TAILLE, stdin);
            suppr_retour_chariot(liste[i].mel);
            break;
        case 7:
            printf("Entrez la nouvelle profession : ");
            fgets(liste[i].profession, TAILLE, stdin);
            suppr_retour_chariot(liste[i].profession);
            break;
        case 8:
            printf("Donner la nouvelle date de naissance en separant les numeros par un / : ") ;
            scanf("%d/%d/%d", &liste[i].date_nai.jour , &liste[i].date_nai.mois , &liste[i].date_nai.annee) ;
            break;
        case 0:
            printf("Arret de la modification\n");
            break;
        default:
            printf("Erreur de saisie\n");
            break;
        }
    }while (reponse!=0);

}

void supprimer(CLIENT liste[], int i) {
    int reponse;

    printf("1/ Prenom : %s \n",liste[i].prenom);
    printf("2/ Nom : %s \n",liste[i].nom);
    printf("3/ Ville : %s \n",liste[i].ville);
    printf("4/ Code postal : %s \n",liste[i].cp);
    printf("5/ Telephone : %s \n",liste[i].tel);
    printf("6/ Mail : %s \n",liste[i].mel);
    printf("7/ Profession : %s \n",liste[i].profession);
    printf("8/ Age : %02d \n", age(liste[i]));
    printf("Etes vous sur de vouloir supprimer ce client ? (1 pour oui, autre chiffre pour non): ");
    scanf("%d", &reponse);
    if (reponse==1)
        liste[i].tel[0]='\0';
}

void sauvegarder(CLIENT liste[], FILE* annuaire) {
    int i=0;
    rewind(annuaire);
    while (i<nb_client){
        if (liste[i].tel[0]!='\0') {
            if (strcmp(liste[i].ville, liste[i].cp)==0)
                fprintf(annuaire , "%s,%s,,%s,%s,%s,%02d/%02d/%04d\n", liste[i].prenom ,liste[i].nom, liste[i].tel , liste[i].mel, liste[i].profession, liste[i].date_nai.jour , liste[i].date_nai.mois , liste[i].date_nai.annee) ;
            else
                fprintf(annuaire , "%s,%s,%s %s,%s,%s,%s,%02d/%02d/%04d\n", liste[i].prenom ,liste[i].nom, liste[i].ville, liste[i].cp , liste[i].tel , liste[i].mel, liste[i].profession, liste[i].date_nai.jour , liste[i].date_nai.mois , liste[i].date_nai.annee) ;
        }
        i++;
    }
}

int tri_filtre (CLIENT liste[], int i_fin, char filtre[], int type){
    int i=0, i_insertion=0, j=0;
    char filtrelim[TAILLE];

    while (j<TAILLE){
        filtrelim[j]=filtre[j];
        j++;
    }
    j=strlen(filtre);
    filtrelim[j-1]++;

    do {
        switch (type) {
            case 1:
                if (stricmp(liste[i].prenom, filtre)>=0) {
                    if (stricmp(liste[i].prenom, filtrelim)<0) {
                        echange(liste, i, i_insertion);
                        i_insertion++;
                    }
                }
                i++;
                break;
            case 2:
                if (stricmp(liste[i].nom, filtre)>=0) {
                    if (stricmp(liste[i].nom, filtrelim)<0) {
                        echange(liste, i, i_insertion);
                        i_insertion++;
                    }
                }
                i++;
                break;
            case 3:
                if (stricmp(liste[i].profession, filtre)>=0) {
                    if (stricmp(liste[i].profession, filtrelim)<0) {
                        echange(liste, i, i_insertion);
                        i_insertion++;
                    }
                }
                i++;
                break;
            case 4:
                if (stricmp(liste[i].cp, filtre)>=0) {
                    if (stricmp(liste[i].cp, filtrelim)<0) {
                        echange(liste, i, i_insertion);
                        i_insertion++;
                    }
                }
                i++;
                break;
            default:
                printf("Erreur de saisie");
                i=nb_client;
                break;
            }
    } while (i<=i_fin) ;
    return i_insertion-1;
}

int tri_filtre_age (CLIENT liste[], int i_fin, int age_c) {
    int i=0, i_insertion=0;

    do {
        if (liste[i].age==age_c) {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        i++;
    } while (i<=i_fin) ;
    return i_insertion-1;
}

int tri_filtre_nul (CLIENT liste[], int i_fin) {
    int i=0, i_insertion=0;

    do {
        if (liste[i].prenom[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].nom[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].ville[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].cp[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].mel[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].profession[0]=='\0') {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        else if (liste[i].age==0) {
            echange(liste, i, i_insertion);
            i_insertion++;
        }
        i++;
    } while (i<=i_fin) ;
    return i_insertion-1;
}

void echange (CLIENT liste[], int i, int j){
    CLIENT tmp;

    tmp=liste[i];
    liste[i]=liste[j];
    liste[j]=tmp;

}



int age(CLIENT client){
    int age_c ;
    if (client.date_nai.annee!=0) {
        age_c = date_jour.annee - client.date_nai.annee ;
        if(date_jour.mois < client.date_nai.mois)
            age_c--;

        else if(date_jour.mois == client.date_nai.mois)
            if(date_jour.jour < client.date_nai.jour)
                age_c--;
    }
    else
        age_c=0;
    return age_c ;
}

int menu_recherche(CLIENT liste[]){
    int i = nb_client ;
    int j ;
    int trouve = 0 ;
    int rep ;
    char tel_rec[15] ;
    char nom_rec[TAILLE] ;
    char pren_rec[TAILLE];
    char mel_rec[TAILLE] ;
    while(trouve != 1 && i >= 0){
    printf("\n1/ Nom \t\t2/ Prenom \n");
    printf("3/ Telephone \t4/Adresse mail\n");
    printf("0/ Annuler\n");
    printf("Quel critere voulez-vous utilise ? ");
    scanf("%d", &rep) ;
    switch(rep){
    case 1:
        printf("\nEcrire le nom de la personne recherche : ");
        fflush(stdin);
        fgets(nom_rec, TAILLE, stdin);
        suppr_retour_chariot(nom_rec);
        i = tri_filtre(liste, i, nom_rec,2);
        if(i > 0){
            printf("%d personnes trouve\n", i+1);
            printf("\n1/ Afficher toutes les personnes avant de continuer\t 2/Continuer la recherche\n");
            printf("Que voulez vous faire ? ");
            scanf("%d",&rep) ;
        if(rep == 1)
            affiche(liste, i,0);
        else
            trouve = 0 ;
        }
        else if(i == 0)
            trouve = 1 ;
        break;
    case 2:
        printf("\nEcrire le prenom de la personne recherche : ");
        fflush(stdin);
        fgets(pren_rec, TAILLE, stdin);
        suppr_retour_chariot(pren_rec);
        i = tri_filtre(liste,  i,pren_rec,1);
        if(i > 0){
            printf("%d personnes trouve\n", i+1);
            printf("\n1/ Afficher toutes les personnes avant de continuer\t 2/Continuer la recherche\n");
            printf("Que voulez vous faire ? ");
            scanf("%d",&rep) ;
        if(rep == 1)
            affiche(liste, i,0);
        else
            trouve = 0 ;
        }
        else if(i == 0)
            trouve = 1 ;
        break;
    case 3 :
        printf("\nEcrire le telephone de la personne recherche : ");
        fflush(stdin);
        fgets(tel_rec, TAILLE, stdin);
        suppr_retour_chariot(tel_rec);
        j = 0 ;
        while(j<i && trouve == 0){
            if(stricmp(liste[j].tel , tel_rec) == 0){
                i = j ;
                trouve = 1 ;
            }
        else
            j++;
        }
        if(trouve != 1)
         i= -1 ;
        break ;
    case 4 :
        printf("\nEcrire l'adresse mail de la personne recherche : ");
        fflush(stdin);
        fgets( mel_rec, TAILLE, stdin );
        suppr_retour_chariot(mel_rec);
        j=0;
        while(j<i && trouve == 0){
        if(stricmp(liste[j].mel , mel_rec) == 0){
            i = j ;
            trouve = 1 ;
        }
        else
            j++;
        }
        if(trouve != 1)
         i= -1 ;
    break;
    case 0 :
        trouve = 1 ;
        i = -1 ;
        break ;
    }
        default :
        printf("Erreur de saisie\n");
        break ;
    }
    if(i >= 0)
        affiche(liste, i, i);
    else
        printf("\nPersonne non trouve\n") ;
    return i ;
}

int repartition(CLIENT liste[], int i_debut, int i_fin, int rep){ //MODIFIE
    int i = i_debut + 1 ;
    int j = i_fin ;
    char pivot[30];
    int pivot_age ;
    switch(rep){
    case 1:
        strcpy(pivot, liste[i_debut].nom) ;
        while(i < j){
        while(i < j && (stricmp(liste[i].nom, pivot) <= 0))
            i++;
        while(i < j && (stricmp(liste[j].nom, pivot) > 0))
            j--;
        if(i < j)
            echange(liste, i, j);
        }
        if(stricmp(liste[i].nom, pivot) > 0)
            i--;
        echange(liste, i, i_debut);
        break;

    case 2:
        strcpy(pivot, liste[i_debut].cp) ;
        while(i < j){
        while(i < j && (stricmp(liste[i].cp, pivot) <= 0))
            i++;
        while(i < j && (stricmp(liste[j].cp, pivot) > 0))
            j--;
        if(i < j)
            echange(liste, i, j);
        }
        if(stricmp(liste[i].cp, pivot) > 0)
            i--;
        echange(liste, i, i_debut);
        break;
    case 3:
        strcpy(pivot, liste[i_debut].profession) ;
        while(i < j){
        while(i < j && (stricmp(liste[i].profession, pivot) <= 0))
            i++;
        while(i < j && (stricmp(liste[j].profession, pivot) > 0))
            j--;
        if(i < j)
            echange(liste, i, j);
        }
        if(stricmp(liste[i].profession, pivot) > 0)
            i--;
        echange(liste, i, i_debut);
        break;
    case 4:
        pivot_age = liste[i_debut].age ;
        while(i < j){
        while(i < j && (liste[i].age <= pivot_age))
            i++;
        while(i < j && (liste[j].age > pivot_age))
            j--;
        if(i < j)
            echange(liste, i, j);
        }
        if(liste[i].age > pivot_age)
            i--;
        echange(liste, i, i_debut);
        break;
    default:
        printf("Erreur: Cas non trouvé");
        break;
    }
    return i ;
}

void tri(CLIENT liste[], int i_debut, int i_fin, int rep){
    int i_pivot ;
    switch(rep){
    case 1 :
    if(i_debut == i_fin-1){
        if(stricmp(liste[i_debut].nom , liste[i_fin].nom) > 0)
        echange(liste,i_debut,i_fin);
    }
    else if(i_debut < i_fin){
        i_pivot = repartition(liste, i_debut, i_fin, 1);
        tri(liste, i_debut, i_pivot - 1, 1);
        tri(liste, i_pivot + 1, i_fin, 1);
    }
    break;

    case 2 :
    if(i_debut == i_fin-1){
        if(stricmp(liste[i_debut].cp , liste[i_fin].cp) > 0)
        echange(liste,i_debut,i_fin);
    }
    else if(i_debut < i_fin){
        i_pivot = repartition(liste, i_debut, i_fin, 2);
        tri(liste, i_debut, i_pivot - 1, 2);
        tri(liste, i_pivot + 1, i_fin, 2);
    }
    break;

    case 3 :
        if(i_debut == i_fin-1){
            if(stricmp(liste[i_debut].profession , liste[i_fin].profession) > 0)
            echange(liste,i_debut,i_fin);
        }
        else if(i_debut < i_fin){
            i_pivot = repartition(liste, i_debut, i_fin, 3);
            tri(liste, i_debut, i_pivot - 1, 3);
            tri(liste, i_pivot + 1, i_fin, 3);
        }
    break;
    case 4 :
        if(i_debut == i_fin-1){
            if(liste[i_debut].age > liste[i_fin].age)
                echange(liste,i_debut,i_fin);
        }
        else if(i_debut < i_fin){
            i_pivot = repartition(liste, i_debut, i_fin, 4);
            tri(liste, i_debut, i_pivot - 1, 4);
            tri(liste, i_pivot + 1, i_fin, 4);
        }
        break;
    default:
        printf("Erreur: Ce cas n'existe pas\n");
        break;
    }
}
