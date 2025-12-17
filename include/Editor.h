#ifndef EDITOR_H
#define EDITOR_H

#include <string>
#include <memory>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <shared_mutex>
#include <condition_variable>
#include <queue>
#include <functional>
#include <random>
#include <map>
#include <shared_mutex>



class NPC;
class FightVisitor;

class Editor {
public:
    Editor();
    ~Editor();

    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;
    
    void initializeGame(int mapWidth = 100, int mapHeight = 100);
    void startGame(int durationSeconds = 30);
    void stopGame();
    
    void addNPC(const std::string& type, const std::string& name, int x, int y);
    void addRandomNPCs(int count);
    
    void printMap() const;
    void printSurvivors() const;
    
    int getNPCCount() const;
    bool isGameRunning() const;

private:

    int mapWidth;
    int mapHeight;
    std::atomic<bool> gameRunning;
    std::atomic<bool> stopThreads;
    std::vector<std::shared_ptr<NPC>> npcs;
    mutable std::shared_mutex npcsMutex;
    
    std::unique_ptr<FightVisitor> fightVisitor;
    std::thread movementThread;
    std::thread combatThread;
    std::thread printThread;
    

    using BattlePair = std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>;
    std::queue<BattlePair> battleQueue;
    mutable std::mutex battleQueueMutex;
    std::condition_variable battleQueueCV;
    

    mutable std::mutex coutMutex;

    std::random_device rd;
    std::mt19937 gen;

    void movementWorker();
    void combatWorker();
    void printWorker();
    
    void processMovement();
    void processCombat();
    
    void moveNPC(std::shared_ptr<NPC> npc);
    void checkForBattles(std::shared_ptr<NPC> npc);
    void addBattleTask(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender);
    
    void removeDeadNPCs();
    
    std::pair<int, int> generateRandomPosition() const;

    void executeBattle(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender);
};

#endif