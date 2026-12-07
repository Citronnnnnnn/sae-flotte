#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct flotte{
    char Immatriculation[10];
    char Categorie[20];
    int Anciennete;
    float Kilometrage;
    float conso;
    int Entretien;
    int Etat;
}voiture;


int lirecsv(voiture tab[]){
    int nbvoiture = 0;
    FILE *fichier = fopen("flotte50.csv", "r");
    char ligne[200];
    if(fichier != NULL){
        fgets(ligne, 200, fichier);   // on saute la ligne d'en-tête
        while(fgets(ligne, 200, fichier) != NULL){
            char *morceau = strtok(ligne, ",");
            strcpy(tab[nbvoiture].Immatriculation, morceau);
            morceau = strtok(NULL, ",");
            strcpy(tab[nbvoiture].Categorie, morceau);
            morceau = strtok(NULL, ",");
            tab[nbvoiture].Anciennete = atoi(morceau);
            morceau = strtok(NULL, ",");
            tab[nbvoiture].Kilometrage = atof(morceau);
            morceau = strtok(NULL, ",");
            tab[nbvoiture].conso = atof(morceau);
            morceau = strtok(NULL, ",");
            tab[nbvoiture].Entretien = atoi(morceau);
            morceau = strtok(NULL, ",");
            tab[nbvoiture].Etat = atoi(morceau);
            nbvoiture++;
        }
        fclose(fichier);
    }
    return nbvoiture;
}

void afficherFlotte(voiture tab[], int nbvoiture){
    printf("%-21s%-16s%-13s%-14s%-9s%-12s%-7s\n","Immatriculation","Categorie","Anciennete","Kilometrage","conso","Entretien","Etat");
    for(int i = 0; i < nbvoiture; i++){
        printf("%-19s|", tab[i].Immatriculation);
        printf(" %-14s|", tab[i].Categorie);
        printf(" %-11d |", tab[i].Anciennete);
        printf(" %-12.1f|", tab[i].Kilometrage);
        printf(" %-7.1f|", tab[i].conso);
        printf(" %-10d|", tab[i].Entretien);
        printf(" %-5d\n", tab[i].Etat);
    }
}

void triRapide(voiture tab[], int debut, int fin){
    int i = debut;
    int j = fin;
    int pivot = tab[(debut + fin) / 2].Anciennete;
    voiture temp;
    while(i <= j){
        while(tab[i].Anciennete < pivot){
            i++;}
        while(tab[j].Anciennete > pivot){
            j--;}
        if(i <= j){
            temp = tab[i];
            tab[i] = tab[j];
            tab[j] = temp;
            i++;
            j--;}}
    if(debut < j){
        triRapide(tab, debut, j);}
    if(i < fin){
        triRapide(tab, i, fin);}}
void triAnciennete(voiture tab[], int nbvoiture){
    if(nbvoiture > 1){
        triRapide(tab, 0, nbvoiture - 1);}}

void fusion(voiture tab[], voiture tmp[], int debut, int milieu, int fin){
    int i = debut;
    int j = milieu + 1;
    int k = debut;

    while(i <= milieu && j <= fin){
        if(tab[i].Etat <= tab[j].Etat){
            tmp[k++] = tab[i++];
        }
        else{
            tmp[k++] = tab[j++];
        }
    }
    while(i <= milieu){
        tmp[k++] = tab[i++];
    }
    while(j <= fin){
        tmp[k++] = tab[j++];
    }
    for(k = debut; k <= fin; k++){
        tab[k] = tmp[k];
    }
}

void triFusion(voiture tab[], voiture tmp[], int debut, int fin){
    if(debut < fin){
        int milieu = (debut + fin) / 2;
        triFusion(tab, tmp, debut, milieu);
        triFusion(tab, tmp, milieu + 1, fin);
        fusion(tab, tmp, debut, milieu, fin);
    }
}

void triEtat(voiture tab[], int nbvoiture){
    if(nbvoiture > 1){
        voiture *tmp = malloc(nbvoiture * sizeof(voiture));
        if(tmp != NULL){
            triFusion(tab, tmp, 0, nbvoiture - 1);
            free(tmp);
        }
        else{
            printf("Erreur : memoire insuffisante pour le tri\n");
        }
    }
}

int main(){
    voiture tab[100];
    int nb = lirecsv(tab);

    printf("Flotte avant tri\n");
    afficherFlotte(tab, nb);

    triAnciennete(tab, nb);
    printf("\nFlotte par anciennete (tri rapide)\n");
    afficherFlotte(tab, nb);

    triEtat(tab, nb);
    printf("\nFlotte par etat general (tri fusion)\n");
    afficherFlotte(tab, nb);

    return 0;
}
