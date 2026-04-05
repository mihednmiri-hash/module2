#include <stdio.h>
#include <string.h>

struct FicheOF {
    char ref[30];
    int qte;
    char etat[20]; // En attente, En cours, Fini
    int idLot;
};

struct Depot {
    char art[30];
    float qteStock;
};

//Procédure 1
void cree_ordre(struct FicheOF *f, int n) {
    printf("\n--- Creation de l'Ordre n%d ---\n", n+1);
    printf("Reference: "); scanf("%s", f->ref);
    printf("Quantite: "); scanf("%d", &f->qte);
    f->idLot = 2000 + n; 
    strcpy(f->etat, "En attente");
    printf("=> OK: Ordre cree avec Succes!\n");
}
// Procédure 2
void gestion_magasin(struct Depot *d) {
    float v;
    printf("\n--- Sortie du Stock (%s) ---\n", d->art);
    printf("Donner la quantite a sortir: "); scanf("%f", &v);
    if(d->qteStock >= v) {
        d->qteStock -= v;
        printf("Verification: Il reste %.2f dans le magasin.\n", d->qteStock);
    } else {
        printf("Alerte: Pas assez de stock!\n");
    }
}
//Procédure 3
void mise_a_jour_wip(struct FicheOF *f) {
    int s;
    printf("\n--- Suivi WIP pour %s ---\n", f->ref);
    printf("Choisir l'etat: (1) En cours | (2) Fini\nChoix: "); 
    scanf("%d", &s);
    if(s == 1) strcpy(f->etat, "En cours");
    else if(s == 2) strcpy(f->etat, "Fini");
    else printf("Choix non valide.\n");
}
// Procédure 4
void controle_rebuts(struct FicheOF *f) {
    int r;
    printf("\n--- Controle Qualite (Rebuts) ---\n");
    printf("Nombre de pieces defectueuses: "); scanf("%d", &r);
    printf("Log: %d pieces perdues. Reste: %d conformes.\n", r, f->qte - r);
}
// Procédure 5
void cloture_transfert(struct FicheOF *f, float *stock_PF) {
    if (strcmp(f->etat, "Fini") == 0) {
        printf("\n--- Cloture de l'OF %s ---\n", f->ref);
        *stock_PF += f->qte; 
        strcpy(f->etat, "Cloture");
        printf("Transfert reussi: %d pieces ajoutees au stock Produits Finis.\n", f->qte);
        printf("Nouvel etat de l'OF: %s\n", f->etat);
    } else {
        printf("\n[Erreur] L'OF doit etre en etat 'Fini' pour etre cloture!\n");
        printf("Etat actuel: %s\n", f->etat);
    }
}

// Procédure 6
void chercher_ordre(struct FicheOF tab[], int n) {
    char ref_recherche[30];
    int trouve = 0;

    printf("\n--- Recherche d'un OF ---\n");
    printf("Entrer la Reference a chercher: ");
    scanf("%s", ref_recherche);

    for (int i = 0; i < n; i++) {
        if (strcmp(tab[i].ref, ref_recherche) == 0) {
            printf("[TROUVE] Lot: %d | Ref: %s | Qte: %d | Etat: %s\n", 
                   tab[i].idLot, tab[i].ref, tab[i].qte, tab[i].etat);
            trouve = 1;
            break; 
        }
    }

    if (!trouve) {
        printf("[ERREUR] Aucun OF avec la reference '%s' n'a ete trouve.\n", ref_recherche);
    }
}


int main() {
    struct FicheOF tab_of[50];
    struct Depot stock_tissu = {"Tissu Denim", 300.0};
    int total_of = 0;
    int menu;
    float stock_produits_finis = 0.0;



    do {
        printf("\n GESTION PRODUCTION - COMPTE RENDU 3\n");
        printf("1. Ajouter un nouvel OF\n");
        printf("2. Sortie de matiere\n");
        printf("3. Mise a jour WIP (Suivi)\n");
        printf("4. Declaration des Rebuts\n");
        printf("5. Afficher la table des OFs\n");
        printf("6. Cloture et Transfert (PF)\n");
        printf("7. Rechercher un OF (par Ref)\n");
        printf("0. Quitter\n");
        printf("Tapez votre choix: "); scanf("%d", &menu);

        switch(menu) {
            case 1: 
                cree_ordre(&tab_of[total_of], total_of); 
                total_of++; 
                break;
            case 2: 
                gestion_magasin(&stock_tissu); 
                break;
            case 3: 
                if(total_of > 0) mise_a_jour_wip(&tab_of[total_of-1]); 
                else printf("Pas d'OF disponible.\n");
                break;
            case 4: 
                if(total_of > 0) controle_rebuts(&tab_of[total_of-1]); 
                break;
            case 5:
                printf("\n--- TABLEAU DES ORDRES ENREGISTRES ---\n");
                for(int i=0; i<total_of; i++) {
                    printf("[%d] Lot: %d | Ref: %s | Qte: %d | Etat: %s\n", 
                           i+1, tab_of[i].idLot, tab_of[i].ref, tab_of[i].qte, tab_of[i].etat);
                }
                break;
            case 6:
                if(total_of > 0) cloture_transfert(&tab_of[total_of-1], &stock_produits_finis);
                else printf("Pas d'OF a cloturer.\n");

                break;
           case 7:
                if(total_of > 0) chercher_ordre(tab_of, total_of);
                else printf("La table est vide!\n");
                break; 
        }
    } while(menu != 0);

    return 0;
}
