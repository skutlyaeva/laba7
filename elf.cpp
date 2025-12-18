#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"

Elf::Elf(int x, int y, const std::string &name)
    : NPC(ElfType, x, y, name) {}

Elf::Elf(std::istream &is) : NPC(ElfType, is) {}

void Elf::print() { std::cout << *this; }

void Elf::save(std::ostream &os) {
  os << ElfType << std::endl;
  NPC::save(os);
}

bool Elf::accept(std::shared_ptr<NPC> attacker) {
  std::shared_ptr<Visitor> visitor =
      std::dynamic_pointer_cast<Visitor>(attacker);
  if (visitor)
    return visitor->visit(*this);
  return false;
}

// Эльф не может атаковать дракона
bool Elf::visit(Dragon &other) {
  fight_notify(other.shared_from_this(), false);
  return false;
}

// Эльф не может атаковать эльфа
bool Elf::visit(Elf &other) {
  fight_notify(other.shared_from_this(), false);
  return false;
}

// Эльф атакует друида
bool Elf::visit(Druid &other) {
  fight_notify(other.shared_from_this(), true);
  return true;
}

std::ostream &operator<<(std::ostream &os, Elf &elf) {
  os << "elf: " << *static_cast<NPC *>(&elf) << std::endl;
  return os;
}