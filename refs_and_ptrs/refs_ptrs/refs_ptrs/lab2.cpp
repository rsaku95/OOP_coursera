#include <iostream>
#include <vector>
#include <string>
#include <memory>

using namespace std;

class Character{
    private:
        string name;
        int experience, health, level;

    public:

        Character(string& name_, int experience_, int health_, int level_ ): name(name_), experience(experience_), level(level_) {
            cout << "Character created!" << endl; 
        }

        // Display char info
        void displayInfo(){
            cout << "Character: " << name << " | Level: " << level  << " | Experience: " << experience << " | Health: " << health << endl;
        }

        ~Character(){
            cout << "Character deleted!" << endl;
        };
};
