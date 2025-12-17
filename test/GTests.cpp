#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "../include/Editor.h"
#include "../include/NPC.h"
#include "../include/NPCFactory.h"
#include "../include/Orc.h"
#include "../include/Druid.h"

using namespace std::chrono_literals;

TEST(BasicTests, NPCCreation) {
    auto orc = NPCFactory::createNPC("Орк", "Долболоб", 10, 20);
    auto druid = NPCFactory::createNPC("Друид", "Пеньковский", 30, 40);
    auto trader = NPCFactory::createNPC("Работорговец", "Жадюга", 50, 60);
    
    EXPECT_NE(orc, nullptr);
    EXPECT_NE(druid, nullptr);
    EXPECT_NE(trader, nullptr);
    
    EXPECT_EQ(orc->getType(), "Орк");
    EXPECT_EQ(druid->getType(), "Друид");
    EXPECT_EQ(trader->getType(), "Работорговец");
    
    EXPECT_EQ(orc->getName(), "Долболоб");
    EXPECT_EQ(orc->getX(), 10);
    EXPECT_EQ(orc->getY(), 20);
    EXPECT_TRUE(orc->isAlive());
}

TEST(BasicTests, AttackRules) {
    auto orc = NPCFactory::createNPC("Орк", "Орк", 0, 0);
    auto druid = NPCFactory::createNPC("Друид", "Друид", 0, 0);
    auto trader = NPCFactory::createNPC("Работорговец", "Торговец", 0, 0);

    EXPECT_TRUE(orc->canAttack(druid.get()));
    EXPECT_TRUE(orc->canAttack(trader.get()));
    EXPECT_TRUE(orc->canAttack(orc.get()));

    EXPECT_FALSE(druid->canAttack(orc.get()));
    EXPECT_FALSE(druid->canAttack(trader.get()));
    EXPECT_FALSE(druid->canAttack(druid.get()));

    EXPECT_TRUE(trader->canAttack(druid.get()));
    EXPECT_FALSE(trader->canAttack(orc.get()));
    EXPECT_FALSE(trader->canAttack(trader.get()));
}

TEST(BasicTests, CombatMechanics) {
    Orc orc("ТестовыйОрк", 0, 0);
    Druid druid("ТестовыйДруид", 0, 0);

    for (int i = 0; i < 100; i++) {
        int attack = orc.getAttackPower();
        int defense = druid.getDefensePower();
        
        EXPECT_GE(attack, 1);
        EXPECT_LE(attack, 6);
        EXPECT_GE(defense, 1);
        EXPECT_LE(defense, 6);
    }

    int initialHealth = druid.getHealth();
    druid.takeDamage(30);
    EXPECT_EQ(druid.getHealth(), initialHealth - 30);

    druid.takeDamage(1000);
    EXPECT_EQ(druid.getHealth(), 0);
    EXPECT_FALSE(druid.isAlive());
}

TEST(EditorTests, AddAndRemoveNPCs) {
    Editor editor;

    editor.initializeGame(50, 50);
    
    EXPECT_EQ(editor.getNPCCount(), 0);
    

    editor.addNPC("Орк", "Долболоб", 10, 10);
    editor.addNPC("Друид", "Пеньковский", 20, 20);
    editor.addNPC("Работорговец", "Жадюга", 30, 30);

    EXPECT_EQ(editor.getNPCCount(), 3);
    

    testing::internal::CaptureStdout();
    editor.addNPC("Орк", "Невалидный", 100, 100);
    std::string output = testing::internal::GetCapturedStdout();
    

    EXPECT_EQ(editor.getNPCCount(), 3);
    

    editor.stopGame();
}

TEST(EditorTests, MultiThreadedNPCGeneration) {
    Editor editor;

    editor.initializeGame(100, 100);

    testing::internal::CaptureStdout();
    editor.addRandomNPCs(50);
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_EQ(editor.getNPCCount(), 50);
    

    EXPECT_TRUE(output.find("Добавлен") != std::string::npos ||
                output.find("Создано") != std::string::npos);
    

    editor.stopGame();
    

    testing::internal::CaptureStdout();
    editor.printSurvivors();
    std::string survivorsOutput = testing::internal::GetCapturedStdout();
    
    EXPECT_TRUE(survivorsOutput.find("ВЫЖИВШИЕ") != std::string::npos ||
                survivorsOutput.find("выжило") != std::string::npos);
}

TEST(EditorTests, DistanceAndMovement) {
    auto npc1 = NPCFactory::createNPC("Орк", "Орк1", 0, 0);
    auto npc2 = NPCFactory::createNPC("Друид", "Друид1", 3, 4);

    EXPECT_DOUBLE_EQ(npc1->distanceTo(npc2.get()), 5.0);

    EXPECT_EQ(npc1->getMoveDistance(), 20); 
    EXPECT_EQ(npc2->getMoveDistance(), 10); 

    EXPECT_EQ(npc1->getKillDistance(), 10); 
    EXPECT_EQ(npc2->getKillDistance(), 10); 
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}