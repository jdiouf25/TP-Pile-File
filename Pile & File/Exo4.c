#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Client {
    int num_compte;
    char nom[50];
    char prenom[50];
    float solde;
    struct Client *suivant;
} Client;

typedef struct File {
    Client *sommet;
    Client *queue;
} File;


File* initialisationFile() {
    File *f = (File*)malloc(sizeof(File));
    if (f == NULL) exit(EXIT_FAILURE);
    f->sommet = NULL;
    f->queue = NULL;
    return f;
}


void ajouterClient(File *f, int num_compte, const char *nom, const char *prenom, float solde) {
    if (f == NULL) exit(EXIT_FAILURE);
    
    Client *nouveau = (Client*)malloc(sizeof(Client));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->num_compte = num_compte;
    strcpy(nouveau->nom, nom);
    strcpy(nouveau->prenom, prenom);
    nouveau->solde = solde;
    nouveau->suivant = NULL;
    
    if (f->queue == NULL) {
        f->sommet = nouveau;
        f->queue = nouveau;
    } else {
        f->queue->suivant = nouveau;
        f->queue = nouveau;
    }
    
    printf("Client ajoute: %s %s (Compte: %d)\n", prenom, nom, num_compte);
}

// Servir un client (retirer du debut de la file)
Client* servirClient(File *f) {
    if (f == NULL || f->sommet == NULL) {
        printf("Aucun client en attente\n");
        return NULL;
    }
    
    Client *client_servi = f->sommet;
    
    f->sommet = f->sommet->suivant;
    
    if (f->sommet == NULL) {
        f->queue = NULL;
    }
    
    printf("Client servi: %s %s (Compte: %d, Solde: %.2f)\n", 
           client_servi->prenom, client_servi->nom, 
           client_servi->num_compte, client_servi->solde);
    
    return client_servi;
}


void afficherClients(File *f) {
    if (f == NULL || f->sommet == NULL) {
        printf("Aucun client en attente\n");
        return;
    }
    
    Client *tmp = f->sommet;
    int position = 1;
    
    printf("\n=== CLIENTS EN ATTENTE ===\n");
    printf("+-----+------------+---------------------+---------------------+-----------+\n");
    printf("| Pos | N° Compte  | Nom                 | Prenom              | Solde     |\n");
    printf("+-----+------------+---------------------+---------------------+-----------+\n");
    
    while (tmp != NULL) {
        printf("| %3d | %10d | %-19s | %-19s | %9.2f |\n", 
               position++, 
               tmp->num_compte,
               tmp->nom,
               tmp->prenom,
               tmp->solde);
        tmp = tmp->suivant;
    }
    
    printf("----------------------------------------------------------------------\n");
}


int nombreClients(File *f) {
    if (f == NULL) return 0;
    
    int compteur = 0;
    Client *tmp = f->sommet;
    
    while (tmp != NULL) {
        compteur++;
        tmp = tmp->suivant;
    }
    
    return compteur;
}


void libererClient(Client *c) {
    if (c != NULL) {
        free(c);
    }
}


void libererFile(File *f) {
    if (f == NULL) return;
    
    Client *tmp = f->sommet;
    Client *temp;
    
    while (tmp != NULL) {
        temp = tmp;
        tmp = tmp->suivant;
        free(temp);
    }
    
    free(f);
}


void menu() {
    File *file_clients = initialisationFile();
    int choix;
    
    do {
        printf("\n=== GESTION FILE CLIENTS BANQUE ===\n");
        printf("1. Ajouter un client\n");
        printf("2. Servir un client\n");
        printf("3. Afficher tous les clients en attente\n");
        printf("4. Nombre de clients en attente\n");
        printf("5. Quitter\n");
        printf("Choix: ");
        scanf("%d", &choix);
        getchar(); 
        
        switch(choix) {
            case 1: {
                int num_compte;
                char nom[50], prenom[50];
                float solde;
                
                printf("Numero de compte: ");
                scanf("%d", &num_compte);
                getchar();
                
                printf("Nom: ");
                fgets(nom, 50, stdin);
                nom[strcspn(nom, "\n")] = 0;
                
                printf("Prenom: ");
                fgets(prenom, 50, stdin);
                prenom[strcspn(prenom, "\n")] = 0;
                
                printf("Solde: ");
                scanf("%f", &solde);
                
                ajouterClient(file_clients, num_compte, nom, prenom, solde);
                break;
            }
                
            case 2: {
                Client *client_servi = servirClient(file_clients);
                if (client_servi != NULL) {
                    libererClient(client_servi);
                }
                break;
            }
                
            case 3:
                afficherClients(file_clients);
                break;
                
            case 4:
                printf("Nombre de clients en attente: %d\n", nombreClients(file_clients));
                break;
                
            case 5:
                printf("Au revoir!\n");
                break;
                
            default:
                printf("Choix invalide!\n");
        }
    } while(choix != 5);
    
    libererFile(file_clients);
}


int main() {
    printf("=== GESTION FILE CLIENTS BANQUE ===\n\n");
    
    
    File *file_clients = initialisationFile();
    
    
    ajouterClient(file_clients, 1001, "Diouf", "Jose", 1500.50);
    ajouterClient(file_clients, 1002, "Moussa", "Dembele", 2300.75);
    ajouterClient(file_clients, 1003, "Malik", "Kanne", 890.25);
    ajouterClient(file_clients, 1004, "Alioune", "Diop", 5400.00);
    
    printf("\n");
    afficherClients(file_clients);
    
    printf("\n");
    servirClient(file_clients);
    
    printf("\n");
    afficherClients(file_clients);
    
    printf("\n");
    servirClient(file_clients);
    
    printf("\n");
    afficherClients(file_clients);
    
    // Liberation memoire
    libererFile(file_clients);
    
   
    
    return 0;
}



