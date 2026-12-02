#include "CellState.hpp"
#include <memory>



class Cell {
private:
    std::unique_ptr<CellState> state;
public:
    Cell() : state(std::make_unique<DeadCell>()) {}

    void setState(bool alive) {
        if (alive)
            state = std::make_unique<AliveCell>();
        else
            state = std::make_unique<DeadCell>();
    }

    int getState() {return state->value();}
    bool isAlive() {return state->isALive();}
};