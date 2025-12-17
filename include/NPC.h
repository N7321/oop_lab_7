#ifndef NPC_H
#define NPC_H

#include <string>
#include <sstream>
#include <atomic>
#include <mutex>
#include <memory>

class NPC {
protected:
    std::string name;
    int x, y;
    std::atomic<int> health;
    std::mutex mtx;
    
public:
    NPC(const std::string& n, int xPos, int yPos);
    virtual ~NPC() = default;
    
    virtual std::string getType() const = 0;
    virtual std::string getSymbol() const = 0;
    virtual bool canAttack(NPC* other) const = 0;
    virtual int getAttackPower() const = 0;
    virtual int getDefensePower() const = 0;
    virtual int getMoveDistance() const = 0;
    virtual int getKillDistance() const = 0;
    
    int getHealth() const;
    std::string getName() const;
    int getX() const;
    int getY() const;
    
    void setPosition(int newX, int newY);
    std::pair<int, int> getPosition() const;
    
    double distanceTo(NPC* other) const;
    bool isAlive() const;
    void takeDamage(int damage);
    
    virtual std::string save() const;
    

    std::unique_lock<std::mutex> getLock();
};

#endif