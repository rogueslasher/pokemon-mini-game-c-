#include <iostream>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
#include <string>
#include <limits>  // For clearing input buffer
#include <vector>  // To properly handle dual-types

using namespace std;

// --- Utility Functions ---
// We call srand() ONCE at the beginning of main().
// We don't need to call it in every function.

/**
 * @brief Clears the console screen in a portable way (by printing newlines).
 */
void clearScreen()
{
    // system("CLS") is Windows-specific. This is a simple, portable alternative.
    cout << string(100, '\n');
}

/**
 * @brief Pauses the console until the user presses Enter.
 */
void pause()
{
    // system("PAUSE") is also Windows-specific.
    cout << "Press Enter to continue..." << flush;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (cin.rdbuf()->in_avail() > 0) { // Handle if there's leftover input
        cin.get();
    }
    cin.get();
}

// Forward declaration of Battle class so Pkmn can befriend it
class Battle;

// --- Pokemon Class ---
class Pkmn
{
    int og_hp;
    double atk;
    double def;
    double spd;
    double sp_atk;
    double sp_def;
    string type; // e.g., "gp" for Grass/Poison

public:
    int movelist[4];
    int hp;
    string Name;

    // Grant Battle access to private stats for damage calculation and modification
    friend class Battle; 

    void setPkmn(int choice)
    {
        switch (choice)
        {
        case 1:
            Name = "Venusaur";
            og_hp = hp = 80;
            atk = 82;
            def = 83;
            spd = 80;
            sp_atk = 100;
            sp_def = 100;
            type = "gp"; // Grass/Poison
            movelist[0] = 1; movelist[1] = 2; movelist[2] = 3; movelist[3] = 4;
            break;
        case 2:
            Name = "Charizard";
            og_hp = hp = 78;
            atk = 84;
            def = 78;
            spd = 100;
            sp_atk = 109;
            sp_def = 85;
            type = "fa"; // Fire/Flying
            movelist[0] = 5; movelist[1] = 6; movelist[2] = 7; movelist[3] = 8;
            break;
        case 3:
            Name = "Blastoise";
            og_hp = hp = 79;
            atk = 83;
            def = 100;
            spd = 78;
            sp_atk = 85;
            sp_def = 105;
            type = "w"; // Water
            movelist[0] = 9; movelist[1] = 10; movelist[2] = 11; movelist[3] = 12;
            break;
        case 4:
            Name = "Tapu Koko";
            og_hp = hp = 70; // Original HP is 70, not 83
            atk = 115;       // Original Atk is 115
            def = 85;        // Original Def is 85
            spd = 130;       // Original Spd is 130
            sp_atk = 95;
            sp_def = 75;
            type = "eq"; // Electric/Fairy
            movelist[0] = 13; movelist[1] = 14; movelist[2] = 15; movelist[3] = 8;
            break;
        case 5:
            Name = "Gengar";
            og_hp = hp = 60;
            atk = 65;
            def = 60;
            spd = 110;
            sp_atk = 130;
            sp_def = 75;
            type = "bp"; // Ghost/Poison
            movelist[0] = 16; movelist[1] = 17; movelist[2] = 18; movelist[3] = 19;
            break;
        case 6:
            Name = "Golem";
            og_hp = hp = 80;
            atk = 120;
            def = 130;
            spd = 45;
            sp_atk = 55;
            sp_def = 65;
            type = "rz"; // Rock/Ground
            movelist[0] = 20; movelist[1] = 21; movelist[2] = 22; movelist[3] = 23;
            break;
        }
    }

    void healthBar()
    {
        cout << "[";
        int healthBar;
        if (this->hp == this->og_hp)
        {
            healthBar = 10;
        }
        else if (this->hp <= 0)
            healthBar = 0;
        else
            // Use floating-point division to avoid truncation errors
            healthBar = static_cast<int>((static_cast<double>(this->hp) / this->og_hp) * 10.0) + 1;
        
        // Ensure healthBar doesn't exceed 10
        if(healthBar > 10) healthBar = 10;


        for (int i = 0; i < healthBar; i++)
        {
            cout << "#";
        }
        for (int i = 0; i < 10 - healthBar; i++)
        {
            cout << " ";
        }
        cout << "]";
    }

