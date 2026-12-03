#pragma once

#include "Cell.hpp"
#include <vector>
#include "Rules.hpp"
#include <memory>
#include <utility>


class Grid {
    private:
    const int col;
    const int line;

    /*Pointeur unique non copiable sur Rules*/
    std::unique_ptr<Rules> rules;

    /*Définition de deux grilles en bool*/
    std::vector<std::vector<Cell>>current_grid, next_grid;


    
    public:

    /*Intialisation de deux grilles en matrices :
    - current_grid contient les états actuels des cellules
    - next_grid contiendra les états après application des règles
    */
    Grid(const int l, const int c, std::unique_ptr<Rules> r) : 
    line(l), col(c), rules(std::move(r)), current_grid(l, std::vector<Cell>(c)), next_grid(l, std::vector<Cell>(c)) {}


    /*Accès aux données de taille de la grille à l'extérieur*/
    int getCol() const {return col;}
    int getLine() const {return line;}
    const Cell& at(int l, int c) const { return current_grid[l][c]; }



    int countAliveNeigh(int li, int co) const {
        int count = 0;

        for (int l1 = li - 1; l1 <= li + 1; l1++) {
            for (int c1 = co - 1; c1 <= co + 1; c1++) {

                /*Check : si true alors saute la cellule car c'est notre cellule à qui on étudie ses voisines*/
                if (l1 == li && c1 == co) continue;  
                /*Check : si true alors saute la cellule car elles sont en bordures*/                
                if (l1 < 0 || l1 >= line || c1 < 0 || c1 >= col) continue;  

                /*Si cellule voisine en vie alors on la compte*/
                if (current_grid[l1][c1].isAlive())
                    count++;
            }
        }

        return count;
    }

    bool apply() {

        bool changed = false;

        /*Pour chaque cellule*/
        for (int l=0; l < line; l++) {
            for (int c=0; c < col; c++) {
                /*Compte le nombre de cellule voisine vivante*/
                int n = countAliveNeigh(l, c);

                /*Applique les règles : 
                si elles sont vérifiées alors on change l'état de la cellule dans la grille next*/
                next_grid[l][c].setState(rules->nextState(n, current_grid[l][c]));


                /*Test de changement d'état de la cellule entre la grille en cours et nouvelle
                pour s'assurer de l'évolution du graphe*/
                if (next_grid[l][c].isAlive() != current_grid[l][c].isAlive())
                    changed = true;
            }
        }

        /*Enfin on incrémente dans current_grid la grille next_grid pour l'étape suivante*/
        std::swap(current_grid, next_grid);
        return changed;
    }

    void setAlive(int l, int c, bool alive) {
        current_grid[l][c].setState(alive);
    }


    /*Check de la vie de la grille : si aucune cellule est vivante on doit arrêter la simulation*/
    bool gridAlive() {
        int count=0;
        for (int l=0; l < line; l++) {
            for (int c=0; c < col; c++) {
                if (current_grid[l][c].isAlive()) {
                    count++;
                }
        }
    }
    return count;
    };

    bool sameCellsAs(const Grid& other) const {
        if (line != other.line || col != other.col) return false;
        for (int l = 0; l < line; l++)
            for (int c = 0; c < col; c++)
                if (current_grid[l][c].isAlive() != other.current_grid[l][c].isAlive())
                    return false;
        return true;
    }


};

