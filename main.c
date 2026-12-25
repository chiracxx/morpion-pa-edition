#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialise une grille vide
void initialiserGrille(char grille[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            grille[i][j] = ' ';
        }
    }
}

// Affiche la grille avec les symboles en couleur
void afficherGrille(char grille[3][3]) {
    printf("\n     1   2   3\n");

    for (int i = 0; i < 3; i++) {
        printf("%d    ", i + 1);

        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == 'X') {
                printf("\033[31mX\033[0m");
            }
            else if (grille[i][j] == 'O') {
                printf("\033[34mO\033[0m");
            }
            else {
                printf(" ");
            }

            if (j < 2) {
                printf(" | ");
            }
        }

        printf("\n");

        if (i < 2) {
            printf("    ---+---+---\n");
        }
    }
}

// Verifie que la saisie est comprise entre 1 et 3
int lireNombre() {
    char saisie[100];

    if (scanf("%99s", saisie) != 1) {
        exit(0);
    }

    if (saisie[1] == '\0') {
        if (saisie[0] == '1') {
            return 1;
        }
        else if (saisie[0] == '2') {
            return 2;
        }
        else if (saisie[0] == '3') {
            return 3;
        }
    }

    return -1;
}

// Controle et enregistre le coup du joueur
void jouerCoup(char grille[3][3], char symbole) {
    int x, y;
    int valide = 0;

    while (valide == 0) {
        printf("Entrez X (colonne) : ");
        x = lireNombre();

        printf("Entrez Y (ligne) : ");
        y = lireNombre();

        if (x < 1 || x > 3 || y < 1 || y > 3) {
            printf("Coordonnees invalides !\n");
        }
        else if (grille[y - 1][x - 1] != ' ') {
            printf("Cette case est deja occupee !\n");
        }
        else {
            grille[y - 1][x - 1] = symbole;
            valide = 1;
        }
    }
}


// Verifie les huit alignements gagnants
int verifierVictoire(char grille[3][3], char symbole) {

    // Verification des lignes
    for (int i = 0; i < 3; i++) {
        if (grille[i][0] == symbole &&
            grille[i][1] == symbole &&
            grille[i][2] == symbole) {
            return 1;
            }
    }

    // Verification des colonnes
    for (int j = 0; j < 3; j++) {
        if (grille[0][j] == symbole &&
            grille[1][j] == symbole &&
            grille[2][j] == symbole) {
            return 1;
            }
    }

    // Premiere diagonale
    if (grille[0][0] == symbole &&
        grille[1][1] == symbole &&
        grille[2][2] == symbole) {
        return 1;
        }

    // Deuxieme diagonale
    if (grille[0][2] == symbole &&
        grille[1][1] == symbole &&
        grille[2][0] == symbole) {
        return 1;
        }

    return 0;
}


// Verifie si la grille est pleine
int verifierMatchNul(char grille[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}


// Ordinateur de niveau facile : coup aleatoire
void jouerOrdinateurV1(char grille[3][3]) {
    int x, y;
    int valide = 0;

    while (valide == 0) {
        x = rand() % 3;
        y = rand() % 3;

        if (grille[y][x] == ' ') {
            grille[y][x] = 'O';
            valide = 1;
        }
    }

    printf("L'ordinateur joue en X = %d et Y = %d\n",
           x + 1, y + 1);
}



// Ordinateur de niveau difficile : strategie par priorites
void jouerOrdinateurV2(char grille[3][3]) {

    printf("\n[IA] Analyse de la grille...\n");

    // Priorite 1 : essayer de gagner
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == ' ') {

                grille[i][j] = 'O';

                if (verifierVictoire(grille, 'O') == 1) {

                    printf("[IA] Opportunite de victoire detectee.\n");
                    printf("Ordinateur : Echec et mat ! t'etais vraiment a 100 pour 100 la ahaha ???\n");

                    printf("L'ordinateur joue en X = %d et Y = %d\n",
                           j + 1, i + 1);
                    return;
                }

                grille[i][j] = ' ';
            }
        }
    }

    // Priorite 2 : bloquer le joueur
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (grille[i][j] == ' ') {

                grille[i][j] = 'X';

                if (verifierVictoire(grille, 'X') == 1) {
                    grille[i][j] = 'O';

                    printf("[IA] Menace adverse detectee. Blocage.\n");
                    printf("Ordinateur : Bien essaye, mais trop previsible !\n");

                    printf("L'ordinateur joue en X = %d et Y = %d\n",
                           j + 1, i + 1);
                    return;
                }

                grille[i][j] = ' ';
            }
        }
    }

    // Priorite 3 : prendre le centre
    if (grille[1][1] == ' ') {
        grille[1][1] = 'O';

        printf("[IA] Position centrale disponible.\n");
        printf("Ordinateur : Je prends le controle du terrain !!!\n");

        printf("L'ordinateur joue en X = 2 et Y = 2\n");
        return;
    }

    // Priorite 4 : jouer aleatoirement
    printf("[IA] Aucune priorite strategique immediate.\n");
    printf("Ordinateur : A toi de deviner mon prochain coup AHAHA.\n");

    jouerOrdinateurV1(grille);
}


