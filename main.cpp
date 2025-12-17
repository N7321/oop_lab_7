#include "include/Editor.h"
#include <iostream>

int main() {
    try {
        Editor editor;
        editor.initializeGame(40, 20);
        std::cout << "\nГенерация 50 NPC..." << std::endl;
        editor.addRandomNPCs(50);
        
  
        editor.startGame(30);
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}