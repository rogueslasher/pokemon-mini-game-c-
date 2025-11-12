#include<iostream>
#include<stdlib.h>
#include<cstdlib>
#include<ctime>

using namespace std;

class Pkmn
{
    int og_hp;
    double atk;
    double def;
    double spd;
    double sp_atk;
    double sp_def;
    string type;


public:
    int movelist[4];
    int hp;
    string Name;

    void setPkmn(int choice)
    {
                switch(choice)
                {
                case 1:
                    Name= "Venusaur";
                    og_hp = hp = 80;
                    atk = 82;
                    def = 83;
                    spd = 80;
                    sp_atk = 100;
                    sp_def = 100;
                    type = "gp";

                    //initializing Movelist:
                    movelist[0] = 1;
                    movelist[1] = 2;
                    movelist[2] = 3;
                    movelist[3] = 4;

                    break;

                case 2:
                    Name= "Charizard";
                    og_hp = hp = 78;
                    atk = 84;
                    def = 78;
                    spd = 100;
                    sp_atk = 109;
                    sp_def = 85;
                    type = "fa";

                    //initializing Movelist:
                    movelist[0] = 5;
                    movelist[1] = 6;
                    movelist[2] = 7;
                    movelist[3] = 8;

                    break;

                case 3:
                    Name= "Blastoise";
                    og_hp = hp = 79;
                    atk = 83;
                    def = 100;
                    spd = 78;
                    sp_atk = 85;
                    sp_def = 105;
                    type = "w";

                    //initializing Movelist:
                    movelist[0] = 9;
                    movelist[1] = 10;
                    movelist[2] = 11;
                    movelist[3] = 12;

                    break;

                case 4:
                    Name= "Tapu Koko";
                    og_hp = hp = 83;
                    atk = 80;
                    def = 75;
                    spd = 91;
                    sp_atk = 95;
                    sp_def = 75;
                    type = "eq";

                    //initializing Movelist:
                    movelist[0] = 13;
                    movelist[1] = 14;
                    movelist[2] = 15;
                    movelist[3] = 8;

                    break;

                case 5:
                    Name= "Gengar";
                    og_hp = hp = 60;
                    atk = 65;
                    def = 60;
                    spd = 110;
                    sp_atk = 130;
                    sp_def = 75;
                    type = "bp";

                    //initializing Movelist:
                    movelist[0] = 16;
                    movelist[1] = 17;
                    movelist[2] = 18;
                    movelist[3] = 19;

                    break;

                case 6:
                    Name= "Golem";
                    og_hp = hp = 80;
                    atk = 120;
                    def = 130;
                    spd = 45;
                    sp_atk = 55;
                    sp_def = 65;
                    type = "rz";

                    //initializing Movelist:
                    movelist[0] = 20;
                    movelist[1] = 21;
                    movelist[2] = 22;
                    movelist[3] = 23;

                    break;

                }
    }

    void healthBar()
    {
        cout<<"[";
        int healthBar;
        if(this->hp == this->og_hp)
        {
            healthBar = 10;
        }
        else if(this->hp<=0)
            healthBar = 0;
        else
            healthBar = ((this->hp*10)/(this->og_hp))+1;


        for(int i=0;i<healthBar;i++)
        {
            cout<<"#";
        }
        for(int i=0;i<10-healthBar;i++)
        {
            cout<<" ";
        }
        cout<<"]";
    }

    void MoveChoice(int& choice)
    {
        cout<<"\nWhat move would you like to use?:\n";
        for(int i=0;i<4;i++)
        {
            cout<<i+1<<")"<<moveOut(movelist[i])<<endl;
        }
        cout<<">>>: ";
        checkpt2:
        try
        {
            cin>>choice;
            if(!(choice<5 && choice>0))
                throw 5;
        }
        catch(int)
        {
            cout<<"Invalid Choice! Try Again!";
            goto checkpt2;
        }

    }