    void MoveChoice(int& choice)
    {
        cout << "\nWhat move would you like to use?:\n";
        for (int i = 0; i < 4; i++)
        {
            cout << i + 1 << ")" << moveOut(movelist[i]) << endl;
        }
        cout << ">>>: ";
        
        // Replaced 'goto' with a modern 'while' loop for input validation
        while (true)
        {
            if (cin >> choice && choice > 0 && choice < 5)
            {
                break; // Valid input, exit loop
            }
            else
            {
                cout << "Invalid Choice! Try Again (1-4): ";
                cin.clear(); // Clear the error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            }
        }
    }

    string moveOut(int moveCode)
    {
        switch (moveCode)
        {
        case 1: return "Giga Drain";
        case 2: return "Body Slam";
        case 3: return "Energy Ball";
        case 4: return "Leaf Storm";
        case 5: return "Flamethrower";
        case 6: return "Dragon Claw";
        case 7: return "Fire Punch";
        case 8: return "Aerial Ace";
        case 9: return "Crunch";
        case 10: return "Hydro Pump";
        case 11: return "Aqua Jet";
        case 12: return "Aqua Tail";
        case 13: return "Thunderbolt";
        case 14: return "Thunder";
        case 15: return "Brave Bird";
        case 16: return "Psychic";
        case 17: return "Shadow Claw";
        case 18: return "Shadow Ball";
        case 19: return "Ice Punch";
        case 20: return "Earthquake";
        case 21: return "Stone Edge";
        case 22: return "Brick Break";
        case 23: return "Rock Blast";
        }
        return "Unknown Move"; // Return something clear if moveCode is invalid
    }
};

// --- Battle Class ---
// Renamed 'moveset' to 'Battle' as it manages the entire battle logic.
class Battle
{
    char moveType;
    double multiplier; // Use double for multipliers
    int accuracy;
    int crit;
    int damage;
    Pkmn* poke[2]; // poke[0] is player, poke[1] is enemy

public:
    Battle(Pkmn* pk1, Pkmn* pk2) //Parametrized Constructor
    {
        poke[0] = pk1;
        poke[1] = pk2;
    }

