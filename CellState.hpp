

class CellState {
public :
    virtual ~CellState() = default;

    virtual bool isALive() const = 0;
    virtual int value() const = 0;
};

class AliveCell : public CellState {
    public:
    
    bool isAlive() const {return true;}
    int value() const {return 1;}
};

class DeadCell : public CellState {
    public:
    
    bool isAlive() const {return false;}
    int value() const {return 0;}
};

