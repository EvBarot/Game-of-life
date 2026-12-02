#include <iostream>
#include "Cell.hpp"


/*Classe Abstract*/
class Rules {
public: 
    ~Rules() = default;

    virtual std::unique_ptr<CellState> NextState(int nbAliveNeigh, CellState& currentState) const = 0;
};




class Conway_Rules : public Rules {
public :
    int NextState(int nbAliveNeigh, Cell& currentState) const {


        /*Application des règles de Conway*/
        if (!(currentState.isAlive())) {

            /*
            Si une cellule morte est entourée de 3 cellules vivantes alors elle sera vivante
            - donc setState de Cell passe la cellule sur AliveCell
            - getState retourne 1 (vivante)
            */
            if (nbAliveNeigh == 3) {
                
                currentState.setState(true);
                return currentState.getState();
            }

            /*
            Sinon elle reste morte
            - donc setState de Cell passe la cellule sur DeadCell
            - getState retourne 0 (morte)
            */
            currentState.setState(false);
            return currentState.getState();
        }


        /*Si une cellule vivante est entourée de 2 ou 3 cellules vivantes alors elle reste en vit*/
        if (nbAliveNeigh == 2 || nbAliveNeigh == 3) {
            currentState.setState(true);
            return currentState.getState();
        }

        /*Sinon elle meurt*/
        currentState.setState(false);
        return currentState.getState();
    }
};