    // Refactored the massive 'setMultiplier' into a cleaner switch statement
    // This is much easier to read and maintain.
    void setMultiplier(char move, const Pkmn& defender)
    {
        multiplier = 1.0;
        string defenderType = defender.type;

        // Loop through the defender's types (handles dual types)
        for (char dType : defenderType)
        {
            switch (move)
            {
            case 'n': // Normal
                if (dType == 'b') multiplier *= 0;
                if (dType == 'r' || dType == 's') multiplier *= 0.5;
                break;
            case 'f': // Fire
                if (dType == 'f' || dType == 'w' || dType == 'r' || dType == 'd') multiplier *= 0.5;
                if (dType == 'g' || dType == 'k' || dType == 'i' || dType == 's') multiplier *= 2.0;
                break;
            case 'w': // Water
                if (dType == 'w' || dType == 'g' || dType == 'd') multiplier *= 0.5;
                if (dType == 'f' || dType == 'z' || dType == 'r') multiplier *= 2.0;
                break;
            case 'e': // Electric
                if (dType == 'e' || dType == 'g' || dType == 'd') multiplier *= 0.5;
                if (dType == 'w' || dType == 'a') multiplier *= 2.0;
                if (dType == 'z') multiplier *= 0;
                break;
            case 'g': // Grass
                if (dType == 'f' || dType == 'g' || dType == 'p' || dType == 'a' || dType == 'k' || dType == 'd' || dType == 's') multiplier *= 0.5;
                if (dType == 'w' || dType == 'z' || dType == 'r') multiplier *= 2.0;
                break;
            case 'i': // Ice
                if (dType == 'f' || dType == 'w' || dType == 'i' || dType == 's') multiplier *= 0.5;
                if (dType == 'g' || dType == 'z' || dType == 'a' || dType == 'd') multiplier *= 2.0;
                break;
            case 'l': // Fighting
                if (dType == 'p' || dType == 'a' || dType == 'm' || dType == 'k' || dType == 'q') multiplier *= 0.5;
                if (dType == 'n' || dType == 'i' || dType == 'z' || dType == 'x' || dType == 's') multiplier *= 2.0;
                if (dType == 'b') multiplier *= 0;
                break;
            case 'p': // Poison
                if (dType == 'p' || dType == 'z' || dType == 'r' || dType == 'b') multiplier *= 0.5;
                if (dType == 'g' || dType == 'q') multiplier *= 2.0;
                if (dType == 's') multiplier *= 0;
                break;
            case 'z': // Ground
                if (dType == 'g' || dType == 'k') multiplier *= 0.5;
                if (dType == 'f' || dType == 'e' || dType == 'p' || dType == 'r' || dType == 's') multiplier *= 2.0;
                // Note: Electric immunity (e) is handled by 'e' case, Flying (a) is immune
                break;
            case 'a': // Flying
                if (dType == 'e' || dType == 'r' || dType == 's') multiplier *= 0.5;
                if (dType == 'g' || dType == 'l' || dType == 'k') multiplier *= 2.0;
                break;
            case 'm': // Psychic
                if (dType == 'm' || dType == 's') multiplier *= 0.5;
                if (dType == 'l' || dType == 'p') multiplier *= 2.0;
                if (dType == 'x') multiplier *= 0;
                break;
            case 'k': // Bug
                if (dType == 'f' || dType == 'l' || dType == 'p' || dType == 'a' || dType == 'b' || dType == 's' || dType == 'q') multiplier *= 0.5;
                if (dType == 'g' || dType == 'm' || dType == 'x') multiplier *= 2.0;
                break;
            case 'r': // Rock
                if (dType == 'l' || dType == 'z' || dType == 's') multiplier *= 0.5;
                if (dType == 'f' || dType == 'i' || dType == 'a' || dType == 'k') multiplier *= 2.0;
                break;
            case 'b': // Ghost
                if (dType == 'x') multiplier *= 0.5;
                if (dType == 'm' || dType == 'b') multiplier *= 2.0;
                if (dType == 'n') multiplier *= 0;
                break;
            case 'd': // Dragon
                if (dType == 's') multiplier *= 0.5;
                if (dType == 'd') multiplier *= 2.0;
                if (dType == 'q') multiplier *= 0;
                break;
            case 'x': // Dark
                if (dType == 'l' || dType == 'x' || dType == 'q') multiplier *= 0.5;
                if (dType == 'm' || dType == 'b') multiplier *= 2.0;
                break;
            case 's': // Steel
                if (dType == 'f' || dType == 'w' || dType == 'e' || dType == 's') multiplier *= 0.5;
                if (dType == 'i' || dType == 'r' || dType == 'q') multiplier *= 2.0;
                // Note: Poison immunity (p) is handled by 'p' case
                break;
            case 'q': // Fairy
                if (dType == 'f' || dType == 'p' || dType == 's') multiplier *= 0.5;
                if (dType == 'l' || dType == 'd' || dType == 'x') multiplier *= 2.0;
                break;
            }
        }
    }

    //critical hit
    void critHit()
    {
        // No need to call srand() here! It's called once in main.
        crit = rand() % 100 + 1;
        if (crit <= 6) // 6%
            crit = 2;
        else
            crit = 1;
    }

    void critHit(int) //higher chances
    {
        crit = rand() % 100 + 1;
        if (crit <= 10) //10%
            crit = 2;
        else
            crit = 1;
    }

