#pragma once
#include "CellState.hpp"

class Cell {
private:
    const CellState* state;


    /*Création de deux instances uniques où Cell pointera sur l'une d'entre une par state*/
    static const CellState* aliveState() {
        static const AliveCell instance;
        return &instance;
    }

    static const CellState* deadState() {
        static const DeadCell instance;
        return &instance;
    }

public:
    /*état initial d'une cellule = morte*/
    Cell() : state(deadState()) {}

    /*
    setState pointe vers une des deux instances suivant alive:
    - si alive = true alors on pointe à l'instance aliveState() soit la classe AliveCell
    - si alive = false alors on pointe à l'instance deadState() soit la classe DeadCell
    */
    void setState(bool alive) { state = alive ? aliveState() : deadState(); }

    /*Check essentiel de l'état de la cellule (vivante = true ou morte = false)*/
    bool isAlive() const { return state->isAlive(); }
};