    string moveOut(int moveCode)
    {
        switch(moveCode)
        {
        case 1:
            return "Giga Drain";
        case 2:
            return "Body Slam";
        case 3:
            return "Energy Ball";
        case 4:
            return "Leaf Storm";
        case 5:
            return "Flamethrower";
        case 6:
            return "Dragon Claw";
        case 7:
            return "Fire Punch";
        case 8:
            return "Aerial Ace";
        case 9:
            return "Crunch";
        case 10:
            return "Hydro Pump";
        case 11:
            return "Aqua Jet";
        case 12:
            return "Aqua Tail";
        case 13:
            return "Thunderbolt";
        case 14:
            return "Thunder";
        case 15:
            return "Brave Bird";
        case 16:
            return "Psychic";
        case 17:
            return "Shadow Claw";
        case 18:
            return "Shadow Ball";
        case 19:
            return "Ice Punch";
        case 20:
            return "Earthquake";
        case 21:
            return "Stone Edge";
        case 22:
            return "Brick Break";
        case 23:
            return "Rock Blast";
        }
        return "";
    }

    friend class moveset;
};

class moveset
{
    char moveType;
    float multiplier;
    int accuracy;
    int crit;
    int damage;
    Pkmn* poke[2];

    public:
    moveset(Pkmn* pk1, Pkmn* pk2) //Parametrized Constructor
    {
        poke[0] = pk1;
        poke[1] = pk2;
    }

    //multiplier
    void setMultiplier(char move,Pkmn Uska)
    {
        multiplier = 1.0;

        for(int j=0;j<2;j++)
        {
                //normal type
                if(move=='n')
                {
                    if(Uska.type[j]=='b')
                        multiplier *= 0;

                    if(Uska.type[j]=='r')
                        multiplier /= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;
                }

                //fire type
                else if(move=='f')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='w')
                        multiplier /= 2;

                    if(Uska.type[j]=='r')
                        multiplier /= 2;

                    if(Uska.type[j]=='d')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier *= 2;

                    if(Uska.type[j]=='k')
                        multiplier *= 2;

                    if(Uska.type[j]=='i')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier *= 2;
                }

                //water type
                else if(move=='w')
                {
                    if(Uska.type[j]=='f')
                        multiplier *= 2;

                    if(Uska.type[j]=='w')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier *= 2;

                    if(Uska.type[j]=='r')
                        multiplier *= 2;

                    if(Uska.type[j]=='d')
                        multiplier /= 2;
                }

                //electric type
                else if(move=='e')
                {
                    if(Uska.type[j]=='w')
                        multiplier *= 2;

                    if(Uska.type[j]=='e')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier *= 0;

                    if(Uska.type[j]=='a')
                        multiplier *= 2;

                    if(Uska.type[j]=='d')
                        multiplier /= 2;
                }