    // --- Moves ---
    // Renamed 'Mera' to 'attacker' and 'Uska' to 'defender' for clarity
    
    //Giga Drain: 1
    void Giga_Drain(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'g';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 75 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 1);

        attacker.hp += damage / 2; //recovers
        if (attacker.hp > attacker.og_hp)
            attacker.hp = attacker.og_hp;
        cout << attacker.Name << " Recovers!\n";
        pause();
        clearScreen();
        NameAndHealth();
    }

    //Body Slam: 2
    void Body_Slam(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'n';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 85 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 2);
    }

    //Energy Ball: 3
    void Energy_Ball(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'g';
        setMultiplier(moveType, defender);
        critHit();
        damage = ((((2 * 20 * crit) / 5) + 2) * 90 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 3);
    }

    //Leaf Storm: 4
    void Leaf_Storm(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'g';
        setMultiplier(moveType, defender);
        critHit();

        //accuracy: 90%
        accuracy = rand() % 10 + 1;
        if (accuracy == 1)
        {
            cout << attacker.Name << " Used " << attacker.moveOut(4) << "\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            cout << attacker.Name << "'s Attack Missed!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            return;
        }

        damage = ((((2 * 20 * crit) / 5) + 2) * 130 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 4);
        if (defender.hp <= 0)
            return;
        
        // --- BUG FIX ---
        // Leaf Storm lowers the *USER'S* (attacker's) Sp. Atk, not the defender's.
        attacker.sp_atk -= 2; // Accessing private member thanks to 'friend class'
        cout << attacker.Name << "'s Special Attack Decreases!\n" << flush;
        pause();
    }

    //Flamethrower: 5
    void Flamethrower(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'f';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 90 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 5);
    }

    //Dragon Claw: 6
    void Dragon_Claw(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'd';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 80 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 6);
    }

    //Fire Punch: 7
    void Fire_Punch(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'f';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 75 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 7);
    }

    //Aerial Ace: 8
    void Aerial_Ace(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'a';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 60 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 8);
    }

    //Crunch: 9
    void Crunch(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'x';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 80 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 9);
    }

    //Hydro Pump: 10
    void Hydro_Pump(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'w';
        setMultiplier(moveType, defender);
        critHit();

        //accuracy: 80%
        accuracy = rand() % 10 + 1;
        if (accuracy <= 2)
        {
            cout << attacker.Name << " Used " << attacker.moveOut(10) << "\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            cout << attacker.Name << "'s Attack Missed!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            return;
        }

        damage = ((((2 * 20 * crit) / 5) + 2) * 110 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 10);
    }

    //Aqua Jet: 11
    void Aqua_Jet(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'w';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 40 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 11);
    }

    //Aqua Tail: 12
    void Aqua_Tail(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'w';
        setMultiplier(moveType, defender);
        critHit();

        //accuracy: 90%
        accuracy = rand() % 10 + 1;
        if (accuracy <= 1)
        {
            cout << attacker.Name << " Used " << attacker.moveOut(12) << "\n";
            pause();
            clearScreen();
            NameAndHealth();
            cout << attacker.Name << "'s Attack Missed!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            return;
        }

        damage = ((((2 * 20 * crit) / 5) + 2) * 90 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 12);
    }

    //Thunderbolt: 13
    void Thunderbolt(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'e';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 90 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 13);
    }

    //Thunder: 14
    void Thunder(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'e';
        setMultiplier(moveType, defender);
        critHit();

        //accuracy: 70%
        accuracy = rand() % 10 + 1;
        if (accuracy <= 3)
        {
            cout << attacker.Name << " Used " << attacker.moveOut(14) << "\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            cout << attacker.Name << "'s Attack Missed!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            return;
        }

        damage = ((((2 * 20 * crit) / 5) + 2) * 110 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 14);
    }

    //Brave Bird: 15
    void Brave_Bird(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'a'; // Type is Flying, not Fire ('f')
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 120 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 15);
        if (defender.hp > 0) // Only take recoil if the opponent isn't fainted
        {
             attacker.hp -= damage / 3; //recoil
            cout << attacker.Name << " Suffers From Recoil!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
        }
    }

    //Psychic: 16
    void Psychic(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'm';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 90 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 16);
    }

    //Shadow Claw: 17
    void Shadow_Claw(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'b';
        setMultiplier(moveType, defender);
        critHit(5);

        damage = ((((2 * 20 * crit) / 5) + 2) * 70 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 17);
    }

    //Shadow Ball: 18
    void Shadow_Ball(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'b';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 80 * (attacker.sp_atk / defender.sp_def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 18);
    }

    //Ice Punch: 19
    void Ice_Punch(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'i';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 75 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 19);
    }

    //Earthquake: 20
    void Earthquake(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'z';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 100 * (attacker.atk / defender.def)) / 50 * multiplier;
        // Flying type immunity
        if (defender.type.find('a') != string::npos)
        {
            multiplier = 0;
            damage = 0;
        }
        defender.hp -= damage;
        afterMove(attacker, defender, 20);
    }

    //Stone Edge: 21
    void Stone_Edge(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'r';
        setMultiplier(moveType, defender);
        critHit(5);

        //accuracy: 80%
        accuracy = rand() % 10 + 1;
        if (accuracy <= 2)
        {
            cout << attacker.Name << " Used " << attacker.moveOut(21) << "\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            cout << attacker.Name << "'s Attack Missed!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
            return;
        }

        damage = ((((2 * 20 * crit) / 5) + 2) * 100 * (attacker.atk / defender.def)) / 50 * multiplier; // Power is 100, uses Atk/Def
        defender.hp -= damage;
        afterMove(attacker, defender, 21);
    }

    //Brick Break: 22
    void Brick_Break(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'l';
        setMultiplier(moveType, defender);
        critHit();

        damage = ((((2 * 20 * crit) / 5) + 2) * 75 * (attacker.atk / defender.def)) / 50 * multiplier;
        defender.hp -= damage;
        afterMove(attacker, defender, 22);
    }

    //Rock Blast: 23
    void Rock_Blast(Pkmn& attacker, Pkmn& defender)
    {
        moveType = 'r';
        setMultiplier(moveType, defender);

        int times = rand() % 4 + 2; //attack hits 2-5 times
        cout << attacker.Name << " is about to use Rock Blast!\n";
        cout << attacker.Name << "'s Attack hits " << times << " times!\n" << flush;
        pause();
        clearScreen();
        NameAndHealth();
        for(int i = 0; i < times; i++)
        {
            if (defender.hp <= 0)
                return;
            critHit();
            damage = ((((2 * 20 * crit) / 5) + 2) * 25 * (attacker.atk / defender.def)) / 50 * multiplier; // Power is 25
            defender.hp -= damage;
            // Only call afterMove on the *last* hit to avoid clutter
            if (i == times - 1)
            {
                afterMove(attacker, defender, 23);
            }
            else // Show hits in-between
            {
                cout << "Hit " << (i + 1) << "!\n" << flush;
                pause();
                clearScreen();
                NameAndHealth();
            }
        }
    }

    //Move Order and Execution
    void MoveOrder(Pkmn& player, Pkmn& enemy, int playerMoveCode, int enemyMoveCode)
    {
        //Aqua Jet gets first priority
        bool playerFirst = player.spd > enemy.spd;
        if (playerMoveCode == 11 && enemyMoveCode != 11)
            playerFirst = true;
        else if (playerMoveCode != 11 && enemyMoveCode == 11)
            playerFirst = false;

        if (playerFirst)
        {
            MoveExecution(player, enemy, playerMoveCode);
            if (enemy.hp <= 0) return;
            MoveExecution(enemy, player, enemyMoveCode);
        }
        else
        {
            MoveExecution(enemy, player, enemyMoveCode);
            if (player.hp <= 0) return;
            MoveExecution(player, enemy, playerMoveCode);
        }
    }

    void MoveExecution(Pkmn& attacker, Pkmn& defender, int moveCode)
    {
        switch (moveCode)
        {
        case 1: Giga_Drain(attacker, defender); break;
        case 2: Body_Slam(attacker, defender); break;
        case 3: Energy_Ball(attacker, defender); break;
        case 4: Leaf_Storm(attacker, defender); break;
        case 5: Flamethrower(attacker, defender); break;
        case 6: Dragon_Claw(attacker, defender); break;
        case 7: Fire_Punch(attacker, defender); break;
        case 8: Aerial_Ace(attacker, defender); break;
        case 9: Crunch(attacker, defender); break;
        case 10: Hydro_Pump(attacker, defender); break;
        case 11: Aqua_Jet(attacker, defender); break;
        case 12: Aqua_Tail(attacker, defender); break;
        case 13: Thunderbolt(attacker, defender); break;
        case 14: Thunder(attacker, defender); break;
        case 15: Brave_Bird(attacker, defender); break;
        case 16: Psychic(attacker, defender); break;
        case 17: Shadow_Claw(attacker, defender); break;
        case 18: Shadow_Ball(attacker, defender); break;
        case 19: Ice_Punch(attacker, defender); break;
        case 20: Earthquake(attacker, defender); break;
        case 21: Stone_Edge(attacker, defender); break;
        case 22: Brick_Break(attacker, defender); break;
        case 23: Rock_Blast(attacker, defender); break;
        }
    }

    //Display:
    void NameAndHealth()
    {
        cout << poke[0]->Name;
        int space = 60 - (poke[0]->Name.length() + poke[1]->Name.length());
        for(int i = 0; i < space; i++) cout << " ";
        cout << poke[1]->Name << endl;

        poke[0]->healthBar();
        space = 36; // This spacing seems fine
        for(int i = 0; i < space; i++) cout << " ";
        poke[1]->healthBar();
        cout << "\n\n";
    }

    void afterMove(Pkmn& attacker, Pkmn& defender, int code)
    {
        cout << attacker.Name << " Used " << attacker.moveOut(code) << "!\n" << flush;
        pause();
        //After Damage:
        clearScreen();
        NameAndHealth();
        
        // Don't show messages if the Pokemon fainted
        if (defender.hp <= 0) return;

        //Critical Hit:
        if (crit == 2)
        {
            cout << "It's a Critical Hit!\n" << flush;
            pause();
            clearScreen();
            NameAndHealth();
        }

        //Multiplier
        if (multiplier != 1.0)
        {
            if (multiplier >= 2.0)
                cout << "It's Super Effective!\n";
            else if (multiplier == 0)
                cout << "It does not have an Effect...\n";
            else // (multiplier is 0.5 or 0.25)
                cout << "It's Not Very Effective...\n";
            cout << flush;
            pause();
            clearScreen();
            NameAndHealth();
        }
    }
};

