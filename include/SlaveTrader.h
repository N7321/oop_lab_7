#ifndef SLAVE_TRADER_H
#define SLAVE_TRADER_H

#include "NPC.h"
#include <random>

class SlaveTrader : public NPC {
private:
    static const int MAX_HEALTH = 65;
    static const int MOVE_DISTANCE = 10;
    static const int KILL_DISTANCE = 10;
    
public:
    SlaveTrader(const std::string& name, int x, int y);
    
    std::string getType() const override;
    std::string getSymbol() const override;
    bool canAttack(NPC* other) const override;
    int getAttackPower() const override;
    int getDefensePower() const override;
    int getMoveDistance() const override;
    int getKillDistance() const override;
};

#endif