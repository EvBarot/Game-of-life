#pragma once
#include "Game.hpp"


class UnitTests {
public:

    /*Construit une Grid selon les règles de Conway à partir d'un tableau de bool*/
    Grid makeGrid(const std::vector<std::vector<bool>>cells) {
        const int lines = static_cast<int>(cells.size());
        const int cols  = static_cast<int>(cells[0].size());

        Grid g(lines, cols, std::make_unique<ConwayRules>());
        for (int l = 0; l < lines; l++)
            for (int c = 0; c < cols; c++)
                g.setAlive(l, c, cells[l][c]);
        return g;
    }


    /*Méthode d'affichage des grilles*/
    void printGrid(const Grid& g) {
        for (int l = 0; l < g.getLine(); l++) {
            std::cout << "    ";
            for (int c = 0; c < g.getCol(); c++)
                std::cout << (g.at(l, c).isAlive() ? '1' : '0');
            std::cout << "\n";
        }
    }

    

    /*Lance le test unitaire et effectue une comparaison avec la méthode dans Grid sameCellAs*/
    bool CheckTestGrids(const std::vector<std::vector<bool>>initial, const std::vector<std::vector<bool>>expected, int iterations) {
        Game game(iterations, makeGrid(initial));
        while (game.step()) {}      // s'arrête à la fin (limite atteinte, grille stable ou éteinte)

        const Grid expectedGrid = makeGrid(expected);
        if (game.getGrid().sameCellsAs(expectedGrid))
            return true;

        std::cout << "  attendu :\n"; printGrid(expectedGrid);
        std::cout << "  obtenu :\n";  printGrid(game.getGrid());
        return false;
    }

    
    /*Effectue tous les tests unitaires d'un coup*/
    bool runAllTests() {
        bool allPassed = true;

        // Test 1 : Structure stable (Bloc 2x2) -> ne doit pas changer après 5 itérations
        std::vector<std::vector<bool>>blockInitial = {
            {false, false, false, false},
            {false, true,  true,  false},
            {false, true,  true,  false},
            {false, false, false, false}
        };
        bool t1 = CheckTestGrids(blockInitial, blockInitial, 5);
        std::cout << (t1 ? "[OK] " : "[ECHEC] ") << "Test 1 : Bloc 2x2 stable (5 iterations)\n";
        allPassed = allPassed && t1;

        // Test 2 : Oscillateur (Blinker) -> horizontal puis vertical (1 itération),
        //          puis retour à la position initiale (2 itérations)
        std::vector<std::vector<bool>>blinkerHorizontal = {
            {false, false, false, false, false},
            {false, false, false, false, false},
            {false, true,  true,  true,  false},
            {false, false, false, false, false},
            {false, false, false, false, false}
        };
        std::vector<std::vector<bool>>blinkerVertical = {
            {false, false, false, false, false},
            {false, false, true,  false, false},
            {false, false, true,  false, false},
            {false, false, true,  false, false},
            {false, false, false, false, false}
        };
        bool t2a = CheckTestGrids(blinkerHorizontal, blinkerVertical, 1);
        bool t2b = CheckTestGrids(blinkerHorizontal, blinkerHorizontal, 2);
        std::cout << ((t2a && t2b) ? "[OK] " : "[ECHEC] ") << "Test 2 : Oscillateur Blinker (1 et 2 iterations)\n";
        allPassed = allPassed && t2a && t2b;

        // Test 3 : Planeur 5x10 -> décalé d'une case en diagonale (bas-droite) après 4 itérations
        std::vector<std::vector<bool>>gliderInitial = {
            {false, false, true,  false, false, false, false, false, false, false},
            {false, false, false, true,  false, false, false, false, false, false},
            {false, true,  true,  true,  false, false, false, false, false, false},
            {false, false, false, false, false, false, false, false, false, false},
            {false, false, false, false, false, false, false, false, false, false}
        };
        std::vector<std::vector<bool>>gliderExpected4 = {
            {false, false, false, false, false, false, false, false, false, false},
            {false, false, false, true,  false, false, false, false, false, false},
            {false, false, false, false, true,  false, false, false, false, false},
            {false, false, true,  true,  true,  false, false, false, false, false},
            {false, false, false, false, false, false, false, false, false, false}
        };

        bool t3 = CheckTestGrids(gliderInitial, gliderExpected4, 4);
        std::cout << (t3 ? "[OK] " : "[ECHEC] ") << "Test 3 : Planeur 5x10 (4 iterations)\n";
        allPassed = allPassed && t3;



        return allPassed;

};
};
