#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct ElementInt {
    int valeur;
    struct ElementInt *suivant;
} ElementInt;

typedef struct PileInt {
    ElementInt *sommet;
} PileInt;

typedef struct ElementChar {
    char caractere;
    struct ElementChar *suivant;
} ElementChar;

typedef struct PileChar {
    ElementChar *sommet;
} PileChar;

typedef struct ElementString {
    char *valeur;
    struct ElementString *suivant;
} ElementString;

typedef struct PileString {
    ElementString *sommet;
} PileString;

PileInt* initPileInt() {
    PileInt *p = (PileInt*)malloc(sizeof(PileInt));
    if (p == NULL) exit(EXIT_FAILURE);
    p->sommet = NULL;
    return p;
}

void empilerInt(PileInt *pile, int valeur) {
    if (pile == NULL) exit(EXIT_FAILURE);
    
    ElementInt *nouveau = (ElementInt*)malloc(sizeof(ElementInt));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->valeur = valeur;
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
}

int depilerInt(PileInt *pile) {
    if (pile == NULL || pile->sommet == NULL) return -1;
    
    ElementInt *toDelete = pile->sommet;
    int valeur = toDelete->valeur;
    pile->sommet = pile->sommet->suivant;
    free(toDelete);
    return valeur;
}

void afficherPileInt(PileInt *pile) {
    if (pile == NULL) return;
    
    ElementInt *courant = pile->sommet;
    while (courant != NULL) {
        printf("%d ", courant->valeur);
        courant = courant->suivant;
    }
}

PileChar* initPileChar() {
    PileChar *p = (PileChar*)malloc(sizeof(PileChar));
    if (p == NULL) exit(EXIT_FAILURE);
    p->sommet = NULL;
    return p;
}

void empilerChar(PileChar *pile, char c) {
    if (pile == NULL) exit(EXIT_FAILURE);
    
    ElementChar *nouveau = (ElementChar*)malloc(sizeof(ElementChar));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->caractere = c;
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
}

char depilerChar(PileChar *pile) {
    if (pile == NULL || pile->sommet == NULL) return '\0';
    
    ElementChar *toDelete = pile->sommet;
    char c = toDelete->caractere;
    pile->sommet = pile->sommet->suivant;
    free(toDelete);
    return c;
}

PileString* initPileString() {
    PileString *p = (PileString*)malloc(sizeof(PileString));
    if (p == NULL) exit(EXIT_FAILURE);
    p->sommet = NULL;
    return p;
}

void empilerString(PileString *pile, const char *str) {
    if (pile == NULL) exit(EXIT_FAILURE);
    
    ElementString *nouveau = (ElementString*)malloc(sizeof(ElementString));
    if (nouveau == NULL) exit(EXIT_FAILURE);
    
    nouveau->valeur = (char*)malloc(strlen(str) + 1);
    if (nouveau->valeur == NULL) exit(EXIT_FAILURE);
    strcpy(nouveau->valeur, str);
    
    nouveau->suivant = pile->sommet;
    pile->sommet = nouveau;
}

char* depilerString(PileString *pile) {
    if (pile == NULL || pile->sommet == NULL) return NULL;
    
    ElementString *toDelete = pile->sommet;
    char *str = toDelete->valeur;
    pile->sommet = pile->sommet->suivant;
    free(toDelete);
    return str;
}

void inverserPile(PileInt *pile) {
    if (pile == NULL || pile->sommet == NULL) return;
    
    PileInt *temp1 = initPileInt();
    PileInt *temp2 = initPileInt();
    
    while (pile->sommet != NULL) {
        empilerInt(temp1, depilerInt(pile));
    }
    
    while (temp1->sommet != NULL) {
        empilerInt(temp2, depilerInt(temp1));
    }
    
    while (temp2->sommet != NULL) {
        empilerInt(pile, depilerInt(temp2));
    }
    
    free(temp1);
    free(temp2);
}

