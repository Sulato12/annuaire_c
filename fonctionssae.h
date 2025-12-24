#ifndef FONCTIONSSAE_H_INCLUDED
#define FONCTIONSSAE_H_INCLUDED
#include "structuresae.h"


/** \brief permet d'ajouter un client dans la liste de client
 *
 * \param liste[] CLIENT
 * \return void
 *
 */
void ajout(CLIENT liste[]) ; //Binôme

/** \brief supprime le retour chariot à la fin de la chaine de caractère ch
 *
 * \param ch[] char
 * \return void
 *
 */
void suppr_retour_chariot (char ch[]); //Corentin

/** \brief extrait la chaine de caractère pt du fichier
 *
 * \param fichier FILE*
 * \param pt char*
 * \return void
 *
 */
void extraction_char (FILE* fichier, char* pt); //Corentin

/** \brief extrait les chaines de caractère pt_ville et pt_cp du fichier
 *
 * \param fichier FILE*
 * \param pt_ville char*
 * \param pt_cp char*
 * \return void
 *
 */
void extraction_char_villecp (FILE* fichier, char* pt_ville, char* pt_cp); //Corentin

/** \brief transfert les données presentent dans le fichier dans le tableau liste
 *
 * \param fichier FILE*
 * \param liste[] CLIENT
 * \return void
 *
 */
void passe_liste (FILE* fichier, CLIENT liste[]); //Corentin

/** \brief calcule le nombre de clients presents dans le fichier
 *
 * \param fichier FILE*
 * \return void
 *
 */
void calcul_client(FILE* fichier); //Corentin

/** \brief modifie le client au rang i dans le tableau liste
 *
 * \param liste[] CLIENT
 * \param i int
 * \return void
 *
 */
void modifier(CLIENT liste[], int i); //Corentin

/** \brief supprime le client au rang i dans le tableau liste
 *
 * \param liste[] CLIENT
 * \param i int
 * \return void
 *
 */
void supprimer(CLIENT liste[], int i); //Corentin

/** \brief sauvegarde les données presentes dans le tableau liste dans le fichier
 *
 * \param liste[] CLIENT
 * \param annuaire FILE*
 * \return void
 *
 */
void sauvegarder(CLIENT liste[], FILE* annuaire); //Corentin

/** \brief recherche la premiere occurence de la chaine de caractere tel dans le tableau liste
 *
 * \param liste[] CLIENT
 * \param tel char[]
 * \return void
 *
 */
int recherche_tel (CLIENT liste[], char tel[]); //Corentin

/** \brief affiche les donnees des clients compris entre i_debut et i_fin dans le tableau liste
 *
 * \param liste[] CLIENT
 * \param i_debut int
 * \param i_fin int
 * \return void
 *
 */
void affiche (CLIENT liste[], int i_fin, int i_debut); //Corentin

/** \brief filtre en fonction de type et la chaine de caractere ch les clients dans le tableau liste
 *         jusqu'a l'indice i_fin et renvoi l'indice i_insertion du dernier client remplissant les conditions au -1 si aucun
 *
 * \param liste[] CLIENT
 * \param i_fin int
 * \param rh[] char
 * \param type int
 * \return i_insertion int
 *
 */
int tri_filtre (CLIENT liste[], int i_fin, char rh[], int type); //Corentin

/** \brief filtre en fonction de l'age entre les clients dans le tableau liste
 *         jusqu'a l'indice i_fin et renvoi l'indice i_insertion du dernier client remplissant les conditions ou - 1 si aucun
 *
 * \param liste[] CLIENT
 * \param i_fin int
 * \param age_c int
 * \return i_insertion int
 *
 */
int tri_filtre_age (CLIENT liste[], int i_fin, int age_c); //Corentin

/** \brief filtre en les clients dans le tableau liste dont il manque une information
 *         jusqu'a l'indice i_fin et renvoi l'indice i_insertion du dernier client remplissant les conditions ou -1 si aucun
 *
 * \param liste[] CLIENT
 * \param i_fin int
 * \return i_insertion int
 *
 */
int tri_filtre_nul (CLIENT liste[], int i_fin) ; //Corentin

/** \brief echange les deux client du tableau liste aux indices i et j
 *
 * \param liste[] CLIENT
 * \param i int
 * \param j int
 * \return void
 *
 */
void echange (CLIENT liste[], int i, int j); //Corentin

/** \brief recherche en fonction du nom, prenom et numero de telephone ou adresse mail
 *         l'indice d'un client et le renvoi ou renvoi -1 s'il n'es pas trouve
 *
 * \param liste[] CLIENT
 * \return int
 *
 */
int menu_recherche (CLIENT liste[]); //Aloys

/** \brief calcul l'age du client en fonction de la date actuelle
 *
 * \param client CLIENT
 * \return int
 *
 */
int age(CLIENT client) ;//Aloys

/** \brief tri le tableau liste[] entre les  indices i_debut et _fin en fonction de rep et renvoi l'indice du prochain pivot
 *
 * \param n int
 * \param liste[] CLIENT
 * \param i_debut int
 * \param i_fin int
 * \param rep int
 * \return int
 *
 */
int repartition(CLIENT liste[], int i_debut, int i_fin, int rep);//Aloys

/** \brief tri le tableau liste[] entre les  indices i_debut et _fin en fonction de rep
 *
 * \param n int
 * \param liste[] CLIENT
 * \param i_debut int
 * \param i_fin int
 * \param rep int
 * \return void
 *
 */
void tri(CLIENT liste[], int i_debut, int i_fin, int rep) ;//Aloys

#endif // FONCTIONSSAE_H_INCLUDED
