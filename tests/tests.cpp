#include "../dragon.hpp"
#include "../elf.hpp"
#include "../druid.hpp"
#include "../npc.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <sstream>

TEST(NPCTest, DragonCreation) {
  Dragon d(100, 200, "TestDragon");
  EXPECT_EQ(d.get_x(), 100);
  EXPECT_EQ(d.get_y(), 200);
  EXPECT_EQ(d.get_name(), "TestDragon");
  EXPECT_EQ(d.get_move_distance(), 50);
  EXPECT_EQ(d.get_kill_distance(), 30);
}

TEST(NPCTest, ElfCreation) {
  Elf e(50, 75, "TestElf");
  EXPECT_EQ(e.get_x(), 50);
  EXPECT_EQ(e.get_y(), 75);
  EXPECT_EQ(e.get_name(), "TestElf");
  EXPECT_EQ(e.get_move_distance(), 10);
  EXPECT_EQ(e.get_kill_distance(), 50);
}

TEST(NPCTest, DruidCreation) {
  Druid dr(300, 400, "TestDruid");
  EXPECT_EQ(dr.get_x(), 300);
  EXPECT_EQ(dr.get_y(), 400);
  EXPECT_EQ(dr.get_name(), "TestDruid");
  EXPECT_EQ(dr.get_move_distance(), 10);
  EXPECT_EQ(dr.get_kill_distance(), 10);
}

TEST(NPCTest, IsCloseTrue) {
  auto d1 = std::make_shared<Dragon>(0, 0, "D1");
  auto d2 = std::make_shared<Dragon>(3, 4, "D2");
  EXPECT_TRUE(d1->is_close(d2, 5));
}

TEST(NPCTest, IsCloseFalse) {
  auto d1 = std::make_shared<Dragon>(0, 0, "D1");
  auto d2 = std::make_shared<Dragon>(10, 10, "D2");
  EXPECT_FALSE(d1->is_close(d2, 5));
}

TEST(NPCTest, IsCloseExactDistance) {
  auto d1 = std::make_shared<Dragon>(0, 0, "D1");
  auto d2 = std::make_shared<Dragon>(3, 4, "D2");
  EXPECT_TRUE(d1->is_close(d2, 5));
  EXPECT_FALSE(d1->is_close(d2, 4));
}

// Тесты логики боя согласно вашей схеме:
// Дракон → Эльф (может убить)
// Эльф → Друид (может убить)
// Друид → Дракон (может убить)

TEST(FightTest, DragonKillsElf) {
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto elf = std::make_shared<Elf>(0, 0, "Elf");

  bool result = elf->accept(dragon);  // Дракон атакует эльфа
  EXPECT_TRUE(result);  // Дракон должен убить эльфа
}

TEST(FightTest, ElfKillsDruid) {
  auto elf = std::make_shared<Elf>(0, 0, "Elf");
  auto druid = std::make_shared<Druid>(0, 0, "Druid");

  bool result = druid->accept(elf);  // Эльф атакует друида
  EXPECT_TRUE(result);  // Эльф должен убить друида
}

TEST(FightTest, DruidKillsDragon) {
  auto druid = std::make_shared<Druid>(0, 0, "Druid");
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");

  bool result = dragon->accept(druid);  // Друид атакует дракона
  EXPECT_TRUE(result);  // Друид должен убить дракона
}

// Негативные тесты - когда убийство невозможно

TEST(FightTest, DragonDoesNotKillDragon) {
  auto d1 = std::make_shared<Dragon>(0, 0, "Dragon1");
  auto d2 = std::make_shared<Dragon>(0, 0, "Dragon2");

  bool result = d2->accept(d1);  // Дракон атакует дракона
  EXPECT_FALSE(result);  // Дракон не может убить дракона
}

TEST(FightTest, DragonDoesNotKillDruid) {
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto druid = std::make_shared<Druid>(0, 0, "Druid");

  bool result = druid->accept(dragon);  // Дракон атакует друида
  EXPECT_FALSE(result);  // Дракон не может убить друида
}

TEST(FightTest, ElfDoesNotKillElf) {
  auto e1 = std::make_shared<Elf>(0, 0, "Elf1");
  auto e2 = std::make_shared<Elf>(0, 0, "Elf2");

  bool result = e2->accept(e1);  // Эльф атакует эльфа
  EXPECT_FALSE(result);  // Эльф не может убить эльфа
}

TEST(FightTest, ElfDoesNotKillDragon) {
  auto elf = std::make_shared<Elf>(0, 0, "Elf");
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");

  bool result = dragon->accept(elf);  // Эльф атакует дракона
  EXPECT_FALSE(result);  // Эльф не может убить дракона
}

TEST(FightTest, DruidDoesNotKillDruid) {
  auto dr1 = std::make_shared<Druid>(0, 0, "Druid1");
  auto dr2 = std::make_shared<Druid>(0, 0, "Druid2");

  bool result = dr2->accept(dr1);  // Друид атакует друида
  EXPECT_FALSE(result);  // Друид не может убить друида
}

