#include "dragon.hpp"
#include "elf.hpp"
#include "druid.hpp"

Druid::Druid(int x, int y, const std::string &name)
    : NPC(DruidType, x, y, name) {}

Druid::Druid(std::istream &is) : NPC(DruidType, is) {}

void Druid::print() { std::cout << *this; }

void Druid::save(std::ostream &os) {
  os << DruidType << std::endl;
  NPC::save(os);
}

bool Druid::accept(std::shared_ptr<NPC> attacker) {
  std::shared_ptr<Visitor> visitor =
      std::dynamic_pointer_cast<Visitor>(attacker);
  if (visitor)
    return visitor->visit(*this);
  return false;
}

bool Druid::visit(Dragon &other) {
  fight_notify(other.shared_from_this(), true);
  return true;
}

bool Druid::visit(Elf &other) {
  fight_notify(other.shared_from_this(), false);
  return false;
}

bool Druid::visit(Druid &other) {
  fight_notify(other.shared_from_this(), false);
  return false;
}

std::ostream &operator<<(std::ostream &os, Druid &druid) {
  os << "druid: " << *static_cast<NPC *>(&druid) << std::endl;
  return os;
}