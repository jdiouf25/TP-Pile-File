#include <stdio.h>
#include <stdlib.h>

typedef struct Element {
    int valeur;
    struct Element *suivant;
} Element;

typedef struct Pile {
    Element *sommet;
} Pile;

Pile* initialisationPile() {
    Pile *p = (Pile*)malloc(sizeof(Pile));
    if (p == NULL) {
        exit(EXIT_FAILURE);
    }
    p->sommet = NULL;
    return p;
}

void empiler(Pile *pile, int nombre) {
    if (pile == NULL) {
        exit(EXIT_FAILURE);
    }
    
    Element *nouveau = (Element*)malloc(sizeof(Element));
    if (nouveau == NULL) {
        exit(EXIT_FAILURE);
    }
    
    nouveau->valeur = nombre;
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
}

int depiler(Pile *pile) {
    if (pile == NULL || pile->sommet == NULL) {
        printf("Pile vide\n");
        return -1;
    }
    
    Element *toDelete = pile->sommet;
    int valeur = toDelete->valeur;
    pile->sommet = pile->sommet->suivant;
    free(toDelete);
    return valeur;
}

void afficherPile(Pile *pile) {
    if (pile == NULL) {
        return;
    }
    
    Element *tmp = pile->sommet;
    printf("Contenu de la pile (sommet -> fin): ");
    
    while (tmp != NULL) {
        printf("%d ", tmp->valeur);
        tmp = tmp->suivant;
    }
    printf("\n");
}

int nombreElements(Pile *pile) {
    if (pile == NULL) {
        return 0;
    }
    
    int compteur = 0;
    Element *tmp = pile->sommet;
    
    while (tmp != NULL) {
        compteur++;
        tmp = tmp->suivant;
    }
    
    return compteur;
}

int pilesIdentiques(Pile *p1, Pile *p2) {
    if (p1 == NULL && p2 == NULL) return 1;
    if (p1 == NULL || p2 == NULL) return 0;
    
    
    if (nombreElements(p1) != nombreElements(p2)) {
        return 0;
    }
    
    
    Element *tmp1 = p1->sommet;
    Element *tmp2 = p2->sommet;
    
    while (tmp1 != NULL && tmp2 != NULL) {
        if (tmp1->valeur != tmp2->valeur) {
            return 0;
        }
        tmp1 = tmp1->suivant;
        tmp2 = tmp2->suivant;
    }
    
    return 1;
}


int main() {
    
    Pile *p = initialisationPile();
    
    
    empiler(p, 52);
    empiler(p, 20);
    empiler(p, 35);
    empiler(p, 6);
    empiler(p, 32);
    empiler(p, 24);
    
    printf("Affichage de la pile :\n");
    afficherPile(p);
    
    
    printf("Valeur depilee: %d\n", depiler(p));
    printf("Valeur depilee: %d\n", depiler(p));
    
    printf("Affichage de la pile apres depilement:\n");
    afficherPile(p);
    

    printf("Nombre d'elements dans la pile: %d\n", nombreElements(p));
    
    
    Pile *p2 = initialisationPile();
    empiler(p2, 35);
    empiler(p2, 6);
    empiler(p2, 32);
    empiler(p2, 24);
    
    printf("\nDeuxieme pile:\n");
    afficherPile(p2);
    
    
    Pile *p3 = initialisationPile();
     

    empiler(p3, 35);
    empiler(p3, 6);
    empiler(p3, 32);
    empiler(p3, 24);
    
    printf("Troisieme pile (identique a p):\n");
    afficherPile(p3);
    
    printf("p et p2 sont identiques %s\n", 
           pilesIdentiques(p, p2) ? "Oui" : "Non");
    
    printf("p et p3 sont identiques %s\n", 
           pilesIdentiques(p, p3) ? "Oui" : "Non");
    
   
    while (p->sommet != NULL) depiler(p);
    while (p2->sommet != NULL) depiler(p2);
    while (p3->sommet != NULL) depiler(p3);
    
    free(p);
    free(p2);
    free(p3);
    
    return 0;
}