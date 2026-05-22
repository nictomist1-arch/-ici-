#include <iostream>
#include <string>
#include <cmath>
using namespace std;

// Передача параметров функций
// Передача значению

void TakeDamage(int& hp, int damage)
{
    hp = hp - damage;
}

//Pдесь hp копируется
// Если вызвать

//int playerHp = 100;
//TakeDamage(playerHp, 30);

// То playerHp останется 100

// Передача по ссылке
/*void TakeDamage(int& hp, int damage)
{
    hp = hp - damage;
}*/
// int& hp означает:
// hp - это ссылка на оригинальную переменную

struct  CharacterStats
{
    string name;
    int hp;
    int maxHp;
    int damage;
};

// Передача по const-ссылке
// Подходит когда обьекты передаются большими но функция не должна их менять

void PrintPlayer(const CharacterStats& stats)
{
    cout << stats.name << endl;
    cout << stats.hp << " / " << stats.maxHp << endl;
    cout << stats.damage << endl;
}

// const - запрещает менять обьект
// & - позволяет не копировать обьект
void Heal(int* hp, int amount);
// Функция принимает адрес переменной hp

void HealByPointer(int* hp, int amount, int maxHp)
{
    if (hp == nullptr)
    {
        return;
    }
    
    *hp = *hp + amount; // Разыменование указателя (меняем оригинальное значение)
    
    if (*hp > maxHp)
    {
        *hp = maxHp;
    }
    
    
}

int CalculateDamage(int baseDamage, float multiplier, int armor)
{
    float damage = baseDamage * multiplier;
    float afterArmor = damage - armor;

    if (afterArmor < 0)
    {
        afterArmor = 0;
    }

    return static_cast<int>(round(afterArmor));
}

int main()
{
    CharacterStats oleg{"Oleg", 80, 100, 20};
    PrintPlayer(oleg);
    
    int playerHP = 50;
    int maxHP = 100;
    HealByPointer(&playerHP, 50,  maxHP);
    
    cout << "Player hp:" << playerHP << endl;

    int baseDamage = 50;
    float critMultiplier = 2.0f;
    int enemyArmor = 30;

    int finalDamage = CalculateDamage(baseDamage, critMultiplier, enemyArmor);
    cout << "Final damage: " << finalDamage << endl;

    return 0;
}