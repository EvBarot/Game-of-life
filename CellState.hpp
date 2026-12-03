#pragma once


/*Class Abstract des états de cellules*/
class CellState {
public :
    virtual ~CellState() = default;

    virtual bool isAlive() const = 0;
};


class AliveCell : public CellState {
    public:
    
    bool isAlive() const override {return true;}
};


class DeadCell : public CellState {
    public:
    
    bool isAlive() const override {return false;}
};

