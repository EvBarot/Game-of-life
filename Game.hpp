#pragma once
#include "Grid.hpp"


class Game {
    private :
    int maxIterations ;
    int iterations=0;
    Grid grid;
    bool completed=false;
    public :

    Game(int MaxIt, Grid g) : grid(std::move(g)), maxIterations(MaxIt) {};

    int getIterations() const {return iterations;}
    int getMaxIterations() {return maxIterations;}
    const Grid& getGrid() const {return grid;}


    /*Fait avancer d'une itération la simulation*/
    bool step() {

        /*SI tâche complétée (aucune cellule en vie ou max d'itérations atteint) alors arrêter simulation*/
        if (completed) return false;

        bool changed = grid.apply();
        iterations++;

        if (!(grid.gridAlive()) || iterations >= maxIterations || !changed) {
            completed = true;
        }
        
        
        
        
        return !completed;
    };

};