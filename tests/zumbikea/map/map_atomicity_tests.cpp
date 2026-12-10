#include <gtest/gtest.h>
#include <zumbikea/entities/kind.hpp>
#include <zumbikea/id.hpp>
#include <zumbikea/map/entry.hpp>
#include <zumbikea/map/map.hpp>
#include <zumbikea/math/vec.hpp>

namespace {
	Zumbikea::Entities::IdWithKind zombie_id(Zumbikea::Core::Id id) {
		return {.id = id, .kind = Zumbikea::Entities::Kind::ZOMBIE};
	}

	Zumbikea::Map::Entry map_entry(Zumbikea::Core::Id id, Zumbikea::Math::Vec2 position) {
		return {.id = zombie_id(id), .position = position};
	}
} // namespace

TEST(MapAtomicityTest, rejected_adds_leave_existing_entries_unchanged) {
	Zumbikea::Map::Map map;
	const auto         original = map_entry(1001, {10, 20});
	ASSERT_TRUE(map.add(original));

	const auto duplicate_id = map_entry(1001, {30, 40});
	EXPECT_FALSE(map.add(duplicate_id));
	EXPECT_TRUE(map.exists(original.id));
	EXPECT_FALSE(map.overlapps(duplicate_id.position));

	const auto duplicate_position = map_entry(1002, original.position);
	EXPECT_FALSE(map.add(duplicate_position));
	EXPECT_FALSE(map.exists(duplicate_position.id));
	EXPECT_TRUE(map.overlapps(original.position));

	EXPECT_TRUE(map.add(map_entry(1003, duplicate_id.position)));
}

TEST(MapAtomicityTest, rejected_removals_leave_existing_entries_unchanged) {
	Zumbikea::Map::Map map;
	const auto         original = map_entry(2001, {10, 20});
	ASSERT_TRUE(map.add(original));

	const auto                 missing_id = zombie_id(2002);
	const Zumbikea::Math::Vec2 missing_position{30, 40};
	EXPECT_FALSE(map.remove(missing_id));
	EXPECT_FALSE(map.remove(missing_position));
	EXPECT_TRUE(map.exists(original.id));
	EXPECT_TRUE(map.overlapps(original.position));

	ASSERT_TRUE(map.remove(original.id));
	EXPECT_FALSE(map.exists(original.id));
	EXPECT_FALSE(map.overlapps(original.position));
	EXPECT_TRUE(map.add(map_entry(2002, original.position)));
}