// Gestion du menu et du deroulement des parties
int main() {
    int choix = 0;
    char grille[3][3];
    char joueur1[50];
    char joueur2[50];
    int tour;
    char symbole;
    int difficulte = 0;

    srand(time(NULL));

    while (choix != 3) {
        printf("\n==================================\n");
        printf("            MORPION\n");
        printf("           P A EDITION\n");
        printf("==================================\n");
        printf("    ECE Paris - Bachelor IA\n");
        printf("          Edition 2026\n");
        printf("==================================\n");
        printf("\n1. Joueur contre joueur\n");
        printf("2. Joueur contre ordinateur\n");
        printf("3. Quitter\n");
        printf("\nVotre choix : ");

        choix = lireNombre();

        if (choix == 1 || choix == 2) {

            if (choix == 2) {
                difficulte = 0;

                while (difficulte != 1 && difficulte != 2) {
                    printf("\nChoisissez la difficulte :\n");
                    printf("1. Facile (aleatoire)\n");
                    printf("2. Difficile (strategique)\n");
                    printf("Votre choix : ");

                    difficulte = lireNombre();

                    if (difficulte != 1 && difficulte != 2) {
                        printf("Choix invalide !\n");
                    }
                }
            }
            printf("Nom du joueur 1 (X), sans espace : ");

            if (scanf("%49s", joueur1) != 1) {
                exit(0);
            }

            if (choix == 1) {
                printf("Nom du joueur 2 (O), sans espace : ");

                if (scanf("%49s", joueur2) != 1) {
                    exit(0);
                }
            }
            else {
                char nom[] = "Ordinateur";

                for (int i = 0; i < 11; i++) {
                    joueur2[i] = nom[i];
                }
            }

            initialiserGrille(grille);

            tour = rand() % 2 + 1;

            if (tour == 1) {
                symbole = 'X';
                printf("%s commence avec X\n", joueur1);
            }
            else {
                symbole = 'O';
                printf("%s commence avec O\n", joueur2);
            }


            afficherGrille(grille);

            int partieTerminee = 0;

            while (partieTerminee == 0) {

                if (tour == 1) {
                    symbole = 'X';
                    printf("\nTour de %s (X)\n", joueur1);
                }
                else {
                    symbole = 'O';
                    printf("\nTour de %s (O)\n", joueur2);
                }

                if (choix == 2 && tour == 2) {
                    if (difficulte == 1) {
                        jouerOrdinateurV1(grille);
                    }
                    else {
                        jouerOrdinateurV2(grille);
                    }
                }
                else {
                    jouerCoup(grille, symbole);
                }

                afficherGrille(grille);

                if (verifierVictoire(grille, symbole) == 1) {

                    if (tour == 1) {
                        printf("\n%s a gagne !\n", joueur1);

                        if (choix == 2 && difficulte == 2) {
                            printf("Ordinateur : Impossible... Tu as certainement eu de la chance !\n");
                        }
                    }
                    else {
                        printf("\n%s a gagne !\n", joueur2);
                    }

                    partieTerminee = 1;
                }
                else if (verifierMatchNul(grille) == 1) {
                    printf("\nMatch nul !\n");

                    if (choix == 2 && difficulte == 2) {
                        printf("Ordinateur : Je te laisse cette egalite. Profites-en !\n");
                    }

                    partieTerminee = 1;
                }
                else {
                    if (tour == 1) {
                        tour = 2;
                    }
                    else {
                        tour = 1;
                    }
                }
            }
        }

        else if (choix == 3) {
            printf("Au revoir !\n");
        }
        else {
            printf("Choix invalide !\n");
        }
    }
}