                //grass type
                else if(move=='g')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='w')
                        multiplier *= 2;

                    if(Uska.type[j]=='g')
                        multiplier /= 2;

                    if(Uska.type[j]=='p')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier *= 2;

                    if(Uska.type[j]=='a')
                        multiplier /= 2;

                    if(Uska.type[j]=='k')
                        multiplier /= 2;

                    if(Uska.type[j]=='r')
                        multiplier *= 2;

                    if(Uska.type[j]=='d')
                        multiplier /= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;
                }

                //ice type
                else if(move=='i')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='w')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier *= 2;

                    if(Uska.type[j]=='i')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier *= 2;

                    if(Uska.type[j]=='a')
                        multiplier *= 2;

                    if(Uska.type[j]=='d')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;
                }

                //fighting type
                else if(move=='l')
                {
                    if(Uska.type[j]=='n')
                        multiplier *= 2;

                    if(Uska.type[j]=='i')
                        multiplier *= 2;

                    if(Uska.type[j]=='p')
                        multiplier /= 2;

                    if(Uska.type[j]=='a')
                        multiplier /= 2;

                    if(Uska.type[j]=='m')
                        multiplier /= 2;

                    if(Uska.type[j]=='k')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier *= 2;

                    if(Uska.type[j]=='b')
                        multiplier *= 0;

                    if(Uska.type[j]=='x')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier *= 2;

                    if(Uska.type[j]=='q')
                        multiplier /= 2;
                }

                //poison type
                else if(move=='p')
                {
                    if(Uska.type[j]=='g')
                        multiplier *= 2;

                    if(Uska.type[j]=='p')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier /= 2;

                    if(Uska.type[j]=='r')
                        multiplier /= 2;

                    if(Uska.type[j]=='b')
                        multiplier /= 2;

                    if(Uska.type[j]=='s')
                        multiplier *= 0;

                    if(Uska.type[j]=='q')
                        multiplier *= 2;
                }

                //ground type
                else if(move=='z')
                {
                    if(Uska.type[j]=='f')
                        multiplier *= 2;

                    if(Uska.type[j]=='e')
                        multiplier *= 2;

                    if(Uska.type[j]=='g')
                        multiplier /= 2;

                    if(Uska.type[j]=='p')
                        multiplier *= 2;

                    if(Uska.type[j]=='k')
                        multiplier /= 2;

                    if(Uska.type[j]=='r')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier *= 2;
                }

                //flying type
                else if(move=='a')
                {
                    if(Uska.type[j]=='e')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier *= 2;

                    if(Uska.type[j]=='l')
                        multiplier *= 2;

                    if(Uska.type[j]=='k')
                        multiplier *= 2;

                    if(Uska.type[j]=='k')
                        multiplier *= 2;

                    if(Uska.type[j]=='r')
                        multiplier /= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;
                }

                //psychic type
                else if(move=='m')
                {
                    if(Uska.type[j]=='l')
                        multiplier *= 2;

                    if(Uska.type[j]=='p')
                        multiplier *= 2;

                    if(Uska.type[j]=='m')
                        multiplier /= 2;

                    if(Uska.type[j]=='x')
                        multiplier *= 0;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;
                }

                //bug type
                else if(move=='k')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='g')
                        multiplier *= 2;

                    if(Uska.type[j]=='l')
                        multiplier /= 2;

                    if(Uska.type[j]=='p')
                        multiplier /= 2;

                    if(Uska.type[j]=='a')
                        multiplier /= 2;

                    if(Uska.type[j]=='m')
                        multiplier *= 2;

                    if(Uska.type[j]=='b')
                        multiplier /= 2;

                    if(Uska.type[j]=='x')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;

                    if(Uska.type[j]=='q')
                        multiplier /= 2;
                }

                //rock type
                else if(move=='r')
                {
                    if(Uska.type[j]=='f')
                        multiplier *= 2;

                    if(Uska.type[j]=='i')
                        multiplier *= 2;

                    if(Uska.type[j]=='l')
                        multiplier /= 2;

                    if(Uska.type[j]=='z')
                        multiplier /= 2;

                    if(Uska.type[j]=='a')
                        multiplier *= 2;

                    if(Uska.type[j]=='k')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;

                }

                //ghost type
                else if(move=='b')
                {
                    if(Uska.type[j]=='n')
                        multiplier *= 0;

                    if(Uska.type[j]=='m')
                        multiplier *= 2;

                    if(Uska.type[j]=='b')
                        multiplier *= 2;

                    if(Uska.type[j]=='x')
                        multiplier /= 2;

                }

                //dragon type
                else if(move=='d')
                {
                    if(Uska.type[j]=='d')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;

                    if(Uska.type[j]=='q')
                        multiplier *= 0;

                }

                //dark type
                else if(move=='x')
                {
                    if(Uska.type[j]=='l')
                        multiplier /= 2;

                    if(Uska.type[j]=='m')
                        multiplier *= 2;

                    if(Uska.type[j]=='b')
                        multiplier *= 2;

                    if(Uska.type[j]=='x')
                        multiplier /= 2;

                    if(Uska.type[j]=='q')
                        multiplier /= 2;
                }

                //steel type
                else if(move=='x')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='w')
                        multiplier /= 2;

                    if(Uska.type[j]=='e')
                        multiplier /= 2;

                    if(Uska.type[j]=='i')
                        multiplier *= 2;

                    if(Uska.type[j]=='r')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;

                    if(Uska.type[j]=='q')
                        multiplier *= 2;
                }

                //fairy type
                else if(move=='q')
                {
                    if(Uska.type[j]=='f')
                        multiplier /= 2;

                    if(Uska.type[j]=='l')
                        multiplier *= 2;

                    if(Uska.type[j]=='p')
                        multiplier /= 2;

                    if(Uska.type[j]=='d')
                        multiplier *= 2;

                    if(Uska.type[j]=='x')
                        multiplier *= 2;

                    if(Uska.type[j]=='s')
                        multiplier /= 2;

                }

        }
    }

    //critical hit
    void critHit()
    {
        srand(time(0));
        crit = rand()%100 + 1;
        if(crit<=6) //6%
            crit = 2;
        else
            crit = 1;
    }

    void critHit(int) //higher chances
    {
        srand(time(0));
        crit = rand()%100 + 1;
        if(crit<=10) //10%
            crit = 2;
        else
            crit = 1;
    }

    //Moves:
    //Giga Drain: 1
    void Giga_Drain(Pkmn& Mera, Pkmn& Uska)
    {
        //cout<<Mera.Name<<" used Giga Drain";
        moveType = 'g';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 75 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 1);


        Mera.hp += damage/2; //recovers
        if(Mera.hp>Mera.og_hp)
            Mera.hp = Mera.og_hp;
        cout<<Mera.Name<<" Recovers!\n";
        system("PAUSE");
        system("CLS");
        NameAndHealth();
    }

    //Body Slam: 2
    void Body_Slam(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'n';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 85 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 2);
    }

    //Energy Ball: 3
    void Energy_Ball(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'g';
        setMultiplier(moveType, Uska);
        critHit();
        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 90 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 3);
    }

    //Leaf Storm: 4
    void Leaf_Storm(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'g';
        setMultiplier(moveType, Uska);
        critHit();

        //accuracy: 90%
        srand(time(0));
        accuracy = rand()%10 + 1;
        if(accuracy == 1)
        {
            cout<<Mera.Name<<" Used "<<Mera.moveOut(4)<<"\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            cout<<Mera.Name<<"'s Attack Missed!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            return;
        }

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 130 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 4);
        if(Uska.hp<=0)
            return;
        //sp_atk: -2
        Uska.sp_atk -= 2;
        cout<<Uska.Name<<"'s Special Attack Decreases!\n"<<flush;
        system("PAUSE");
    }

    //Flamethrower: 5
    void Flamethrower(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'f';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 90 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 5);
    }

    //Dragon Claw: 6
    void Dragon_Claw(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'd';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 80 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 6);
    }

    //Fire Punch: 7
    void Fire_Punch(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'f';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 75 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 7);
    }

    //Aerial Ace: 8
    void Aerial_Ace(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'a';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 60 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 8);
    }

    //Crunch: 9
    void Crunch(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'x';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 80 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 9);
    }

    //Hydro Pump: 10
    void Hydro_Pump(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'w';
        setMultiplier(moveType, Uska);
        critHit();

        //accuracy: 80%
        srand(time(0));
        accuracy = rand()%10 + 1;
        if(accuracy <= 2)
        {
            cout<<Mera.Name<<" Used "<<Mera.moveOut(10)<<"\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            cout<<Mera.Name<<"'s Attack Missed!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            return;
        }

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 110 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 10);
    }

    //Aqua Jet: 11
    void Aqua_Jet(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'w';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 40 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 11);
    }

    //Aqua Tail: 12
    void Aqua_Tail(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'w';
        setMultiplier(moveType, Uska);
        critHit();

        //accuracy: 90%
        srand(time(0));
        accuracy = rand()%10 + 1;
        if(accuracy <= 1)
        {
            cout<<Mera.Name<<" Used "<<Mera.moveOut(12)<<"\n";
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            cout<<Mera.Name<<"'s Attack Missed!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            return;
        }

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 90 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 12);
    }

    //Thunderbolt: 13
    void Thunderbolt(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'e';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 90 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 13);
    }

    //Thunder: 14
    void Thunder(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'e';
        setMultiplier(moveType, Uska);
        critHit();

        //accuracy: 70%
        srand(time(0));
        accuracy = rand()%10 + 1;
        if(accuracy <= 3)
        {
            cout<<Mera.Name<<" Used "<<Mera.moveOut(14)<<"\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            cout<<Mera.Name<<"'s Attack Missed!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            return;
        }

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 110 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 14);
    }

    //Brave Bird: 15
    void Brave_Bird(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'f';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 120 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 15);
        Mera.hp -= damage/3; //recoil
        cout<<Mera.Name<<" Suffers From Recoil!\n"<<flush;
        system("PAUSE");
        system("CLS");
        NameAndHealth();
    }

    //Psychic: 16
    void Psychic(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'm';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 90 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 16);
    }

    //Shadow Claw: 17
    void Shadow_Claw(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'b';
        setMultiplier(moveType, Uska);
        critHit(5);

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 70 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 17);
    }

    //Shadow Ball: 18
    void Shadow_Ball(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'b';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 80 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 18);
    }

    //Ice Punch: 19
    void Ice_Punch(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'i';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 75 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 19);
    }

    //Earthquake: 20
    void Earthquake(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'z';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 100 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 20);
    }

    //Stone Edge: 21
    void Stone_Edge(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'r';
        setMultiplier(moveType, Uska);
        critHit(5);

        //accuracy: 80%
        srand(time(0));
        accuracy = rand()%10 + 1;
        if(accuracy <= 2)
        {
            cout<<Mera.Name<<" Used "<<Mera.moveOut(21)<<"\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            cout<<Mera.Name<<"'s Attack Missed!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
            return;
        }

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 110 * (Mera.sp_atk/Uska.sp_def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 21);
    }

    //Brick Break: 22
    void Brick_Break(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'l';
        setMultiplier(moveType, Uska);
        critHit();

        damage = ( ( ( ((2*20*crit)/5) + 2 ) * 75 * (Mera.atk/Uska.def) )/50 ) * multiplier;
        Uska.hp -= damage;
        afterMove(Mera, Uska, 22);
    }

    //Rock Blast: 23
    void Rock_Blast(Pkmn& Mera, Pkmn& Uska)
    {
        moveType = 'r';
        setMultiplier(moveType, Uska);

        srand(time(0));
        int times = rand()%4 + 2; //attack hits 2-5 times
        cout<<Mera.Name<<" is about to use Rock Blast!\n";
        cout<<Mera.Name<<"'s Attack hits "<<times<<" times!\n"<<flush;
        system("PAUSE");
        system("CLS");
        NameAndHealth();
        while(times > 0)
        {
            if(Uska.hp <= 0)
                return;
            critHit();
            damage = ( ( ( ((2*20*crit)/5) + 2 ) * 20 * (Mera.atk/Uska.def) )/50 ) * multiplier;
            Uska.hp -= damage;
            afterMove(Mera, Uska, 23);
            times--;
        }

    }

    //Move Order and Execution
    void MoveOrder(Pkmn& Mera, Pkmn& Uska, int MeraCode, int UskaCode)
    {
        //Aqua Jet gets first priority
        if(MeraCode == 11)
        {
            MoveExecution(Mera,Uska,MeraCode);
            if(Uska.hp <= 0)
                return;
            MoveExecution(Uska,Mera,UskaCode);
            if(Mera.hp <= 0)
                return;
        }
        else if(UskaCode == 11)
        {
            MoveExecution(Uska,Mera,UskaCode);
            if(Mera.hp <= 0)
                return;
            MoveExecution(Mera,Uska,MeraCode);
            if(Uska.hp <= 0)
                return;
        }
        //Move Priority on the basis of speed
        else
        {
            if(Mera.spd>Uska.spd)
            {
                MoveExecution(Mera,Uska,MeraCode);
                if(Uska.hp <= 0)
                    return;
                MoveExecution(Uska,Mera,UskaCode);
                if(Mera.hp <= 0)
                    return;
            }
            else
            {
                MoveExecution(Uska,Mera,UskaCode);
                if(Mera.hp <= 0)
                    return;
                MoveExecution(Mera,Uska,MeraCode);
                if(Uska.hp <= 0)
                    return;
            }
        }
    }

    void MoveExecution(Pkmn& Mera, Pkmn& Uska, int moveCode)
    {
        switch(moveCode)
        {
        case 1:
            Giga_Drain(Mera, Uska);
            break;
        case 2:
            Body_Slam(Mera, Uska);
            break;
        case 3:
            Energy_Ball(Mera, Uska);
            break;
        case 4:
            Leaf_Storm(Mera, Uska);
            break;
        case 5:
            Flamethrower(Mera, Uska);
            break;
        case 6:
            Dragon_Claw(Mera, Uska);
            break;
        case 7:
            Fire_Punch(Mera, Uska);
            break;
        case 8:
            Aerial_Ace(Mera, Uska);
            break;
        case 9:
            Crunch(Mera, Uska);
            break;
        case 10:
            Hydro_Pump(Mera, Uska);
            break;
        case 11:
            Aqua_Jet(Mera, Uska);
            break;
        case 12:
            Aqua_Tail(Mera, Uska);
            break;
        case 13:
            Thunderbolt(Mera, Uska);
            break;
        case 14:
            Thunder(Mera, Uska);
            break;
        case 15:
            Brave_Bird(Mera, Uska);
            break;
        case 16:
            Psychic(Mera, Uska);
            break;
        case 17:
            Shadow_Claw(Mera, Uska);
            break;
        case 18:
            Shadow_Ball(Mera, Uska);
            break;
        case 19:
            Ice_Punch(Mera, Uska);
            break;
        case 20:
            Earthquake(Mera, Uska);
            break;
        case 21:
            Stone_Edge(Mera, Uska);
            break;
        case 22:
            Brick_Break(Mera, Uska);
            break;
        case 23:
            Rock_Blast(Mera, Uska);
            break;
        }
    }

    //Display:
    void NameAndHealth()
    {
        cout<<poke[0]->Name;
        int space = 60 - (poke[0]->Name.length() + poke[1]->Name.length() );
        while(space)
        {
            cout<<" ";
            space--;
        }
        cout<<poke[1]->Name<<endl;
       poke[0]->healthBar();
        space = 36;
        while(space)
        {
            cout<<" ";
            space--;
        }
        poke[1]->healthBar();
        cout<<"\n\n";
    }

    void afterMove(Pkmn& Mera, Pkmn& Uska, int code)
    {
        cout<<Mera.Name<<" Used "<<Mera.moveOut(code)<<"!\n"<<flush;
        system("PAUSE");
        //After Damage:
        system("CLS");
        NameAndHealth();

        //Critical Hit:
        if(crit==2)
        {
            cout<<"It's a Critical Hit!\n"<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
        }

        //Multiplier
        if(multiplier != 1.0)
        {
            if(multiplier==2.0 || multiplier == 4.0)
            cout<<"It's Super Effective!\n";
            else if(multiplier == 0.5 || multiplier == 0.25)
                cout<<"It's Not Very Effective...\n";
            else if(multiplier == 0)
                cout<<"It does not have an Effect...\n";
            cout<<flush;
            system("PAUSE");
            system("CLS");
            NameAndHealth();
        }

    }

};

