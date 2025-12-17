#ifndef ORC_H
#define ORC_H

#include "NPC.h"
#include <random>

class Orc : public NPC {
private:
    static const int MAX_HEALTH = 100;
    static const int MOVE_DISTANCE = 20;
    static const int KILL_DISTANCE = 10;
    
public:
    Orc(const std::string& name, int x, int y);
    
    std::string getType() const override;
    std::string getSymbol() const override;
    bool canAttack(NPC* other) const override;
    int getAttackPower() const override;
    int getDefensePower() const override;
    int getMoveDistance() const override;
    int getKillDistance() const override;
};

#endif