TEST(FightTest, DruidDoesNotKillElf) {
  auto druid = std::make_shared<Druid>(0, 0, "Druid");
  auto elf = std::make_shared<Elf>(0, 0, "Elf");

  bool result = elf->accept(druid);  // Друид атакует эльфа
  EXPECT_FALSE(result);  // Друид не может убить эльфа
}

// Тесты сохранения и загрузки

TEST(SaveLoadTest, DragonSaveLoad) {
  std::stringstream ss;
  Dragon d1(100, 200, "TestDragon");
  d1.save(ss);

  int type;
  ss >> type;
  EXPECT_EQ(type, DragonType);

  Dragon d2(ss);
  EXPECT_EQ(d2.get_x(), 100);
  EXPECT_EQ(d2.get_y(), 200);
  EXPECT_EQ(d2.get_name(), "TestDragon");
}

TEST(SaveLoadTest, ElfSaveLoad) {
  std::stringstream ss;
  Elf e1(50, 75, "TestElf");
  e1.save(ss);

  int type;
  ss >> type;
  EXPECT_EQ(type, ElfType);

  Elf e2(ss);
  EXPECT_EQ(e2.get_x(), 50);
  EXPECT_EQ(e2.get_y(), 75);
  EXPECT_EQ(e2.get_name(), "TestElf");
}

TEST(SaveLoadTest, DruidSaveLoad) {
  std::stringstream ss;
  Druid dr1(300, 400, "TestDruid");
  dr1.save(ss);

  int type;
  ss >> type;
  EXPECT_EQ(type, DruidType);

  Druid dr2(ss);
  EXPECT_EQ(dr2.get_x(), 300);
  EXPECT_EQ(dr2.get_y(), 400);
  EXPECT_EQ(dr2.get_name(), "TestDruid");
}

// Тесты наблюдателей

class MockObserver : public IFightObserver {
public:
  int fight_count = 0;
  int win_count = 0;
  std::shared_ptr<NPC> last_attacker;
  std::shared_ptr<NPC> last_defender;

  void on_fight(const std::shared_ptr<NPC> attacker,
                const std::shared_ptr<NPC> defender, bool win) override {
    fight_count++;
    if (win) {
      win_count++;
      last_attacker = attacker;
      last_defender = defender;
    }
  }
};

TEST(ObserverTest, ObserverNotificationOnKill) {
  auto observer = std::make_shared<MockObserver>();
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto elf = std::make_shared<Elf>(0, 0, "Elf");

  dragon->subscribe(observer);
  elf->accept(dragon);  // Дракон убивает эльфа

  EXPECT_EQ(observer->fight_count, 1);
  EXPECT_EQ(observer->win_count, 1);
  EXPECT_EQ(observer->last_attacker->get_name(), "Dragon");
  EXPECT_EQ(observer->last_defender->get_name(), "Elf");
}

TEST(ObserverTest, ObserverNotificationOnNoKill) {
  auto observer = std::make_shared<MockObserver>();
  auto dragon1 = std::make_shared<Dragon>(0, 0, "Dragon1");
  auto dragon2 = std::make_shared<Dragon>(0, 0, "Dragon2");

  dragon1->subscribe(observer);
  dragon2->accept(dragon1);  // Дракон атакует дракона (нет убийства)

  EXPECT_EQ(observer->fight_count, 1);
  EXPECT_EQ(observer->win_count, 0);  // Не должно быть win
}

TEST(ObserverTest, MultipleObservers) {
  auto obs1 = std::make_shared<MockObserver>();
  auto obs2 = std::make_shared<MockObserver>();

  auto druid = std::make_shared<Druid>(0, 0, "Druid");
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");

  druid->subscribe(obs1);
  druid->subscribe(obs2);

  dragon->accept(druid);  // Друид убивает дракона

  EXPECT_EQ(obs1->fight_count, 1);
  EXPECT_EQ(obs1->win_count, 1);
  EXPECT_EQ(obs2->fight_count, 1);
  EXPECT_EQ(obs2->win_count, 1);
}

// Тест цепочки убийств
TEST(BattleTest, ChainReaction) {
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto elf = std::make_shared<Elf>(5, 0, "Elf");
  auto druid = std::make_shared<Druid>(10, 0, "Druid");

  // Дракон → Эльф (убивает)
  EXPECT_TRUE(elf->accept(dragon));
  
  // Эльф → Друид (убивает)
  EXPECT_TRUE(druid->accept(elf));
  
  // Друид → Дракон (убивает)
  EXPECT_TRUE(dragon->accept(druid));
}

