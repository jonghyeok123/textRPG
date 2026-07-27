#include <iostream>
#include <string>
#include <vector>
#include<cstdlib>
using namespace std;



void printstatus(int stat[])
{
    cout << "HP : " << stat[0] << " " << " " << "MP : " << stat[1] << endl << "공격력 : " << stat[2] << " " << " " << "방어력 : " << stat[3] << endl;
}


struct item
{
    string name;
    int price;
    int count;


    item(string name, int price, int count)
    {
        this->name = name;
        this->price = price;
        this->count = count;
    }
    void printinfo() const
    {
        cout << "이름 : " << name << endl << "가격 : " << price << endl;
        if (count > 0)
        {

            cout << "수량 : " << count << endl;
        }
        else
        {
            cout << "수량 : 0" << endl;

        }
    }

};

struct ingredient
{
    string name;
    int count;
};
struct potionrecipe
{
    string name;
    vector<ingredient> ingredients;

};
vector<potionrecipe> potionrecipes;

void recipes()
{
    potionrecipe hp;
    hp.name = "HP 포션";
    hp.ingredients.push_back({ "허브",1 });
    hp.ingredients.push_back({ "맑은 물" , 1 });
    potionrecipes.push_back(hp);

    potionrecipe stamina;
    stamina.name = "스테미나 포션";
    stamina.ingredients.push_back({ "허브",1 });
    stamina.ingredients.push_back({ "베리",1 });
    potionrecipes.push_back(stamina);
}

void showallrecipes()
{
    for (const potionrecipe& recipe : potionrecipes)
    {
        cout << recipe.name << " : ";

        bool first = true;
        for (const ingredient& ing : recipe.ingredients)
        {
            if (!first) cout << " , ";
            cout << ing.name << " x" << ing.count;
            first = false;
        }
        cout << endl;
    }
}

void SearchByName(string name)
{
    bool found = false;
    for (const potionrecipe& recipe : potionrecipes)
    {
        if (recipe.name == name)
        {
            cout << recipe.name << " : ";
            for (const ingredient& i : recipe.ingredients)
            {
                cout << i.name << " x " << i.count;
            }
            found = true;
            cout << endl;
            break;
        }
    }
    if (!found)
    {
        cout << " 찾을 수 없습니다" << endl;
    }
}

void SearchByIngredient(string name)
{
    bool found = false;
    for (const potionrecipe& recipe : potionrecipes)
    {
        for (const ingredient& i : recipe.ingredients)
        {
            if (i.name == name)
            {
                cout << recipe.name << " : ";
                for (const ingredient& ing : recipe.ingredients)
                {
                    cout << ing.name << " x " << ing.count;
                }
                cout << endl;
                found = true;
                break;
            }
        }
    }
    if (!found)
    {
        cout << " 찾을 수 없습니다" << endl;
    }
}

void line()
{
    cout << "==================================" << endl;
}

void menu()
{
    line();
    cout << "1. HP UP   2. MP UP   3. 공격력 2배" << endl << "4. 방어력 2배   5. 현재 능력치   0. 게임 시작" << endl;
    line();
}
class Monster;


class Player
{
protected:
    string name;
    string job;
    int level;
    int hp;
    int mp;
    int power;
    int defence;

public:
    Player(string name, int stat[])
    {
        this->name = name;
        this->hp = stat[0];
        this->mp = stat[1];
        this->power = stat[2];
        this->defence = stat[3];
        this->level = 1;

    }

    int gethp()
    {
        return  hp;
    }
    int getmp()
    {
        return  mp;
    }
    int getpower()
    {
        return  power;
    }
    int getdefence()
    {
        return  defence;
    }
    void sethp(int newhp)
    {
        hp = newhp;
    }
    string getname()
    {
        return name;
    }


    void printplayerstatus()
    {
        line();
        cout << "닉네임 : " << name << " | " << "직업 : " << job << " | " << "Lv." << level <<
            endl << "HP : " << hp << " | " << "MP : " << mp << " | " << "공격력 : " << power << " | " << "방어력 : " << defence << endl;
        line();
    }


    virtual void attack(Monster* monster) = 0;

    virtual ~Player() { }

};



