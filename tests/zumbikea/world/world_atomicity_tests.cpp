#include <gtest/gtest.h>
#include <optional>
#include <zumbikea/entities/kind.hpp>
#include <zumbikea/entities/zombie/zombie.hpp>
#include <zumbikea/id.hpp>
#include <zumbikea/math/vec.hpp>
#include <zumbikea/world/world.hpp>

namespace {
	Zumbikea::Entities::IdWithKind zombie_id(Zumbikea::Core::Id id) {
		return {.id = id, .kind = Zumbikea::Entities::Kind::ZOMBIE};
	}

	Zumbikea::Entities::Zombie::Zombie zombie(Zumbikea::Core::Id id, Zumbikea::Math::Vec2 position) {
		return Zumbikea::Entities::Zombie::make_zombie(std::nullopt, id, position);
	}
} // namespace

TEST(WorldAtomicityTest, rejected_adds_leave_storage_and_map_unchanged) {
	Zumbikea::World::World     world;
	const Zumbikea::Math::Vec2 original_position{10, 20};
	ASSERT_TRUE(world.add(zombie(3001, original_position)));

	const Zumbikea::Math::Vec2 duplicate_id_position{30, 40};
	EXPECT_FALSE(world.add(zombie(3001, duplicate_id_position)));
	EXPECT_TRUE(world.has(zombie_id(3001)));
	EXPECT_FALSE(world.has(zombie_id(3002)));
	EXPECT_TRUE(world.add(zombie(3002, duplicate_id_position)));

	EXPECT_FALSE(world.add(zombie(3003, original_position)));
	EXPECT_FALSE(world.has(zombie_id(3003)));
	EXPECT_EQ(world.get_all_zombies().size(), 2U);

	ASSERT_TRUE(world.remove(zombie_id(3001)));
	EXPECT_TRUE(world.add(zombie(3003, original_position)));
}

TEST(WorldAtomicityTest, rejected_removal_preserves_storage_and_map) {
	Zumbikea::World::World     world;
	const Zumbikea::Math::Vec2 position{10, 20};
	ASSERT_TRUE(world.add(zombie(4001, position)));

	EXPECT_FALSE(world.remove(zombie_id(4002)));
	EXPECT_TRUE(world.has(zombie_id(4001)));
	EXPECT_EQ(world.get_all_zombies().size(), 1U);
	EXPECT_FALSE(world.add(zombie(4003, position)));

	ASSERT_TRUE(world.remove(zombie_id(4001)));
	EXPECT_FALSE(world.has(zombie_id(4001)));
	EXPECT_TRUE(world.add(zombie(4003, position)));
}