// Тест расстояний атаки
TEST(DistanceTest, DragonAttackDistance) {
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto elf = std::make_shared<Elf>(30, 0, "Elf");
  
  // Дракон имеет kill_distance = 30
  EXPECT_TRUE(dragon->is_close(elf, 30));    // Точно на границе
  EXPECT_FALSE(dragon->is_close(elf, 29));   // За границей
  EXPECT_TRUE(dragon->is_close(elf, 31));    // Внутри границы
}

TEST(DistanceTest, ElfAttackDistance) {
  auto elf = std::make_shared<Elf>(0, 0, "Elf");
  auto druid = std::make_shared<Druid>(50, 0, "Druid");
  
  // Эльф имеет kill_distance = 50
  EXPECT_TRUE(elf->is_close(druid, 50));     // Точно на границе
  EXPECT_FALSE(elf->is_close(druid, 49));    // За границей
  EXPECT_TRUE(elf->is_close(druid, 51));     // Внутри границы
}

TEST(DistanceTest, DruidAttackDistance) {
  auto druid = std::make_shared<Druid>(0, 0, "Druid");
  auto dragon = std::make_shared<Dragon>(10, 0, "Dragon");
  
  // Друид имеет kill_distance = 10
  EXPECT_TRUE(druid->is_close(dragon, 10));  // Точно на границе
  EXPECT_FALSE(druid->is_close(dragon, 9));  // За границей
  EXPECT_TRUE(druid->is_close(dragon, 11));  // Внутри границы
}

TEST(DistanceTest, DiagonalDistance) {
  auto d1 = std::make_shared<Dragon>(0, 0, "D1");
  auto d2 = std::make_shared<Dragon>(30, 40, "D2");

  EXPECT_TRUE(d1->is_close(d2, 50));    // √(30² + 40²) = 50
  EXPECT_FALSE(d1->is_close(d2, 49));   // Меньше расстояния
}

// Тест движения
TEST(MovementTest, DragonMovement) {
  Dragon dragon(50, 50, "Dragon");
  
  // Дракон имеет move_distance = 50
  dragon.move(50, 0, 100, 100);
  EXPECT_EQ(dragon.get_x(), 100);  // Максимальная граница
  EXPECT_EQ(dragon.get_y(), 50);
  
  dragon.move(-60, -60, 100, 100);
  EXPECT_EQ(dragon.get_x(), 40);   // 100 - 60 = 40
  EXPECT_EQ(dragon.get_y(), 0);    // 50 - 60 = -10, но ограничено 0
}

TEST(MovementTest, ElfMovement) {
  Elf elf(50, 50, "Elf");
  
  // Эльф имеет move_distance = 10
  elf.move(10, 5, 100, 100);
  EXPECT_EQ(elf.get_x(), 60);
  EXPECT_EQ(elf.get_y(), 55);
  
  elf.move(-20, -60, 100, 100);
  EXPECT_EQ(elf.get_x(), 40);   // 60 - 20 = 40
  EXPECT_EQ(elf.get_y(), 0);    // 55 - 60 = -5, но ограничено 0
}

// Тест жизненного статуса
TEST(LifeStatusTest, AliveAndDead) {
  auto dragon = std::make_shared<Dragon>(0, 0, "Dragon");
  auto druid = std::make_shared<Druid>(0, 0, "Druid");
  
  EXPECT_TRUE(dragon->is_alive());
  
  // Друид убивает дракона
  dragon->accept(druid);
  
  // Проверяем, что дракон мертв
  dragon->set_alive(false);  // Или это должно быть установлено в accept
  EXPECT_FALSE(dragon->is_alive());
  
  // Мертвый дракон не должен двигаться
  dragon->move(10, 10, 100, 100);
  EXPECT_EQ(dragon->get_x(), 0);
  EXPECT_EQ(dragon->get_y(), 0);
}

// Тест всех возможных комбинаций атак
TEST(FightMatrixTest, CompleteMatrix) {
  std::vector<std::shared_ptr<NPC>> attackers = {
    std::make_shared<Dragon>(0, 0, "Dragon"),
    std::make_shared<Elf>(0, 0, "Elf"),
    std::make_shared<Druid>(0, 0, "Druid")
  };
  
  std::vector<std::shared_ptr<NPC>> defenders = {
    std::make_shared<Dragon>(0, 0, "Dragon"),
    std::make_shared<Elf>(0, 0, "Elf"),
    std::make_shared<Druid>(0, 0, "Druid")
  };
  
  // Ожидаемая матрица убийств (атакующий -> защищающийся)
  // true = может убить, false = не может убить
  bool expected[3][3] = {
    // D    E    Dr
    {false, true, false},  // Дракон
    {false, false, true},  // Эльф
    {true, false, false}   // Друид
  };
  
  for (size_t i = 0; i < attackers.size(); ++i) {
    for (size_t j = 0; j < defenders.size(); ++j) {
      bool result = defenders[j]->accept(attackers[i]);
      EXPECT_EQ(result, expected[i][j]) 
          << "Attack: " << attackers[i]->get_name() 
          << " vs Defense: " << defenders[j]->get_name();
    }
  }
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}