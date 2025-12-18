#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"

Dragon::Dragon(int x, int y, const std::string& name) 
    : NPC(DragonType, x, y, name) {}

Dragon::Dragon(std::istream& is) 
    : NPC(DragonType, is) {}

void Dragon::print()
{
    std::cout << *this;
}

void Dragon::save(std::ostream& os)
{
    os << DragonType << std::endl;
    NPC::save(os);
}

bool Dragon::accept(std::shared_ptr<NPC> attacker)
{
    std::shared_ptr<Visitor> visitor = std::dynamic_pointer_cast<Visitor>(attacker);
    if (visitor)
        return visitor->visit(*this);
    return false;
}

// Дракон атакует эльфа
bool Dragon::visit(Elf& other)
{
    fight_notify(other.shared_from_this(), true);
    return true;
}

// Дракон не может атаковать дракона
bool Dragon::visit(Dragon& other)
{
    fight_notify(other.shared_from_this(), false);
    return false;
}

// Дракон не может атаковать друида
bool Dragon::visit(Druid& other)
{
    fight_notify(other.shared_from_this(), false);
    return false;
}

std::ostream& operator<<(std::ostream& os, Dragon& dragon)
{
    os << "dragon: " << *static_cast<NPC*>(&dragon) << std::endl;
    return os;
}