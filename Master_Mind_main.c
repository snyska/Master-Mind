#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

/**
 *
 * @param couleur chaine de caractère contenant 6 couleur
 * @param code code secret
 */
void mystere(char couleur[6],char code[4]) {
    for (int i=0;i<4;i++) {
        code[i] = couleur[rand()%6];
    }
}

/**
 * @brief affiche le code qu'on est pas sensé connaitre
 * @param code
 */
void triche(char code[4]) {
    for (int i=0;i<4;i++) {
        printf("%c, ",code[i]);
    }
    printf("\n");
}

/**
 * @brief fait une tentative
 * @param couleur chaine de couleur
 * @param code stockage
 */
void tentative(char couleur[6],char code[4]) {
    for (int i=0;i<4;i++) {
        printf("choisir la couleur %i parmis : ",i+1);
        for (int j=0;j<6;j++) {
            printf("%c%s ",couleur[j],(j<5? " , " : "\n"));
        }
        scanf(" %c",&code[i]);
        code[i] = (char)toupper((unsigned char)code[i]);
    }
}

/**
 * @breif compare ce que vous mettez avec le code secret
 * @param code_mysterieu code secret
 * @param code ce que vous essayer
 * @param resultat_comparaison reponse de code comparer a code secret
 * @param placement caratere de comparaison
 */
void comparaison(const char code_mysterieu[4], const char code[4],char resultat_comparaison[4], const char placement[3]) {
    char code_secret[4] = {code_mysterieu[0], code_mysterieu[1], code_mysterieu[2], code_mysterieu[3]};
    char essai[4] = {code[0], code[1], code[2], code[3]};
    bool traite[4] = {false, false, false, false};

    // Passe 1 : éléments bien placés
    for (int i = 0; i < 4; i++) {
        if (code_secret[i] == essai[i]) {
            resultat_comparaison[i] = placement[0];
            essai[i] = ' ';
            code_secret[i] = ' ';
            traite[i] = true;
        }
    }

    // Passe 2 : éléments mal placés
    for (int i = 0; i < 4; i++) {
        if (!traite[i]) {
            for (int j = 0; j < 4; j++) {
                if (code_secret[j] != ' ' && code_secret[j] == essai[i]) {
                    resultat_comparaison[i] = placement[1];
                    essai[i] = ' ';
                    code_secret[j] = ' ';
                    traite[i] = true;
                    break;
                }
            }
        }
    }

    // Passe 3 : éléments absents
    for (int i = 0; i < 4; i++) {
        if (!traite[i]) {
            resultat_comparaison[i] = placement[2];
            essai[i] = ' ';
        }
    }
}

/**
 *@biref trouve si je joueur a gagner
 * @param resultat_comparaison chaine de comparaison
 * @param placement diferent caractere de comparaison
 * @return true si la codition est vrai
 */
bool fin(char resultat_comparaison[4],char placement[3]) {
    if (resultat_comparaison[0]==placement[0] &&
        resultat_comparaison[1]==placement[0] &&
        resultat_comparaison[2]==placement[0] &&
        resultat_comparaison[3]==placement[0]) {
        return true;
    }return false;
}

/**
 * @brief déroulement de toute la partie
 * @param couleur chaine de couleur
 * @param code_mysterieu code secret aleatoir
 * @param code tentative du joueur
 * @param resultat_comparaison comparaison de code et code_myusterieu
 * @param placement caracter de comparaison
 */
void Master_Mind(char couleur[6], char code_mysterieu[4], char code[4], char resultat_comparaison[4], char placement[3]) {
    char historique_code[10][4];
    char historique_res[10][4];
    bool gagne = false;
    mystere(couleur, code_mysterieu);
    triche(code_mysterieu);
    for (int i = 0; i < 10; i++) {
        printf("\n_______________________________________\n");
        printf("Tentative %d / 10\n", i + 1);
        tentative(couleur, code);
        comparaison(code_mysterieu, code, resultat_comparaison, placement);

        // Sauvegarde de la tentative et de son résultat pour l'historique
        for (int y = 0; y < 4; y++) {
            historique_code[i][y] = code[y];
            historique_res[i][y] = resultat_comparaison[y];
        }
        // Affichage de la tentative courante et de son résultat
        printf("\nVotre choix : ");
        for (int y = 0; y < 4; y++) {
            printf("%c%s", code[y], (y < 3) ? " , " : "\n");
        }
        printf("Resultat    : ");
        for (int y = 0; y < 4; y++) {
            printf("%c%s", resultat_comparaison[y], (y < 3) ? "  " : "\n");
        }
        printf("'+' = Bien place   '~' = Mal place   '.' = Absent\n");

        // Historique des tentatives précédentes
        if (i > 0) {
            printf("\n--- Historique ---\n");
            for (int j = 0; j <= i; j++) {
                printf("Tour %2d : ", j + 1);
                for (int y = 0; y < 4; y++) {
                    printf("%c ", historique_code[j][y]);
                }
                printf(" => ");
                for (int y = 0; y < 4; y++) {
                    printf("%c ", historique_res[j][y]);
                }
                printf("\n");
            }
        }
        if (fin(resultat_comparaison, placement)) {
            gagne = true;
            printf("\n|______________________________________|\n");
            printf("|                                      |\n");
            printf("|          Vous avez gagne !!          |\n");
            printf("|                                      |\n");
            printf("|______________________________________|\n");
            break;
        }
    }
    if (!gagne) {
        printf("\n|______________________________________|\n");
        printf("|                                      |\n");
        printf("|          Vous avez perdu !           |\n");
        printf("|                                      |\n");
        printf("|______________________________________|\n");
        printf("Code secret : ");
        for (int y = 0; y < 4; y++) {
            printf("%c%s", code_mysterieu[y], (y < 3) ? " , " : "\n");
        }
    }
}


int main(void) {
    srand(time(NULL));
    const char* couleur_entiere[6]={"Jaune","Bleu","Rouge","Vert","Blanc","Noir"};
    char couleur[6]={'J','B','R','V','W','N'};
    char placement[3]={'+','~','.'};
    char code_mysterieu[4];
    char code[4];
    char resultat_comparaison[4];

    Master_Mind(couleur, code_mysterieu, code, resultat_comparaison, placement);
    return 0;
}
