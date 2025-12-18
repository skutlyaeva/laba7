#pragma once
#include "npc.hpp"

class Druid : public NPC, public Visitor
{
public:
    Druid(int x, int y, const std::string& name);
    Druid(std::istream& is);

    void print() override;
    void save(std::ostream& os) override;
    bool accept(std::shared_ptr<NPC> attacker) override;

    bool visit(Dragon& other) override;
    bool visit(Elf& other) override;
    bool visit(Druid& other) override;
    
    int get_move_distance() const override { return 10; }
    int get_kill_distance() const override { return 10; }

    friend std::ostream& operator<<(std::ostream& os, Druid& druid);
};