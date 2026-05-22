/// Типы данных
/// bool
/// float
/// int
/// string
/// char
/// long long
/// double
/// size_t
/// int32_t - точный 32 битный int
/// unit32_t - unsigned о есть беззнаковый (не отрицательный)
/// int64_t - точный 64 битный int
/// 
/// Отличие float от double
/// float - занимает 3 байта
/// double - 8 байта
/// занимает и выделяет больше памяти 
/// int: hp, кол-ва предметов, уровней, очков опыта, индексов
/// float: координат, скорости, дельта времени, ножителя урона пданой анимации
/// double: используем там же где и float но когда значение нужно точнее или для обработки не в real-time
/// Беззнаковые типы:
/// Кажется удобным то есть переменная не может быть отрицательной но:
/// unsigned int gold = 0;
/// gold = gold - 1;
/// Если unsigned тип уходит в минус то он перекручивается в огромное число 
/// int: 0 -> 2 147 483 647
/// Так же мы не можем класть int число в unit - даже если оно положительное
/// gold = max(0, gold - cost)
/// 
/// static_cost -> конвертация типа данных что u .toInt()
/// int damage = static_cast<int>(baseDamage * multiplier);
/// Явная смена данных
/// 
#include <iostream>
/// i -> in
/// o -> out
/// stream - поток
#include <limits>
/// Для просмотра границ типов данных
#include <cstdint>
/// Подключаем фисксированные типа данных (int32_t, int64_t)
#define NOMINMAX
#include <windows.h>
using namespace std;
#include <vector>
#include <cmath>

enum  class ItemType
{
    Weapon,
    Armor,
    Potion
};

struct Item
{
    string id;
    string name;
    ItemType type;
    int maxStack;
};

struct ItemStack
{
    Item item;
    int count;
};

struct Enemy
{
    string name;
    int hp;
    int armor;
};

string ItemTypeToText(ItemType type)
{
    switch(type)
    {
    case ItemType::Weapon: return  "Weapon";
    case ItemType::Armor: return  "Armor";
    case ItemType::Potion: return  "Potion";
    }
}

void PrintStack(const ItemStack& stack)
{
    cout << stack.item.name;
    cout << "x" << stack.count;
    cout << "[" << ItemTypeToText(stack.item.type) << "]"
    << endl;
}

int CalculateDamage(int baseDamage, float critMultiplier, int armor)
{
    float damage = baseDamage * critMultiplier;
    float afterArmor = damage - armor;

    if (afterArmor < 0)
    {
        afterArmor = 0;
    }

    return static_cast<int>(round(afterArmor));
}

void ApplyDamage(Enemy& enemy, int damage)
{
    enemy.hp = enemy.hp - damage;

    if (enemy.hp < 0)
    {
        enemy.hp = 0;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    setlocale(LC_ALL, ".UTF-8");
    Item potion{"porion_heal", "Healing potion", ItemType::Potion};
    Item sword{"sword", "Sword", ItemType::Weapon, 1};
    
    vector<ItemStack> inventory;
    
    inventory.push_back(ItemStack{potion, 6});
    inventory.push_back(ItemStack{sword, 1});
    
    cout << "inventory: "<< endl;
    for (const ItemStack& stack : inventory)
    {
        PrintStack(stack);
    }

    Enemy goblin{"Goblin", 100, 30};
    int baseDamage = 50;
    float critMultiplier = 2.0f;

    int damage = CalculateDamage(baseDamage, critMultiplier, goblin.armor);
    cout << "Damage: " << damage << endl;

    ApplyDamage(goblin, damage);
    cout << goblin.name << " hp: " << goblin.hp << endl;
    
    return 0;
}