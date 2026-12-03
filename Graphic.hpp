#pragma once
#include <SFML/Graphics.hpp>
#include "Game.hpp"
#include "FileManager.hpp"
#include <functional>

class GraphicUi {
private:
    int cellSize;
    Game& game;

    /*Durée entre deux Itérations*/
    sf::Time stepDelay;

    /*Appelé après chaque génération calculée*/
    std::function<void(const Game&)> onStep;  
    

public:
    
    GraphicUi(Game& g, int cellSize, int delayMs) : 
    game(g), cellSize(cellSize), stepDelay(sf::milliseconds(delayMs)) {}

    

    void renderGrid(sf::RenderWindow &window) {
        const Grid& grid = game.getGrid();
        
        window.clear();
        sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));


        for (int l = 0; l < grid.getLine(); ++l) {
            for (int c = 0; c < grid.getCol(); ++c) {
                if (grid.at(l, c).isAlive()) {
                cell.setPosition(c * cellSize, l * cellSize);  // x = colonne, y = ligne
                window.draw(cell);
            }
        }
    }
        window.display();
    }

    /*Méthode de lancement de la fenêtre GUI*/
    void launch() {
        const Grid& grid = game.getGrid();

        sf::RenderWindow window(sf::VideoMode(grid.getCol() * cellSize, grid.getLine() * cellSize), "Game of Life");
        
        /*Initialisation d'une Horloge pour la durée entre deux itérations */
        sf::Clock clock;


        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();
            }

            /*Avance d'une génération quand le délai est écoulé*/
            if (clock.getElapsedTime() >= stepDelay) {
                
                int before = game.getIterations();
                /*sans effet si le jeu est terminé*/
                game.step();  

                if (onStep && game.getIterations() != before)           
                    onStep(game); /*Donc une nouvelle génération existe*/     

                clock.restart();
            }

            renderGrid(window);

        }
    }

    /*CallBack appelé à chaque étape afin de renvoyer à l'écriture de fichier*/
    void setOnStep(std::function<void(const Game&)> f) { onStep = std::move(f); }
    
};


