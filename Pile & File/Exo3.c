#include <stdio.h>
#include <stdlib.h>

typedef struct Element {
    int valeur;
    struct Element *suivant;
} Element;

typedef struct File {
    Element *sommet;
    Element *queue;
} File;


File* initialisationFile() {
    File *f = (File*)malloc(sizeof(File));
    if (f == NULL) exit(EXIT_FAILURE);
    f->sommet = NULL;
    f->queue = NULL;
    return f;
}

void enfiler(File *f, int nombre) {
    if (f == NULL) exit(EXIT_FAILURE);
    
    Element *nouveau = (Element*)malloc(sizeof(Element));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->valeur = nombre;
    nouveau->suivant = NULL;
    
    if (f->queue == NULL) {
        f->sommet = nouveau;
        f->queue = nouveau;
    } else {
        f->queue->suivant = nouveau;
        f->queue = nouveau;
    }
}

int defiler(File *f) {
    if (f == NULL || f->sommet == NULL) {
        printf("File vide\n");
        return -1;
    }
    
    Element *toDelete = f->sommet;
    int valeur = toDelete->valeur;
    
    f->sommet = f->sommet->suivant;
    
    if (f->sommet == NULL) {
        f->queue = NULL;
    }
    
    free(toDelete);
    return valeur;
}

void afficherFile(File *f) {
    if (f == NULL) return;
    
    Element *tmpfile = f->sommet;
    printf("Contenu de la file (debut -> fin): ");
    
    while (tmpfile != NULL) {
        printf("%d ", tmpfile->valeur);
        tmpfile = tmpfile->suivant;
    }
    printf("\n");
}


typedef struct FileCirculaire {
    Element *dernier;  
} FileCirculaire;

FileCirculaire* initialisationFileCirculaire() {
    FileCirculaire *fc = (FileCirculaire*)malloc(sizeof(FileCirculaire));
    if (fc == NULL) exit(EXIT_FAILURE);
    fc->dernier = NULL;
    return fc;
}

void enfilerCirculaire(FileCirculaire *fc, int nombre) {
    if (fc == NULL) exit(EXIT_FAILURE);
    
    Element *nouveau = (Element*)malloc(sizeof(Element));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->valeur = nombre;
    
    if (fc->dernier == NULL) {
        nouveau->suivant = nouveau;  
        fc->dernier = nouveau;
    } else {
        nouveau->suivant = fc->dernier->suivant;  
        fc->dernier->suivant = nouveau;           
        fc->dernier = nouveau;                    
    }
}

int defilerCirculaire(FileCirculaire *fc) {
    if (fc == NULL || fc->dernier == NULL) {
        printf("File circulaire vide\n");
        return -1;
    }
    
    Element *toDelete = fc->dernier->suivant;  
    int valeur = toDelete->valeur;
    
    if (fc->dernier == fc->dernier->suivant) {
        
        fc->dernier = NULL;
    } else {
        
        fc->dernier->suivant = toDelete->suivant;
    }
    
    free(toDelete);
    return valeur;
}

void afficherFileCirculaire(FileCirculaire *fc) {
    if (fc == NULL || fc->dernier == NULL) {
        printf("File circulaire vide\n");
        return;
    }
    
    Element *tmpfile = fc->dernier->suivant;  
    printf("Contenu de la file circulaire (debut -> fin): ");
    
    do {
        printf("%d ", tmpfile->valeur);
        tmpfile = tmpfile->suivant;
    } while (tmpfile != fc->dernier->suivant);
    
    printf("\n");
}


int nombreElements(File *f) {
    if (f == NULL) return 0;
    
    int compteur = 0;
    Element *tmpfile = f->sommet;
    
    while (tmpfile != NULL) {
        compteur++;
        tmpfile = tmpfile->suivant;
    }
    
    return compteur;
}


int nombreElementsCirculaire(FileCirculaire *fc) {
    if (fc == NULL || fc->dernier == NULL) return 0;
    
    int compteur = 0;
    Element *tmpfile = fc->dernier->suivant;
    
    do {
        compteur++;
        tmpfile = tmpfile->suivant;
    } while (tmpfile != fc->dernier->suivant);
    
    return compteur;
}


int filesIdentiques(File *f1, File *f2) {
    if (f1 == NULL && f2 == NULL) 
    return 1;
    if (f1 == NULL || f2 == NULL) 
    return 0;
    
   
    if (nombreElements(f1) != nombreElements(f2)) {
        return 0;
    }
    
    Element *tmpfile1 = f1->sommet;
    Element *tmpfile2 = f2->sommet;
    
    while (tmpfile1 != NULL && tmpfile2 != NULL) {
        if (tmpfile1->valeur != tmpfile2->valeur) {
            return 0;
        }
        tmpfile1 = tmpfile1->suivant;
        tmpfile2 = tmpfile2->suivant;
    }
    
    return 1;
}


void libererFile(File *f) {
    if (f == NULL) return;
    
    while (f->sommet != NULL) {
        defiler(f);
    }
    
    free(f);
}


void libererFileCirculaire(FileCirculaire *fc) {
    if (fc == NULL) return;
    
    while (fc->dernier != NULL) {
        defilerCirculaire(fc);
    }
    
    free(fc);
}

int main() {
    printf("=== EXERCICE 3: MANIPULATIONS DE BASE D'UNE FILE ===\n\n");
    
    
    printf("1. File normale:\n");
    File *f1 = initialisationFile();
    
    
    enfiler(f1, 10);
    enfiler(f1, 20);
    enfiler(f1, 30);
    enfiler(f1, 40);
    enfiler(f1, 50);
    
    printf("   Apres enfilage: ");
    afficherFile(f1);
    
    
    printf("   Valeurs depilees: %d, %d\n", defiler(f1), defiler(f1));
    
    printf("   Apres depilage: ");
    afficherFile(f1);
    
   
    printf("   Nombre d'elements: %d\n\n", nombreElements(f1));
    
    
    printf("2. File circulaire:\n");
    FileCirculaire *fc1 = initialisationFileCirculaire();
    
    enfilerCirculaire(fc1, 100);
    enfilerCirculaire(fc1, 200);
    enfilerCirculaire(fc1, 300);
    enfilerCirculaire(fc1, 400);
    
    printf("   Apres enfilage: ");
    afficherFileCirculaire(fc1);
    
    printf("   Valeurs depilees: %d, %d\n", defilerCirculaire(fc1), defilerCirculaire(fc1));
    
    printf("   Apres depilage: ");
    afficherFileCirculaire(fc1);
    
    printf("   Nombre d'elements: %d\n\n", nombreElementsCirculaire(fc1));
    
    
    printf("4. Comparaison de files:\n");
    
    
    File *f2 = initialisationFile();
    
    enfiler(f2, 30);
    enfiler(f2, 40);
    enfiler(f2, 50);
    
    
    File *f3 = initialisationFile();
    enfiler(f3, 30);
    enfiler(f3, 40);
    enfiler(f3, 99);  
    
    printf("   f1: ");
    afficherFile(f1);
    printf("   f2: ");
    afficherFile(f2);
    printf("   f3: ");
    afficherFile(f3);
    
    printf("   f1 et f2 identiques? %s\n", filesIdentiques(f1, f2) ? "Oui" : "Non");
    printf("   f1 et f3 identiques? %s\n", filesIdentiques(f1, f3) ? "Oui" : "Non");
    
    
    libererFile(f1);
    libererFile(f2);
    libererFile(f3);
    libererFileCirculaire(fc1);
    
    return 0;
}
