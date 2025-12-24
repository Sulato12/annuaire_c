#include <stdio.h>
#include <stdlib.h>
#include "fonctionssae.h"
#define FIC "annuaire_5000_entrees.csv"

int main() {
    FILE* annuaire = fopen(FIC,"r") ;
    if (annuaire == NULL) {
        printf("Echec ouverture fichier '%s' \n", FIC) ;
        exit (EXIT_FAILURE) ;
    }
    nb_client=0;
    marge=150;
    int execution=1, reponse, sauver=1, i;
    int recherche_age;
    char recherche[TAILLE];

    printf("Rentrez la date du jour avec les nombres separes par un / : ") ;
    scanf("%d/%d/%d", &date_jour.jour , &date_jour.mois, &date_jour.annee) ;

    calcul_client(annuaire);
    CLIENT liste[nb_client+marge];
    passe_liste(annuaire, liste);

    do {
        i=nb_client-1;
        fflush(stdin);

        printf("---\t---\t---\n");
        printf("Il vous reste %d modification avant sauvegarde\n", marge);
        if (marge==0)
            printf("Espace insuffisant. Veuillez sauvegarder et quitter\n");
        printf("\n");

        printf("1/ ajout d'un client\t\t\t\t 2/ modification des donnees\n");
        printf("3/ suppression d'un client\t\t\t 4/ rechercher un client\n");
        printf("5/ trie et afficher la liste des clients\t 6/ filtrer les clients\n");
        printf("7/ afficher les donnees incompletes\t\t 8/ sauvegarder\n");
        printf("9/ arreter\n");
        printf("Que voulez vous faire ? ");
        scanf("%d", &reponse);
        fflush(stdin);
        switch (reponse) {

        case 1 :                //ajout d'un client
            if (marge>0) {
                printf("\n");
                ajout(liste);
                sauver=0;
            }
            else
                printf("Vous ne pouvez plus rien ajouter\n");
            printf("\n");
            break;

        case 2 :                //modifier des données
            printf("\nRecherchez le client a modifier\n");
            i=menu_recherche(liste);
            if (i>=0){
                modifier(liste,i);
                sauver=0;
            }
            printf("\n");
            break;

        case 3 :                //suppression d'un client
            printf("\nRecherchez le client a supprimer\n");
            i=menu_recherche(liste);
            if (i>=0){
                supprimer(liste,i);
                sauver=0;
            }
            printf("\n");
            break;

        case 4 :                //rechercher un client
            menu_recherche(liste);
            break;

        case 5 :                //afficher la liste des clients
            printf("\n1/ Nom\t\t2/ Code postal\n");
            printf("3/ Profession\t4/ Age\n");
            printf("Autres chiffres pour ne pas trier et afficher simplement\n");
            printf("Comment voulez-vous trier les clients ? ");
            scanf("%d", &reponse);
            if(reponse > 0 && reponse < 5){
                tri(liste, 0, nb_client-1, reponse);
            }
            affiche(liste, nb_client-1, 0);
            printf("\n");
            break;

        case 6 :                //filtrer les clients
            do {
                printf("\n1/ le prenom\t\t 2/ le nom\n");
                printf("3/ la profession\t 4/ le code postal\n");
                printf("5/ l'age\t\t 0/ arreter\n");
                printf("(filtres sur %d clients)\n", i+1);
                printf("Quel filtre voulez vous selectionner ? ");
                scanf("%d", &reponse);
                fflush(stdin);
                switch(reponse) {
                case 0 :
                    printf("Arret des filtres");
                    break;
                case 1 :            //prenom
                case 2 :            //nom
                case 3 :            //profession
                case 4 :            //code postal
                    printf("Entrez le filtre : ");
                    fgets(recherche, TAILLE, stdin);
                    suppr_retour_chariot(recherche);
                    i=tri_filtre(liste, i, recherche, reponse);
                    if (i>=0)
                        affiche(liste, i, 0);
                    printf("Il y a %d resultats\n", i+1);
                    break;
                case 5 :            //age
                    printf("Entrez le filtre : ");
                    scanf("%d", &recherche_age);
                    suppr_retour_chariot(recherche);
                    i=tri_filtre_age(liste, i, recherche_age);
                    if (i>=0)
                        affiche(liste, i, 0);
                    printf("Il y a %d resultats\n", i+1);
                    break;
                default:
                    printf("Erreur de saisie\n");
                    printf("\n");
                    break;
                }
                if (i<0)
                    i=nb_client-1;
                printf("\n");
            } while (reponse!=0);
            break;

        case 7 :                //donnees incompletes
            i=tri_filtre_nul(liste, i);
            printf("\nVoici les cients pour lesquelles les donnees sont manquantes :\n");
            if (i>=0)
                affiche(liste, i, 0);
            printf("\n");
            printf("Il y a %d clients dont les donnees manquent\n", i+1);
            break;

        case 8 :                //sauvegarde
            fclose(annuaire);
            annuaire = fopen(FIC,"w") ;
            sauvegarder(liste, annuaire);
            fclose(annuaire) ;
            annuaire = fopen(FIC,"r") ;
            printf("Sauvegarde effectuee\n");
            sauver=1;
            printf("\n");
            break;

        case 9 :                //arret
            if (!sauver)
                printf("VOUS N'AVEZ PAS SAUVEGARDE\n");
            printf("Etes vous sur de vouloir quitter ? (1 pour confirmer) ");
            scanf("%d", &reponse);
            if (reponse==1)
                execution=0;
            break;

        default:
            printf("Erreur de saisie\n");
            printf("\n");
            break;
        }
    } while (execution);
    fclose(annuaire);
    printf("Arret du programme\n\n");

    return 0;
}