int parenthesesEquilibrees(const char *chaine) {
    if (chaine == NULL) return 1;
    
    PileChar *p = initPileChar();
    
    for (int i = 0; chaine[i] != '\0'; i++) {
        char c = chaine[i];
        
        if (c == '(' || c == '[' || c == '{') {
            empilerChar(p, c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            char sommet = depilerChar(p);
            
            if ((c == ')' && sommet != '(') ||
                (c == ']' && sommet != '[') ||
                (c == '}' && sommet != '{')) {
                while (p->sommet != NULL) depilerChar(p);
                free(p);
                return 0;
            }
        }
    }
    
    int resultat = (p->sommet == NULL);
    
    while (p->sommet != NULL) depilerChar(p);
    free(p);
    
    return resultat;
}

int parenthesesCorrectementImbriquees(const char *expression) {
    if (expression == NULL) return 1;
    
    PileChar *p = initPileChar();
    
    for (int i = 0; expression[i] != '\0'; i++) {
        char c = expression[i];
        
        if (c == '(') {
            empilerChar(p, c);
        }
        else if (c == ')') {
            if (p->sommet == NULL) {
                free(p);
                return 0;
            }
            depilerChar(p);
        }
    }
    
    int resultat = (p->sommet == NULL);
    
    while (p->sommet != NULL) depilerChar(p);
    free(p);
    
    return resultat;
}

void entierVersBinaire(int nombre) {
    if (nombre == 0) {
        printf("0");
        return;
    }
    
    PileInt *p = initPileInt();
    
    while (nombre > 0) {
        empilerInt(p, nombre % 2);
        nombre = nombre / 2;
    }
    
    while (p->sommet != NULL) {
        printf("%d", depilerInt(p));
    }
    
    free(p);
}

void inverserChaine(const char *chaine) {
    if (chaine == NULL) return;
    
    PileChar *p = initPileChar();
    int longueur = strlen(chaine);
    
    for (int i = 0; i < longueur; i++) {
        empilerChar(p, chaine[i]);
    }
    
    for (int i = 0; i < longueur; i++) {
        printf("%c", depilerChar(p));
    }
    
    free(p);
}


int extraireNomBalise(const char *chaine, char *nom, int debut) {
    int i = debut;
    int j = 0;
    
    while (chaine[i] != '\0' && chaine[i] != '>' && !isspace(chaine[i])) {
        nom[j++] = chaine[i++];
    }
    nom[j] = '\0';
    
    return i;
}

int htmlCorrectementFerme(const char *html) {
    if (html == NULL) return 1;
    
    PileString *p = initPileString();
    int i = 0;
    int longueur = strlen(html);
    
    while (i < longueur) {
        if (html[i] == '<') {
            i++;
            
            if (html[i] == '/') {
                i++;
                char nomFermante[50];
                i = extraireNomBalise(html, nomFermante, i);
                
                if (p->sommet == NULL) {
                    free(p);
                    return 0;
                }
                
                char *nomOuvrante = depilerString(p);
                int correct = (strcmp(nomOuvrante, nomFermante) == 0);
                free(nomOuvrante);
                
                if (!correct) {
                    free(p);
                    return 0;
                }
            }
            else {
                char nomOuvrante[50];
                i = extraireNomBalise(html, nomOuvrante, i);
                empilerString(p, nomOuvrante);
            }
            
            while (i < longueur && html[i] != '>') i++;
            i++;
        }
        else {
            i++;
        }
    }
    
    int resultat = (p->sommet == NULL);
    
    while (p->sommet != NULL) {
        char *str = depilerString(p);
        free(str);
    }
    free(p);
    
    return resultat;
}


int main() {
    printf("=== EXERCICE 2: ALGORITHMIQUES ===\n\n");
    
    // Question 1
    printf("1. Inverser une pile:\n");
    PileInt *p = initPileInt();
    empilerInt(p, 1); empilerInt(p, 2); empilerInt(p, 3); empilerInt(p, 4);
    printf("   Original: ");
    afficherPileInt(p);
    inverserPile(p);
    printf("\n   Inversee: ");
    afficherPileInt(p);
    printf("\n\n");
    
    // Libérer pile
    while (p->sommet != NULL) depilerInt(p);
    free(p);
    
    // Question 2
    printf("2. Parentheses equilibrees:\n");
    const char *tests1[] = {"()", "()[]{}", "(]", "([)]", "{[]}", NULL};
    for (int i = 0; tests1[i] != NULL; i++) {
        printf("   '%s' -> %s\n", tests1[i], 
               parenthesesEquilibrees(tests1[i]) ? "OK" : "NON");
    }
    printf("\n");
    
    // Question 3
    printf("3. Parentheses correctement imbriquees:\n");
    const char *tests2[] = {"((a+b)*c)", "(a+b*(c-d)", "a+b)", "((a+b)*(c-d))", NULL};
    for (int i = 0; tests2[i] != NULL; i++) {
        printf("   '%s' -> %s\n", tests2[i], 
               parenthesesCorrectementImbriquees(tests2[i]) ? "OK" : "NON");
    }
    printf("\n");
    
    // Question 4
    printf("4. Conversion binaire:\n");
    int nombres[] = {0, 1, 2, 5, 10, 15, 255};
    for (int i = 0; i < sizeof(nombres)/sizeof(nombres[0]); i++) {
        printf("   %d -> ", nombres[i]);
        entierVersBinaire(nombres[i]);
        printf("\n");
    }
    printf("\n");
    
    // Question 5
    printf("5. Inverser une chaine:\n");
    const char *chaines[] = {"bonjour", "hello", "abcde", "12345", NULL};
    for (int i = 0; chaines[i] != NULL; i++) {
        printf("   '%s' -> '", chaines[i]);
        inverserChaine(chaines[i]);
        printf("'\n");
    }
    printf("\n");
    
    // Question 6
    printf("6. Balises HTML correctement fermees:\n");
    const char *htmlTests[] = {
        "<div></div>",
        "<div><p></p></div>",
        "<div></p>",
        "<div><span></div></span>",
        "<ul><li></li><li></li></ul>",
        NULL
    };
    for (int i = 0; htmlTests[i] != NULL; i++) {
        printf("   '%s' -> %s\n", htmlTests[i], 
               htmlCorrectementFerme(htmlTests[i]) ? "OK" : "NON");
    }
    
    return 0;
}