class
    Monster
{
protected:
    string name;
    int hp;
    int power;
    int defence;
    item dropitem;



public:
    Monster(string name, int hp, int power, int defence, item dropitem) : dropitem(dropitem)
    {
        this->name = name;
        this->hp = hp;
        this->power = power;
        this->defence = defence;
        this->dropitem = dropitem;


    }
    int gethp()
    {
        return  hp;
    }
    int getpower()
    {
        return  power;
    }
    int getdefence()
    {
        return  defence;
    }
    void sethp(int newhp)
    {
        hp = newhp;
    }
    string getname()
    {
        return name;
    }
    item getdropitem()
    {
        return dropitem;
    }
    int damage(Player* player)
    {
        if (power - player->getdefence() <= 0)
        {
            return 1;

        }
        else
        {
            return power - player->getdefence();
        }
    }
    virtual void attack(Player* player)
    {
        {
            player->sethp(player->gethp() - damage(player));
            cout << name << "이" << player->getname() << "에게" << damage(player) << "의 피해를 입혔습니다!" << endl;
        }
    }
};


class Slime : public Monster
{
public:
    Slime()
        : Monster("슬라임", 30, 20, 10, item("슬라임의 체액", 20, 1))
    {

    }


};


class Goblin : public Monster
{
public:
    Goblin()
        : Monster("고블린", 20, 10, 30, item("짐승 뼈 장신구", 30, 1))
    {

    }


};

class Warrior : public Player
{
public:
    Warrior(string name, int stat[]) : Player(name, stat)
    {
        hp += 30;
        job = "전사";
    }

    void printplayerstatus();

    void attack()
    {
        cout << "칼을 휘두릅니다." << endl;
    }

    int damage(Monster* monster)
    {
        if (power - monster->getdefence() <= 0)
        {
            return 1;

        }
        else
        {
            return power - monster->getdefence();
        }
    }
    virtual void attack(Monster* monster)
    {
        {
            monster->sethp(monster->gethp() - damage(monster));
            cout << name << "이" << monster->getname() << "에게" << damage(monster) << "의 피해를 입혔습니다!" << endl;
        }
    }

};
class Magician : public Player
{
public:
    Magician(string name, int stat[]) :Player(name, stat)
    {
        mp += 30;
        job = "마법사";
    }
    void printplayerstatus();
    void attack()
    {
        cout << " 화염구를 날립니다." << endl;
    }
    int damage(Monster* monster)
    {
        if (power - monster->getdefence() <= 0)
        {
            return 1;

        }
        else
        {
            return power - monster->getdefence();
        }
    }
    virtual void attack(Monster* monster)
    {
        {
            monster->sethp(monster->gethp() - damage(monster));
            cout << name << "이" << monster->getname() << "에게" << damage(monster) << "의 피해를 입혔습니다!" << endl;
        }
    }
};

class Thief : public Player
{
public:
    Thief(string name, int stat[]) :Player(name, stat)
    {
        power += 30;
        job = "도적";
    }
    void printplayerstats();
    void attack()
    {
        cout << "단검을 휘두릅니다." << endl;
    }
    int damage(Monster* monster)
    {
        if (power - monster->getdefence() <= 0)
        {
            return 1;

        }
        else
        {
            return power - monster->getdefence();
        }
    }
    virtual void attack(Monster* monster)
    {
        {
            monster->sethp(monster->gethp() - damage(monster));
            cout << name << "이" << monster->getname() << "에게" << damage(monster) << "의 피해를 입혔습니다!" << endl;
        }
    }
};
class Archer : public Player

{
public:
    Archer(string name, int stat[]) : Player(name, stat)
    {
        defence += 30;
        job = "궁수";
    }
    void printplayerstatus();
    void attack()
    {
        cout << "화살을 날립니다." << endl;
    }
    int damage(Monster* monster)
    {
        if (power - monster->getdefence() <= 0)
        {
            return 1;

        }
        else
        {
            return power - monster->getdefence();
        }
    }
    virtual void attack(Monster* monster)
    {
        {
            monster->sethp(monster->gethp() - damage(monster));
            cout << name << "이" << monster->getname() << "에게" << damage(monster) << "의 피해를 입혔습니다!" << endl;
        }
    }
};






vector<item> inventory;

