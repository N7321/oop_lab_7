#ifndef FIGHT_VISITOR_H
#define FIGHT_VISITOR_H

#include "NPC.h"
#include <mutex>
#include <iostream>

class FightVisitor {
private:
    std::mutex& coutMutex;
    
public:
    FightVisitor(std::mutex& mutex) : coutMutex(mutex) {}
    
    void visitBattle(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) {
        if (!attacker || !defender) return;
        if (!attacker->isAlive() || !defender->isAlive()) return;
        

        auto lock1 = attacker->getLock();
        auto lock2 = defender->getLock();
        

        if (!attacker->canAttack(defender.get())) {
            return;
        }

        int attackPower = attacker->getAttackPower();
        int defensePower = defender->getDefensePower();
        
        {
            std::lock_guard<std::mutex> lock(coutMutex);
            std::cout << "БИТВА: " << attacker->getName() << " (" << attacker->getType() 
                      << ") vs " << defender->getName() << " (" << defender->getType() << ")" << std::endl;
            std::cout << "Атака: " << attackPower << ", Защита: " << defensePower << std::endl;
        }
        
        if (attackPower > defensePower) {
            defender->takeDamage(100); 
            
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout <<  defender->getName() << " убит!" << std::endl;
            }
        } else {
            {
                std::lock_guard<std::mutex> lock(coutMutex);
                std::cout << defender->getName() << " защитился!" << std::endl;
            }
        }
    }
};

#endif