int HomeScreen()
{
    system("CLS");
    system("color F");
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
    cout<<"\n";
    cout<<"PRESS 1 TO PLAY\n";
    cout<<"PRESS 2 TO QUIT\n";
    cout<<("    >>>:");
    int choice;
    try
    {
        cin>>choice;
        if(!(choice == 1 || choice == 2))
            throw choice;
    }
    catch(int)
    {
        cout<<"Invalid Choice!\n"<<flush;
        system("PAUSE");
        system("CLS");
        HomeScreen();
    }
    if(choice == 1)
        return 1;
    else
        return 0;
}

void ColorChange(int choice)
{
    switch(choice)
    {
    case 1:
        system("color A");
        break;
    case 2:
        system("color 4");
        break;
    case 3:
        system("color 9");
        break;
    case 4:
        system("color 6");
        break;
    case 5:
        system("color 5");
        break;
    case 6:
        system("color 8");
        break;
    }

}

int main()
{
    while(true)
    {
        if(!HomeScreen())
    {
        cout<<"YOU HAVE CHOSEN TO QUIT!\n";
        cout<<"         BYE!";
        return 0;
    }

    Pkmn niga1, niga2;
    moveset mobj(&niga1, &niga2);
    //player's choice
    int choice1;
    checkpt1:
    try
    {
        cout<<"\nSelect a Pokemon:\n";
        cout<<"1)Venusaur\n";
        cout<<"2)Charizard\n";
        cout<<"3)Blastoise\n";
        cout<<"4)Tapu Koko\n";
        cout<<"5)Gengar\n";
        cout<<"6)Golem\n";
        cout<<">>>: ";
        cin>>choice1;
        if(!(choice1<7 && choice1>0))
            throw 5;
    }
    catch(int)
    {
        cout<<"Invalid Choice!";
        goto checkpt1;
    }
    ColorChange(choice1);
    niga1.setPkmn(choice1);

    //computer's choice:
    int choice2;
    srand(time(0));
    do
    {
        choice2 = rand()%6+1;
    } while (choice2 == choice1); //Checks if Player And Computer Choice is Same

    niga2.setPkmn(choice2);
    cout<<flush;
    system("PAUSE");
    system("CLS");
    cout<<"YOU CHOSE: "<<niga1.Name<<"\n"<<flush;
    system("PAUSE");
    system("CLS");
    cout<<"TEAM ROCKET CHOSE: "<<niga2.Name<<"\n"<<flush;
    system("PAUSE");
    system("CLS");

    while(niga1.hp > 0 && niga2.hp > 0)
    {
        cout<<flush;
        system("CLS");
        mobj.NameAndHealth();
        //Players Move Choice:
        niga1.MoveChoice(choice1);
        cout<<flush;
        system("PAUSE");
        system("CLS");
        mobj.NameAndHealth();
        srand(time(0));
        choice2 = rand()%4+1;
        mobj.MoveOrder(niga1, niga2, niga1.movelist[choice1-1], niga2.movelist[choice2-1]);

    }
    if(niga1.hp<=0)
    {
        cout<<niga1.Name<<" has Fainted!\n"<<flush;
        system("PAUSE");
        cout<<"YOU LOST!\n"<<flush;
        system("PAUSE");
        cout<<"Now you have to pay for child support!\n"<<flush;
        system("PAUSE");
    }
    else
    {
        cout<<niga2.Name<<" has Fainted!\n"<<flush;
        system("PAUSE");
        cout<<"TEAM ROCKET LOST!\n"<<flush;
        system("PAUSE");
        cout<<"You have sucessfully completed Tax Evasion!\n"<<flush;
        system("PAUSE");
    }

    }

}
