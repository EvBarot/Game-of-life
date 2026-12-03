#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include "Graphic.hpp"
#include "UnitTests.hpp"



int main() {
    std::cout << "Que voulez-vous faire ? :\n";
    std::cout << "1 - Effectuer les tests unitaires\n";
    std::cout << "2 - Lancer le Jeu de la vie a partir d'un fichier\n";

    int choice = 0;
    std::cout << "(1 ou 2) : ";
    std::cin >> choice;

    if (choice == 1) {
        UnitTests test;
        return test.runAllTests() ? 0 : 1;
    }
    if (choice != 2) {
        std::cerr << "Choix possible uniquement entre 1 et 2\n";
        return 1;
    }

    std::cout << "Comment voulez-vous afficher le jeu ? :\n";
    std::cout << "1 - Interface graphique (GUI)\n";
    std::cout << "2 - Console : n iterations avec fichiers de sortie\n";

    int mode = 0;
    std::cout << "(1 ou 2) : ";
    std::cin >> mode;
    if (mode != 1 && mode != 2) {
        std::cerr << "Choix possible uniquement entre 1 et 2\n";
        return 1;
    }

    // Vide le retour a la ligne reste dans le buffer avant getline
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string path;
    std::cout << "Chemin du fichier d'entree : ";
    std::getline(std::cin, path);

    FileManager fm(path);
    const auto cells = fm.getFiGrid();

    Grid grid(fm.getFiLine(), fm.getFiCol(), std::make_unique<ConwayRules>());
    for (int l = 0; l < fm.getFiLine(); l++)
        for (int c = 0; c < fm.getFiCol(); c++)
            grid.setAlive(l, c, cells[l][c]);

    if (mode == 2) {
        int n = 0;
        std::cout << "Nombre d'iterations : ";
        std::cin >> n;

        fm.write(grid, 0);                 // etat initial
        for (int i = 1; i <= n; i++) {
            grid.apply();
            fm.write(grid, i);
        }
        std::cout << "Fichiers ecrits dans le dossier _out\n";
    } else {
        Game game(1000000, std::move(grid));
        GraphicUi ui(game, 20, 150);
        ui.launch();
    }
}