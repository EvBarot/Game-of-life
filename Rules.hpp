#pragma once
#include <iostream>
#include "Cell.hpp"


/*Classe Abstract*/
class Rules {
public: 
    virtual ~Rules() = default;

    virtual bool nextState(int nbAliveNeigh, const Cell& currentState) const = 0;
};




class ConwayRules : public Rules {
public :
    bool nextState(int nbAliveNeigh, const Cell& currentState) const override {

        /* Application des Règles de Conway*/
        if (currentState.isAlive()) {


            /*Si la cellule est en vie:
            - elle reste vivante si 3 ou 2 cellules voisines sont en vies et renvoie true (sera vivante)
            - elle meurt sinon et renvoie false (sera morte)*/
            return (nbAliveNeigh == 2 || nbAliveNeigh == 3);
        }
         /*Si la cellule est morte:
            - elle vie si 3 cellules voisines sont en vies et renvoie true (sera vivante)
            - elle reste morte sinon et renvoie false (sera morte)*/
        return (nbAliveNeigh == 3);
        }

       
    };