int main()
{
    string name;
    const int SIZE = 4;
    int stat[SIZE] = { 0 }; //  stat[0] = HP, stat[1] = MP, stat[2] = ad, stat[3] = def

    bool isGameStart = false;
    int choice = 0;
    Player* player = nullptr;
    bool havejob = false;
    Monster* monster = nullptr;
    item hppotion("HP 회복 포션", 15, 5);
    item mppotion("MP 회복 포션", 15, 5);
    bool isgameover = false;
    potionrecipe hp;
    hp.name = "HP포션";
    hp.ingredients.push_back({ "허브",1 });
    hp.ingredients.push_back({ "맑은 물" , 1 });
    potionrecipe stamina;
    stamina.name = "스테미나 포션";
    stamina.ingredients.push_back({ "허브",1 });
    stamina.ingredients.push_back({ "베리",1 });
    srand(time(0));
    recipes();



    line();
    cout << "[ 던전 탈출 텍스트 RPG ]" << endl;
    line();
    system("pause");
    system("cls");

    cout << "용사의 이름을 입력하세요 : " << endl;
    getline(cin, name);
    while (true)
    {
        cout << "HP와 MP를 입력하세요 : " << endl;
        cin >> stat[0] >> stat[1];
        if (stat[0] > 50 && stat[1] > 50)
        {
            break;
        }
        cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
    }

    while (true)
    {
        cout << "공격력과 방어력을 입력하세요 : " << endl;
        cin >> stat[2] >> stat[3];
        if (stat[2] > 50 && stat[3] > 50)
        {
            break;
        }
        cout << "공격력이나 방어력의 값이 너무 작습니다. 다시 입력해주세요." << endl;
    }


    system("cls");
    line();
    cout << name << "의 현재 능력치" << endl;
    line();
    printstatus(stat);
    line();

    system("pause");
    system("cls");

    inventory.push_back(hppotion);
    inventory.push_back(mppotion);

    cout << "* HP 포션 5개, MP포션 5개가 기본 지급되었습니다." << endl;


    menu();


    while (!isGameStart)
    {
        cout << "번호를 선택해주세요 : ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            if (hppotion.count > 0)
            {

                stat[0] += 20;
                hppotion.count -= 1;
                cout << "* HP가 20 증가했습니다.(HP 포션 차감 : 남은 포션 " << hppotion.count << "개)" << endl;
                break;
            }
            else
            {
                cout << "HP 포션이 부족합니다." << endl;
                break;
            }
        case 2:
            if (mppotion.count > 0)
            {

                stat[1] += 20;
                mppotion.count -= 1;
                cout << "* MP가 20 증가했습니다.(MP 포션 차감 : 남은 포션 " << mppotion.count << "개)" << endl;
                break;
            }
            else
            {
                cout << "MP 포션이 부족합니다." << endl;
                break;
            }
        case 3:
            stat[2] *= 2;
            cout << "* 공격력이 2배 증가했습니다. (현재 공격력 :" << stat[2] << ")" << endl;
            break;
        case 4:
            stat[3] *= 2;
            cout << "* 방어력이 2배 증가했습니다. (현재 방어력 :" << stat[3] << ")" << endl;
            break;
        case 5:
            printstatus(stat);
            break;
        case 0:
            cout << "게임을 시작합니다!" << endl;
            isGameStart = true;
            break;
        }




    }

    system("cls");

    cout << "< 전직 시스템 >" << endl << "1. 전사 2. 마법사 3. 도적 4. 궁수 " << endl << "선택 : ";



    while (!havejob)
    {
        cin >> choice;
        switch (choice)
        {
        case 1:
        {
            player = new Warrior(name, stat);
            cout << "* 전사로 전직하였습니다. (HP + 30)" << endl << "* 칼을 휘두른다!" << endl;
            havejob = true;
            break;
        }
        case 2:
        {
            player = new Magician(name, stat);
            cout << "* 마법사로 전직하였습니다. (MP + 30)" << endl << "* 파이어볼을 발사한다!" << endl;
            havejob = true;
            break;
        }
        case 3:
        {
            player = new Thief(name, stat);
            cout << "* 도적으로 전직하였습니다. (공격력 + 30)" << endl << "* 단검을 휘두른다!" << endl;
            havejob = true;
            break;
        }
        case 4:
        {
            player = new Archer(name, stat);
            cout << "* 궁수로 전직하였습니다. (방어력 + 30)" << endl << "* 화살을 발사한다!" << endl;
            havejob = true;
            break;
        }
        }
    }



    player->printplayerstatus();


    system("pause");
    system("cls");

    monster = new Slime();
    cout << " [ 전투 시작! ]" << name << " vs " << monster->getname() << endl;

    while (player->gethp() > 0 && monster->gethp() > 0)
    {
        cout << "---플레이어 턴---" << endl;
        player->attack(monster);
        cout << monster->getname() << " 현재 HP : " << monster->gethp() << endl;
    }
    inventory.push_back(monster->getdropitem());
    cout << "★ 전투 승리!" << endl << "-> " << monster->getdropitem().name << " 획득! " << endl << "-> 인벤토리에 저장되었습니다." << endl;



    while (!isgameover)
    {
        cout << "=== 메인 메뉴 ===" << endl << "1. 던전 입장" << endl << "2. 인벤토리 확인" << endl << "3. 포션 제작소" << endl << "0. 게임종료" << endl << "선택 : ";
        cin >> choice;


        switch (choice)
        {
        case 1:
        {
            delete monster;
            int randomnumber = rand() % 2 + 1;
            if (randomnumber == 1)
            {
                monster = new Slime();
            }
            else
            {
                monster = new Goblin();
            }

            system("cls");
            cout << " [ 전투 시작! ]" << name << " vs " << monster->getname() << endl;

            while (player->gethp() > 0 && monster->gethp() > 0)
            {
                cout << "---플레이어 턴---" << endl;
                player->attack(monster);
                cout << monster->getname() << " 현재 HP : " << monster->gethp() << endl;


            }
            bool itemFound = false;
            for (item& i : inventory)
            {
                if (i.name == monster->getdropitem().name)
                {
                    i.count++;
                    itemFound = true;
                    break;
                }
            }
            if (!itemFound)
            {
                inventory.push_back(monster->getdropitem());
            }
            cout << "★ 전투 승리!" << endl << "-> " << monster->getdropitem().name << " 획득! " << endl << "-> 인벤토리에 저장되었습니다." << endl;
            break;
        }
        case 2:
        {
            system("cls");
            int number = 1;
            cout << "[ 인벤토리 (" << inventory.size() << "/10) ])" << endl;
            for (const item& i : inventory)
            {


                cout << number << ". ";
                i.printinfo();
                number++;
            }
            break;
        }
        case 3:
        {

            int asd = 1;

            showallrecipes();
            while (asd == 1)
            {
                system("cls");
                cout << "==== 포션 제작소 ===" << endl << "1. 전체 레시피 보기" << endl << "2. 포션 이름으로 검색" << endl << "3. 재료로 검색" << endl << "0. 돌아가기" << endl << "선택 : ";
                cin >> choice;
                switch (choice)
                {
                case 1:
                {

                    showallrecipes();
                    int re;



                    cout << "0. 돌아가기" << endl << "입력 : ";
                    cin >> re;
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    break;


                }

                case 2:
                {
                    string searchname;
                    bool xit = false;
                    int choices;
                    system("cls");
                    cout << "포션 이름을 검색하세요 :";
                    cin.ignore();
                    getline(cin, searchname);
                    SearchByName(searchname);
                    while (!xit)
                    {


                        cout << "1. 다시 검색하기" << "  0. 나가기" << endl << "입력 :";
                        cin >> choices;
                        switch (choices)
                        {
                        case 1:
                        {
                            cout << "포션 이름을 검색하세요 :";
                            cin.ignore();
                            getline(cin, searchname);
                            SearchByName(searchname);
                            break;
                        }
                        case 0:
                        {
                            xit = true;
                            break;

                        }
                        }

                    }
                    break;

                }
                case 3:
                {

                    string searchname;
                    bool exit = false;
                    int choices;
                    system("cls");
                    cout << "재료 이름을 검색하세요 :";
                    cin.ignore();
                    getline(cin, searchname);
                    SearchByIngredient(searchname);
                    while (!exit)
                    {


                        cout << "1. 다시 검색하기" << "  0. 나가기" << endl << "입력 :";
                        cin >> choices;
                        switch (choices)
                        {
                        case 1:
                        {
                            cout << "재료 이름을 검색하세요 :";
                            cin.ignore();
                            getline(cin, searchname);
                            SearchByIngredient(searchname);
                            break;
                        }
                        case 0:
                        {
                            exit = true;
                            break;

                        }
                        }

                    }
                    break;


                }



                case 0:
                {
                    asd = 0;
                    break;
                }



                }

            }





            break;



        }
        case 0:
        {
            system("cls");
            cout << " 게임을 종료합니다. ";
            isgameover = true;
            break;
        }


        }



    }




    delete player;
    return 0;
}