int HomeScreen()
{
    clearScreen();
    system("color F"); // system() calls are generally discouraged, but color is fun
    cout << R"(
                                  ,'\
    _.----.        ____         ,'  _\   ___    ___     ____
_,-'       `.     |    |  /`.   \,-'    |   \  /   |   |    \  |`.
\      __    \    '-.  | /   `.  ___    |    \/    |   '-.   \ |  |
 \.    \ \   |  __  |  |/    ,','_  `.  |          | __  |    \|  |
   \    \/   /,' _`.|      ,' / / / /   |          ,' _`.|     |  |
    \     ,-'/  /   \    ,'   | \/ / ,`.|         /  /   \  |     |
     \    \ |   \_/  |   `-.  \    `'  /|  |    ||   \_/  | |\    |
      \    \ \      /       `-.`.___,-' |  |\  /| \      /  | |   |
       \    \ `.__,'|  |`-._    `|      |__| \/ |  `.__,'|  | |   |
        \_.-'       |__|    `-._ |              '-.|     '-.| |   |
                                `'                            '-._|
    )" << endl;
    cout << "\n";
    cout << "PRESS 1 TO PLAY\n";
    cout << "PRESS 2 TO QUIT\n";
    cout << ("    >>>:");
    int choice;
    
    // Modern input validation
    while(true)
    {
        if (cin >> choice && (choice == 1 || choice == 2))
        {
            break;
        }
        else
        {
            cout << "Invalid Choice! (1 or 2): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
    
    if (choice == 1)
        return 1;
    else
        return 0;
}

void ColorChange(int choice)
{
    switch (choice)
    {
    case 1: system("color A"); break; // Green
    case 2: system("color 4"); break; // Red
    case 3: system("color 9"); break; // Blue
    case 4: system("color 6"); break; // Yellow/Gold
    case 5: system("color 5"); break; // Purple
    case 6: system("color 8"); break; // Gray
    }
}

int main()
{
    // --- CRITICAL FIX ---
    // Call srand() ONCE at the very beginning of the program.
    // Calling it inside loops or functions (like you did) resets the
    // random seed, making it not random at all.
    srand(static_cast<unsigned int>(time(0)));

    while (true)
    {
        if (!HomeScreen())
        {
            cout << "YOU HAVE CHOSEN TO QUIT!\n";
            cout << "         BYE!";
            return 0;
        }

        Pkmn playerPokemon, enemyPokemon;
        Battle battle(&playerPokemon, &enemyPokemon);
        
        //player's choice
        int choice1;
        // Replaced 'goto checkpt1' with a modern do-while loop
        do
        {
            cout << "\nSelect a Pokemon:\n";
            cout << "1)Venusaur\n";
            cout << "2)Charizard\n";
            cout << "3)Blastoise\n";
            cout << "4)Tapu Koko\n";
            cout << "5)Gengar\n";
            cout << "6)Golem\n";
            cout << ">>>: ";
            if (cin >> choice1 && choice1 > 0 && choice1 < 7)
            {
                break; // Valid input
            }
            else
            {
                cout << "Invalid Choice! Try Again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        } while (true);
        
        ColorChange(choice1);
        playerPokemon.setPkmn(choice1);

        //computer's choice:
        int choice2;
        do
        {
            choice2 = rand() % 6 + 1;
        } while (choice2 == choice1); //Checks if Player And Computer Choice is Same

        enemyPokemon.setPkmn(choice2);
        pause();
        clearScreen();
        cout << "YOU CHOSE: " << playerPokemon.Name << "\n" << flush;
        pause();
        clearScreen();
        cout << "TEAM ROCKET CHOSE: " << enemyPokemon.Name << "\n" << flush;
        pause();
        clearScreen();

        while (playerPokemon.hp > 0 && enemyPokemon.hp > 0)
        {
            clearScreen();
            battle.NameAndHealth();
            
            //Players Move Choice:
            playerPokemon.MoveChoice(choice1);
            clearScreen();
            battle.NameAndHealth();
            
            //Computer's Move Choice
            choice2 = rand() % 4 + 1;
            
            battle.MoveOrder(playerPokemon, enemyPokemon, playerPokemon.movelist[choice1 - 1], enemyPokemon.movelist[choice2 - 1]);
        }
        
        // Game Over
        clearScreen();
        if (playerPokemon.hp <= 0)
        {
            cout << playerPokemon.Name << " has Fainted!\n" << flush;
            pause();
            cout << "YOU LOST!\n" << flush;
            pause();
            cout << "Now you have to pay for child support!\n" << flush;
            pause();
        }
        else
        {
            cout << enemyPokemon.Name << " has Fainted!\n" << flush;
            pause();
            cout << "TEAM ROCKET LOST!\n" << flush;
            pause();
            cout << "You have successfully completed Tax Evasion!\n" << flush;
            pause();
        }
    }
}